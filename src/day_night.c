// Pure Gold: day and night cycle.
// The time comes from the cartridge clock (RTC), which emulators fill in with the
// computer's clock. Outdoor maps get a colour tint for the time of day, like the
// morning, day and night of Gold and Silver plus the evening of HeartGold and SoulSilver.
// Nothing is stored in the save file, so trading with the original games is unaffected.
// If there is no clock, or the clock never moves (an emulator with its clock turned
// off), the game stays in daytime.
#include "global.h"
#include "main.h"
#include "overworld.h"
#include "fieldmap.h"
#include "palette.h"
#include "siirtc.h"
#include "day_night.h"
#include "constants/map_types.h"
#include "constants/species.h"

#define RTC_READ_INTERVAL 60 // frames between clock reads

static bool8 sRtcFound;
static bool8 sRtcRunning;
static u8 sHour;
static u8 sLastSecond;
static bool8 sClockMoved;
static u8 sTimer;
static u8 sTimeOfDay;
static bool8 sTintActive;

// Multipliers out of 32 for red, green and blue
static const u8 sTints[][3] = {
    [TIME_OF_DAY_MORNING] = {32, 30, 27},
    [TIME_OF_DAY_DAY]     = {32, 32, 32},
    [TIME_OF_DAY_EVENING] = {32, 24, 19},
    [TIME_OF_DAY_NIGHT]   = {16, 18, 28},
};

static u8 BcdToBin(u8 bcd)
{
    return (bcd >> 4) * 10 + (bcd & 0xF);
}

static u8 HourToTimeOfDay(u8 hour)
{
#ifdef PUREGOLD_DNS_FORCE_HOUR
    hour = PUREGOLD_DNS_FORCE_HOUR;
#endif
    if (hour >= 4 && hour < 10)
        return TIME_OF_DAY_MORNING;
    if (hour >= 10 && hour < 17)
        return TIME_OF_DAY_DAY;
    if (hour >= 17 && hour < 20)
        return TIME_OF_DAY_EVENING;
    return TIME_OF_DAY_NIGHT;
}

static void ReadClock(void)
{
    struct SiiRtcInfo rtc;
    u16 ime = REG_IME;
    u8 hour, second;

    REG_IME = 0;
    if (!SiiRtcGetTime(&rtc))
    {
        REG_IME = ime;
        return;
    }
    REG_IME = ime;

    hour = BcdToBin(rtc.hour & 0x3F);
    second = BcdToBin(rtc.second & 0x7F);
    if (hour >= 24 || second >= 60)
    {
        sRtcRunning = FALSE;
        return;
    }
    // A clock that has never moved since the game started is treated as stopped
    // (for example an emulator with its clock option turned off), so the game stays in daytime.
    if (sLastSecond != 0xFF && second != sLastSecond)
        sClockMoved = TRUE;
    sLastSecond = second;
    sRtcRunning = sClockMoved;
    sHour = hour;
}

void DayNight_Init(void)
{
    u16 ime = REG_IME;

    REG_IME = 0;
    SiiRtcUnprotect();
    sRtcFound = ((SiiRtcProbe() & 0xF) == 1);
    REG_IME = ime;
    sRtcRunning = FALSE;
    sLastSecond = 0xFF;
    sClockMoved = FALSE;
    sTimer = 0;
    sTimeOfDay = TIME_OF_DAY_DAY;
    sTintActive = FALSE;
    if (sRtcFound)
        ReadClock();
}

static bool8 MapHasDayNight(void)
{
    switch (gMapHeader.mapType)
    {
    case MAP_TYPE_TOWN:
    case MAP_TYPE_CITY:
    case MAP_TYPE_ROUTE:
    case MAP_TYPE_OCEAN_ROUTE:
        return TRUE;
    }
    return FALSE;
}

// Called every frame from the overworld
void DayNight_Update(void)
{
    if (sRtcFound && ++sTimer >= RTC_READ_INTERVAL)
    {
        sTimer = 0;
        ReadClock();
    }
    if (sRtcFound && sRtcRunning)
        sTimeOfDay = HourToTimeOfDay(sHour);
    else
        sTimeOfDay = TIME_OF_DAY_DAY;
#ifdef PUREGOLD_DNS_FORCE_HOUR
    sTimeOfDay = HourToTimeOfDay(0);
#endif
    sTintActive = (sTimeOfDay != TIME_OF_DAY_DAY && IsOverworldCallback2() && MapHasDayNight());
}

u8 DayNight_GetTimeOfDay(void)
{
    return sTimeOfDay;
}

