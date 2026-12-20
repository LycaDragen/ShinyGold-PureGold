GoldenrodCity_Interior12_MapScripts::
	@ ShinyGold: map script header pointer was NULL
	.byte 0

GoldenrodCity_Interior12_EventScript_Clerk::
	lock
	faceplayer
	message Text_MayIHelpYou
	waitmessage
	@ Pure Gold: the TM counter adds TMs as you earn badges (asked by Lyca).
	setvar VAR_0x8004, 0
	call_if_set FLAG_BADGE01_GET, GoldenrodCity_Interior12_EventScript_AddBadge
	call_if_set FLAG_BADGE02_GET, GoldenrodCity_Interior12_EventScript_AddBadge
	call_if_set FLAG_BADGE03_GET, GoldenrodCity_Interior12_EventScript_AddBadge
	call_if_set FLAG_BADGE04_GET, GoldenrodCity_Interior12_EventScript_AddBadge
	call_if_set FLAG_BADGE05_GET, GoldenrodCity_Interior12_EventScript_AddBadge
	call_if_set FLAG_BADGE06_GET, GoldenrodCity_Interior12_EventScript_AddBadge
	call_if_set FLAG_BADGE07_GET, GoldenrodCity_Interior12_EventScript_AddBadge
	call_if_set FLAG_BADGE08_GET, GoldenrodCity_Interior12_EventScript_AddBadge
	goto_if_ge VAR_0x8004, 8, GoldenrodCity_Interior12_EventScript_Mart8
	goto_if_ge VAR_0x8004, 7, GoldenrodCity_Interior12_EventScript_Mart7
	goto_if_ge VAR_0x8004, 6, GoldenrodCity_Interior12_EventScript_Mart6
	goto_if_ge VAR_0x8004, 5, GoldenrodCity_Interior12_EventScript_Mart5
	goto_if_ge VAR_0x8004, 4, GoldenrodCity_Interior12_EventScript_Mart4
	goto_if_ge VAR_0x8004, 3, GoldenrodCity_Interior12_EventScript_Mart3
	goto_if_ge VAR_0x8004, 2, GoldenrodCity_Interior12_EventScript_Mart2
	goto_if_ge VAR_0x8004, 1, GoldenrodCity_Interior12_EventScript_Mart1
	goto GoldenrodCity_Interior12_EventScript_Mart0

GoldenrodCity_Interior12_EventScript_AddBadge::
	addvar VAR_0x8004, 1
	return

GoldenrodCity_Interior12_EventScript_Mart0::
	pokemart GoldenrodCity_Interior12_Items_Mart0
	release
	end

GoldenrodCity_Interior12_EventScript_Mart1::
	pokemart GoldenrodCity_Interior12_Items_Mart1
	release
	end

GoldenrodCity_Interior12_EventScript_Mart2::
	pokemart GoldenrodCity_Interior12_Items_Mart2
	release
	end

GoldenrodCity_Interior12_EventScript_Mart3::
	pokemart GoldenrodCity_Interior12_Items_Mart3
	release
	end

GoldenrodCity_Interior12_EventScript_Mart4::
	pokemart GoldenrodCity_Interior12_Items_Mart4
	release
	end

GoldenrodCity_Interior12_EventScript_Mart5::
	pokemart GoldenrodCity_Interior12_Items_Mart5
	release
	end

GoldenrodCity_Interior12_EventScript_Mart6::
	pokemart GoldenrodCity_Interior12_Items_Mart6
	release
	end

GoldenrodCity_Interior12_EventScript_Mart7::
	pokemart GoldenrodCity_Interior12_Items_Mart7
	release
	end

GoldenrodCity_Interior12_EventScript_Mart8::
	pokemart GoldenrodCity_Interior12_Items_Mart8
	release
	end

	.align 2
GoldenrodCity_Interior12_Items_Mart0::
	.2byte ITEM_TM40
	.2byte ITEM_TM41
	.2byte ITEM_TM42
	.2byte ITEM_TM02
	.2byte ITEM_NONE
	release
	end

	.align 2
GoldenrodCity_Interior12_Items_Mart1::
	.2byte ITEM_TM40
	.2byte ITEM_TM41
	.2byte ITEM_TM42
	.2byte ITEM_TM02
	.2byte ITEM_TM33
	.2byte ITEM_TM09
	.2byte ITEM_NONE
	release
	end

	.align 2
