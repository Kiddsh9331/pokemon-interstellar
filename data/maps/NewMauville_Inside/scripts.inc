NewMauville_Inside_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, NewMauville_Inside_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, NewMauville_Inside_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, NewMauville_Inside_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, NewMauville_Inside_OnFrame
	.byte 0

@ Interstellar: badge three. The service lift sets the player down in the
@ middle of the map; one fat cable runs from the lift to the generator. Every
@ electric door stands open for good except the green one across the cable,
@ which opens once with the green button in the side room (PIKACHU stands next
@ to it). Behind it: the campfire scene, the tag battle with ASH, and WATTSON.
@ The old door on ROUTE 110 stays a way in (from state 10) and out.

NewMauville_Inside_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, NewMauville_Inside_EventScript_TryRemoveVoltorb
	end

NewMauville_Inside_EventScript_TryRemoveVoltorb::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

NewMauville_Inside_OnTransition:
	setvar VAR_TEMP_5, 1
	call Interstellar_Mauville_EventScript_SyncPower
	@ The door upstairs never shuts on someone who is already down here.
	setflag FLAG_INTERSTELLAR_NM_DOOR_OPENED
	call_if_unset FLAG_DEFEATED_VOLTORB_1_NEW_MAUVILLE, NewMauville_Inside_EventScript_ShowVoltorb1
	call_if_unset FLAG_DEFEATED_VOLTORB_2_NEW_MAUVILLE, NewMauville_Inside_EventScript_ShowVoltorb2
	call_if_unset FLAG_DEFEATED_VOLTORB_3_NEW_MAUVILLE, NewMauville_Inside_EventScript_ShowVoltorb3
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, Interstellar_NewMauville_EventScript_NightShiftOnly
	@ In older saves it was switched off before the badge.
	clearflag FLAG_INTERSTELLAR_NM_GENERATOR_OFF
	setweather WEATHER_SHADE
	clearflag FLAG_INTERSTELLAR_HIDE_NEWMAUVILLE_WATTSON
	clearflag FLAG_INTERSTELLAR_HIDE_ASH_NM
	call_if_set FLAG_INTERSTELLAR_ASH_NM_DONE, Interstellar_NewMauville_EventScript_AshIsGone
	goto_if_eq VAR_INTERSTELLAR_MAUVILLE_SCENE, 11, Interstellar_NewMauville_EventScript_PlaceWattsonOnLift
	goto_if_set FLAG_INTERSTELLAR_NM_TAG_WON, Interstellar_NewMauville_EventScript_PlaceForGymBattle
	goto_if_set FLAG_INTERSTELLAR_NM_GREEN_DOOR_OPEN, Interstellar_NewMauville_EventScript_PlaceForCampfire
	setobjectxyperm 9, 36, 4
	call_if_set FLAG_INTERSTELLAR_NM_ASH_MET, Interstellar_NewMauville_EventScript_PlaceAtGreenDoor
	call_if_unset FLAG_INTERSTELLAR_NM_ASH_MET, Interstellar_NewMauville_EventScript_ArmMeetAsh
	setvar VAR_TEMP_7, 1
	end

@ WATTSON back in his gym, ASH gone north, the two squatters on the dials.
Interstellar_NewMauville_EventScript_NightShiftOnly::
	setflag FLAG_INTERSTELLAR_HIDE_NEWMAUVILLE_WATTSON
	call Interstellar_NewMauville_EventScript_AshIsGone
	call Interstellar_NewMauville_EventScript_PlaceNightShift
	end

Interstellar_NewMauville_EventScript_AshIsGone::
	setflag FLAG_INTERSTELLAR_HIDE_ASH_NM
	return

Interstellar_NewMauville_EventScript_PlaceNightShift::
	setobjectxyperm 10, 34, 5
	setobjectxyperm 11, 35, 7
	setobjectmovementtype 11, MOVEMENT_TYPE_FACE_LEFT
	return

Interstellar_NewMauville_EventScript_PlaceWattsonOnLift::
	setobjectxyperm 9, 23, 26
	setobjectmovementtype 9, MOVEMENT_TYPE_FACE_LEFT
	call_if_unset FLAG_INTERSTELLAR_NM_ASH_MET, Interstellar_NewMauville_EventScript_ArmMeetAsh
	setvar VAR_TEMP_7, 1
	end

Interstellar_NewMauville_EventScript_ArmMeetAsh::
	setvar VAR_TEMP_6, 1
	return

Interstellar_NewMauville_EventScript_PlaceAtGreenDoor::
	setobjectxyperm LOCALID_NEW_MAUVILLE_PIKACHU, 17, 9
	setobjectmovementtype LOCALID_NEW_MAUVILLE_PIKACHU, MOVEMENT_TYPE_FACE_DOWN
	setvar VAR_TEMP_8, 1
	return

Interstellar_NewMauville_EventScript_PlaceForCampfire::
	setobjectxyperm 9, 36, 4
	call Interstellar_NewMauville_EventScript_PutAshInGeneratorRoom
	setvar VAR_TEMP_7, 1
	end

Interstellar_NewMauville_EventScript_PutAshInGeneratorRoom::
	setobjectxyperm LOCALID_NEW_MAUVILLE_ASH, 30, 7
	setobjectxyperm LOCALID_NEW_MAUVILLE_PIKACHU, 31, 7
	setobjectmovementtype LOCALID_NEW_MAUVILLE_ASH, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_NEW_MAUVILLE_PIKACHU, MOVEMENT_TYPE_FACE_RIGHT
	return

@ The two are beaten, WATTSON is not.
Interstellar_NewMauville_EventScript_PlaceForGymBattle::
	setobjectxyperm 9, 31, 5
	setobjectxyperm LOCALID_NEW_MAUVILLE_ASH, 29, 6
	setobjectxyperm LOCALID_NEW_MAUVILLE_PIKACHU, 29, 7
	setobjectmovementtype LOCALID_NEW_MAUVILLE_PIKACHU, MOVEMENT_TYPE_FACE_RIGHT
	call Interstellar_NewMauville_EventScript_PlaceNightShift
	end

