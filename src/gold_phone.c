#include "global.h"
#include "gflib.h"
#include "battle.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "item.h"
#include "list_menu.h"
#include "menu.h"
#include "menu_indicators.h"
#include "new_menu_helpers.h"
#include "overworld.h"
#include "quest_log.h"
#include "random.h"
#include "script.h"
#include "strings.h"
#include "task.h"
#include "text_window.h"
#include "constants/gold_phone.h"
#include "constants/items.h"
#include "constants/map_types.h"
#include "constants/opponents.h"
#include "constants/songs.h"
#include "constants/region_map_sections.h"

// Pure Gold: POKéGEAR phone, as in Gold/Silver/Crystal.
//
// The hack's phone (data/maps/Route35/scripts.inc, "Sign4") only worked from phone booths, listed contacts as
// "MEM3".."MEM6" and contacts never called. Its contacts, call conversations and rematch battles are kept; this
// file adds:
// - the contact list with names (booths, the start menu and the bag all open it),
// - ten contact slots instead of eight,
// - incoming calls while walking outside: chat, a rematch, or a gift to pick up (Crystal's phone gifts).

extern const u8 EventScript_PhoneIncomingCall[];
extern const u8 EventScript_Pokegear[];
extern const u8 EventScript_Radio[];

enum
{
    GIFT_NONE,
    GIFT_FIRE_STONE,
    GIFT_LEAF_STONE,
    GIFT_THUNDER_STONE,
    GIFT_WATER_STONE,
    GIFT_STAR_PIECE,
    GIFT_NUGGET,
    GIFT_SILK_SCARF,
    GIFT_BALLS,
    GIFT_BERRIES,
    GIFT_HP_UP,
};

struct PhoneContact
{
    u16 trainerId;      // for the name and class
    const u8 *place;    // where they wait for a rematch or with a gift
    u8 gift;
};

static const u8 sPlace_Route26[] = _("ROUTE 26");
static const u8 sPlace_Route27[] = _("ROUTE 27");
static const u8 sPlace_Route30[] = _("ROUTE 30");
static const u8 sPlace_Route31[] = _("ROUTE 31");
static const u8 sPlace_Route32[] = _("ROUTE 32");
static const u8 sPlace_Route33[] = _("ROUTE 33");
static const u8 sPlace_Route34[] = _("ROUTE 34");
static const u8 sPlace_Route35[] = _("ROUTE 35");
static const u8 sPlace_Route36[] = _("ROUTE 36");
static const u8 sPlace_Route38[] = _("ROUTE 38");
static const u8 sPlace_Route39[] = _("ROUTE 39");
static const u8 sPlace_Route42[] = _("ROUTE 42");
static const u8 sPlace_Route43[] = _("ROUTE 43");
static const u8 sPlace_Route44[] = _("ROUTE 44");
static const u8 sPlace_Route45[] = _("ROUTE 45");
static const u8 sPlace_Route46[] = _("ROUTE 46");
static const u8 sPlace_NationalPark[] = _("the NATIONAL PARK");
static const u8 sPlace_Lighthouse[] = _("the LIGHTHOUSE");

#define MAX_CONTACT_ID 40

