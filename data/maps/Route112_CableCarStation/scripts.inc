Route112_CableCarStation_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route112_CableCarStation_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route112_CableCarStation_OnFrame
	.byte 0

Route112_CableCarStation_OnTransition:
	setescapewarp MAP_ROUTE112, 28, 28
	call_if_eq VAR_CABLE_CAR_STATION_STATE, 2, Route112_CableCarStation_EventScript_MoveAttendantAside
	end

Route112_CableCarStation_EventScript_MoveAttendantAside::
	setobjectxyperm LOCALID_ROUTE112_CABLE_CAR_ATTENDANT, 7, 4
	setobjectmovementtype LOCALID_ROUTE112_CABLE_CAR_ATTENDANT, MOVEMENT_TYPE_FACE_LEFT
	return

Route112_CableCarStation_OnFrame:
	map_script_2 VAR_CABLE_CAR_STATION_STATE, 2, Route112_CableCarStation_EventScript_ExitCableCar
	.2byte 0

Route112_CableCarStation_EventScript_ExitCableCar::
	lockall
	applymovement LOCALID_PLAYER, Route112_CableCarStation_Movement_ExitCableCar
	applymovement LOCALID_ROUTE112_CABLE_CAR_ATTENDANT, Route112_CableCarStation_Movement_FollowPlayerOutFromCableCar
	waitmovement 0
	setvar VAR_CABLE_CAR_STATION_STATE, 0
	setobjectxyperm LOCALID_ROUTE112_CABLE_CAR_ATTENDANT, 6, 7
	setobjectmovementtype LOCALID_ROUTE112_CABLE_CAR_ATTENDANT, MOVEMENT_TYPE_FACE_DOWN
	releaseall
	end

Route112_CableCarStation_EventScript_Attendant::
	lock
	faceplayer
	.if IS_FRLG
	@ Interstellar: the car hangs on WATTSON's grid, so badge three comes first.
	goto_if_lt VAR_INTERSTELLAR_STATE, 12, Interstellar_CableCarStation_EventScript_NoPower
	.endif
	msgbox Route112_CableCarStation_Text_CableCarReadyGetOn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route112_CableCarStation_EventScript_RideCableCar
	goto_if_eq VAR_RESULT, NO, Route112_CableCarStation_EventScript_DeclineRide
	end

Interstellar_CableCarStation_EventScript_NoPower::
	msgbox Interstellar_CableCarStation_Text_NoPower, MSGBOX_DEFAULT
	release
	end

Route112_CableCarStation_EventScript_RideCableCar::
	msgbox Route112_CableCarStation_Text_StepThisWay, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_CABLE_CAR_ATTENDANT, Route112_CableCarStation_Movement_LeadPlayerToCableCar
	applymovement LOCALID_PLAYER, Route112_CableCarStation_Movement_BoardCableCar
	waitmovement 0
	setvar VAR_0x8004, FALSE  @ Going up
	setvar VAR_CABLE_CAR_STATION_STATE, 1
	incrementgamestat GAME_STAT_RODE_CABLE_CAR
	special CableCarWarp
	special CableCar
	release
	end

Route112_CableCarStation_EventScript_DeclineRide::
	msgbox Route112_CableCarStation_Text_RideAnotherTime, MSGBOX_DEFAULT
	release
	end

Route112_CableCarStation_Movement_LeadPlayerToCableCar:
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_left
	step_end

Route112_CableCarStation_Movement_FollowPlayerOutFromCableCar:
	delay_16
	walk_left
	walk_down
	walk_down
	step_end

Route112_CableCarStation_Movement_BoardCableCar:
	walk_up
	walk_up
	walk_up
	delay_16
	step_end

Route112_CableCarStation_Movement_ExitCableCar:
	walk_down
	walk_down
	walk_down
	delay_16
	step_end

