// Pure Gold: APRICORN and BERRY trees, and KURT's APRICORN BALLS.
// Every tree has its own regrow counter (they all used to share one 500-step counter,
// so picking one tree emptied all the others). KURT takes one APRICORN chosen from a menu
// and makes 5 BALLS out of it.
// Everything lives in save block extension variables, so trading is unaffected.
#include "global.h"
#include "event_data.h"
#include "item.h"
#include "save_block_ext.h"
#include "constants/items.h"

#define VAR_TREE_START      0x4640 // 0x4640-0x464F: one countdown per tree, 0 = ready
#define NUM_TREES           16
#define TREE_REGROW_STEPS   500
#define VAR_KURT_START      0x4650 // 0x4650-0x4656: BALLS KURT is making, per colour
#define NUM_APRICORNS       7
#define FLAG_KURT_OLD_START 0x1138 // old saves: one APRICORN per colour (0x1138-0x113E)

static const u16 sApricorns[NUM_APRICORNS] = {
    ITEM_UP_GRADE,       // white
    ITEM_GREEN_SCARF,    // green
    ITEM_DEEP_SEA_TOOTH, // black
    ITEM_RED_SCARF,      // red
    ITEM_PINK_SCARF,     // pink
    ITEM_BLUE_SCARF,     // blue
    ITEM_YELLOW_SCARF,   // yellow
};

void StartSaveBlockExtStepCounter(void);

// VAR_0x8004 = tree number. VAR_RESULT = TRUE if it has fruit.
void PureGold_CheckTree(void)
{
    gSpecialVar_Result = (VarGet(VAR_TREE_START + (gSpecialVar_0x8004 % NUM_TREES)) == 0);
}

// VAR_0x8004 = tree number. Starts its regrow countdown.
void PureGold_PickTree(void)
{
    VarSet(VAR_TREE_START + (gSpecialVar_0x8004 % NUM_TREES), TREE_REGROW_STEPS);
}

// Called for every step.
void PureGold_UpdateTrees(void)
{
    u32 i;
    u16 v;

    for (i = 0; i < NUM_TREES; i++)
    {
        v = VarGet(VAR_TREE_START + i);
        if (v != 0)
            VarSet(VAR_TREE_START + i, v - 1);
    }
}

// Old saves kept one APRICORN per colour in flags; move them into the counts.
void PureGold_KurtConvertOldFlags(void)
{
    u32 i;

    for (i = 0; i < NUM_APRICORNS; i++)
    {
        if (FlagGet(FLAG_KURT_OLD_START + i))
        {
            FlagClear(FLAG_KURT_OLD_START + i);
            VarSet(VAR_KURT_START + i, VarGet(VAR_KURT_START + i) + 5);
        }
    }
}

// VAR_RESULT = TRUE if KURT is working on any APRICORN.
void PureGold_KurtHasPending(void)
{
    u32 i;

    gSpecialVar_Result = FALSE;
    for (i = 0; i < NUM_APRICORNS; i++)
        if (VarGet(VAR_KURT_START + i) != 0)
            gSpecialVar_Result = TRUE;
}

// VAR_RESULT = TRUE if the bag holds any APRICORN.
void PureGold_PlayerHasApricorns(void)
{
    u32 i;

    gSpecialVar_Result = FALSE;
    for (i = 0; i < NUM_APRICORNS; i++)
        if (CheckBagHasItem(sApricorns[i], 1))
            gSpecialVar_Result = TRUE;
}

#define BALLS_PER_APRICORN 5

// VAR_0x8004 = APRICORN colour (0 white ... 6 yellow). VAR_RESULT = TRUE if the bag has one.
void PureGold_KurtCheckApricorn(void)
{
    gSpecialVar_Result = CheckBagHasItem(sApricorns[gSpecialVar_0x8004 % NUM_APRICORNS], 1);
}

// VAR_0x8004 = APRICORN colour. KURT takes one and will make BALLS_PER_APRICORN BALLS of its kind.
void PureGold_KurtStartBalls(void)
{
    u32 i = gSpecialVar_0x8004 % NUM_APRICORNS;

    RemoveBagItem(sApricorns[i], 1);
    VarSet(VAR_KURT_START + i, BALLS_PER_APRICORN);
    StartSaveBlockExtStepCounter();
}

// (unused) KURT takes every APRICORN in the bag and starts working. VAR_RESULT = how many.
void PureGold_KurtTakeApricorns(void)
{
    u32 i;
    u16 n, total = 0;

    for (i = 0; i < NUM_APRICORNS; i++)
    {
        n = BagGetQuantityByItemId(sApricorns[i]);
        if (n != 0 && RemoveBagItem(sApricorns[i], n))
        {
            VarSet(VAR_KURT_START + i, VarGet(VAR_KURT_START + i) + n);
            total += n;
        }
    }
    gSpecialVar_Result = total;
    if (total != 0)
        StartSaveBlockExtStepCounter();
}
