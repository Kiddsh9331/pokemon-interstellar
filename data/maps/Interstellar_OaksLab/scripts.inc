Interstellar_OaksLab_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Interstellar_OaksLab_OnFrame
	.byte 0

Interstellar_OaksLab_OnFrame:
	map_script_2 VAR_INTERSTELLAR_STATE, 5, Interstellar_OaksLab_EventScript_Wake
	.2byte 0

Interstellar_OaksLab_EventScript_Wake::
	lockall
	@ Oak has already led the player inside. Bring him into frame before the
	@ lab narration resumes, and turn the player toward him.
	applymovement LOCALID_INTERSTELLAR_OAK, Interstellar_OaksLab_Movement_OakApproach
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	fadescreenspeed FADE_FROM_BLACK, 2
	delay 40
	msgbox Interstellar_OaksLab_Text_Wake, MSGBOX_DEFAULT
	closemessage
	msgbox Interstellar_OaksLab_Text_OakEasyNow, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Interstellar_OaksLab_Text_OakTheSkyBroke, MSGBOX_DEFAULT
	closemessage
	msgbox Interstellar_OaksLab_Text_OakYouCrossed, MSGBOX_DEFAULT
	closemessage
	@ BIRCH never got the case open. OAK has twelve of them sitting in his lab
	@ and no good explanation for why, which is explanation enough.
	msgbox Interstellar_OaksLab_Text_OakTwelveGathered, MSGBOX_DEFAULT
	closemessage
	call Interstellar_EventScript_ChooseStarter
	bufferleadmonspeciesname STR_VAR_1
	msgbox Interstellar_OaksLab_Text_OakGoodChoice, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message Interstellar_OaksLab_Text_ReceivedFieldKit
	waitfanfare
	waitmessage
	giveitem ITEM_POKE_BALL, 5
	giveitem ITEM_POTION, 3
	giveitem ITEM_ANTIDOTE, 2
	.if INTERSTELLAR_DEMO_TEST_KIT
	giveitem ITEM_RARE_CANDY, 999
	giveitem ITEM_MASTER_BALL, 999
	giveitem ITEM_OLD_SEA_MAP
	giveitem ITEM_AURORA_TICKET
	giveitem ITEM_MYSTIC_TICKET
	setflag FLAG_INTERSTELLAR_TEST_KIT_ISSUED
	.endif
	setflag FLAG_SYS_POKEDEX_GET
	special EnableNationalPokedex
	setflag FLAG_SYS_B_DASH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	msgbox Interstellar_OaksLab_Text_OakRunningShoes, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_TOWN_MAP
	giveitem ITEM_EXP_SHARE
	setflag FLAG_INTERSTELLAR_EXPSHARE
	msgbox Interstellar_OaksLab_Text_OakExpShare, MSGBOX_DEFAULT
	closemessage
	call Interstellar_EventScript_ReceiveRiftGauge
	@ DAISY's TOWN MAP is already in the bag. Straight to 2: this var is also
	@ VAR_SLATEPORT_CITY_STATE, where 1 would stage the STERN interview.
	setvar VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 2
	setflag FLAG_HIDE_TOWN_MAP
	setrespawn HEAL_LOCATION_PALLET_TOWN
	setflag FLAG_INTERSTELLAR_PALLET_ROAD_CLEARED
	setvar VAR_INTERSTELLAR_STATE, 6
	@ Act 1 begins: painted KANTO arrival card
	setvar VAR_0x8004, 0
	special Interstellar_ShowSplashCard
	releaseall
	end

Interstellar_EventScript_Oak::
	lock
	faceplayer
	call Interstellar_EventScript_ReceiveRiftGauge
	.if INTERSTELLAR_DEMO_TEST_KIT
	goto_if_unset FLAG_INTERSTELLAR_TEST_KIT_ISSUED, Interstellar_EventScript_OakIssueTestKit
	.endif
	goto_if_eq VAR_INTERSTELLAR_STATE, 7, Interstellar_EventScript_OakGateOpen
	goto_if_eq VAR_INTERSTELLAR_STATE, 8, Interstellar_EventScript_OakGateOpen
	msgbox Interstellar_OaksLab_Text_OakRestAMoment, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Interstellar_EventScript_OakHint
	call Interstellar_EventScript_OakHeal
	goto Interstellar_EventScript_OakHint
	end

