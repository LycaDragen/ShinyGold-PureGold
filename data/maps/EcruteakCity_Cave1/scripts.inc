EcruteakCity_Cave1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakCity_Cave1_OnTransition
	.byte 0

EcruteakCity_Cave1_EventScript_ItemUltraBall::
	finditem ITEM_ULTRA_BALL
	end

EcruteakCity_Cave1_EventScript_ItemBurnHeal::
	finditem ITEM_BURN_HEAL
	end

EcruteakCity_Cave1_EventScript_ItemHpUp::
	finditem ITEM_HP_UP
	end

EcruteakCity_Cave1_EventScript_ItemTm50::
	finditem ITEM_TM50
	end

EcruteakCity_Cave1_EventScript_ItemNugget::
	finditem ITEM_NUGGET
	end

EcruteakCity_Cave1_EventScript_Trigger::
	call_if_set 0x10AC, EcruteakCity_Cave1_EventScript_Trigger_1
	setflag 0x10AC
	playbgm MUS_NONE, 51
	applymovement 7, EcruteakCity_Cave1_Movement_Trigger_1
	delay 32
	waitse
	playmoncry SPECIES_RAIKOU, 0x3028
	nop
	delay 48
	applymovement 8, EcruteakCity_Cave1_Movement_Trigger_1
	delay 32
	waitse
	playmoncry SPECIES_ENTEI, 0x3028
	nop
	delay 48
	applymovement 9, EcruteakCity_Cave1_Movement_Trigger_1
	delay 32
	waitse
	playmoncry SPECIES_SUICUNE, 0x3028
	nop
	delay 48
	applymovement 7, EcruteakCity_Cave1_Movement_Trigger_2
	delay 128
	applymovement 8, EcruteakCity_Cave1_Movement_Trigger_3
	delay 144
	applymovement 9, EcruteakCity_Cave1_Movement_Trigger_4
	delay 96
	playbgm MUS_MT_MOON, 51
	special InitRoamMons @ Pure Gold: the beasts now roam Johto (pokegold BurnedTowerB1F ReleaseTheBeasts)
	goto EcruteakCity_Cave1_EventScript_EusineArrives

EcruteakCity_Cave1_EventScript_Trigger_1::
	release
	end

EcruteakCity_Cave1_Movement_Trigger_1::
	jump_in_place_down
	step_end

EcruteakCity_Cave1_Movement_Trigger_2::
	jump_2_right
	jump_2_right
	jump_2_right
	jump_2_right
	set_invisible
	walk_fast_up
	walk_fast_up
	step_end

EcruteakCity_Cave1_Movement_Trigger_3::
	jump_2_down
	jump_2_down
	jump_2_down
	jump_2_down
	set_invisible
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

EcruteakCity_Cave1_Movement_Trigger_4::
	jump_2_left
	jump_2_left
	jump_2_left
	set_invisible
	walk_fast_up
	walk_fast_up
	step_end

EcruteakCity_Cave1_OnTransition::
	call EcruteakCity_Cave1_EventScript_KimonoTransition
	end

EcruteakCity_Cave1_EventScript_KimonoTransition::
	setflag FLAG_EUSINE_HIDE_TOWER_B1F
	return

EcruteakCity_Cave1_EventScript_EusineArrives::
	delay 30
	clearflag FLAG_EUSINE_HIDE_TOWER_B1F
	playbgm MUS_HG_EUSINE, 0
	addobject 10
	applymovement 10, EcruteakCity_Cave1_Movement_EusineWalkUp
	waitmovement 0
	applymovement LOCALID_PLAYER, EcruteakCity_Cave1_Movement_PlayerFaceDown
	waitmovement 0
	msgbox EcruteakCity_Cave1_Text_TowerEusineB1F, MSGBOX_DEFAULT
	closemessage
	applymovement 10, EcruteakCity_Cave1_Movement_EusineLeave
	waitmovement 0
	removeobject 10
	fadedefaultbgm
	setflag FLAG_EUSINE_HIDE_TOWER_B1F
	release
	end

EcruteakCity_Cave1_EventScript_TowerEusineB1F::
	end

EcruteakCity_Cave1_Movement_EusineWalkUp::
	walk_up
	walk_up
	step_end

EcruteakCity_Cave1_Movement_PlayerFaceDown::
	face_down
	step_end

EcruteakCity_Cave1_Movement_EusineLeave::
	walk_down
	walk_down
	walk_down
	step_end
