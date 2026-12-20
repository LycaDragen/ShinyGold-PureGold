// Pure Gold: in-game partner battles (Lance and the player against Ariana and a grunt),
// based on pokeemerald's multi battle with Steven. The battle engine reuses its multi
// battle logic: the player uses party slots 0-2 and the partner slots 3-5, and fake
// link player entries give the engine the trainers' names and sides.
#include "global.h"
#include "gflib.h"
#include "battle.h"
#include "battle_main.h"
#include "link.h"
#include "pokemon.h"
#include "partner_battle.h"
#include "script.h"
#include "string_util.h"
#include "constants/battle.h"
#include "constants/opponents.h"

EWRAM_DATA u16 gTrainerBattleOpponent_B = 0;
EWRAM_DATA u16 gPartnerTrainerId = 0;

static EWRAM_DATA bool8 sPartnerBattlePending = FALSE;
static EWRAM_DATA bool8 sPartnerBattleActive = FALSE;
static EWRAM_DATA u8 sPlayerMonOrigSlot[PARTY_SIZE / 2] = {0};
// No EWRAM left: the player's party is parked in the Mystery Gift RAM script
// buffer (995 bytes, unused in Pure Gold) while the partner battle runs.
#define sSavedPlayerParty ((struct Pokemon *)gSaveBlock1Ptr->ramScript.data.script)
#define SAVED_PARTY_SIZE (sizeof(struct Pokemon) * PARTY_SIZE)

// special SetupLancePartnerBattle: the next trainerbattle becomes a double battle
// with Lance as partner, against trainer A (from the script) and the grunt.
void SetupLancePartnerBattle(void)
{
    sPartnerBattlePending = TRUE;
    gTrainerBattleOpponent_B = TRAINER_TEAM_ROCKET_GRUNT_ARIANA_PAIR;
    gPartnerTrainerId = TRAINER_LANCE_PARTNER;
}

bool8 PartnerBattle_IsPending(void)
{
    return sPartnerBattlePending;
}

static bool8 IsUsableMon(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
        && !GetMonData(mon, MON_DATA_IS_EGG)
        && GetMonData(mon, MON_DATA_HP) != 0;
}

static void SetFakeLinkPlayer(u8 id, const u8 *name, u8 gender)
{
    struct LinkPlayer *player = &gLinkPlayers[id];

    memset(player, 0, sizeof(*player));
    player->version = VERSION_FIRE_RED;
    player->id = id; // battler id
    player->gender = gender;
    player->language = GAME_LANGUAGE;
    StringCopyN(player->name, name, PLAYER_NAME_LENGTH);
    player->name[PLAYER_NAME_LENGTH] = EOS;
}

void PartnerBattle_RefreshPartnerMenuData(void)
{
    s32 i;

    for (i = 0; i < PARTY_SIZE / 2; i++)
    {
        struct Pokemon *mon = &gPlayerParty[PARTY_SIZE / 2 + i];

        memset(&gMultiPartnerParty[i], 0, sizeof(gMultiPartnerParty[i]));
        gMultiPartnerParty[i].species = GetMonData(mon, MON_DATA_SPECIES);
        if (gMultiPartnerParty[i].species == SPECIES_NONE)
            continue;
        gMultiPartnerParty[i].heldItem = GetMonData(mon, MON_DATA_HELD_ITEM);
        GetMonData(mon, MON_DATA_NICKNAME, gMultiPartnerParty[i].nickname);
        StringGet_Nickname(gMultiPartnerParty[i].nickname);
        gMultiPartnerParty[i].level = GetMonData(mon, MON_DATA_LEVEL);
        gMultiPartnerParty[i].hp = GetMonData(mon, MON_DATA_HP);
        gMultiPartnerParty[i].maxhp = GetMonData(mon, MON_DATA_MAX_HP);
        gMultiPartnerParty[i].status = GetMonData(mon, MON_DATA_STATUS);
        gMultiPartnerParty[i].personality = GetMonData(mon, MON_DATA_PERSONALITY);
        gMultiPartnerParty[i].gender = GetMonGender(mon);
        gMultiPartnerParty[i].language = GetMonData(mon, MON_DATA_LANGUAGE);
    }
}

// Called from StartTrainerBattle when a partner battle is pending.
void PartnerBattle_PrepareBattle(void)
{
    s32 i, n;

    sPartnerBattlePending = FALSE;
    sPartnerBattleActive = TRUE;
    gBattleTypeFlags |= BATTLE_TYPE_DOUBLE | BATTLE_TYPE_MULTI | BATTLE_TYPE_INGAME_PARTNER | BATTLE_TYPE_TWO_OPPONENTS;

    // The player fights with the first three usable Pokemon of the party.
    memcpy(sSavedPlayerParty, gPlayerParty, SAVED_PARTY_SIZE);
    for (i = 0; i < PARTY_SIZE / 2; i++)
        sPlayerMonOrigSlot[i] = PARTY_SIZE;
    for (i = 0, n = 0; i < PARTY_SIZE && n < PARTY_SIZE / 2; i++)
    {
        if (IsUsableMon(&sSavedPlayerParty[i]))
            sPlayerMonOrigSlot[n++] = i;
    }
    ZeroPlayerPartyMons();
    for (i = 0; i < n; i++)
        gPlayerParty[i] = sSavedPlayerParty[sPlayerMonOrigSlot[i]];

    // The partner's Pokemon go in slots 3-5.
    CreatePartnerTrainerParty(&gPlayerParty[PARTY_SIZE / 2], gPartnerTrainerId);
    PartnerBattle_RefreshPartnerMenuData();

    // Fake link players: index == battler id.
    SetFakeLinkPlayer(B_POSITION_PLAYER_LEFT, gSaveBlock2Ptr->playerName, gSaveBlock2Ptr->playerGender);
    SetFakeLinkPlayer(B_POSITION_OPPONENT_LEFT, gTrainers[gTrainerBattleOpponent_A].trainerName, 1);
    SetFakeLinkPlayer(B_POSITION_PLAYER_RIGHT, gTrainers[gPartnerTrainerId].trainerName, 0);
    SetFakeLinkPlayer(B_POSITION_OPPONENT_RIGHT, gTrainers[gTrainerBattleOpponent_B].trainerName, 0);
}

// Called when the battle ends: put the player's Pokemon back where they were.
void PartnerBattle_RestoreParty(void)
{
    s32 i;
    struct Pokemon *battleMons;

    if (!sPartnerBattleActive)
        return;
    sPartnerBattleActive = FALSE;

    battleMons = AllocZeroed(sizeof(struct Pokemon) * (PARTY_SIZE / 2));
    memcpy(battleMons, gPlayerParty, sizeof(struct Pokemon) * (PARTY_SIZE / 2));
    memcpy(gPlayerParty, sSavedPlayerParty, SAVED_PARTY_SIZE);
    for (i = 0; i < PARTY_SIZE / 2; i++)
    {
        if (sPlayerMonOrigSlot[i] < PARTY_SIZE)
            gPlayerParty[sPlayerMonOrigSlot[i]] = battleMons[i];
    }
    Free(battleMons);
    ClearRamScript();
    CalculatePlayerPartyCount();
    memset(gLinkPlayers, 0, sizeof(struct LinkPlayer) * MAX_LINK_PLAYERS);
}
