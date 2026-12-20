#ifndef GUARD_CONSTANTS_GOLD_LEGENDARIES_H
#define GUARD_CONSTANTS_GOLD_LEGENDARIES_H

// Pure Gold/Silver build: flags and vars for the legendary beasts, GS Ball and Celebi (worker W4).
// Reserved: flags 0x1C80-0x1CBF (save block extension), vars 0x45C0-0x45FF (save block extension).
// Nothing else in the tree uses these numbers.

// Roaming beasts (src/roamer.c): set by special InitRoamMons (Burned Tower scene). Saves from before the
// beasts roamed have the Burned Tower flag but not this one; roamer.c starts their beasts on the next map change.
#define FLAG_GOLD_ROAMERS_STARTED               0x1C80

// GS Ball event, as in Crystal (pokecrystal GoldenrodPokecenter1F, KurtsHouse, AzaleaTown, IlexForest,
// Route34IlexForestGate). Object hide flags; the map scripts set or clear them on every map load.
#define FLAG_GOLD_HIDE_GS_BALL_RECEPTIONIST     0x1C81  // Goldenrod POKéMON CENTER 1F: link receptionist
#define FLAG_GOLD_HIDE_AZALEA_KURT              0x1C82  // Azalea Town: Kurt waiting outside his house
#define FLAG_GOLD_HIDE_ILEX_KURT                0x1C83  // Ilex Forest: Kurt after Celebi was caught
#define FLAG_GOLD_HIDE_ILEX_CELEBI              0x1C84  // Ilex Forest: Celebi flying to the shrine
#define FLAG_GOLD_HIDE_ILEX_LASS                0x1C85  // Ilex Forest: lass (only while the forest is restless)
#define FLAG_GOLD_HIDE_ILEX_GATE_LASS           0x1C86  // Route 34 gate: lass (away while the forest is restless)
#define FLAG_GOLD_HIDE_ILEX_GATE_TEACHER        0x1C87  // Route 34 gate: teacher at her usual place
#define FLAG_GOLD_HIDE_ILEX_GATE_TEACHER_DOOR   0x1C88  // Route 34 gate: teacher blocking the way into the forest

// VAR_GOLD_GS_BALL: progress of the GS Ball event.
#define VAR_GOLD_GS_BALL                        0x45C0
#define GS_BALL_NOT_RECEIVED      0  // the player has not entered the HALL OF FAME / not been to Goldenrod's POKéMON CENTER yet
#define GS_BALL_RECEIVED          1  // Crystal EVENT_GOT_GS_BALL_FROM_GOLDENROD_POKEMON_CENTER + EVENT_CAN_GIVE_GS_BALL_TO_KURT
#define GS_BALL_KURT_CHECKING     2  // EVENT_GAVE_GS_BALL_TO_KURT; Kurt works on it for 500 steps (VAR_GOLD_GS_BALL_STEPS,
                                     // a stand-in for G/S's daily ENGINE_KURT_MAKING_BALLS)
#define GS_BALL_KURT_OUTSIDE      3  // EVENT_FOREST_IS_RESTLESS: Kurt ran out and waits in Azalea Town with the GS Ball
#define GS_BALL_RETURNED          4  // ENGINE_FOREST_IS_RESTLESS: the player has the GS Ball back, the forest is restless
#define GS_BALL_USED              5  // the GS Ball was put in the Ilex Forest shrine (Celebi event done)

// Steps walked while Kurt checks the GS Ball (its own counter, so it never shares the Apricorn ball timer).
#define VAR_GOLD_GS_BALL_STEPS                  0x45C1

// Kimono Girls around Johto, as in HeartGold/SoulSilver (Pure Gold v24). HIDE_* are object hide flags that the
// map scripts set or clear on every map load; MET_* remember each scene.
#define FLAG_KIMONO_HIDE_ZUKI                   0x1C90  // Violet City: Zuki, after the Mystery Egg
#define FLAG_KIMONO_MET_ZUKI                    0x1C91
#define FLAG_KIMONO_HIDE_NAOKO                  0x1C92  // Ilex Forest: Naoko lost, after the Slowpoke Well
#define FLAG_KIMONO_MET_NAOKO                   0x1C93
#define FLAG_KIMONO_HIDE_THEATER_GRUNT          0x1C94  // Dance Theater: grunt bothering Miki
#define FLAG_KIMONO_SAVED_MIKI                  0x1C95  // grunt beaten; the gentleman gives HM03 (flag 0x10A9)
#define FLAG_KIMONO_HIDE_KUNI                   0x1C96  // Goldenrod Underground: Kuni, during the Radio Tower takeover
#define FLAG_KIMONO_MET_KUNI                    0x1C97
#define FLAG_KIMONO_HIDE_SAYO                   0x1C98  // Ice Path: Sayo, after the Glacier Badge (Pryce)
#define FLAG_KIMONO_MET_SAYO                    0x1C99
#define FLAG_KIMONO_HIDE_THEATER_GIRLS          0x1C9A  // Dance Theater: Naoko, Sayo, Zuki and Kuni, until the player has met all five

// Eusine and Morty at the Burned Tower, as in HeartGold/SoulSilver (Pure Gold v24).
#define FLAG_EUSINE_HIDE_TOWER_1F               0x1C9B  // Burned Tower 1F: Morty and Eusine, until the beasts flee (0x10AC)
#define FLAG_EUSINE_HIDE_GYM_MORTY              0x1C9C  // Ecruteak Gym: Morty is away at the tower until the beasts flee
#define FLAG_EUSINE_HIDE_TOWER_B1F              0x1C9D  // Burned Tower B1F: Eusine, only during the scene

#define FLAG_EUSINE_HIDE_CIANWOOD               0x1C9E  // Cianwood City: Eusine, only during the scene
#define FLAG_EUSINE_HIDE_CIANWOOD_SUICUNE       0x1C9F  // Cianwood City: Suicune on the north beach until the scene
// VAR_EUSINE_CIANWOOD: 0 = the Suicune scene and Eusine battle in Cianwood City have not happened yet, 1 = done.
#define VAR_EUSINE_CIANWOOD                     0x45C2

// Pure Gold: Suicune does not roam. As in Crystal it waits on the Bell Tower ground floor once the Cianwood scene with
// Eusine is done; it is gone once caught or knocked out (FLAG_SG_STATIC_SUICUNE_DONE, 0x1236).
#define FLAG_SUICUNE_HIDE_BELL_TOWER            0x1CA0
#define FLAG_SG_STATIC_SUICUNE_DONE             0x1236

// Mahogany Rocket base B3F: Petrel, shown only once his Giovanni disguise comes off.
#define FLAG_PETREL_HIDE_B3F                    0x1CA1
#define FLAG_LANCE_DRAGONITE_SHOP_HIDE            0x1CA3  // Mahogany shop: Lance's Dragonite, only for the HYPER BEAM
#define FLAG_PETREL_HIDE_RADIO_TOWER            0x1CA2  // Radio Tower: Petrel once the fake DIRECTOR shows who he is
#define FLAG_FAKE_DIRECTOR_HIDE                 0x1CA4  // Radio Tower: the fake DIRECTOR once he turns into Petrel

#endif // GUARD_CONSTANTS_GOLD_LEGENDARIES_H
