Route4_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Interstellar_Route4_OnTransition
	.byte 0

Route4_EventScript_Unused::
	end

Route4_EventScript_Woman::
	msgbox Route4_Text_TrippedOverGeodude, MSGBOX_NPC
	end

Route4_EventScript_MtMoonSign::
	msgbox Route4_Text_MtMoonEntrance, MSGBOX_SIGN
	end

Route4_EventScript_RouteSign::
	msgbox Route4_Text_RouteSign, MSGBOX_SIGN
	end

Route4_Text_TrippedOverGeodude::
	.string "Ouch! I tripped over a GEODUDE!\p"
	.string "Then it tripped over me. We were both\n"
	.string "looking at the mountain.$"

Route4_Text_CrissyIntro::
	.string "I came to MT. MOON in search of\n"
	.string "mushroom POKéMON.$"

Route4_Text_CrissyDefeat::
	.string "After all I did to catch them!$"

Route4_Text_CrissyPostBattle::
	.string "I picked one the size of my hand last\n"
	.string "week. Today it's the size of a house.\p"
	.string "I think I'm done with mushrooms.$"

Route4_Text_MtMoonEntrance::
	.string "MT. MOON\n"
	.string "Tunnel Entrance\p"
	.string "“If you hear yourself coming the\n"
	.string "other way, let yourself pass.”$"

Route4_Text_RouteSign::
	.string "ROUTE 4\n"
	.string "MT. MOON - CERULEAN CITY$"

Text_MegaPunchTeach::
	.string "A punch of roaring ferocity!\p"
	.string "Packed with destructive power!\p"
	.string "When the chips are down,\n"
	.string "MEGA PUNCH is the ultimate attack!\l"
	.string "You agree, yes?\p"
	.string "Now!\n"
	.string "Let me teach it to your POKéMON!$"

Text_MegaPunchDeclined::
	.string "You'll be back when you understand\n"
	.string "the worth of MEGA PUNCH.$"

Text_MegaPunchWhichMon::
	.string "Fine!\n"
	.string "Which POKéMON will learn it?$"

Text_MegaPunchTaught::
	.string "Now, we are comrades in the way of\n"
	.string "punching!\p"
	.string "You should go before you're seen\n"
	.string "by the misguided fool who trains\l"
	.string "only his silly kicking over there.$"

Text_MegaKickTeach::
	.string "A kick of brutal ferocity!\p"
	.string "Packed with destructive power!\p"
	.string "When you get right down to it,\n"
	.string "MEGA KICK is the ultimate attack!\l"
	.string "Don't you agree?\p"
	.string "Okay!\n"
	.string "I'll teach it to your POKéMON!$"

Text_MegaKickDeclined::
	.string "You'll come crawling back when you\n"
	.string "realize the value of MEGA KICK.$"

Text_MegaKickWhichMon::
	.string "All right!\n"
	.string "Which POKéMON wants to learn it?$"

Text_MegaKickTaught::
	.string "Now, we are soul mates in the way\n"
	.string "of kicking!\p"
	.string "You should run before you're seen\n"
	.string "by the deluded nitwit who trains\l"
	.string "only simple punching over there.$"

Route4_Text_PeopleLikeAndRespectBrock::
	.string "Oh, wow, that's the BOULDERBADGE!\n"
	.string "You got it from BROCK, didn't you?\p"
	.string "BROCK is cool. When the fossils came\n"
	.string "down the street, he stood in it.\p"
	.string "I want to become a GYM LEADER\n"
	.string "like him.$"

Interstellar_Route4_OnTransition::
	clearflag FLAG_TEMP_11
	clearflag FLAG_TEMP_12
	goto_if_unset FLAG_INTERSTELLAR_RIVAL4_DONE, Interstellar_Route4_OT_End
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
Interstellar_Route4_OT_End::
	end