NewMauville_Inside_OnLoad:
	call_if_unset FLAG_INTERSTELLAR_NM_GREEN_DOOR_OPEN, Interstellar_NewMauville_EventScript_ShutGreenDoor
	call_if_set FLAG_INTERSTELLAR_NM_GENERATOR_OFF, NewMauville_Inside_EventScript_SetGeneratorOffMetatiles
	end

@ The map is stored with the door open.
Interstellar_NewMauville_EventScript_ShutGreenDoor::
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, Common_EventScript_NopReturn
	setmetatile 21, 2, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 21, 3, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 21, 4, METATILE_BikeShop_Barrier_Green_BottomMid_Cable, TRUE
	setmetatile 21, 5, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	return

NewMauville_Inside_OnFrame:
	map_script_2 VAR_INTERSTELLAR_MAUVILLE_SCENE, 11, Interstellar_NewMauville_EventScript_ArriveWithWattson
	.2byte 0

@ ---------------------------------------------------------------------------
@ The lift
@ ---------------------------------------------------------------------------
Interstellar_NewMauville_EventScript_ArriveWithWattson::
	lockall
	setvar VAR_INTERSTELLAR_MAUVILLE_SCENE, 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox Interstellar_NewMauville_Text_WattsonEndOfLine, MSGBOX_DEFAULT
	closemessage
	applymovement 9, Interstellar_NewMauville_Movement_WattsonTakesCrawlway
	waitmovement 0
	removeobject 9
	setobjectxyperm 9, 36, 4
	clearflag FLAG_INTERSTELLAR_HIDE_NEWMAUVILLE_WATTSON
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	releaseall
	end

Interstellar_NewMauville_Movement_WattsonTakesCrawlway:
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Interstellar_NewMauville_EventScript_LiftPlate::
	lockall
	msgbox Interstellar_NewMauville_Text_RideUp, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, YES, Interstellar_NewMauville_EventScript_RideUpAlone
	releaseall
	end

Interstellar_NewMauville_EventScript_RideUpAlone::
	setvar VAR_INTERSTELLAR_MAUVILLE_SCENE, 4
	goto Interstellar_NewMauville_EventScript_LiftRises

Interstellar_NewMauville_EventScript_LiftRises::
	playse SE_SWITCH
	delay 20
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 4
	playse SE_ELEVATOR
	special ShakeCamera
	waitstate
	warpsilent MAP_INTERSTELLAR_MAUVILLE_LIFT, 6, 5
	waitstate
	releaseall
	end

@ ---------------------------------------------------------------------------
@ ASH, a wild PIKACHU, and the green door
@ ---------------------------------------------------------------------------
Interstellar_NewMauville_EventScript_MeetAsh::
	lockall
	setvar VAR_TEMP_6, 0
	setflag FLAG_INTERSTELLAR_NM_ASH_MET
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	applymovement LOCALID_NEW_MAUVILLE_PIKACHU, Interstellar_NewMauville_Movement_PikachuNotices
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	waitmoncry
	applymovement LOCALID_NEW_MAUVILLE_ASH, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	call_if_eq VAR_INTERSTELLAR_ASH_SCENE, 0, Interstellar_NewMauville_EventScript_AshNewHere
	msgbox Interstellar_NewMauville_Text_AshGoodTiming, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Interstellar_NewMauville_Movement_CameraToDoor
	applymovement LOCALID_NEW_MAUVILLE_ASH, Common_Movement_WalkInPlaceFasterRight
	@ The camera, not ASH: moved again while it is still on its way it would
	@ ignore the way back, and the player would walk off the screen.
	waitmovement LOCALID_CAMERA
	msgbox Interstellar_NewMauville_Text_AshNoHandle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, Interstellar_NewMauville_Movement_CameraFromDoor
	waitmovement 0
	special RemoveCameraObject
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	applymovement LOCALID_NEW_MAUVILLE_PIKACHU, Interstellar_NewMauville_Movement_PikachuRunsToButton
	applymovement LOCALID_NEW_MAUVILLE_ASH, Interstellar_NewMauville_Movement_AshWatchesPikachu
	waitmovement 0
	setobjectxyperm LOCALID_NEW_MAUVILLE_PIKACHU, 17, 9
	setobjectmovementtype LOCALID_NEW_MAUVILLE_PIKACHU, MOVEMENT_TYPE_FACE_DOWN
	msgbox Interstellar_NewMauville_Text_AshItsPikachu, MSGBOX_DEFAULT
	closemessage
	waitmovement LOCALID_NEW_MAUVILLE_PIKACHU
	applymovement LOCALID_NEW_MAUVILLE_ASH, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_TEMP_8, 1
	releaseall
	end

@ Only a save from before he fell onto ROUTE 110 has not met him yet.
Interstellar_NewMauville_EventScript_AshNewHere::
	msgbox Interstellar_NewMauville_Text_AshNewHere, MSGBOX_DEFAULT
	return

Interstellar_NewMauville_Movement_PikachuNotices:
	walk_in_place_faster_left
	emote_exclamation_mark
	jump_in_place_left
	step_end

Interstellar_NewMauville_Movement_CameraToDoor:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Interstellar_NewMauville_Movement_CameraFromDoor:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Interstellar_NewMauville_Movement_PikachuRunsToButton:
	jump_in_place_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_in_place_faster_down
	step_end

Interstellar_NewMauville_Movement_AshWatchesPikachu:
	delay_16
	walk_in_place_faster_left
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

