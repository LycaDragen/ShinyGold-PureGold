IcePath_Cave1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IcePath_Cave1_OnTransition
	.byte 0

IcePath_Cave1_OnTransition::
	call IcePath_Cave1_EventScript_KimonoTransition
	setworldmapflag FLAG_WORLD_MAP_SIX_ISLAND_DOTTED_HOLE_1F
	end

IcePath_Cave1_EventScript_ItemHm07::
	finditem ITEM_HM07
	end

IcePath_Cave1_EventScript_ItemHpUp::
	finditem ITEM_HP_UP
	end

IcePath_Cave1_EventScript_ItemPpUp::
	finditem ITEM_PP_UP
	end

IcePath_Cave1_EventScript_ItemBlueFlute::
	finditem ITEM_BLUE_FLUTE
	end

IcePath_Cave1_EventScript_Trigger1::
	call_if_set 0x114A, IcePath_Cave1_EventScript_Trigger1_1
	setflag 0x112E
	setflag 0x112F
	setflag 0x1130
	setflag 0x1131
	clearflag 0x040
	clearflag 0x041
	clearflag 0x042
	clearflag 0x043
	release
	end

IcePath_Cave1_EventScript_Trigger1_1::
	release
	end

IcePath_Cave1_EventScript_KimonoTransition::
	setflag FLAG_KIMONO_HIDE_SAYO
	goto_if_set FLAG_KIMONO_MET_SAYO, IcePath_Cave1_EventScript_KimonoTransitionDone
	goto_if_unset FLAG_BADGE07_GET, IcePath_Cave1_EventScript_KimonoTransitionDone
	clearflag FLAG_KIMONO_HIDE_SAYO
IcePath_Cave1_EventScript_KimonoTransitionDone::
	return

IcePath_Cave1_EventScript_KimonoSayo::
	lock
	faceplayer
	playbgm MUS_HG_ENCOUNTER_KIMONO, 0 @ Pure Gold: HGSS Kimono Girl encounter theme
	msgbox IcePath_Cave1_Text_KimonoSayo1, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	removeobject 5
	setflag FLAG_KIMONO_MET_SAYO
	setflag FLAG_KIMONO_HIDE_SAYO
	delay 30
	fadescreen FADE_FROM_BLACK
	msgbox IcePath_Cave1_Text_KimonoSayo2, MSGBOX_DEFAULT
	fadedefaultbgm
	release
	end
