@ Pure Gold: POKéGEAR phone (src/gold_phone.c). The calls themselves are the hack's (Route35 "Sign4" scripts).

@ Start menu and bag: PHONE / RADIO once the player has the RADIO-VISIO, otherwise straight to the phone.
EventScript_Pokegear::
	lock
	special Pokegear_HasRadio
	goto_if_eq VAR_RESULT, FALSE, EventScript_PokegearPhone
	message Text_PokegearMenu
	waitmessage
	special Pokegear_ShowMainMenu
	waitstate
	goto_if_eq VAR_RESULT, POKEGEAR_MENU_PHONE, EventScript_PokegearPhone
	goto_if_eq VAR_RESULT, POKEGEAR_MENU_RADIO, EventScript_RadioMenu
	closemessage
	release
	end

@ Same as a phone booth (Route35_EventScript_Sign4) without having to face it.
EventScript_PokegearPhone::
	setvar 0x700B, 0
	call_if_unset 0x1027, EventScript_PhoneMomNotMet
	goto EventScript_PhoneMenu

@ The RADIO-VISIO from the bag.
EventScript_Radio::
	lock
EventScript_RadioMenu::
	message Text_RadioMenu
	waitmessage
	special Radio_ShowChannels
	waitstate
	goto_if_eq VAR_RESULT, PHONE_MENU_CANCEL, EventScript_RadioClose
	special Radio_PlayChannel
	goto_if_eq VAR_RESULT, RADIO_CHANNEL_OFF, EventScript_RadioOff
	msgbox Text_RadioPlaying
EventScript_RadioClose::
	closemessage
	release
	end

EventScript_RadioOff::
	msgbox Text_RadioOff
	closemessage
	release
	end

EventScript_PhoneMomNotMet::
	setvar 0x700B, 7
	return

EventScript_PhoneMenu::
	message Route35_Text_Sign4_1
	waitmessage
	special Phone_ShowContactList
	waitstate
	goto_if_eq VAR_RESULT, PHONE_MENU_MOM, Route35_EventScript_Sign4_3
	goto_if_eq VAR_RESULT, PHONE_MENU_ELM, Route35_EventScript_Sign4_4
	goto_if_eq VAR_RESULT, PHONE_MENU_CONTACT, EventScript_PhoneCallContact
	closemessage
	release
	end

@ Calling a contact (VAR_0x8004 = contact id): the hack's call script for that contact.
EventScript_PhoneCallContact::
	goto_if_eq VAR_0x8004, 1, Route35_EventScript_Sign4_37
	goto_if_eq VAR_0x8004, 2, Route35_EventScript_Sign4_38
	goto_if_eq VAR_0x8004, 3, Route35_EventScript_Sign4_39
	goto_if_eq VAR_0x8004, 4, Route35_EventScript_Sign4_40
	goto_if_eq VAR_0x8004, 5, Route35_EventScript_Sign4_41
	goto_if_eq VAR_0x8004, 6, Route35_EventScript_Sign4_42
	goto_if_eq VAR_0x8004, 7, Route35_EventScript_Sign4_43
	goto_if_eq VAR_0x8004, 8, Route35_EventScript_Sign4_44
	goto_if_eq VAR_0x8004, 9, Route35_EventScript_Sign4_45
	goto_if_eq VAR_0x8004, 16, Route35_EventScript_Sign4_46
	goto_if_eq VAR_0x8004, 17, Route35_EventScript_Sign4_47
	goto_if_eq VAR_0x8004, 18, Route35_EventScript_Sign4_48
	goto_if_eq VAR_0x8004, 19, Route35_EventScript_Sign4_49
	goto_if_eq VAR_0x8004, 20, Route35_EventScript_Sign4_50
	goto_if_eq VAR_0x8004, 21, Route35_EventScript_Sign4_51
	goto_if_eq VAR_0x8004, 22, Route35_EventScript_Sign4_52
	goto_if_eq VAR_0x8004, 23, Route35_EventScript_Sign4_53
	goto_if_eq VAR_0x8004, 24, Route35_EventScript_Sign4_54
	goto_if_eq VAR_0x8004, 25, Route35_EventScript_Sign4_55
	goto_if_eq VAR_0x8004, 32, Route35_EventScript_Sign4_56
	goto_if_eq VAR_0x8004, 33, Route35_EventScript_Sign4_57
	goto_if_eq VAR_0x8004, 34, Route35_EventScript_Sign4_58
	goto_if_eq VAR_0x8004, 35, Route35_EventScript_Sign4_59
	goto_if_eq VAR_0x8004, 36, Route35_EventScript_Sign4_60
	goto_if_eq VAR_0x8004, 37, Route35_EventScript_Sign4_61
	goto_if_eq VAR_0x8004, 38, Route35_EventScript_Sign4_62
	goto_if_eq VAR_0x8004, 39, Route35_EventScript_Sign4_63
	goto_if_eq VAR_0x8004, 40, Route35_EventScript_Sign4_64
	release
	end