Interstellar_NewMauville_EventScript_GreenDoor::
	goto_if_set FLAG_INTERSTELLAR_NM_GREEN_DOOR_OPEN, NewMauville_Inside_EventScript_Nothing
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, NewMauville_Inside_EventScript_Nothing
	msgbox Interstellar_NewMauville_Text_GreenDoor, MSGBOX_SIGN
	end

NewMauville_Inside_EventScript_Nothing::
	end

@ The one button left. Opens the green door for good.
NewMauville_Inside_EventScript_GreenButton::
	lockall
	setvar VAR_TEMP_8, 0
	setflag FLAG_INTERSTELLAR_NM_GREEN_DOOR_OPEN
	playse SE_PIN
	delay 20
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Interstellar_NewMauville_Movement_CameraUpToDoor
	waitmovement 0
	delay 16
	setmetatile 21, 2, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 21, 3, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 21, 4, METATILE_BikeShop_Floor_Shadow_Top_Cable, FALSE
	setmetatile 21, 5, METATILE_BikeShop_Wall_Edge_Top, FALSE
	special DrawWholeMapView
	playse SE_BANG
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	applymovement LOCALID_NEW_MAUVILLE_ASH, Interstellar_NewMauville_Movement_AshSeesDoorOpen
	waitmovement 0
	msgbox Interstellar_NewMauville_Text_AshThanksPikachu, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NEW_MAUVILLE_ASH, Interstellar_NewMauville_Movement_AshRunsIn
	applymovement LOCALID_NEW_MAUVILLE_PIKACHU, Interstellar_NewMauville_Movement_PikachuRunsAfter
	waitmovement 0
	removeobject LOCALID_NEW_MAUVILLE_ASH
	removeobject LOCALID_NEW_MAUVILLE_PIKACHU
	call Interstellar_NewMauville_EventScript_PutAshInGeneratorRoom
	clearflag FLAG_INTERSTELLAR_HIDE_ASH_NM
	applymovement LOCALID_CAMERA, Interstellar_NewMauville_Movement_CameraDownFromDoor
	waitmovement 0
	special RemoveCameraObject
	releaseall
	end

Interstellar_NewMauville_Movement_CameraUpToDoor:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

Interstellar_NewMauville_Movement_CameraDownFromDoor:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Interstellar_NewMauville_Movement_AshSeesDoorOpen:
	emote_exclamation_mark
	jump_in_place_right
	step_end

Interstellar_NewMauville_Movement_AshRunsIn:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Interstellar_NewMauville_Movement_PikachuRunsAfter:
	jump_in_place_up
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	step_end

Interstellar_NewMauville_EventScript_Pikachu::
	lock
	faceplayer
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	goto_if_set FLAG_INTERSTELLAR_NM_GREEN_DOOR_OPEN, Interstellar_NewMauville_EventScript_PikachuSparks
	msgbox Interstellar_NewMauville_Text_PikachuAtButton, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Interstellar_NewMauville_EventScript_PikachuSparks::
	msgbox Interstellar_NewMauville_Text_PikachuSparks, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Interstellar_NewMauville_EventScript_Ash::
	lock
	faceplayer
	@ Only a save from before he was here comes to him from behind.
	goto_if_unset FLAG_INTERSTELLAR_NM_ASH_MET, Interstellar_NewMauville_EventScript_MeetAsh
	goto_if_unset FLAG_INTERSTELLAR_NM_GREEN_DOOR_OPEN, Interstellar_NewMauville_EventScript_AshAtDoor
	goto_if_unset FLAG_INTERSTELLAR_NM_TAG_WON, Interstellar_NewMauville_EventScript_TagPrompt
	msgbox Interstellar_NewMauville_Text_AshGoOn, MSGBOX_DEFAULT
	release
	end

Interstellar_NewMauville_EventScript_AshAtDoor::
	msgbox Interstellar_NewMauville_Text_AshWaitsAtDoor, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------------
@ The campfire: a tag battle, then WATTSON. Column 28 is the only way across
@ the room, so the scene cannot be walked round.
@ ---------------------------------------------------------------------------
Interstellar_NewMauville_EventScript_Campfire::
	lockall
	setvar VAR_TEMP_7, 0
	hidefollower
	getplayerxy VAR_0x8004, VAR_0x8005
	switch VAR_0x8005
	case 4, Interstellar_NewMauville_EventScript_StepUpFrom4
	case 5, Interstellar_NewMauville_EventScript_StepUpFrom5
	case 6, Interstellar_NewMauville_EventScript_StepUpFrom6
	case 7, Interstellar_NewMauville_EventScript_StepUpFrom7
	case 8, Interstellar_NewMauville_EventScript_StepUpFrom8
	goto Interstellar_NewMauville_EventScript_CampfireStart

Interstellar_NewMauville_EventScript_StepUpFrom4::
	applymovement LOCALID_PLAYER, Interstellar_NewMauville_Movement_StepUpFrom4
	goto Interstellar_NewMauville_EventScript_CampfireStart

Interstellar_NewMauville_EventScript_StepUpFrom5::
	applymovement LOCALID_PLAYER, Interstellar_NewMauville_Movement_StepUpFrom5
	goto Interstellar_NewMauville_EventScript_CampfireStart

Interstellar_NewMauville_EventScript_StepUpFrom6::
	applymovement LOCALID_PLAYER, Interstellar_NewMauville_Movement_StepUpFrom6
	goto Interstellar_NewMauville_EventScript_CampfireStart

Interstellar_NewMauville_EventScript_StepUpFrom7::
	applymovement LOCALID_PLAYER, Interstellar_NewMauville_Movement_StepUpFrom7
	goto Interstellar_NewMauville_EventScript_CampfireStart

Interstellar_NewMauville_EventScript_StepUpFrom8::
	applymovement LOCALID_PLAYER, Interstellar_NewMauville_Movement_StepUpFrom8
	goto Interstellar_NewMauville_EventScript_CampfireStart

Interstellar_NewMauville_Movement_StepUpFrom8:
	walk_up