GoldenrodCity_Interior12_Items_Mart2::
	.2byte ITEM_TM40
	.2byte ITEM_TM41
	.2byte ITEM_TM42
	.2byte ITEM_TM02
	.2byte ITEM_TM33
	.2byte ITEM_TM09
	.2byte ITEM_TM27
	.2byte ITEM_TM21
	.2byte ITEM_NONE
	release
	end

	.align 2
GoldenrodCity_Interior12_Items_Mart3::
	.2byte ITEM_TM40
	.2byte ITEM_TM41
	.2byte ITEM_TM42
	.2byte ITEM_TM02
	.2byte ITEM_TM33
	.2byte ITEM_TM09
	.2byte ITEM_TM27
	.2byte ITEM_TM21
	.2byte ITEM_TM20
	.2byte ITEM_TM17
	.2byte ITEM_NONE
	release
	end

	.align 2
GoldenrodCity_Interior12_Items_Mart4::
	.2byte ITEM_TM40
	.2byte ITEM_TM41
	.2byte ITEM_TM42
	.2byte ITEM_TM02
	.2byte ITEM_TM33
	.2byte ITEM_TM09
	.2byte ITEM_TM27
	.2byte ITEM_TM21
	.2byte ITEM_TM20
	.2byte ITEM_TM17
	.2byte ITEM_TM08
	.2byte ITEM_TM11
	.2byte ITEM_TM18
	.2byte ITEM_NONE
	release
	end

	.align 2
GoldenrodCity_Interior12_Items_Mart5::
	.2byte ITEM_TM40
	.2byte ITEM_TM41
	.2byte ITEM_TM42
	.2byte ITEM_TM02
	.2byte ITEM_TM33
	.2byte ITEM_TM09
	.2byte ITEM_TM27
	.2byte ITEM_TM21
	.2byte ITEM_TM20
	.2byte ITEM_TM17
	.2byte ITEM_TM08
	.2byte ITEM_TM11
	.2byte ITEM_TM18
	.2byte ITEM_TM48
	.2byte ITEM_TM35
	.2byte ITEM_TM13
	.2byte ITEM_NONE
	release
	end

	.align 2
GoldenrodCity_Interior12_Items_Mart6::
	.2byte ITEM_TM40
	.2byte ITEM_TM41
	.2byte ITEM_TM42
	.2byte ITEM_TM02
	.2byte ITEM_TM33
	.2byte ITEM_TM09
	.2byte ITEM_TM27
	.2byte ITEM_TM21
	.2byte ITEM_TM20
	.2byte ITEM_TM17
	.2byte ITEM_TM08
	.2byte ITEM_TM11
	.2byte ITEM_TM18
	.2byte ITEM_TM48
	.2byte ITEM_TM35
	.2byte ITEM_TM13
	.2byte ITEM_TM29
	.2byte ITEM_TM30
	.2byte ITEM_NONE
	release
	end

	.align 2
GoldenrodCity_Interior12_Items_Mart7::
	.2byte ITEM_TM40
	.2byte ITEM_TM41
	.2byte ITEM_TM42
	.2byte ITEM_TM02
	.2byte ITEM_TM33
	.2byte ITEM_TM09
	.2byte ITEM_TM27
	.2byte ITEM_TM21
	.2byte ITEM_TM20
	.2byte ITEM_TM17
	.2byte ITEM_TM08
	.2byte ITEM_TM11
	.2byte ITEM_TM18
	.2byte ITEM_TM48
	.2byte ITEM_TM35
	.2byte ITEM_TM13
	.2byte ITEM_TM29
	.2byte ITEM_TM30
	.2byte ITEM_TM38
	.2byte ITEM_TM25
	.2byte ITEM_TM14
	.2byte ITEM_NONE
	release
	end

	.align 2