@ A contact calls (VAR_0x8004 = contact id, VAR_0x8005 = PHONE_CALL_*, STR_VAR_1 = name, STR_VAR_2 = gift,
@ STR_VAR_3 = place).
EventScript_PhoneIncomingCall::
	lock
	playse SE_BIKE_BELL
	waitse
	delay 6
	playse SE_BIKE_BELL
	waitse
	msgbox Text_PhoneRinging
	copyvar 0x7008, VAR_0x8004
	call Route35_EventScript_Sign4_7
	call EventScript_PhoneGreeting
	goto_if_eq VAR_0x8005, PHONE_CALL_REMATCH, Route35_EventScript_Sign4_179
	goto_if_eq VAR_0x8005, PHONE_CALL_GIFT, EventScript_PhoneGiftCall
	goto Route35_EventScript_Sign4_70

EventScript_PhoneGiftCall::
	msgbox Text_PhoneGiftCall
	special Phone_SetGiftWaiting
	goto Route35_EventScript_Sign4_24

EventScript_PhoneGreeting::
	goto_if_eq 0x7008, 1, EventScript_PhoneGreeting_1
	goto_if_eq 0x7008, 2, EventScript_PhoneGreeting_2
	goto_if_eq 0x7008, 3, EventScript_PhoneGreeting_3
	goto_if_eq 0x7008, 4, EventScript_PhoneGreeting_4
	goto_if_eq 0x7008, 5, EventScript_PhoneGreeting_5
	goto_if_eq 0x7008, 6, EventScript_PhoneGreeting_6
	goto_if_eq 0x7008, 7, EventScript_PhoneGreeting_7
	goto_if_eq 0x7008, 8, EventScript_PhoneGreeting_8
	goto_if_eq 0x7008, 9, EventScript_PhoneGreeting_9
	goto_if_eq 0x7008, 16, EventScript_PhoneGreeting_16
	goto_if_eq 0x7008, 17, EventScript_PhoneGreeting_17
	goto_if_eq 0x7008, 18, EventScript_PhoneGreeting_18
	goto_if_eq 0x7008, 19, EventScript_PhoneGreeting_19
	goto_if_eq 0x7008, 20, EventScript_PhoneGreeting_20
	goto_if_eq 0x7008, 21, EventScript_PhoneGreeting_21
	goto_if_eq 0x7008, 22, EventScript_PhoneGreeting_22
	goto_if_eq 0x7008, 23, EventScript_PhoneGreeting_23
	goto_if_eq 0x7008, 24, EventScript_PhoneGreeting_24
	goto_if_eq 0x7008, 25, EventScript_PhoneGreeting_25
	goto_if_eq 0x7008, 32, EventScript_PhoneGreeting_32
	goto_if_eq 0x7008, 33, EventScript_PhoneGreeting_33
	goto_if_eq 0x7008, 34, EventScript_PhoneGreeting_34
	goto_if_eq 0x7008, 35, EventScript_PhoneGreeting_35
	goto_if_eq 0x7008, 36, EventScript_PhoneGreeting_36
	goto_if_eq 0x7008, 37, EventScript_PhoneGreeting_37
	goto_if_eq 0x7008, 38, EventScript_PhoneGreeting_38
	goto_if_eq 0x7008, 39, EventScript_PhoneGreeting_39
	goto_if_eq 0x7008, 40, EventScript_PhoneGreeting_40
	return

EventScript_PhoneGreeting_1::
	msgbox Route35_Text_Sign4_29
	return