// Indexed by the hack's contact id (the call scripts in Route35/scripts.inc use the same ids).
static const struct PhoneContact sContacts[MAX_CONTACT_ID + 1] =
{
    [1]  = {TRAINER_YOUNGSTER_JOEY_2,     sPlace_Route30,      GIFT_HP_UP},
    [2]  = {TRAINER_BUG_CATCHER_WADE,     sPlace_Route31,      GIFT_BERRIES},
    [3]  = {TRAINER_FISHERMAN_RALPH,      sPlace_Route32,      GIFT_NONE},
    [4]  = {TRAINER_PICNICKER_LIZ,        sPlace_Route32,      GIFT_NONE},
    [5]  = {TRAINER_HIKER_ANTHONY,        sPlace_Route33,      GIFT_NONE},
    [6]  = {TRAINER_CAMPER_TODD,          sPlace_Route34,      GIFT_NONE},
    [7]  = {TRAINER_PICNICKER_GINA,       sPlace_Route34,      GIFT_LEAF_STONE},
    [8]  = {TRAINER_JUGGLER_IRWIN,        sPlace_Route35,      GIFT_NONE},
    [9]  = {TRAINER_BUG_CATCHER_ARNIE,    sPlace_Route35,      GIFT_NONE},
    [16] = {TRAINER_SCHOOLBOY_JACK,       sPlace_NationalPark, GIFT_NONE},
    [17] = {TRAINER_POKEFAN_BEVERLY,      sPlace_NationalPark, GIFT_NUGGET},
    [18] = {TRAINER_SCHOOLBOY_ALAN,       sPlace_Route36,      GIFT_FIRE_STONE},
    [19] = {TRAINER_LASS_DANA,            sPlace_Route38,      GIFT_THUNDER_STONE},
    [20] = {TRAINER_SCHOOLBOY_CHAD,       sPlace_Route38,      GIFT_NONE},
    [21] = {TRAINER_POKEFAN_DEREK,        sPlace_Route39,      GIFT_NUGGET},
    [22] = {TRAINER_PICNICKER_ERIN,       sPlace_Route46,      GIFT_NONE},
    [23] = {TRAINER_SAILOR_HUEY_2,        sPlace_Lighthouse,   GIFT_NONE},
    [24] = {TRAINER_FISHERMAN_CHRIS,      sPlace_Route42,      GIFT_WATER_STONE},
    [25] = {TRAINER_PICNICKER_TIFFANY,    sPlace_Route43,      GIFT_SILK_SCARF},
    [32] = {TRAINER_POKEMANIAC_BRENT,     sPlace_Route43,      GIFT_NONE},
    [33] = {TRAINER_FISHERMAN_WILTON,     sPlace_Route44,      GIFT_BALLS},
    [34] = {TRAINER_BIRD_KEEPER_VANCE,    sPlace_Route44,      GIFT_NONE},
    [35] = {TRAINER_BLACK_BELT_KENJI,     sPlace_Route45,      GIFT_NONE},
    [36] = {TRAINER_HIKER_PARRY_3,        sPlace_Route45,      GIFT_NONE},
    [37] = {TRAINER_COOLTRAINER_BETH,     sPlace_Route26,      GIFT_NONE},
    [38] = {TRAINER_BIRD_KEEPER_JOSE_3,   sPlace_Route27,      GIFT_STAR_PIECE},
    [39] = {TRAINER_COOLTRAINER_GAVEN_3,  sPlace_Route26,      GIFT_NONE},
    [40] = {TRAINER_COOLTRAINER_REENA_4,  sPlace_Route27,      GIFT_NONE},
};

static const u16 sSlotVars[PHONE_CONTACT_SLOTS] = {
    0x7000, 0x7001, 0x7002, 0x7003, 0x7004, 0x7005, 0x7006, 0x7007, VAR_PHONE_SLOT_9, VAR_PHONE_SLOT_10
};

static bool8 IsValidContact(u16 id)
{
    return id != 0 && id <= MAX_CONTACT_ID && sContacts[id].trainerId != 0;
}

static u16 GetSlot(u8 slot)
{
    return VarGet(sSlotVars[slot]);
}

static u8 FindContactSlot(u16 id)
{
    u8 i;
    for (i = 0; i < PHONE_CONTACT_SLOTS; i++)
    {
        if (GetSlot(i) == id)
            return i;
    }
    return 0xFF;
}

static u8 CountContacts(void)
{
    u8 i, n = 0;
    for (i = 0; i < PHONE_CONTACT_SLOTS; i++)
    {
        if (IsValidContact(GetSlot(i)))
            n++;
    }
    return n;
}