Interstellar_CableCarStation_Text_NoPower:
	.string "Sorry. No power for the CABLE CAR.\p"
	.string "MAUVILLE needs every volt WATTSON\n"
	.string "has. Until his grid settles down,\l"
	.string "nobody goes up.$"

Route112_CableCarStation_Text_CableCarReadyGetOn:
	.string "I still bring the broom. Eleven\n"
	.string "years I swept ash off this platform,\l"
	.string "every single morning.\p"
	.string "Not one flake in weeks. The broom\n"
	.string "looks brand new. I hate it.\p"
	.string "…The CABLE CAR is ready. Going up?$"

Route112_CableCarStation_Text_StepThisWay:
	.string "Mind the gap. Mind the spray at\n"
	.string "the top, too.$"

Route112_CableCarStation_Text_RideAnotherTime:
	.string "No hurry. The mountain has never\n"
	.string "been this patient.$"

@ ---------------------------------------------------------------------------
@ Interstellar: the last hot-spring water in HOENN, in a flask.
@ ---------------------------------------------------------------------------
Interstellar_CableCarStation_EventScript_BathWoman::
	lock
	faceplayer
	goto_if_set FLAG_INTERSTELLAR_ROAD_LAST_FLASK, Interstellar_CableCarStation_EventScript_BathWomanAfter
	msgbox Interstellar_CableCarStation_Text_BathWoman, MSGBOX_DEFAULT
	release
	end

Interstellar_CableCarStation_EventScript_BathWomanAfter::
	msgbox Interstellar_CableCarStation_Text_BathWomanAfter, MSGBOX_DEFAULT
	release
	end

Interstellar_CableCarStation_EventScript_BathMan::
	lock
	faceplayer
	goto_if_set FLAG_INTERSTELLAR_ROAD_LAST_FLASK, Interstellar_CableCarStation_EventScript_BathManAfter
	msgbox Interstellar_CableCarStation_Text_BathManFlask, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_STATION_BATH_MAN, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_INTERSTELLAR_STATION_BATH_WOMAN, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 40
	msgbox Interstellar_CableCarStation_Text_BathWomanNods, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_STATION_BATH_MAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Interstellar_CableCarStation_Text_BathManPours, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	setflag FLAG_INTERSTELLAR_ROAD_LAST_FLASK
	msgbox Interstellar_CableCarStation_Text_BathManStillWarm, MSGBOX_DEFAULT
	release
	end

Interstellar_CableCarStation_EventScript_BathManAfter::
	msgbox Interstellar_CableCarStation_Text_BathManAfter, MSGBOX_DEFAULT
	release
	end

Interstellar_CableCarStation_Text_BathWoman:
	.string "Forty years, the same bath on the\n"
	.string "same evening. LAVARIDGE, second\l"
	.string "pool from the left.\p"
	.string "The day it went cold, he filled a\n"
	.string "flask first. He won't drink it. He\l"
	.string "won't put it down.$"

Interstellar_CableCarStation_Text_BathWomanAfter:
	.string "He slept last night. First time\n"
	.string "since the water went cold.\p"
	.string "Thank you for being thirsty, dear.$"

Interstellar_CableCarStation_Text_BathManFlask:
	.string "This is the last of it. The last hot\n"
	.string "water off MT. CHIMNEY.\p"
	.string "I've been saving it. I couldn't tell\n"
	.string "you what for.\p"
	.string "…You're going up there, aren't you?\n"
	.string "In those wet shoes.$"

Interstellar_CableCarStation_Text_BathWomanNods:
	.string "She nods.$"

Interstellar_CableCarStation_Text_BathManPours:
	.string "Then hold out your hands. One sip\n"
	.string "for everybody you've got.$"

Interstellar_CableCarStation_Text_BathManStillWarm:
	.string "Still warm. How about that.\p"
	.string "Go and see if the mountain is, too.$"

Interstellar_CableCarStation_Text_BathManAfter:
	.string "The flask is empty. My hands are\n"
	.string "still warm, though.\p"
	.string "Funny. I thought I'd mind.$"