EventScript_PhoneGreeting_2::
	msgbox Route35_Text_Sign4_30
	return

EventScript_PhoneGreeting_3::
	msgbox Route35_Text_Sign4_31
	return

EventScript_PhoneGreeting_4::
	msgbox Route35_Text_Sign4_32
	return

EventScript_PhoneGreeting_5::
	msgbox Route35_Text_Sign4_33
	return

EventScript_PhoneGreeting_6::
	msgbox Route35_Text_Sign4_34
	return

EventScript_PhoneGreeting_7::
	msgbox Route35_Text_Sign4_35
	return

EventScript_PhoneGreeting_8::
	msgbox Route35_Text_Sign4_36
	return

EventScript_PhoneGreeting_9::
	msgbox Route35_Text_Sign4_37
	return

EventScript_PhoneGreeting_16::
	msgbox Route35_Text_Sign4_38
	return

EventScript_PhoneGreeting_17::
	msgbox Route35_Text_Sign4_39
	return

EventScript_PhoneGreeting_18::
	msgbox Route35_Text_Sign4_40
	return

EventScript_PhoneGreeting_19::
	msgbox Route35_Text_Sign4_41
	return

EventScript_PhoneGreeting_20::
	msgbox Route35_Text_Sign4_42
	return

EventScript_PhoneGreeting_21::
	msgbox Route35_Text_Sign4_43
	return

EventScript_PhoneGreeting_22::
	msgbox Route35_Text_Sign4_44
	return

EventScript_PhoneGreeting_23::
	msgbox Route35_Text_Sign4_45
	return

EventScript_PhoneGreeting_24::
	msgbox Route35_Text_Sign4_46
	return

EventScript_PhoneGreeting_25::
	msgbox Route35_Text_Sign4_47
	return

EventScript_PhoneGreeting_32::
	msgbox Route35_Text_Sign4_48
	return

EventScript_PhoneGreeting_33::
	msgbox Route35_Text_Sign4_49
	return

EventScript_PhoneGreeting_34::
	msgbox Route35_Text_Sign4_50
	return

EventScript_PhoneGreeting_35::
	msgbox Route35_Text_Sign4_51
	return

EventScript_PhoneGreeting_36::
	msgbox Route35_Text_Sign4_52
	return

EventScript_PhoneGreeting_37::
	msgbox Route35_Text_Sign4_53
	return

EventScript_PhoneGreeting_38::
	msgbox Route35_Text_Sign4_54
	return

EventScript_PhoneGreeting_39::
	msgbox Route35_Text_Sign4_55
	return

EventScript_PhoneGreeting_40::
	msgbox Route35_Text_Sign4_56
	return

@ Talking to a contact who called about a gift (0x700C = contact id).
EventScript_PhoneGiftPickup::
	special Phone_PrepareGift
	msgbox Text_PhoneGiftPickup
	giveitem VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_RESULT, FALSE, EventScript_PhoneGiftBagFull
	special Phone_GiftReceived
	msgbox Text_PhoneGiftAfter
	release
	end

EventScript_PhoneGiftBagFull::
	msgbox Text_PhoneGiftBagFull
	release
	end

Text_PhoneRinging::
	.string "Ring, ring!\p"
	.string "It's a call from {STR_VAR_1}!$"

Text_PhoneGiftCall::
	.string "{PLAYER}, guess what?\n"
	.string "I found {STR_VAR_2}!\p"
	.string "I want you to have it!\n"
	.string "Come see me on {STR_VAR_3}!$"

Text_PhoneGiftPickup::
	.string "Oh, {PLAYER}! You came!\p"
	.string "Here's the gift I told\n"
	.string "you about!$"

Text_PhoneGiftAfter::
	.string "I'll call you if I find\n"
	.string "something else!$"

Text_PhoneGiftBagFull::
	.string "Your BAG is full...\n"
	.string "I'll keep it for you, then!$"

Text_PokegearMenu::
	.string "POKéGEAR$"

Text_RadioMenu::
	.string "Which channel?$"

Text_RadioPlaying::
	.string "The radio is playing\n"
	.string "{STR_VAR_1}.$"

Text_RadioOff::
	.string "The radio was turned off.$"