// "JOEY YOUNGSTER"
static void BufferContactName(u8 *dest, u16 id, bool8 withClass)
{
    const struct Trainer *trainer = &gTrainers[sContacts[id].trainerId];
    dest = StringCopy(dest, trainer->trainerName);
    if (withClass)
    {
        *dest++ = CHAR_SPACE;
        StringCopy(dest, gTrainerClassNames[trainer->trainerClass]);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Registering (Route35_EventScript_Juggler228_2, shared by every contact). Contact id in 0x700C.

// VAR_RESULT = slot of contact 0x700C, or 0xFF
void Phone_FindContact(void)
{
    gSpecialVar_Result = FindContactSlot(VarGet(0x700C));
}

// VAR_RESULT = a free slot, or 0xFF
void Phone_GetFreeSlot(void)
{
    gSpecialVar_Result = FindContactSlot(0);
}

void Phone_RegisterContact(void)
{
    u16 id = VarGet(0x700C);
    u8 slot;

    if (FindContactSlot(id) != 0xFF)
        return;
    slot = FindContactSlot(0);
    if (slot != 0xFF)
        VarSet(sSlotVars[slot], id);
}

void Phone_DeleteContact(void)
{
    u16 id = VarGet(0x700C);
    u8 slot;

    while ((slot = FindContactSlot(id)) != 0xFF)
        VarSet(sSlotVars[slot], 0);
    if (IsValidContact(id))
        FlagClear(FLAG_PHONE_GIFT_BASE + id);
}

// ---------------------------------------------------------------------------------------------------------------
// Lists on the field: the POKéGEAR menu, the contact list (MOM, ELM, the registered trainers) and the radio.
// The chosen item's value goes to VAR_RESULT (PHONE_MENU_CANCEL for EXIT or B) and its contact id to VAR_0x8004.

#define LIST_MAX_ITEMS (2 + PHONE_CONTACT_SLOTS + 1)
#define LIST_MAX_SHOWN 6
#define LIST_NAME_LENGTH 32

struct PhoneListMenu
{
    struct ListMenuItem items[LIST_MAX_ITEMS];
    u8 names[LIST_MAX_ITEMS][LIST_NAME_LENGTH];
    u16 results[LIST_MAX_ITEMS];
    u16 ids[LIST_MAX_ITEMS];
    u8 count;
    u8 windowId;
    u8 listTaskId;
    u8 arrowTaskId;
    u16 scroll;
};

static EWRAM_DATA struct PhoneListMenu *sPhoneList = NULL;

static const u8 sText_Mom[] = _("MOM");
static const u8 sText_Elm[] = _("PROF. ELM");
static const u8 sText_Exit[] = _("EXIT");
static const u8 sText_Call[] = _("PHONE");
static const u8 sText_Radio[] = _("RADIO");
static const u8 sText_RadioMarch[] = _("POKéMON MARCH");
static const u8 sText_RadioLullaby[] = _("POKéMON LULLABY");
static const u8 sText_RadioPokeFlute[] = _("POKé FLUTE");
static const u8 sText_RadioUnown[] = _("??????");
static const u8 sText_RadioOff[] = _("TURN OFF");

static void Task_PhoneListMenu(u8 taskId);

static void PhoneList_MoveCursor(s32 index, bool8 onInit, struct ListMenu *list)
{
    if (!onInit)
        PlaySE(SE_SELECT);
}

static void StartList(void)
{
    sPhoneList = AllocZeroed(sizeof(*sPhoneList));
}

static void AddListItem(const u8 *name, u16 result, u16 id)
{
    u8 n = sPhoneList->count;
    StringCopy(sPhoneList->names[n], name);
    sPhoneList->items[n].label = sPhoneList->names[n];
    sPhoneList->items[n].index = n;
    sPhoneList->results[n] = result;
    sPhoneList->ids[n] = id;
    sPhoneList->count++;
}

static void ShowList(void)
{
    struct ListMenuTemplate template;
    struct WindowTemplate windowTemplate;
    u8 i;
    s32 width, maxWidth = 0;
    u8 shown;

    for (i = 0; i < sPhoneList->count; i++)
    {
        width = GetStringWidth(FONT_NORMAL, sPhoneList->names[i], 0);
        if (width > maxWidth)
            maxWidth = width;
    }
    shown = sPhoneList->count < LIST_MAX_SHOWN ? sPhoneList->count : LIST_MAX_SHOWN;

    windowTemplate = SetWindowTemplateFields(0, 1, 1, (maxWidth + 9) / 8 + 1, (shown * 14 + 7) / 8, 15, 0x038);
    sPhoneList->windowId = AddWindow(&windowTemplate);
    SetStdWindowBorderStyle(sPhoneList->windowId, FALSE);

    template.items = sPhoneList->items;
    template.moveCursorFunc = PhoneList_MoveCursor;
    template.itemPrintFunc = NULL;
    template.totalItems = sPhoneList->count;
    template.maxShowed = shown;
    template.windowId = sPhoneList->windowId;
    template.header_X = 0;
    template.item_X = 8;
    template.cursor_X = 0;
    template.upText_Y = 0;
    template.cursorPal = 2;
    template.fillValue = 1;
    template.cursorShadowPal = 3;
    template.lettersSpacing = 1;
    template.itemVerticalPadding = 0;
    template.scrollMultiple = LIST_NO_MULTIPLE_SCROLL;
    template.fontId = FONT_NORMAL;
    template.cursorKind = 0;
    sPhoneList->listTaskId = ListMenuInit(&template, 0, 0);

    sPhoneList->arrowTaskId = TASK_NONE;
    if (sPhoneList->count > LIST_MAX_SHOWN)
    {
        struct ScrollArrowsTemplate arrows = {
            .firstArrowType = SCROLL_ARROW_UP,
            .firstX = windowTemplate.width * 4 + 8,
            .firstY = 2,
            .secondArrowType = SCROLL_ARROW_DOWN,
            .secondX = windowTemplate.width * 4 + 8,
            .secondY = 8 + windowTemplate.height * 8 + 6,
            .fullyUpThreshold = 0,
            .fullyDownThreshold = sPhoneList->count - shown,
            .tileTag = 2000,
            .palTag = 100,
            .palNum = 0,
        };
        sPhoneList->arrowTaskId = AddScrollIndicatorArrowPair(&arrows, &sPhoneList->scroll);
    }

    PutWindowTilemap(sPhoneList->windowId);
    CopyWindowToVram(sPhoneList->windowId, COPYWIN_FULL);
    CreateTask(Task_PhoneListMenu, 8);
}

void Phone_ShowContactList(void)
{
    u8 i, buffer[LIST_NAME_LENGTH];

    StartList();
    AddListItem(sText_Mom, PHONE_MENU_MOM, 0);
    AddListItem(sText_Elm, PHONE_MENU_ELM, 0);
    for (i = 0; i < PHONE_CONTACT_SLOTS; i++)
    {
        u16 id = GetSlot(i);
        if (IsValidContact(id))
        {
            BufferContactName(buffer, id, TRUE);
            AddListItem(buffer, PHONE_MENU_CONTACT, id);
        }
    }
    AddListItem(sText_Exit, PHONE_MENU_CANCEL, 0);
    ShowList();
}

// VAR_RESULT = TRUE if the POKéGEAR has its radio (the RADIO-VISIO from the Goldenrod RADIO TOWER quiz)
void Pokegear_HasRadio(void)
{
    gSpecialVar_Result = CheckBagHasItem(ITEM_RADIO_CARD, 1);
}

void Pokegear_ShowMainMenu(void)
{
    StartList();
    AddListItem(sText_Call, POKEGEAR_MENU_PHONE, 0);
    AddListItem(sText_Radio, POKEGEAR_MENU_RADIO, 0);
    AddListItem(sText_Exit, PHONE_MENU_CANCEL, 0);
    ShowList();
}

static bool8 InRuinsOfAlph(void)
{
    return gMapHeader.regionMapSectionId == MAPSEC_RUINS_OF_ALPH;
}

void Radio_ShowChannels(void)
{
    StartList();
    AddListItem(sText_RadioMarch, RADIO_CHANNEL_MARCH, 0);
    AddListItem(sText_RadioLullaby, RADIO_CHANNEL_LULLABY, 0);
    if (CheckBagHasItem(ITEM_EXPN_CARD, 1))
        AddListItem(sText_RadioPokeFlute, RADIO_CHANNEL_POKE_FLUTE, 0);
    if (InRuinsOfAlph())
        AddListItem(sText_RadioUnown, RADIO_CHANNEL_UNOWN, 0);
    AddListItem(sText_RadioOff, RADIO_CHANNEL_OFF, 0);
    AddListItem(sText_Exit, PHONE_MENU_CANCEL, 0);
    ShowList();
}

// VAR_RESULT = RADIO_CHANNEL_*. Plays it instead of the map's music until the next map or battle
// (both play the map's music again). STR_VAR_1 = channel name.
// From ELM's call about the Radio Tower (Cianwood) until ARCHER is beaten, every channel plays Team Rocket's theme.
#define FLAG_RADIO_TOWER_TAKEOVER_STARTED 0x110A
#define FLAG_RADIO_TOWER_FREED            0x10BD
static const u8 sText_RadioRocket[] = _("TEAM ROCKET's broadcast");

static bool8 IsRadioTowerTakenOver(void)
{
    return FlagGet(FLAG_RADIO_TOWER_TAKEOVER_STARTED) && !FlagGet(FLAG_RADIO_TOWER_FREED);
}

void Radio_PlayChannel(void)
{
    if (gSpecialVar_Result != RADIO_CHANNEL_OFF && gSpecialVar_Result != PHONE_MENU_CANCEL && IsRadioTowerTakenOver())
    {
        StringCopy(gStringVar1, sText_RadioRocket);
        Overworld_ChangeMusicTo(MUS_ENCOUNTER_ROCKET);
        return;
    }
    switch (gSpecialVar_Result)
    {
    case RADIO_CHANNEL_MARCH:
        StringCopy(gStringVar1, sText_RadioMarch);
        Overworld_ChangeMusicTo(MUS_RADIO_MARCH);
        break;
    case RADIO_CHANNEL_LULLABY:
        StringCopy(gStringVar1, sText_RadioLullaby);
        Overworld_ChangeMusicTo(MUS_RADIO_LULLABY);
        break;
    case RADIO_CHANNEL_POKE_FLUTE:
        StringCopy(gStringVar1, sText_RadioPokeFlute);
        Overworld_ChangeMusicTo(MUS_RADIO_POKE_FLUTE);
        break;
    case RADIO_CHANNEL_UNOWN:
        StringCopy(gStringVar1, sText_RadioUnown);
        Overworld_ChangeMusicTo(MUS_RADIO_UNOWN);
        break;
    default:
        Overworld_ChangeMusicToDefault();
        break;
    }
}

// VAR_RESULT = TRUE while the radio plays the POKé FLUTE channel (Vermilion City's SNORLAX).
void Radio_IsPokeFlutePlaying(void)
{
    gSpecialVar_Result = (GetCurrentMapMusic() == MUS_RADIO_POKE_FLUTE);
}

static void ClosePhoneList(u8 taskId)
{
    if (sPhoneList->arrowTaskId != TASK_NONE)
        RemoveScrollIndicatorArrowPair(sPhoneList->arrowTaskId);
    DestroyListMenuTask(sPhoneList->listTaskId, NULL, NULL);
    ClearStdWindowAndFrameToTransparent(sPhoneList->windowId, TRUE);
    RemoveWindow(sPhoneList->windowId);
    FREE_AND_SET_NULL(sPhoneList);
    DestroyTask(taskId);
    ScriptContext_Enable();
}

static void Task_PhoneListMenu(u8 taskId)
{
    s32 input = ListMenu_ProcessInput(sPhoneList->listTaskId);

    ListMenuGetScrollAndRow(sPhoneList->listTaskId, &sPhoneList->scroll, NULL);
    if (input == LIST_NOTHING_CHOSEN)
        return;

    PlaySE(SE_SELECT);
    if (input == LIST_CANCEL)
    {
        gSpecialVar_Result = PHONE_MENU_CANCEL;
    }
    else
    {
        gSpecialVar_Result = sPhoneList->results[input];
        gSpecialVar_0x8004 = sPhoneList->ids[input];
    }
    ClosePhoneList(taskId);
}

// ---------------------------------------------------------------------------------------------------------------
// Incoming calls

static u16 GetGiftItem(u16 id, u16 *quantity)
{
    static const u16 sBerries[] = {ITEM_ORAN_BERRY, ITEM_PECHA_BERRY, ITEM_CHERI_BERRY, ITEM_PERSIM_BERRY};
    static const u16 sBalls[] = {ITEM_ULTRA_BALL, ITEM_GREAT_BALL, ITEM_POKE_BALL};

    *quantity = 1;
    switch (sContacts[id].gift)
    {
    case GIFT_FIRE_STONE:    return ITEM_FIRE_STONE;
    case GIFT_LEAF_STONE:    return ITEM_LEAF_STONE;
    case GIFT_THUNDER_STONE: return ITEM_THUNDER_STONE;
    case GIFT_WATER_STONE:   return ITEM_WATER_STONE;
    case GIFT_STAR_PIECE:    return ITEM_STAR_PIECE;
    case GIFT_NUGGET:        return ITEM_NUGGET;
    case GIFT_SILK_SCARF:    return ITEM_SILK_SCARF;
    case GIFT_HP_UP:         return ITEM_HP_UP;
    case GIFT_BALLS:
        return sBalls[Random() % ARRAY_COUNT(sBalls)];
    case GIFT_BERRIES:
        return sBerries[Random() % ARRAY_COUNT(sBerries)];
    }
    return ITEM_NONE;
}

static bool8 CanOfferGift(u16 id)
{
    if (sContacts[id].gift == GIFT_NONE || FlagGet(FLAG_PHONE_GIFT_BASE + id))
        return FALSE;
    if (sContacts[id].gift == GIFT_HP_UP && FlagGet(FLAG_PHONE_JOEY_HP_UP_GIVEN))
        return FALSE;
    return TRUE;
}

// Only a flag is saved per gift, so Wilton's balls and Wade's berries are picked when the player comes by.
static const u8 sText_SomePokeBalls[] = _("some POKé BALLS");
static const u8 sText_SomeBerries[] = _("some BERRIES");
static const u8 sText_A[] = _("a ");
static const u8 sText_An[] = _("an ");

static void BufferGiftText(u16 id)
{
    u16 quantity;
    switch (sContacts[id].gift)
    {
    case GIFT_BALLS:
        StringCopy(gStringVar2, sText_SomePokeBalls);
        break;
    case GIFT_BERRIES:
        StringCopy(gStringVar2, sText_SomeBerries);
        break;
    case GIFT_HP_UP:
        CopyItemName(ITEM_HP_UP, StringCopy(gStringVar2, sText_An));
        break;
    default:
        CopyItemName(GetGiftItem(id, &quantity), StringCopy(gStringVar2, sText_A));
        break;
    }
}

static bool8 CanReceiveCallHere(void)
{
    if (gMapHeader.mapType != MAP_TYPE_ROUTE && gMapHeader.mapType != MAP_TYPE_TOWN && gMapHeader.mapType != MAP_TYPE_CITY)
        return FALSE;
    if (!CheckBagHasItem(ITEM_POKEGEAR, 1) || !FlagGet(FLAG_SYS_POKEMON_GET))
        return FALSE;
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_UNDERWATER))
        return FALSE;
    return TRUE;
}