@ ---------------------------------------------------------------------------
@ MAY on the far side of MT. MOON, after GARY was taken. No battle here: she
@ has been counting since the mountain lit up. The triggers are columns 41-42,
@ rows 6-11, which is the whole width of both roads; she waits at (43,5).
@ FLAG_INTERSTELLAR_RIVAL4_DONE is the old name for "this scene is over".
@ ---------------------------------------------------------------------------
Interstellar_Route4_EventScript_MayTrigger::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_INTERSTELLAR_RIVAL4_DONE, Interstellar_Route4_EventScript_TrigDone
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_RivalNotice
	waitmovement 0
	@ She runs into the player's column and ends up right above them, facing
	@ down. On the lower road (rows 10-11) a ledge is in the way of her exit
	@ from there, so she stops beside them instead.
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8005, 6, Interstellar_Route4_EventScript_MayRow6
	call_if_eq VAR_0x8005, 7, Interstellar_Route4_EventScript_MayRow7
	call_if_eq VAR_0x8005, 8, Interstellar_Route4_EventScript_MayRow8
	call_if_eq VAR_0x8005, 9, Interstellar_Route4_EventScript_MayRow9
	call_if_eq VAR_0x8005, 10, Interstellar_Route4_EventScript_MayRow10
	call_if_eq VAR_0x8005, 11, Interstellar_Route4_EventScript_MayRow11
	call_if_le VAR_0x8005, 9, Interstellar_Route4_EventScript_PlayerFaceUp
	call_if_ge VAR_0x8005, 10, Interstellar_Route4_EventScript_PlayerFaceRight
	msgbox Interstellar_Route4_Text_MayCounting, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	delay 20
	msgbox Interstellar_Route4_Text_MayGary, MSGBOX_DEFAULT
	closemessage
	@ She writes it down.
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayWritesItDown
	waitmovement 0
	msgbox Interstellar_Route4_Text_MayLogsHim, MSGBOX_DEFAULT
	closemessage
	delay 20
	@ ...and the thing in the north answers.
	playse SE_POKENAV_CALL
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	applymovement LOCALID_INTERSTELLAR_R4_ROCKRUFF, Common_Movement_ExclamationMark
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Common_Movement_ExclamationMark
	waitmovement 0
	playmoncry SPECIES_ROCKRUFF, CRY_MODE_GROWL_1
	waitmoncry
	msgbox Interstellar_Route4_Text_MayAnchor, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_RivalExit
	applymovement LOCALID_INTERSTELLAR_R4_ROCKRUFF, Interstellar_Route4_Movement_RockruffExit
	waitmovement 0
	removeobject LOCALID_INTERSTELLAR_RIVAL_MAY
	removeobject LOCALID_INTERSTELLAR_R4_ROCKRUFF
	setflag FLAG_INTERSTELLAR_RIVAL4_DONE
Interstellar_Route4_EventScript_TrigDone::
	releaseall
	end

Interstellar_Route4_Movement_RivalNotice:
	emote_exclamation_mark
	delay_16
	step_end

Interstellar_Route4_Movement_MayWritesItDown:
	face_right
	delay_16
	delay_16
	delay_16
	delay_16
	face_left
	delay_16
	step_end

Interstellar_Route4_Movement_RivalExit:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Interstellar_Route4_Movement_RockruffExit:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Interstellar_Route4_Text_MayCounting::
	.string "MAY: There you are. THERE you are!\p"
	.string "The whole mountain lit up. I said I'd\n"
	.string "count to ten, and then I'd go back in\l"
	.string "for you.\p"
	.string "I've been on seven for a while.\p"
	.string "You look like you fell down it.\n"
	.string "Hold still.$"

Interstellar_Route4_Text_MayGary::
	.string "MAY: …A boy? And it took him? Right\n"
	.string "in front of you?\p"
	.string "Did you get his name?\p"
	.string "GARY. All right.$"

Interstellar_Route4_Text_MayLogsHim::
	.string "MAY: DAD logs whatever goes missing in\n"
	.string "a tear. Two SEEDOT. A signpost. Once,\l"
	.string "a bus stop.\p"
	.string "He's never had to log a person.\p"
	.string "GARY, of PALLET TOWN. There. Now\n"
	.string "somebody is looking for him.$"

Interstellar_Route4_Text_MayAnchor::
	.string "MAY: That's the anchor. North of\n"
	.string "CERULEAN. It's been doing that ever\l"
	.string "since the light.\p"
	.string "I asked the scanner what it is. It has\n"
	.string "a name for everything.\p"
	.string "It says: “Not supposed to exist. In\n"
	.string "ANY timeline.”\p"
	.string "…I didn't know it could say that.\p"
	.string "I'll look for a way in from the east.\n"
	.string "You find MISTY. She's what's keeping\l"
	.string "CERULEAN above water.\p"
	.string "And, {PLAYER}? If the air hums, you\n"
	.string "run. We've lost enough people today.$"

