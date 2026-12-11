#ifndef GUARD_DAY_NIGHT_H
#define GUARD_DAY_NIGHT_H

// Pure Gold: day and night cycle read from the cartridge clock (RTC)

enum
{
    TIME_OF_DAY_MORNING,
    TIME_OF_DAY_DAY,
    TIME_OF_DAY_EVENING,
    TIME_OF_DAY_NIGHT,
};

void DayNight_Init(void);
void DayNight_Update(void);
u8 DayNight_GetTimeOfDay(void);
void DayNight_ApplyTintToPltt(void);
u16 DayNight_GetWildSpecies(u16 species);

#endif // GUARD_DAY_NIGHT_H