Interstellar_NewMauville_Movement_StepUpFrom7:
	walk_up
Interstellar_NewMauville_Movement_StepUpFrom6:
	walk_up
Interstellar_NewMauville_Movement_StepUpFrom5:
	walk_right
	step_end

Interstellar_NewMauville_Movement_StepUpFrom4:
	walk_down
	walk_right
	step_end

Interstellar_NewMauville_EventScript_CampfireStart::
	waitmovement 0
	applymovement LOCALID_NEW_MAUVILLE_ASH, Interstellar_NewMauville_Movement_AshJoins
	applymovement LOCALID_NEW_MAUVILLE_PIKACHU, Interstellar_NewMauville_Movement_PikachuJoins
	waitmovement 0
	msgbox Interstellar_NewMauville_Text_AshWhisper, MSGBOX_DEFAULT
	msgbox Interstellar_NewMauville_Text_CampfireTalk, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement 9, Interstellar_NewMauville_Movement_WattsonShouts
	waitmovement 0
	msgbox Interstellar_NewMauville_Text_WattsonHandsFull, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement 10, Interstellar_NewMauville_Movement_GruntsNotice
	applymovement 11, Interstellar_NewMauville_Movement_GruntsNotice
	waitmovement 0
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement 10, Interstellar_NewMauville_Movement_GruntMStepsUp
	applymovement 11, Interstellar_NewMauville_Movement_GruntFStepsUp
	waitmovement 0
	msgbox Interstellar_NewMauville_Text_GruntsKeepWarm, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NEW_MAUVILLE_ASH, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Interstellar_NewMauville_Text_AshTwoAndTwo, MSGBOX_DEFAULT
Interstellar_NewMauville_EventScript_TagPrompt::
	msgbox Interstellar_NewMauville_Text_AshPickThree, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Interstellar_NewMauville_EventScript_TagChooseParty
	msgbox Interstellar_NewMauville_Text_AshTakeYourTime, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	releaseall
	end

Interstellar_NewMauville_EventScript_TagChooseParty::
	closemessage
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	goto_if_ne VAR_RESULT, 0, Interstellar_NewMauville_EventScript_TagBattle
	special LoadPlayerParty
	goto Interstellar_NewMauville_EventScript_TagPrompt

Interstellar_NewMauville_EventScript_TagBattle::
	multi_2_vs_2 TRAINER_INTERSTELLAR_NM_TAG_A, Interstellar_NewMauville_Text_GruntMLose, TRAINER_INTERSTELLAR_NM_TAG_B, Interstellar_NewMauville_Text_GruntFLose, PARTNER_ASH
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Interstellar_NewMauville_EventScript_TagWon
	@ Beaten by two people who are cold. Nobody carries you out: ASH patches
	@ you up beside the fire, and you try again when you like.
	special HealPlayerParty
	msgbox Interstellar_NewMauville_Text_TagLost, MSGBOX_DEFAULT
	goto Interstellar_NewMauville_EventScript_TagPrompt

Interstellar_NewMauville_EventScript_TagWon::
	setflag FLAG_INTERSTELLAR_NM_TAG_WON
	msgbox Interstellar_NewMauville_Text_GruntsAfter, MSGBOX_DEFAULT
	closemessage
	applymovement 10, Interstellar_NewMauville_Movement_GruntMSteps_Back
	applymovement 11, Interstellar_NewMauville_Movement_GruntFSteps_Back
	waitmovement 0
	call Interstellar_NewMauville_EventScript_PlaceNightShift
	@ Nobody sits at the fire now, and the machine runs away with itself.
	setvar VAR_0x8004, 3
	special Interstellar_PowerFx
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 3
	playse SE_M_THUNDERBOLT2
	special ShakeCamera
	waitstate
	applymovement 9, Interstellar_NewMauville_Movement_WattsonComesOver
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_NEW_MAUVILLE_ASH, Common_Movement_WalkInPlaceFasterRight
	waitmovement 9
	setobjectxyperm 9, 31, 5
	msgbox Interstellar_NewMauville_Text_WattsonSheRunsWild, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NEW_MAUVILLE_ASH, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Interstellar_NewMauville_Text_AshHeals, MSGBOX_DEFAULT
	closemessage
	playse SE_USE_ITEM
	special HealPlayerParty
	delay 40
	applymovement LOCALID_NEW_MAUVILLE_ASH, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto Interstellar_NewMauville_EventScript_WattsonPrompt

Interstellar_NewMauville_Movement_AshJoins:
	walk_left
	walk_up
	walk_in_place_faster_right
	step_end

Interstellar_NewMauville_Movement_PikachuJoins:
	walk_left
	walk_left
	walk_in_place_faster_right
	step_end

Interstellar_NewMauville_Movement_WattsonShouts:
	jump_in_place_left
	delay_4
	jump_in_place_left
	step_end

Interstellar_NewMauville_Movement_GruntsNotice:
	walk_in_place_faster_left
	emote_exclamation_mark
	step_end

Interstellar_NewMauville_Movement_GruntMStepsUp:
	walk_left
	walk_left
	step_end

Interstellar_NewMauville_Movement_GruntFStepsUp:
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

Interstellar_NewMauville_Movement_GruntMSteps_Back:
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

Interstellar_NewMauville_Movement_GruntFSteps_Back:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_left
	step_end

Interstellar_NewMauville_Movement_WattsonComesOver:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_in_place_faster_left
	step_end

@ ---------------------------------------------------------------------------
@ The gym battle that calms the generator
@ ---------------------------------------------------------------------------
Interstellar_EventScript_WattsonNewMauville::
	lock
	faceplayer
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, Interstellar_NewMauville_EventScript_WattsonLiftPrompt
	goto_if_set FLAG_INTERSTELLAR_NM_TAG_WON, Interstellar_NewMauville_EventScript_WattsonPrompt
	msgbox Interstellar_NewMauville_Text_WattsonThemFirst, MSGBOX_DEFAULT
	release
	end

