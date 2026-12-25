@ The service lift between WATTSON's gym and NEW MAUVILLE. Nothing here is
@ walked: VAR_INTERSTELLAR_MAUVILLE_SCENE says which ride this is.
@ 1 down with WATTSON, 2 down alone, 3 up with WATTSON, 4 up alone.
Interstellar_MauvilleLift_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Interstellar_MauvilleLift_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Interstellar_MauvilleLift_OnFrame
	.byte 0

Interstellar_MauvilleLift_OnTransition:
	call_if_eq VAR_INTERSTELLAR_MAUVILLE_SCENE, 2, Interstellar_MauvilleLift_EventScript_Alone
	call_if_eq VAR_INTERSTELLAR_MAUVILLE_SCENE, 4, Interstellar_MauvilleLift_EventScript_Alone
	end

Interstellar_MauvilleLift_EventScript_Alone::
	setflag FLAG_TEMP_2
	return

Interstellar_MauvilleLift_OnFrame:
	map_script_2 VAR_INTERSTELLAR_MAUVILLE_SCENE, 1, Interstellar_MauvilleLift_EventScript_DownWithWattson
	map_script_2 VAR_INTERSTELLAR_MAUVILLE_SCENE, 2, Interstellar_MauvilleLift_EventScript_DownAlone
	map_script_2 VAR_INTERSTELLAR_MAUVILLE_SCENE, 3, Interstellar_MauvilleLift_EventScript_UpWithWattson
	map_script_2 VAR_INTERSTELLAR_MAUVILLE_SCENE, 4, Interstellar_MauvilleLift_EventScript_UpAlone
	.2byte 0

Interstellar_MauvilleLift_EventScript_DownWithWattson::
	lockall
	setvar VAR_0x8004, 0
	special Interstellar_LiftStart
	delay 110
	msgbox Interstellar_MauvilleLift_Text_Down1, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Interstellar_MauvilleLift_Text_Down2, MSGBOX_DEFAULT
	closemessage
	delay 30
	special Interstellar_LiftStop
	delay 20
	setvar VAR_INTERSTELLAR_MAUVILLE_SCENE, 11
	warpsilent MAP_NEW_MAUVILLE_INSIDE, 22, 26
	waitstate
	releaseall
	end

Interstellar_MauvilleLift_EventScript_DownAlone::
	lockall
	setvar VAR_0x8004, 0
	special Interstellar_LiftStart
	delay 130
	special Interstellar_LiftStop
	delay 20
	setvar VAR_INTERSTELLAR_MAUVILLE_SCENE, 0
	warpsilent MAP_NEW_MAUVILLE_INSIDE, 22, 26
	waitstate
	releaseall
	end

Interstellar_MauvilleLift_EventScript_UpWithWattson::
	lockall
	setvar VAR_0x8004, 1
	special Interstellar_LiftStart
	delay 110
	msgbox Interstellar_MauvilleLift_Text_Up1, MSGBOX_DEFAULT
	closemessage
	delay 50
	special Interstellar_LiftStop
	delay 20
	setvar VAR_INTERSTELLAR_MAUVILLE_SCENE, 13
	warpsilent MAP_MAUVILLE_CITY_GYM, 4, 2
	waitstate
	releaseall
	end

Interstellar_MauvilleLift_EventScript_UpAlone::
	lockall
	setvar VAR_0x8004, 1
	special Interstellar_LiftStart
	delay 130
	special Interstellar_LiftStop
	delay 20
	setvar VAR_INTERSTELLAR_MAUVILLE_SCENE, 0
	warpsilent MAP_MAUVILLE_CITY_GYM, 4, 4
	waitstate
	releaseall
	end

Interstellar_MauvilleLift_Text_Down1:
	.string "WATTSON: Forty years she's hummed one\n"
	.string "note down there. I shave to it.\p"
	.string "Since the sky broke she hums two.$"

Interstellar_MauvilleLift_Text_Down2:
	.string "WATTSON: There. That one. That's not\n"
	.string "her.$"

Interstellar_MauvilleLift_Text_Up1:
	.string "WATTSON: Hear that?\p"
	.string "No? Me neither! WAHAHAHA!$"