Interstellar_Route4_EventScript_MayRow6::
	call_if_eq VAR_0x8004, 41, Interstellar_Route4_EventScript_MayTo41_6
	call_if_eq VAR_0x8004, 42, Interstellar_Route4_EventScript_MayTo42_6
	return

Interstellar_Route4_EventScript_MayRow7::
	call_if_eq VAR_0x8004, 41, Interstellar_Route4_EventScript_MayTo41_7
	call_if_eq VAR_0x8004, 42, Interstellar_Route4_EventScript_MayTo42_7
	return

Interstellar_Route4_EventScript_MayRow8::
	call_if_eq VAR_0x8004, 41, Interstellar_Route4_EventScript_MayTo41_8
	call_if_eq VAR_0x8004, 42, Interstellar_Route4_EventScript_MayTo42_8
	return

Interstellar_Route4_EventScript_MayRow9::
	call_if_eq VAR_0x8004, 41, Interstellar_Route4_EventScript_MayTo41_9
	call_if_eq VAR_0x8004, 42, Interstellar_Route4_EventScript_MayTo42_9
	return

Interstellar_Route4_EventScript_MayRow10::
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayDownTo10
	waitmovement 0
	goto Interstellar_Route4_EventScript_MayCloseIn

Interstellar_Route4_EventScript_MayRow11::
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayDownTo11
	waitmovement 0
	goto Interstellar_Route4_EventScript_MayCloseIn

@ She is at x43 now, already beside a player at x42.
Interstellar_Route4_EventScript_MayCloseIn::
	goto_if_eq VAR_0x8004, 42, Common_EventScript_NopReturn
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayOneLeft
	waitmovement 0
	return

Interstellar_Route4_EventScript_PlayerFaceUp::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

Interstellar_Route4_EventScript_PlayerFaceRight::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

Interstellar_Route4_EventScript_MayTo41_6::
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayTo41_6
	waitmovement 0
	return

Interstellar_Route4_EventScript_MayTo41_7::
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayTo41_7
	waitmovement 0
	return

Interstellar_Route4_EventScript_MayTo41_8::
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayTo41_8
	waitmovement 0
	return

Interstellar_Route4_EventScript_MayTo41_9::
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayTo41_9
	waitmovement 0
	return

Interstellar_Route4_EventScript_MayTo42_6::
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayTo42_6
	waitmovement 0
	return

Interstellar_Route4_EventScript_MayTo42_7::
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayTo42_7
	waitmovement 0
	return

Interstellar_Route4_EventScript_MayTo42_8::
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayTo42_8
	waitmovement 0
	return

Interstellar_Route4_EventScript_MayTo42_9::
	applymovement LOCALID_INTERSTELLAR_RIVAL_MAY, Interstellar_Route4_Movement_MayTo42_9
	waitmovement 0
	return

Interstellar_Route4_Movement_MayDownTo10:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_left
	step_end

Interstellar_Route4_Movement_MayDownTo11:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_left
	step_end

Interstellar_Route4_Movement_MayOneLeft:
	walk_fast_left
	step_end

@ (43,5) -> (41,5), one tile above a player stood at (41,6)
Interstellar_Route4_Movement_MayTo41_6:
	walk_fast_left
	walk_fast_left
	walk_in_place_faster_down
	step_end

@ (43,5) -> (41,6), one tile above a player stood at (41,7)
Interstellar_Route4_Movement_MayTo41_7:
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_in_place_faster_down
	step_end

@ (43,5) -> (41,7), one tile above a player stood at (41,8)
Interstellar_Route4_Movement_MayTo41_8:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_in_place_faster_down
	step_end

@ (43,5) -> (41,8), one tile above a player stood at (41,9)
Interstellar_Route4_Movement_MayTo41_9:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_in_place_faster_down
	step_end

@ (43,5) -> (42,5), one tile above a player stood at (42,6)
Interstellar_Route4_Movement_MayTo42_6:
	walk_fast_left
	walk_in_place_faster_down
	step_end

@ (43,5) -> (42,6), one tile above a player stood at (42,7)
Interstellar_Route4_Movement_MayTo42_7:
	walk_fast_down
	walk_fast_left
	walk_in_place_faster_down
	step_end

@ (43,5) -> (42,7), one tile above a player stood at (42,8)
Interstellar_Route4_Movement_MayTo42_8:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_in_place_faster_down
	step_end

@ (43,5) -> (42,8), one tile above a player stood at (42,9)
Interstellar_Route4_Movement_MayTo42_9:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_in_place_faster_down
	step_end