// Script commands like faceplayer act on gSelectedObjectEvent, which still holds the last NPC talked to.
static void SelectNoObjectEvent(void)
{
    u8 i;
    for (i = OBJECT_EVENTS_COUNT - 1; i > 0; i--)
    {
        if (!gObjectEvents[i].active)
        {
            gSelectedObjectEvent = i;
            return;
        }
    }
}

// Called on every step outside of forced movement (field_control_avatar.c).
bool8 TryStartIncomingPhoneCall(void)
{
    u16 *steps = GetVarPointer(VAR_PHONE_CALL_STEPS);
    u16 candidates[PHONE_CONTACT_SLOTS];
    u8 i, n = 0;
    u16 id;

    if (steps == NULL || CountContacts() == 0)
        return FALSE;
    if (*steps < 0xFFFF)
        (*steps)++;
    if (*steps < PHONE_CALL_MIN_STEPS || (Random() % PHONE_CALL_CHANCE) != 0)
        return FALSE;
    if (!CanReceiveCallHere())
        return FALSE;

    for (i = 0; i < PHONE_CONTACT_SLOTS; i++)
    {
        id = GetSlot(i);
        if (IsValidContact(id))
            candidates[n++] = id;
    }
    id = candidates[Random() % n];
    *steps = 0;

    gSpecialVar_0x8004 = id;
    if (CanOfferGift(id) && (Random() % 3) == 0)
        gSpecialVar_0x8005 = PHONE_CALL_GIFT;
    else if (!FlagGet(FLAG_PHONE_REMATCH_BASE + id) && !FlagGet(FLAG_PHONE_GIFT_BASE + id) && (Random() % 2) == 0)
        gSpecialVar_0x8005 = PHONE_CALL_REMATCH;
    else
        gSpecialVar_0x8005 = PHONE_CALL_CHAT;

    BufferContactName(gStringVar1, id, FALSE);
    BufferGiftText(id);
    StringCopy(gStringVar3, sContacts[id].place);
    SelectNoObjectEvent();
    ScriptContext_SetupScript(EventScript_PhoneIncomingCall);
    return TRUE;
}