GoldenrodCity_Interior12_Items_Mart8::
	.2byte ITEM_TM40
	.2byte ITEM_TM41
	.2byte ITEM_TM42
	.2byte ITEM_TM02
	.2byte ITEM_TM33
	.2byte ITEM_TM09
	.2byte ITEM_TM27
	.2byte ITEM_TM21
	.2byte ITEM_TM20
	.2byte ITEM_TM17
	.2byte ITEM_TM08
	.2byte ITEM_TM11
	.2byte ITEM_TM18
	.2byte ITEM_TM48
	.2byte ITEM_TM35
	.2byte ITEM_TM13
	.2byte ITEM_TM29
	.2byte ITEM_TM30
	.2byte ITEM_TM38
	.2byte ITEM_TM25
	.2byte ITEM_TM14
	.2byte ITEM_TM15
	.2byte ITEM_TM26
	.2byte ITEM_NONE
	release
	end

GoldenrodCity_Interior12_EventScript_BlackBelt::
	lock
	faceplayer
	setvar VAR_0x8008, 1
	call EventScript_GetInGameTradeSpeciesInfo
	goto_if_set 0x1249, GoldenrodCity_Interior12_EventScript_BlackBelt_1
	msgbox Trade_Text_DoYouHaveMonWouldYouTradeForMon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, 0, GoldenrodCity_Interior12_EventScript_BlackBelt_2
	call EventScript_ChooseMonForInGameTrade
	goto_if_ge VAR_0x8004, 6, GoldenrodCity_Interior12_EventScript_BlackBelt_2
	call EventScript_GetInGameTradeSpecies
	goto_if_ne VAR_RESULT, VAR_0x8009, GoldenrodCity_Interior12_EventScript_BlackBelt_3
	call EventScript_DoInGameTrade
	msgbox Trade_Text_Thanks
	setflag 0x1249
	release
	end

GoldenrodCity_Interior12_EventScript_BlackBelt_1::
	msgbox Trade_Text_HasTradedMonGrownStronger
	release
	end

GoldenrodCity_Interior12_EventScript_BlackBelt_2::
	msgbox Trade_Text_WellIfYouDontWantTo
	release
	end

GoldenrodCity_Interior12_EventScript_BlackBelt_3::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox Trade_Text_ThisIsntMon
	release
	end

GoldenrodCity_Interior12_EventScript_CrushGirl::
	msgbox GoldenrodCity_Interior12_Text_CrushGirl, MSGBOX_NPC
	end

GoldenrodCity_Interior12_EventScript_Hiker::
	msgbox GoldenrodCity_Interior12_Text_Hiker, MSGBOX_NPC
	end

GoldenrodCity_Interior12_EventScript_Woman1::
	msgbox GoldenrodCity_Interior12_Text_Woman1, MSGBOX_NPC
	end

GoldenrodCity_Interior12_EventScript_Woman2::
	call_if_set 0x1088, GoldenrodCity_Interior12_EventScript_Woman2_1
	msgbox GoldenrodCity_Interior12_Text_Woman2_1, MSGBOX_NPC
	specialvar VAR_RESULT, GetLeadMonFriendship
	switch VAR_RESULT
	call_if_lt VAR_0x8000, 2, GoldenrodCity_Interior12_EventScript_Woman2_2
	call_if_gt VAR_0x8000, 4, GoldenrodCity_Interior12_EventScript_Woman2_3
	msgbox GoldenrodCity_Interior12_Text_Woman2_2, MSGBOX_NPC
	end

GoldenrodCity_Interior12_EventScript_Woman2_1::
	msgbox GoldenrodCity_Interior12_Text_Woman2_3, MSGBOX_NPC
	end

GoldenrodCity_Interior12_EventScript_Woman2_2::
	setflag 0x1088
	msgbox GoldenrodCity_Interior12_Text_Woman2_4, MSGBOX_NPC
	giveitem ITEM_TM21
	msgbox GoldenrodCity_Interior12_Text_Woman2_3, MSGBOX_NPC
	end

GoldenrodCity_Interior12_EventScript_Woman2_3::
	setflag 0x1088
	msgbox GoldenrodCity_Interior12_Text_Woman2_5, MSGBOX_NPC
	giveitem ITEM_TM27
	msgbox GoldenrodCity_Interior12_Text_Woman2_3, MSGBOX_NPC
	end

GoldenrodCity_Interior12_EventScript_Trigger::
	setvar VAR_RESULT, 5
	release
	end

GoldenrodCity_Interior12_EventScript_Sign::
	msgbox GoldenrodCity_Interior12_Text_Sign, MSGBOX_AUTOCLOSE
	end