Interstellar_NewMauville_EventScript_WattsonPrompt::
	msgbox Interstellar_NewMauville_Text_WattsonReadyToLoad, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Interstellar_NewMauville_EventScript_WattsonBattle
	msgbox Interstellar_NewMauville_Text_WattsonHurry, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Interstellar_NewMauville_EventScript_WattsonBattle::
	msgbox Interstellar_NewMauville_Text_WattsonGo, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_LEADER_WATTSON, Interstellar_NewMauville_Text_WattsonDefeat
	lockall
	msgbox Interstellar_NewMauville_Text_WattsonNowSwitch, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	@ He takes the short way round the player.
	getplayerxy VAR_0x8004, VAR_0x8005
	setvar VAR_0x8006, 0
	call_if_ge VAR_0x8004, 32, Interstellar_NewMauville_EventScript_PlayerEastOfWattson
	call_if_eq VAR_0x8006, 0, Interstellar_NewMauville_EventScript_WattsonToSwitch
	call_if_eq VAR_0x8006, 1, Interstellar_NewMauville_EventScript_WattsonToSwitchLow
	playse SE_CLICK
	setflag FLAG_INTERSTELLAR_NM_GENERATOR_OFF
	setvar VAR_0x8004, 4
	special Interstellar_PowerFx
	call NewMauville_Inside_EventScript_SetGeneratorOffMetatiles
	setweather WEATHER_NONE
	doweather
	delay 60
	msgbox Interstellar_NewMauville_Text_Quiet, MSGBOX_DEFAULT
	closemessage
	delay 20
	call_if_eq VAR_0x8006, 0, Interstellar_NewMauville_EventScript_WattsonFromSwitch
	call_if_eq VAR_0x8006, 1, Interstellar_NewMauville_EventScript_WattsonFromSwitchLow
	msgbox Interstellar_NewMauville_Text_WattsonSleepWell, MSGBOX_DEFAULT
	message MauvilleCity_Gym_Text_ReceivedDynamoBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox Interstellar_NewMauville_Text_WattsonBadge, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_MAUVILLE_GYM
	setflag FLAG_BADGE03_GET
	setvar VAR_0x8008, 3
	call Common_EventScript_SetGymTrainers
	setvar VAR_INTERSTELLAR_STATE, 12
	setflag FLAG_INTERSTELLAR_ASH_NM_DONE
	special HealPlayerParty
	call MauvilleCity_Gym_EventScript_GiveShockWave
	@ Not fadedefaultbgm: after fadeoutbgm that waits for a paused song, and so does
	@ the next warp, for ever.
	playbgm MUS_MT_PYRE, FALSE
	msgbox Interstellar_NewMauville_Text_NightShift, MSGBOX_DEFAULT
	closemessage
	delay 20
	call Interstellar_NewMauville_EventScript_AshQuietMoment
	goto Interstellar_NewMauville_EventScript_WattsonLiftPrompt

Interstellar_NewMauville_EventScript_PlayerEastOfWattson::
	setvar VAR_0x8006, 1
	return

Interstellar_NewMauville_EventScript_WattsonToSwitch::
	applymovement 9, Interstellar_NewMauville_Movement_WattsonToSwitch
	waitmovement 0
	return

Interstellar_NewMauville_EventScript_WattsonToSwitchLow::
	applymovement 9, Interstellar_NewMauville_Movement_WattsonToSwitchLow
	waitmovement 0
	return

Interstellar_NewMauville_EventScript_WattsonFromSwitch::
	applymovement 9, Interstellar_NewMauville_Movement_WattsonFromSwitch
	waitmovement 0
	return

Interstellar_NewMauville_EventScript_WattsonFromSwitchLow::
	applymovement 9, Interstellar_NewMauville_Movement_WattsonFromSwitchLow
	waitmovement 0
	return

Interstellar_NewMauville_Movement_WattsonToSwitch:
	walk_fast_right
	walk_fast_right
	walk_in_place_faster_down
	delay_8
	jump_down
	jump_in_place_down
	step_end

Interstellar_NewMauville_Movement_WattsonToSwitchLow:
	walk_fast_down
	walk_fast_right
	jump_right
	jump_in_place_down
	step_end

Interstellar_NewMauville_Movement_WattsonFromSwitch:
	walk_up
	walk_left
	walk_left
	step_end

Interstellar_NewMauville_Movement_WattsonFromSwitchLow:
	walk_left
	walk_left
	walk_up
	walk_in_place_faster_right
	step_end

@ ASH and the PIKACHU. He does not know why it makes him quiet.
Interstellar_NewMauville_EventScript_AshQuietMoment::
	applymovement LOCALID_NEW_MAUVILLE_PIKACHU, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	applymovement LOCALID_NEW_MAUVILLE_ASH, Interstellar_NewMauville_Movement_AshLooksDown
	applymovement LOCALID_PLAYER, Interstellar_NewMauville_Movement_PlayerLooksAtAsh
	waitmovement 0
	waitmoncry
	msgbox Interstellar_NewMauville_Text_AshLookingAtMe, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Interstellar_NewMauville_Text_AshOneInTheLab, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_NEW_MAUVILLE_ASH, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Interstellar_NewMauville_Text_AshGoesNorth, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NEW_MAUVILLE_ASH, Interstellar_NewMauville_Movement_AshLeaves
	applymovement LOCALID_NEW_MAUVILLE_PIKACHU, Interstellar_NewMauville_Movement_PikachuFollowsAsh
	applymovement LOCALID_PLAYER, Interstellar_NewMauville_Movement_PlayerWatchesAshGo
	waitmovement LOCALID_NEW_MAUVILLE_PIKACHU
	removeobject LOCALID_NEW_MAUVILLE_ASH
	removeobject LOCALID_NEW_MAUVILLE_PIKACHU
	setflag FLAG_INTERSTELLAR_HIDE_ASH_NM
	return