// Incoming gift call: the contact waits with the gift (VAR_0x8004 = contact id).
void Phone_SetGiftWaiting(void)
{
    u16 id = gSpecialVar_0x8004;
    if (IsValidContact(id))
        FlagSet(FLAG_PHONE_GIFT_BASE + id);
}

// Talking to the contact with a gift waiting (0x700C = contact id).
// VAR_0x8004/VAR_0x8005 = item and quantity for giveitem, STR_VAR_2 = item name.
void Phone_PrepareGift(void)
{
    u16 id = VarGet(0x700C);
    u16 quantity;

    gSpecialVar_0x8004 = ITEM_NONE;
    gSpecialVar_0x8005 = 0;
    if (!IsValidContact(id))
        return;
    gSpecialVar_0x8004 = GetGiftItem(id, &quantity);
    gSpecialVar_0x8005 = quantity;
    CopyItemName(gSpecialVar_0x8004, gStringVar2);
}

void Phone_GiftReceived(void)
{
    u16 id = VarGet(0x700C);
    if (!IsValidContact(id))
        return;
    FlagClear(FLAG_PHONE_GIFT_BASE + id);
    if (sContacts[id].gift == GIFT_HP_UP)
        FlagSet(FLAG_PHONE_JOEY_HP_UP_GIVEN);
}

// ---------------------------------------------------------------------------------------------------------------
// POKéGEAR from the start menu or the bag

void StartPokegearScript(void)
{
    SelectNoObjectEvent();
    ScriptContext_SetupScript(EventScript_Pokegear);
}

void StartRadioScript(void)
{
    SelectNoObjectEvent();
    ScriptContext_SetupScript(EventScript_Radio);
}