@ Check the bag itself so old saves receive the Gauge without a new flag.
@ A full bag leaves the handout retryable on the next conversation.
Interstellar_EventScript_ReceiveRiftGauge::
	checkitem ITEM_RIFT_GAUGE
	goto_if_eq VAR_RESULT, TRUE, Interstellar_EventScript_HasRiftGauge
	giveitem ITEM_RIFT_GAUGE
	checkitem ITEM_RIFT_GAUGE
	goto_if_eq VAR_RESULT, FALSE, Interstellar_EventScript_HasRiftGauge
	msgbox Interstellar_Text_RiftGaugeInstructions, MSGBOX_DEFAULT
	closemessage
Interstellar_EventScript_HasRiftGauge::
	return

Interstellar_Text_RiftGaugeInstructions:
	.string "The RIFT GAUGE tracks your next\n"
	.string "step through the broken regions.\p"
	.string "Use it from KEY ITEMS whenever\n"
	.string "you need your bearings. You can\l"
	.string "register it for a quick reading.$"

Interstellar_EventScript_OakIssueTestKit::
	msgbox Interstellar_OaksLab_Text_OakTestKit, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_RARE_CANDY, 999
	giveitem ITEM_MASTER_BALL, 999
	giveitem ITEM_OLD_SEA_MAP
	giveitem ITEM_AURORA_TICKET
	giveitem ITEM_MYSTIC_TICKET
	setflag FLAG_SYS_B_DASH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_INTERSTELLAR_TEST_KIT_ISSUED
	msgbox Interstellar_OaksLab_Text_OakTestKitControls, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_OakHeal::
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	msgbox Interstellar_OaksLab_Text_OakThereWeAre, MSGBOX_DEFAULT
	return

Interstellar_EventScript_OakHint::
	msgbox Interstellar_OaksLab_Text_OakHint, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_OakGateOpen::
	msgbox Interstellar_OaksLab_Text_OakGateOpen, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_OakAide::
	msgbox Interstellar_OaksLab_Text_Aide1, MSGBOX_NPC
	end

Interstellar_EventScript_OakAide2::
	msgbox Interstellar_OaksLab_Text_Aide2, MSGBOX_NPC
	end

Interstellar_OaksLab_Movement_OakApproach:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Interstellar_OaksLab_Text_Wake:
	.string "The lab smells of machine oil\n"
	.string "and old tea.\p"
	.string "Your legs remember how to stand.\n"
	.string "Barely.$"

Interstellar_OaksLab_Text_OakEasyNow:
	.string "OAK: Sit. Breathe.\p"
	.string "I watched the sky tear open and\n"
	.string "deliver you to my doorstep.\p"
	.string "Nothing in your hands. Nothing on\n"
	.string "your belt. We'll see to that.\p"
	.string "I am PROF. OAK. This is PALLET\n"
	.string "TOWN... though I suspect that\l"
	.string "name means nothing to you.\p"
	.string "You're a long way from HOENN,\n"
	.string "child. Farther than miles.$"

Interstellar_OaksLab_Text_OakTheSkyBroke:
	.string "OAK: The sky broke.\n"
	.string "Time broke with it.\p"
	.string "My KANTO is wearing three\n"
	.string "different centuries at once,\l"
	.string "and it is not alone.\p"
	.string "RIFTS, we call them.\n"
	.string "Doors torn between the eras.\p"
	.string "The largest one seethes in a cave\n"
	.string "north of CERULEAN. It holds this\l"
	.string "whole region hostage-- and\l"
	.string "something inside is holding\l"
	.string "IT open.$"

Interstellar_OaksLab_Text_OakYouCrossed:
	.string "OAK: You crossed a rift and\n"
	.string "lived. Nobody else has.\p"
	.string "That makes you, {PLAYER}, the most\n"
	.string "important trainer in the world.$"

