@ The Bug-Catching Contest (National Park during the contest).
@ ShinyGold gold: wild bugs and judging as in Gold/Silver (src/gold_bug_contest.c). The hack's own rules stay:
@ you enter with one POKéMON, and catching a bug ends the contest. The hack has no clock, so the contest is
@ open after certain story events instead of on Tuesdays, Thursdays and Saturdays (see NationalPark_Interior1).
NationalPark_BugContest_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, NationalPark_BugContest_OnResume
	map_script MAP_SCRIPT_ON_FRAME_TABLE, NationalPark_BugContest_OnFrame
	.byte 0

@ Pure Gold: the contest now uses the real NATIONAL PARK and its normal grass encounters
@ (src/wild_encounter.c picks the bug). After a battle, a caught bug ends the contest.
NationalPark_BugContest_OnResume::
	getpartysize
	copyvar VAR_TEMP_1, VAR_RESULT
	end

NationalPark_BugContest_OnFrame::
	map_script_2 VAR_TEMP_1, 2, NationalPark_BugContest_EventScript_CaughtBugFrame
	.2byte 0

NationalPark_BugContest_EventScript_CaughtBugFrame::
	setvar VAR_TEMP_1, 0
	goto NationalPark_BugContest_EventScript_CaughtBug

@ Walking to a gate asks whether to finish the contest.
NationalPark_BugContest_EventScript_LeaveSouth::
	lockall
	msgbox NationalPark_BugContest_Text_FinishNow, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, NationalPark_BugContest_EventScript_Judging
	applymovement OBJ_EVENT_ID_PLAYER, NationalPark_BugContest_Movement_StepUp
	waitmovement 0
	releaseall
	end

NationalPark_BugContest_EventScript_LeaveEast::
	lockall
	msgbox NationalPark_BugContest_Text_FinishNow, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, NationalPark_BugContest_EventScript_Judging
	applymovement OBJ_EVENT_ID_PLAYER, NationalPark_BugContest_Movement_StepLeft
	waitmovement 0
	releaseall
	end

NationalPark_BugContest_Movement_StepUp:
	walk_up
	step_end

NationalPark_BugContest_Movement_StepLeft:
	walk_left
	step_end

@ The guard at the gate: talk to him to finish early.
NationalPark_BugContest_EventScript_Guard::
	lock
	faceplayer
	msgbox NationalPark_BugContest_Text_FinishNow, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, NationalPark_BugContest_EventScript_Judging
	release
	end

@ Every grass tile with a coord event. The hack's encounter pacing (four steps out of five) is kept;
@ the POKéMON and its level come from the G/S contest table.
NationalPark_BugContest_EventScript_Grass::
	random 5
	goto_if_eq VAR_RESULT, 0, NationalPark_BugContest_EventScript_NoEncounter
	callnative BugContest_CreateEncounter
	dowildbattle
	getpartysize
	goto_if_ge VAR_RESULT, 2, NationalPark_BugContest_EventScript_CaughtBug
	end

NationalPark_BugContest_EventScript_NoEncounter::
	end

NationalPark_BugContest_EventScript_CaughtBug::
	lockall
	playse SE_DING_DONG
	msgbox NationalPark_BugContest_Text_CaughtBug
	goto NationalPark_BugContest_EventScript_Judging

@ pokegold BugContestResultsScript
NationalPark_BugContest_EventScript_Judging::
	lockall
	msgbox NationalPark_BugContest_Text_ReadyToJudge
	callnative BugContest_Judge
	copyvar VAR_0x8008, VAR_RESULT
	setvar VAR_0x8004, 3
	callnative BugContest_BufferPlace
	message NationalPark_BugContest_Text_ThirdPlace
	waitmessage
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox NationalPark_BugContest_Text_Score
	setvar VAR_0x8004, 2
	callnative BugContest_BufferPlace
	message NationalPark_BugContest_Text_SecondPlace
	waitmessage
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox NationalPark_BugContest_Text_Score
	setvar VAR_0x8004, 1
	callnative BugContest_BufferPlace
	message NationalPark_BugContest_Text_FirstPlace
	waitmessage
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox NationalPark_BugContest_Text_WinningScore
	goto_if_eq VAR_0x8008, 1, NationalPark_BugContest_EventScript_FirstPrize
	goto_if_eq VAR_0x8008, 2, NationalPark_BugContest_EventScript_SecondPrize
	goto_if_eq VAR_0x8008, 3, NationalPark_BugContest_EventScript_ThirdPrize
	msgbox NationalPark_BugContest_Text_ConsolationPrize
	giveitem ITEM_ORAN_BERRY
	msgbox NationalPark_BugContest_Text_DidNotWin
	goto NationalPark_BugContest_EventScript_LeavePark

NationalPark_BugContest_EventScript_FirstPrize::
	msgbox NationalPark_BugContest_Text_FirstPrize
	giveitem ITEM_SUN_STONE
	goto NationalPark_BugContest_EventScript_JoinUsNextTime

NationalPark_BugContest_EventScript_SecondPrize::
	msgbox NationalPark_BugContest_Text_SecondPrize
	giveitem ITEM_EVERSTONE
	goto NationalPark_BugContest_EventScript_JoinUsNextTime

NationalPark_BugContest_EventScript_ThirdPrize::
	msgbox NationalPark_BugContest_Text_ThirdPrize
	giveitem ITEM_SITRUS_BERRY
	goto NationalPark_BugContest_EventScript_JoinUsNextTime

NationalPark_BugContest_EventScript_JoinUsNextTime::
	msgbox NationalPark_BugContest_Text_JoinUsNextTime
NationalPark_BugContest_EventScript_LeavePark::
	closemessage
	callnative BugContest_TakeParkBalls
	warp MAP_NATIONAL_PARK_INTERIOR1, 1
	waitstate
	releaseall
	end

NationalPark_BugContest_EventScript_Josh::
	msgbox NationalPark_BugContest_Text_Josh, MSGBOX_NPC
	end

NationalPark_BugContest_EventScript_Samuel::
	msgbox NationalPark_BugContest_Text_Samuel, MSGBOX_NPC
	end

NationalPark_BugContest_EventScript_Barry::
	msgbox NationalPark_BugContest_Text_Barry, MSGBOX_NPC
	end

NationalPark_BugContest_EventScript_Ed::
	msgbox NationalPark_BugContest_Text_Ed, MSGBOX_NPC
	end

NationalPark_BugContest_EventScript_William::
	msgbox NationalPark_BugContest_Text_William, MSGBOX_NPC
	end