Interstellar_NewMauville_Movement_AshLooksDown:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_16
	step_end

Interstellar_NewMauville_Movement_PlayerLooksAtAsh:
	delay_16
	walk_in_place_faster_down
	step_end

@ Along the cable: a row lower the wall would hide them up to the ears. Both
@ stop out of sight, ASH a tile further, or the PIKACHU would walk into him.
Interstellar_NewMauville_Movement_AshLeaves:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Interstellar_NewMauville_Movement_PikachuFollowsAsh:
	delay_16
	delay_16
	jump_in_place_left
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Interstellar_NewMauville_Movement_PlayerWatchesAshGo:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

Interstellar_NewMauville_EventScript_WattsonLiftPrompt::
	applymovement LOCALID_PLAYER, Interstellar_NewMauville_Movement_Beat
	applymovement 9, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Interstellar_NewMauville_Text_WattsonRideUp, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Interstellar_NewMauville_EventScript_RideUpWithWattson
	msgbox Interstellar_NewMauville_Text_WattsonStays, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Interstellar_NewMauville_EventScript_RideUpWithWattson::
	closemessage
	setvar VAR_INTERSTELLAR_MAUVILLE_SCENE, 3
	goto Interstellar_NewMauville_EventScript_LiftRises

Interstellar_NewMauville_Movement_Beat:
	delay_16
	step_end

@ ---------------------------------------------------------------------------
@ The generator, the two on the night shift, the VOLTORB
@ ---------------------------------------------------------------------------
Interstellar_NewMauville_EventScript_GalacticA::
	lock
	faceplayer
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, Interstellar_NewMauville_EventScript_GalacticANight
	goto_if_unset FLAG_INTERSTELLAR_NM_TAG_WON, Interstellar_NewMauville_EventScript_TagPrompt
	msgbox Interstellar_NewMauville_Text_GalacticABeaten, MSGBOX_DEFAULT
	release
	end

Interstellar_NewMauville_EventScript_GalacticANight::
	msgbox Interstellar_NewMauville_Text_GalacticANight, MSGBOX_DEFAULT
	release
	end

Interstellar_NewMauville_EventScript_GalacticB::
	lock
	faceplayer
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, Interstellar_NewMauville_EventScript_GalacticBNight
	goto_if_unset FLAG_INTERSTELLAR_NM_TAG_WON, Interstellar_NewMauville_EventScript_TagPrompt
	msgbox Interstellar_NewMauville_Text_GalacticBBeaten, MSGBOX_DEFAULT
	release
	end

Interstellar_NewMauville_EventScript_GalacticBNight::
	msgbox Interstellar_NewMauville_Text_GalacticBNight, MSGBOX_DEFAULT
	release
	end

NewMauville_Inside_EventScript_Generator::
	lockall
	goto_if_set FLAG_INTERSTELLAR_NM_GENERATOR_OFF, NewMauville_Inside_EventScript_GeneratorOff
	msgbox Interstellar_NewMauville_Text_GeneratorHowls, MSGBOX_DEFAULT
	releaseall
	end

NewMauville_Inside_EventScript_GeneratorOff::
	msgbox Interstellar_NewMauville_Text_GeneratorRests, MSGBOX_DEFAULT
	releaseall
	end

NewMauville_Inside_EventScript_SetGeneratorOffMetatiles::
	setmetatile 33, 6, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 32, 2, METATILE_BikeShop_Generator_Off_Tile0, TRUE
	setmetatile 33, 2, METATILE_BikeShop_Generator_Off_Tile1, TRUE
	setmetatile 34, 2, METATILE_BikeShop_Generator_Off_Tile2, TRUE
	setmetatile 35, 2, METATILE_BikeShop_Generator_Off_Tile3, TRUE
	setmetatile 32, 3, METATILE_BikeShop_Generator_Off_Tile4, TRUE
	setmetatile 33, 3, METATILE_BikeShop_Generator_Off_Tile5, TRUE
	setmetatile 34, 3, METATILE_BikeShop_Generator_Off_Tile6, TRUE
	setmetatile 35, 3, METATILE_BikeShop_Generator_Off_Tile7, TRUE
	special DrawWholeMapView
	return

NewMauville_Inside_EventScript_ShowVoltorb1::
	clearflag FLAG_HIDE_NEW_MAUVILLE_VOLTORB_1
	return

NewMauville_Inside_EventScript_ShowVoltorb2::
	clearflag FLAG_HIDE_NEW_MAUVILLE_VOLTORB_2
	return

NewMauville_Inside_EventScript_ShowVoltorb3::
	clearflag FLAG_HIDE_NEW_MAUVILLE_VOLTORB_3
	return

NewMauville_Inside_EventScript_Voltorb1::
	lock
	faceplayer
	setwildbattle SPECIES_VOLTORB, 25
	waitse
	playmoncry SPECIES_VOLTORB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, NewMauville_Inside_EventScript_DefeatedVoltorb1
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NewMauville_Inside_EventScript_DefeatedVoltorb1
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NewMauville_Inside_EventScript_DefeatedVoltorb1
	setflag FLAG_DEFEATED_VOLTORB_1_NEW_MAUVILLE
	release
	end

NewMauville_Inside_EventScript_DefeatedVoltorb1::
	setflag FLAG_DEFEATED_VOLTORB_1_NEW_MAUVILLE
	goto Common_EventScript_RemoveStaticPokemon
	end