Interstellar_OaksLab_Text_OakTwelveGathered:
	.string "OAK: Now. Before anything else.\p"
	.string "At first light my lab filled up\n"
	.string "with POKéMON that are not from\l"
	.string "this region, and in some cases\l"
	.string "not from this century.\p"
	.string "Twelve of them. Every one a first\n"
	.string "partner, from four different eras,\l"
	.string "sat in my entrance hall waiting.\p"
	.string "I have no theory for it. But they\n"
	.string "came with the dawn, and a few\l"
	.string "hours later, so did you.\p"
	.string "Go on. One of them is yours.$"

Interstellar_OaksLab_Text_OakGoodChoice:
	.string "OAK: {STR_VAR_1}.\p"
	.string "It did not hesitate either. Take\n"
	.string "care of each other-- the road out\l"
	.string "there is not the one I mapped.$"

Interstellar_OaksLab_Text_ReceivedFieldKit:
	.string "OAK handed over his old field kit\n"
	.string "and a POKéDEX!$"

Interstellar_OaksLab_Text_OakRunningShoes:
	.string "OAK: The RUNNING SHOES were my\n"
	.string "grandson's. He'd want a rival out\l"
	.string "there somewhere.\p"
	.string "Press L to toggle running on or\n"
	.string "off. Hold B to reverse the choice\l"
	.string "for a moment.\p"
	.string "Head north, and keep heading\n"
	.string "north. ROUTE 1 runs straight up\l"
	.string "to VIRIDIAN, and the forest road\l"
	.string "past it comes out at PEWTER.\p"
	.string "PEWTER first-- BROCK is holding\n"
	.string "that frontier together.\p"
	.string "Earn his badge, and MISTY's in\n"
	.string "CERULEAN. Then find STEVEN STONE\l"
	.string "at the cave. He's expecting you.$"

Interstellar_OaksLab_Text_OakRestAMoment:
	.string "OAK: Rest a moment?$"

Interstellar_OaksLab_Text_OakThereWeAre:
	.string "OAK: There we are.\n"
	.string "Right as rain.$"

Interstellar_OaksLab_Text_OakHint:
	.string "OAK: The anchor sits in a cave\n"
	.string "north of CERULEAN.\p"
	.string "BROCK first. Then MISTY.\n"
	.string "Then STEVEN, at the west bank.\p"
	.string "One badge at a time, {PLAYER}.$"

Interstellar_OaksLab_Text_OakGateOpen:
	.string "OAK: The readings from CERULEAN...\n"
	.string "The gate is stable. Fixed.\p"
	.string "And its light is WARM, {PLAYER}.\n"
	.string "Hoenn-warm.\p"
	.string "Go home. Find BIRCH.\n"
	.string "Finish this.$"

Interstellar_OaksLab_Text_Aide1:
	.string "The professor hasn't slept since\n"
	.string "the readings spiked.\p"
	.string "Neither have I, but nobody writes\n"
	.string "papers about aides.$"

Interstellar_OaksLab_Text_Aide2:
	.string "The fossils in PEWTER's museum\n"
	.string "woke up last month.\p"
	.string "The curator has stopped calling\n"
	.string "them exhibits and started calling\l"
	.string "them colleagues.$"

Interstellar_OaksLab_Text_OakExpShare:
	.string "OAK: And this-- an EXP. SHARE\n"
	.string "unit from my aide's network.\p"
	.string "It is already running, so your\n"
	.string "whole party learns from every\l"
	.string "battle.\p"
	.string "If you'd rather they didn't,\n"
	.string "switch it off in KEY ITEMS.$"

Interstellar_OaksLab_Text_OakTestKit:
	.string "OAK: Before you go-- a few tools\n"
	.string "for testing the rift routes.\p"
	.string "I kept them in a drawer labelled\n"
	.string "'ABSOLUTELY NOT FOR STUDENTS.'\p"
	.string "Which makes them perfect for you.$"

Interstellar_OaksLab_Text_OakTestKitControls:
	.string "OAK: Your RIFT TEST KIT refills\n"
	.string "RARE CANDIES and MASTER BALLS to\l"
	.string "999 whenever you use it.\p"
	.string "The PHASE MODULE toggles walking\n"
	.string "through walls. Switch it off before\l"
	.string "you leave the test area.$"
