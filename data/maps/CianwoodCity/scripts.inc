CianwoodCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CianwoodCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CianwoodCity_OnFrame
	.byte 0

CianwoodCity_OnFrame::
	map_script_2 0x7040, 0, CianwoodCity_EventScript_FrameScene
	.2byte 0

CianwoodCity_EventScript_FrameScene::
	setflag 0x1370
	setvar 0x7040, 1
	call NewBarkTown_EventScript_FrameScene_1
	end

CianwoodCity_EventScript_Woman3::
	call_if_set 0x10CE, CianwoodCity_EventScript_Woman3_1
	call_if_set FLAG_BADGE03_GET, CianwoodCity_EventScript_Woman3_2
	msgbox CianwoodCity_Text_Woman3_1, MSGBOX_NPC
	end

CianwoodCity_EventScript_Woman3_1::
	msgbox CianwoodCity_Text_Woman3_2, MSGBOX_NPC
	end

CianwoodCity_EventScript_Woman3_2::
	setflag 0x10CE
	msgbox CianwoodCity_Text_Woman3_3, MSGBOX_NPC
	faceplayer
	lock
	giveitem ITEM_HM02
	msgbox CianwoodCity_Text_Woman3_4, MSGBOX_NPC
	msgbox CianwoodCity_Text_Woman3_2, MSGBOX_NPC
	end

CianwoodCity_EventScript_Woman2::
	msgbox CianwoodCity_Text_Woman2, MSGBOX_NPC
	end

CianwoodCity_EventScript_Youngster::
	msgbox CianwoodCity_Text_Youngster, MSGBOX_NPC
	end

CianwoodCity_EventScript_FatMan::
	msgbox CianwoodCity_Text_FatMan, MSGBOX_NPC
	end

CianwoodCity_EventScript_ItemRevive::
	finditem ITEM_REVIVE
	end

CianwoodCity_EventScript_ItemMaxEther::
	finditem ITEM_MAX_ETHER
	end

CianwoodCity_EventScript_Trigger1::
	call_if_unset FLAG_BADGE08_GET, CianwoodCity_EventScript_Trigger1_1
	call_if_unset FLAG_BADGE03_GET, CianwoodCity_EventScript_Trigger1_1
	call_if_unset FLAG_BADGE06_GET, CianwoodCity_EventScript_Trigger1_1
	call_if_set 0x110A, CianwoodCity_EventScript_Trigger1_1
	setflag 0x110A
	setflag 0x10BF
	clearflag 0x10BD
	setflag 0x110B
	setflag 0x1098
	clearflag 0x1099
	call Route30_EventScript_Trigger3_2
	msgbox CianwoodCity_Text_Trigger1, MSGBOX_NPC
	release
	end

CianwoodCity_EventScript_Trigger1_1::
	release
	end

CianwoodCity_EventScript_Sign1::
	msgbox CianwoodCity_Text_Sign1, MSGBOX_AUTOCLOSE
	end

CianwoodCity_EventScript_Sign2::
	msgbox CianwoodCity_Text_Sign2, MSGBOX_AUTOCLOSE
	end

CianwoodCity_EventScript_Sign3::
	msgbox CianwoodCity_Text_Sign3, MSGBOX_AUTOCLOSE
	end

CianwoodCity_EventScript_Sign4::
	msgbox CianwoodCity_Text_Sign4, MSGBOX_AUTOCLOSE
	end

CianwoodCity_OnTransition::
	call CianwoodCity_EventScript_KimonoTransition
	end

CianwoodCity_EventScript_KimonoTransition::
	setflag FLAG_EUSINE_HIDE_CIANWOOD
	setflag FLAG_EUSINE_HIDE_CIANWOOD_SUICUNE
	goto_if_unset 0x10AC, CianwoodCity_EventScript_SuicuneHidden
	goto_if_ne VAR_EUSINE_CIANWOOD, 0, CianwoodCity_EventScript_SuicuneHidden
	clearflag FLAG_EUSINE_HIDE_CIANWOOD_SUICUNE
CianwoodCity_EventScript_SuicuneHidden::
	return

CianwoodCity_EventScript_EusineNothing::
	releaseall
	end

CianwoodCity_EventScript_SuicuneScene::
	goto_if_unset 0x10AC, CianwoodCity_EventScript_EusineNothing
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	applymovement LOCALID_PLAYER, CianwoodCity_Movement_FaceUp
	waitmovement 0
	playmoncry SPECIES_SUICUNE, 0
	waitmoncry
	applymovement 14, CianwoodCity_Movement_SuicuneLook
	waitmovement 0
	delay 20
	applymovement 14, CianwoodCity_Movement_SuicuneFlee
	waitmovement 0
	removeobject 14
	delay 40
	setflag FLAG_EUSINE_HIDE_CIANWOOD_SUICUNE
	copyvar VAR_0x8007, VAR_0x8005
	addvar VAR_0x8007, 3
	setobjectxyperm 15, VAR_0x8004, VAR_0x8007
	clearflag FLAG_EUSINE_HIDE_CIANWOOD
	playbgm MUS_HG_EUSINE, 0
	addobject 15
	applymovement 15, CianwoodCity_Movement_EusineCome
	waitmovement 0
	applymovement LOCALID_PLAYER, CianwoodCity_Movement_FaceDown
	waitmovement 0
	msgbox CianwoodCity_Text_EusineIntro, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_37, CianwoodCity_Text_EusineBattleIntro, CianwoodCity_Text_EusineDefeat, CianwoodCity_EventScript_EusineDefeated
	releaseall
	end

CianwoodCity_EventScript_EusineDefeated::
	playbgm MUS_HG_EUSINE, 0
	msgbox CianwoodCity_Text_EusineAfter, MSGBOX_DEFAULT
	closemessage
	applymovement 15, CianwoodCity_Movement_EusineLeave
	waitmovement 0
	removeobject 15
	fadedefaultbgm
	setflag FLAG_EUSINE_HIDE_CIANWOOD
	setvar VAR_EUSINE_CIANWOOD, 1
	releaseall
	end

CianwoodCity_Movement_FaceUp::
	face_up
	step_end

CianwoodCity_Movement_FaceDown::
	face_down
	step_end

CianwoodCity_Movement_SuicuneLook::
	jump_in_place_down
	step_end

CianwoodCity_Movement_SuicuneFlee::
	jump_2_right
	jump_2_up
	jump_2_up
	jump_2_up
	set_invisible
	step_end

CianwoodCity_Movement_EusineCome::
	walk_up
	walk_up
	step_end

CianwoodCity_Movement_EusineLeave::
	walk_down
	walk_down
	walk_down
	walk_down
	step_end