static void TintRange(u16 *dest, const u16 *src, u32 count, const u8 *tint)
{
    u32 i;
    for (i = 0; i < count; i++)
    {
        u32 c = src[i];
        u32 r = ((c & 0x1F) * tint[0]) >> 5;
        u32 g = (((c >> 5) & 0x1F) * tint[1]) >> 5;
        u32 b = (((c >> 10) & 0x1F) * tint[2]) >> 5;
        dest[i] = r | (g << 5) | (b << 10);
    }
}

// Called from TransferPlttBuffer after the palette buffer was copied to the hardware
void DayNight_ApplyTintToPltt(void)
{
    const u8 *tint;

    // Only on the overworld: menus opened from the map (BAG, POKéMON, ...) keep their own colours
    if (!sTintActive || !IsOverworldCallback2())
        return;
    tint = sTints[sTimeOfDay];
    // Map tileset palettes (0-12); the window and text palettes (13-15) stay as they are
    TintRange((u16 *)BG_PLTT, gPlttBufferFaded, NUM_PALS_TOTAL * 16, tint);
    // All sprite palettes
    TintRange((u16 *)OBJ_PLTT, gPlttBufferFaded + 256, 256, tint);
}

// Wild Pokémon by time of day, in the style of Gold and Silver.
// Only grass encounters on outdoor maps change; the slot keeps its level and rate.
// At night a day-only Pokémon is swapped for its night partner, and during the
// morning and day a night-only Pokémon is swapped for its day partner.
static const u16 sDayToNight[][2] = {
    {SPECIES_PIDGEY,     SPECIES_HOOTHOOT},
    {SPECIES_PIDGEOTTO,  SPECIES_NOCTOWL},
    {SPECIES_LEDYBA,     SPECIES_SPINARAK},
    {SPECIES_LEDIAN,     SPECIES_ARIADOS},
    {SPECIES_CATERPIE,   SPECIES_SPINARAK},
    {SPECIES_METAPOD,    SPECIES_SPINARAK},
    {SPECIES_BUTTERFREE, SPECIES_ARIADOS},
    {SPECIES_WEEDLE,     SPECIES_HOOTHOOT},
    {SPECIES_KAKUNA,     SPECIES_HOOTHOOT},
    {SPECIES_SENTRET,    SPECIES_RATTATA},
    {SPECIES_FURRET,     SPECIES_RATICATE},
    {SPECIES_SPEAROW,    SPECIES_RATTATA},
    {SPECIES_FEAROW,     SPECIES_RATICATE},
    {SPECIES_BELLSPROUT, SPECIES_ODDISH},
    {SPECIES_WEEPINBELL, SPECIES_GLOOM},
    {SPECIES_HOPPIP,     SPECIES_ZUBAT},
    {SPECIES_SKIPLOOM,   SPECIES_GOLBAT},
    {SPECIES_SUNKERN,    SPECIES_VENONAT},
};

static const u16 sNightToDay[][2] = {
    {SPECIES_HOOTHOOT,   SPECIES_PIDGEY},
    {SPECIES_NOCTOWL,    SPECIES_PIDGEOTTO},
    {SPECIES_SPINARAK,   SPECIES_LEDYBA},
    {SPECIES_ARIADOS,    SPECIES_LEDIAN},
    {SPECIES_ODDISH,     SPECIES_BELLSPROUT},
    {SPECIES_GLOOM,      SPECIES_WEEPINBELL},
    {SPECIES_MEOWTH,     SPECIES_PIDGEY},
    {SPECIES_PERSIAN,    SPECIES_PIDGEOTTO},
    {SPECIES_VENONAT,    SPECIES_PIDGEY},
    {SPECIES_VENOMOTH,   SPECIES_PIDGEOTTO},
    {SPECIES_MURKROW,    SPECIES_SPEAROW},
};

u16 DayNight_GetWildSpecies(u16 species)
{
    u32 i;

    // Without a working clock every Pokémon of the area can appear, as before
    if (!sRtcFound || !sRtcRunning || !MapHasDayNight())
        return species;
    if (sTimeOfDay == TIME_OF_DAY_NIGHT)
    {
        for (i = 0; i < ARRAY_COUNT(sDayToNight); i++)
            if (sDayToNight[i][0] == species)
                return sDayToNight[i][1];
    }
    else
    {
        for (i = 0; i < ARRAY_COUNT(sNightToDay); i++)
            if (sNightToDay[i][0] == species)
                return sNightToDay[i][1];
    }
    return species;
}