NewMauville_Inside_EventScript_Voltorb2::
	lock
	faceplayer
	setwildbattle SPECIES_VOLTORB, 25
	waitse
	playmoncry SPECIES_VOLTORB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, NewMauville_Inside_EventScript_DefeatedVoltorb2
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NewMauville_Inside_EventScript_DefeatedVoltorb2
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NewMauville_Inside_EventScript_DefeatedVoltorb2
	setflag FLAG_DEFEATED_VOLTORB_2_NEW_MAUVILLE
	release
	end

NewMauville_Inside_EventScript_DefeatedVoltorb2::
	setflag FLAG_DEFEATED_VOLTORB_2_NEW_MAUVILLE
	goto Common_EventScript_RemoveStaticPokemon
	end

NewMauville_Inside_EventScript_Voltorb3::
	lock
	faceplayer
	setwildbattle SPECIES_VOLTORB, 25
	waitse
	playmoncry SPECIES_VOLTORB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, NewMauville_Inside_EventScript_DefeatedVoltorb3
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NewMauville_Inside_EventScript_DefeatedVoltorb3
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NewMauville_Inside_EventScript_DefeatedVoltorb3
	setflag FLAG_DEFEATED_VOLTORB_3_NEW_MAUVILLE
	release
	end

NewMauville_Inside_EventScript_DefeatedVoltorb3::
	setflag FLAG_DEFEATED_VOLTORB_3_NEW_MAUVILLE
	goto Common_EventScript_RemoveStaticPokemon
	end

Interstellar_NewMauville_Text_WattsonEndOfLine:
	.string "WATTSON: End of the line! NEW\n"
	.string "MAUVILLE!\p"
	.string "I dug a whole second city down here.\n"
	.string "Shops, homes, a park. Nobody moved in\l"
	.string "but her.\p"
	.string "See the fat cable? Follow it. It ends\n"
	.string "at the generator, and that's where the\l"
	.string "visitors are.\p"
	.string "I'm for the crawlway. Somebody has to\n"
	.string "stand on the breakers till you get\l"
	.string "there.\p"
	.string "Need a nurse? The lift's yours. Just\n"
	.string "step on the yellow plate.$"

Interstellar_NewMauville_Text_RideUp:
	.string "The lift hums under your feet.\p"
	.string "Ride up to MAUVILLE GYM?$"

Interstellar_NewMauville_Text_AshNewHere:
	.string "???: …ASH. From PALLET.\p"
	.string "A boy, small, and gray all over,\n"
	.string "like a picture from an old book.\p"
	.string "You tell him your name. He nods.$"

Interstellar_NewMauville_Text_AshGoodTiming:
	.string "ASH: …{PLAYER}.\p"
	.string "He points at the door. He holds up\n"
	.string "two fingers. He pretends to sneeze.\p"
	.string "Two of them, then. With a cold.$"

Interstellar_NewMauville_Text_AshNoHandle:
	.string "ASH: …No handle.\p"
	.string "He has won every league there is.\n"
	.string "He has never beaten a door.$"

Interstellar_NewMauville_Text_AshItsPikachu:
	.string "ASH: …That's not mine.\p"
	.string "It lives down here, on whatever the\n"
	.string "generator drops. It has been at his\l"
	.string "heels since the stairs.\p"
	.string "It is as gray as he is. You look\n"
	.string "twice. It isn't dust.\p"
	.string "ASH: I said no. It doesn't listen.\p"
	.string "He nods after it. You go and look.\n"
	.string "He'll watch the door.$"

Interstellar_NewMauville_Text_GreenDoor:
	.string "An electric door. A green light burns\n"
	.string "over it.\p"
	.string "The cable runs straight on,\n"
	.string "underneath.$"

Interstellar_NewMauville_Text_AshThanksPikachu:
	.string "ASH: …A button.\p"
	.string "He looks at the PIKACHU for a\n"
	.string "moment longer than he has to.\p"
	.string "Then he puts a finger to his lips\n"
	.string "and goes in first.$"

Interstellar_NewMauville_Text_PikachuAtButton:
	.string "The wild PIKACHU looks at the green\n"
	.string "button.\p"
	.string "It looks at you. It looks at the\n"
	.string "button.$"

Interstellar_NewMauville_Text_PikachuSparks:
	.string "The wild PIKACHU sparks a little.\p"
	.string "It never looks away from ASH for long.$"

Interstellar_NewMauville_Text_AshWaitsAtDoor:
	.string "ASH: …\p"
	.string "He tips his head at the side room.\n"
	.string "The PIKACHU keeps looking back at\l"
	.string "him, as if he were slow.$"

Interstellar_NewMauville_Text_AshWhisper:
	.string "ASH: Shh.$"

Interstellar_NewMauville_Text_CampfireTalk:
	.string "GRUNT: It isn't even a fire.\p"
	.string "GRUNT: It's warm. It hums. You can sit\n"
	.string "round it. It's a fire.\p"
	.string "GRUNT: …Pass the soup.$"

Interstellar_NewMauville_Text_WattsonHandsFull:
	.string "WATTSON: KID! Over here! I'd wave, but\n"
	.string "if I let go, the CENTER goes dark!$"

Interstellar_NewMauville_Text_GruntsKeepWarm:
	.string "GRUNT: Don't you put it out! It's the\n"
	.string "only thing that's been warm since we\l"
	.string "fell!\p"
	.string "GRUNT: We don't know the year. We don't\n"
	.string "know the sky. We've got ONE fire. Go\l"
	.string "find your own!$"

Interstellar_NewMauville_Text_AshTwoAndTwo:
	.string "ASH: They're not bad. They're cold.\p"
	.string "He counts them. Two. He looks at\n"
	.string "you, and counts again.\p"
	.string "ASH: …Two.$"

Interstellar_NewMauville_Text_AshPickThree:
	.string "ASH: Three each.\n"
	.string "Ready?$"

Interstellar_NewMauville_Text_AshTakeYourTime:
	.string "He nods. He can wait.\n"
	.string "He was early anyway.$"

Interstellar_NewMauville_Text_GruntMLose:
	.string "It's getting colder already…$"

