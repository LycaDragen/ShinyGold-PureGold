VictoryRoad_Cave4_MapScripts::
	@ ShinyGold: 1 entry with invalid type(s) 0x6C dropped (inert: the engine skips them)
	.byte 0

VictoryRoad_Cave4_EventScript_ItemTimerBall::
	finditem ITEM_TIMER_BALL
	end

VictoryRoad_Cave4_EventScript_ItemFullHeal::
	finditem ITEM_FULL_HEAL
	end

VictoryRoad_Cave4_EventScript_RedNormal::
	special GetQuestLogState
	call_if_eq VAR_RESULT, 2, EventScript_ReleaseEnd
	lockall
	checkpartymove MOVE_HEADBUTT
	call_if_eq VAR_RESULT, 6, VictoryRoad_Cave4_EventScript_RedNormal_1
	setfieldeffectargument 0, VAR_RESULT
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	buffermovename STR_VAR_1, MOVE_ROCK_SMASH
	msgbox VictoryRoad_Cave4_Text_RedNormal, MSGBOX_YESNO
	call_if_eq VAR_RESULT, 0, EventScript_DontSmashRock
	closemessage
	dofieldeffect FLDEFF_USE_ROCK_SMASH
	waitstate
	goto VictoryRoad_Cave4_EventScript_HeadbuttTree

@ ShinyGold: Headbutt trees no longer vanish after a hit (they used the Rock
@ Smash script, which removed the tree's marker until the map reloaded)
VictoryRoad_Cave4_EventScript_HeadbuttTree::
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 3
	special ShakeScreen
	delay 16
	special HeadbuttWildEncounter
	goto_if_eq VAR_RESULT, FALSE, EventScript_RockSmashNoEncounter
	waitstate
	releaseall
	end

VictoryRoad_Cave4_EventScript_RedNormal_1::
	release
	end
