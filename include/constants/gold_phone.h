#ifndef GUARD_CONSTANTS_GOLD_PHONE_H
#define GUARD_CONSTANTS_GOLD_PHONE_H

// POKéGEAR phone (src/gold_phone.c, data/scripts/gold_phone.inc).
// Reserved: flags 0x1D80-0x1DBF (save block extension), vars 0x4600-0x463F (save block extension).

// The hack's phone keeps contacts 1..40 (ids 10-15 and 26-31 unused) in vars 0x7000-0x7007; two more slots here.
#define PHONE_CONTACT_SLOTS        10
#define VAR_PHONE_SLOT_9           0x4600
#define VAR_PHONE_SLOT_10          0x4601
#define VAR_PHONE_CALL_STEPS       0x4602  // steps since the last incoming call

// Set per contact: "come and get the gift I found" (flag = FLAG_PHONE_GIFT_BASE + contact id).
#define FLAG_PHONE_GIFT_BASE       0x1D80
#define FLAG_PHONE_JOEY_HP_UP_GIVEN 0x1DB0

// The hack's own per-contact flags (flag = base + contact id).
#define FLAG_PHONE_REMATCH_BASE    0x1300  // contact waits for a rematch on their route
#define FLAG_PHONE_ASKED_BASE      0x1330  // contact offered their number

// Incoming calls: never before this many steps since the last one, then 1 in PHONE_CALL_CHANCE per step.
#define PHONE_CALL_MIN_STEPS       600
#define PHONE_CALL_CHANCE          300

// VAR_RESULT of Phone_ShowContactList
#define PHONE_MENU_MOM             0
#define PHONE_MENU_ELM             1
#define PHONE_MENU_CONTACT         2  // contact id in VAR_0x8004
#define PHONE_MENU_CANCEL          127

// VAR_RESULT of Pokegear_ShowMainMenu
#define POKEGEAR_MENU_PHONE        0
#define POKEGEAR_MENU_RADIO        1

// VAR_RESULT of Radio_ShowChannels
#define RADIO_CHANNEL_MARCH        0
#define RADIO_CHANNEL_LULLABY      1
#define RADIO_CHANNEL_POKE_FLUTE   2
#define RADIO_CHANNEL_UNOWN        3
#define RADIO_CHANNEL_OFF          4

// VAR_0x8005 of an incoming call
#define PHONE_CALL_CHAT            0
#define PHONE_CALL_REMATCH         1
#define PHONE_CALL_GIFT            2

// The hack's PHONE CARD key item, renamed POKéGEAR.
#define ITEM_POKEGEAR              ITEM_CONTEST_PASS
// The radio: the hack's RADIO-VISIO (Goldenrod RADIO TOWER quiz) and EXPN CARD (Lavender RADIO TOWER).
#define ITEM_RADIO_CARD            ITEM_TEACHY_TV
#define ITEM_EXPN_CARD             ITEM_POKE_FLUTE

#endif // GUARD_CONSTANTS_GOLD_PHONE_H