Interstellar_NewMauville_Text_GruntFLose:
	.string "We only wanted to sit down.$"

Interstellar_NewMauville_Text_TagLost:
	.string "GRUNT: …Are you two all right? Sit down\n"
	.string "a minute. It's warm.\p"
	.string "ASH: …We're fine.\p"
	.string "He sees to your POKéMON first. His\n"
	.string "hands shake a little.$"

Interstellar_NewMauville_Text_GruntsAfter:
	.string "GRUNT: A CENTER? There's sick POKéMON\n"
	.string "on this thing?\p"
	.string "GRUNT: Nobody SAID. We'd have sat\n"
	.string "further back.$"

Interstellar_NewMauville_Text_WattsonSheRunsWild:
	.string "WATTSON: That's not them! That's HER!\p"
	.string "The rift's in the windings! It was going\n"
	.string "into those two as heat. Now it's got\l"
	.string "nowhere to go!\p"
	.string "One way to calm her, kid. Load her to\n"
	.string "the limit, every volt, through POKéMON\l"
	.string "that can take it.\p"
	.string "You know what we call that upstairs? A\n"
	.string "GYM BATTLE!$"

Interstellar_NewMauville_Text_AshHeals:
	.string "He turns out his pockets. He packs\n"
	.string "for a whole league, every time.\p"
	.string "ASH: …Hold still.$"

Interstellar_NewMauville_Text_WattsonReadyToLoad:
	.string "WATTSON: The DYNAMO BADGE, right here,\n"
	.string "right now. Ready?$"

Interstellar_NewMauville_Text_WattsonHurry:
	.string "WATTSON: Then be quick! I can hear her\n"
	.string "counting!$"

Interstellar_NewMauville_Text_WattsonGo:
	.string "WATTSON: Don't hold back! Hold back and\n"
	.string "MAUVILLE stays dark!\p"
	.string "WAHAHAHA! Give me EVERYTHING!$"

Interstellar_NewMauville_Text_WattsonDefeat:
	.string "WAHAHAHA! That's the limit! That's IT!$"

Interstellar_NewMauville_Text_WattsonNowSwitch:
	.string "WATTSON: She's empty! NOW!$"

Interstellar_NewMauville_Text_Quiet:
	.string "The hum stops.\p"
	.string "Somewhere far off, water drips. It has\n"
	.string "been dripping all along.$"

Interstellar_NewMauville_Text_WattsonSleepWell:
	.string "WATTSON: Forty years. She never once\n"
	.string "sat down.\p"
	.string "Sleep, old girl. The grid can carry it,\n"
	.string "now that nobody's drinking from it.\p"
	.string "And you, kid. That wasn't a gym battle\n"
	.string "for show. That one lit a city.$"

Interstellar_NewMauville_Text_WattsonBadge:
	.string "WATTSON: The DYNAMO BADGE! Won in the\n"
	.string "dark, where volts mean something.$"

Interstellar_NewMauville_Text_WattsonThemFirst:
	.string "WATTSON: Them first, kid! My hands are\n"
	.string "full of breakers!$"

Interstellar_NewMauville_Text_NightShift:
	.string "WATTSON: You two! Can you read a dial?\p"
	.string "GRUNT: …He's read nothing else for a\n"
	.string "week.\p"
	.string "WATTSON: Then the night shift's yours.\n"
	.string "It's heated, and it comes with soup.$"

Interstellar_NewMauville_Text_AshLookingAtMe:
	.string "ASH: …It's looking at me.$"

Interstellar_NewMauville_Text_AshOneInTheLab:
	.string "ASH: The one on OAK's table looked\n"
	.string "at people like that.\p"
	.string "I walked right past it.\p"
	.string "… … …\p"
	.string "PIKACHU make me go quiet.\n"
	.string "I don't know why.\p"
	.string "You listen for the difference.\n"
	.string "There isn't one.$"

Interstellar_NewMauville_Text_AshGoesNorth:
	.string "ASH: …North. There's a mountain.\p"
	.string "There's always a mountain.\p"
	.string "He looks at the PIKACHU.\p"
	.string "ASH: It's not following me.\p"
	.string "It is.$"

Interstellar_NewMauville_Text_AshGoOn:
	.string "ASH: …This one's yours.\p"
	.string "He keeps one foot between the\n"
	.string "PIKACHU and the wires.$"

Interstellar_NewMauville_Text_WattsonRideUp:
	.string "WATTSON: The lift's still warm. Shall we\n"
	.string "go up and see?$"

Interstellar_NewMauville_Text_WattsonStays:
	.string "WATTSON: Look around, then! I'll be\n"
	.string "listening to nothing. It's lovely.$"

Interstellar_NewMauville_Text_GalacticABeaten:
	.string "GRUNT: The needle's in the red. It was\n"
	.string "never in the red with us here.$"

Interstellar_NewMauville_Text_GalacticBBeaten:
	.string "GRUNT: We sat round it a whole week. We\n"
	.string "thought it LIKED us.$"

Interstellar_NewMauville_Text_GalacticANight:
	.string "GRUNT: Night shift. Every hour I write\n"
	.string "“quiet”.\p"
	.string "It's the best job I've had in any year.$"

Interstellar_NewMauville_Text_GalacticBNight:
	.string "GRUNT: There were more of us when we\n"
	.string "fell. They went for the mountain. They\l"
	.string "said it looked a bit like home.\p"
	.string "If you see them, tell them there's\n"
	.string "soup.$"

Interstellar_NewMauville_Text_GeneratorHowls:
	.string "The generator howls and swallows.\p"
	.string "The dials read a number that has no\n"
	.string "name on this side of the sky.$"

Interstellar_NewMauville_Text_GeneratorRests:
	.string "The generator is cooling down. It\n"
	.string "ticks, like something settling to\l"
	.string "sleep.$"
