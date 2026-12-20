EcruteakCity_Interior8_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakCity_Interior8_OnTransition
	.byte 0

@ Pure Gold: TIN TOWER 1F. The sage who blocks the way up is gone once the player has the RAINBOW WING, as in Gold
@ (pokegold TinTower1F: he disappears with EVENT_TEAM_ROCKET_DISBANDED, set when the RADIO TOWER director gives the
@ RAINBOW WING). ShinyGold had him say a custom line and walk away when talked to.
EcruteakCity_Interior8_OnTransition::
	setflag FLAG_SUICUNE_HIDE_BELL_TOWER
	goto_if_set FLAG_SG_STATIC_SUICUNE_DONE, EcruteakCity_Interior8_EventScript_SuicuneChecked
	goto_if_ne VAR_EUSINE_CIANWOOD, 1, EcruteakCity_Interior8_EventScript_SuicuneChecked
	clearflag FLAG_SUICUNE_HIDE_BELL_TOWER
EcruteakCity_Interior8_EventScript_SuicuneChecked::
	checkitem ITEM_AURORA_TICKET
	goto_if_eq VAR_RESULT, FALSE, EcruteakCity_Interior8_EventScript_OnTransitionEnd
	setflag 0x1040
EcruteakCity_Interior8_EventScript_OnTransitionEnd::
	end

EcruteakCity_Interior8_EventScript_OldMan1::
	msgbox EcruteakCity_Interior8_Text_OldMan1_1, MSGBOX_NPC
	end

EcruteakCity_Interior8_EventScript_Trigger::
	warp MAP_TIN_TOWER_UPPER_FLOORS, 0, 0x3402, 0x3900
	compare_var_to_var 0x0126, 0xFF02
	.byte 0xFF @ invalid opcode (script stops)

@ Pure Gold: Suicune waits here, as in Crystal. If the player runs it stays; caught or knocked out it is gone.
EcruteakCity_Interior8_EventScript_Suicune::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SUICUNE, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	setwildbattle SPECIES_SUICUNE, 40
	setflag FLAG_SYS_SPECIAL_WILD_BATTLE
	special StartLegendaryBattle
	waitstate
	clearflag FLAG_SYS_SPECIAL_WILD_BATTLE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EcruteakCity_Interior8_EventScript_SuicuneGone
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, EcruteakCity_Interior8_EventScript_SuicuneGone
	release
	end

EcruteakCity_Interior8_EventScript_SuicuneGone::
	setflag FLAG_SG_STATIC_SUICUNE_DONE
	setflag FLAG_SUICUNE_HIDE_BELL_TOWER
	fadescreen FADE_TO_BLACK
	removeobject 2
	fadescreen FADE_FROM_BLACK
	release
	end
