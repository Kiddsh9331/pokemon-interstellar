MauvilleCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, MauvilleCity_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MauvilleCity_OnFrame
	.byte 0

MauvilleCity_OnTransition:
	setflag FLAG_VISITED_MAUVILLE_CITY
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_POPULATION
	setflag FLAG_SYS_TV_START
	setvar VAR_TEMP_B, 1
	setflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	call Interstellar_Mauville_EventScript_SyncPower
	call_if_unset FLAG_INTERSTELLAR_MAUVILLE_BLACKOUT_SEEN, Interstellar_Mauville_EventScript_ArmPowerFails
	call_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, Interstellar_Mauville_EventScript_DarkStreets
	end

MauvilleCity_OnLoad:
	call_if_lt VAR_INTERSTELLAR_STATE, 12, Interstellar_Mauville_EventScript_LayCable
	call_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, Interstellar_Mauville_EventScript_LayCable
	end

MauvilleCity_OnFrame:
	map_script_2 VAR_TEMP_B, 0, Interstellar_Mauville_EventScript_ReloadCity
	map_script_2 VAR_TEMP_C, 1, Interstellar_Mauville_EventScript_PowerReturns
	.2byte 0

@ ---------------------------------------------------------------------------
@ Interstellar: badge three. MAUVILLE goes dark in front of the player
@ (state 9), stays dark while WATTSON and the player are underground (state
@ 10), and gets its lights back the first time the player steps outside with
@ the badge (state 12). FLAG_INTERSTELLAR_MAUVILLE_DARK is the switch: the
@ tint, the emergency lights, the music and the residents' lines read it.
@ See src/interstellar_mauville.c.
@ ---------------------------------------------------------------------------

@ Saves from before the blackout existed: whoever is already past WATTSON's
@ old send-off (states 10 and 11) finds the city dark.
Interstellar_Mauville_EventScript_SyncPower::
	goto_if_lt VAR_INTERSTELLAR_STATE, 10, Common_EventScript_NopReturn
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, Common_EventScript_NopReturn
	setflag FLAG_INTERSTELLAR_MAUVILLE_BLACKOUT_SEEN
	setflag FLAG_INTERSTELLAR_MAUVILLE_DARK
	return

Interstellar_Mauville_EventScript_ArmPowerFails::
	goto_if_ne VAR_INTERSTELLAR_STATE, 9, Common_EventScript_NopReturn
	setvar VAR_TEMP_A, 2
	setvar VAR_TEMP_E, 1
	@ Nobody the scenes move may wander: lockall can freeze a walker between
	@ two tiles, and then the scene waits for it for ever.
	setobjectmovementtype 2, MOVEMENT_TYPE_FACE_LEFT
	return

Interstellar_Mauville_EventScript_DarkStreets::
	setweather WEATHER_SHADE
	goto_if_lt VAR_INTERSTELLAR_STATE, 12, Common_EventScript_NopReturn
	setobjectmovementtype 2, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype 14, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype 15, MOVEMENT_TYPE_FACE_DOWN
	setvar VAR_TEMP_C, 1
	return

Interstellar_Mauville_EventScript_LayCable::
	special Interstellar_LayPowerCable
	return

@ Every room of the city calls this from its ON_TRANSITION.
Interstellar_Mauville_EventScript_IndoorPower::
	call Interstellar_Mauville_EventScript_SyncPower
	goto_if_unset FLAG_INTERSTELLAR_MAUVILLE_DARK, Common_EventScript_NopReturn
	setweather WEATHER_SHADE
	return

@ A save made in this map before v0.99s still carries the old objects. Load
@ the map once more. Its own blackout scene is skipped if the player already
@ stands past it.
Interstellar_Mauville_EventScript_ReloadCity::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_INTERSTELLAR_STATE, 9, Interstellar_Mauville_EventScript_ReloadCityNow
	goto_if_gt VAR_0x8005, 11, Interstellar_Mauville_EventScript_ReloadCityNow
	setflag FLAG_INTERSTELLAR_MAUVILLE_BLACKOUT_SEEN
	setflag FLAG_INTERSTELLAR_MAUVILLE_DARK
Interstellar_Mauville_EventScript_ReloadCityNow::
	warpsilent MAP_MAUVILLE_CITY, VAR_0x8004, VAR_0x8005
	waitstate
	releaseall
	end

Interstellar_Mauville_EventScript_LightsDip::
	lockall
	setvar VAR_TEMP_E, 0
	setvar VAR_0x8004, 0
	special Interstellar_PowerFx
	releaseall
	end

Interstellar_Mauville_EventScript_PowerFails::
	lockall
	setvar VAR_TEMP_A, 0
	setvar VAR_TEMP_E, 0
	setflag FLAG_INTERSTELLAR_MAUVILLE_BLACKOUT_SEEN
	hidefollower
	fadeoutbgm 2
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	playse SE_M_CHARGE
	special ShakeCamera
	waitstate
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Interstellar_Mauville_Text_HumBelow, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Interstellar_Mauville_Movement_CameraToSigns
	waitmovement 0
	delay 20
	setvar VAR_0x8004, 1
	special Interstellar_PowerFx
	playse SE_SWITCH
	setweather WEATHER_SHADE
	doweather
	delay 40
	applymovement 2, Interstellar_Mauville_Movement_RichBoyLooks
	waitmovement 0
	msgbox Interstellar_Mauville_Text_StreetGoesDark, MSGBOX_DEFAULT
	closemessage
	@ Not fadedefaultbgm: after fadeoutbgm that waits for a paused song, and so does
	@ the next warp, for ever.
	playbgm MUS_MT_PYRE, FALSE
	applymovement LOCALID_CAMERA, Interstellar_Mauville_Movement_CameraBack
	waitmovement 0
	special RemoveCameraObject
	msgbox Interstellar_Mauville_Text_Laugh, MSGBOX_DEFAULT
	closemessage
	@ He comes along the main street from the left, whatever column the player
	@ stands in.
	getplayerxy VAR_0x8004, VAR_0x8005
	subvar VAR_0x8004, 9
	setobjectxyperm 8, VAR_0x8004, 9
	clearflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	addobject 8
	applymovement 8, Interstellar_Mauville_Movement_WattsonRunsIn
	applymovement LOCALID_PLAYER, Interstellar_Mauville_Movement_PlayerSeesWattson
	waitmovement 8
	msgbox Interstellar_Mauville_Text_WattsonHandsNow, MSGBOX_DEFAULT
	closemessage
	applymovement 8, Interstellar_Mauville_Movement_WattsonRunsOff
	applymovement LOCALID_PLAYER, Interstellar_Mauville_Movement_PlayerWatchesHimGo
	waitmovement 8
	removeobject 8
	setflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	releaseall
	end

Interstellar_Mauville_Movement_CameraToSigns:
	walk_up
	walk_up
	walk_left
	walk_left
	step_end

Interstellar_Mauville_Movement_CameraBack:
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	step_end

Interstellar_Mauville_Movement_RichBoyLooks:
	emote_exclamation_mark
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_up
	step_end

Interstellar_Mauville_Movement_WattsonRunsIn:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_in_place_faster_down
	step_end

Interstellar_Mauville_Movement_PlayerSeesWattson:
	walk_in_place_faster_left
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

Interstellar_Mauville_Movement_WattsonRunsOff:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Interstellar_Mauville_Movement_PlayerWatchesHimGo:
	delay_16
	walk_in_place_faster_left
	step_end

@ The first step outside with the badge.
Interstellar_Mauville_EventScript_PowerReturns::
	lockall
	setvar VAR_TEMP_C, 0
	setweather WEATHER_SUNNY
	doweather
	fadeoutbgm 1
	delay 30
	getplayerxy VAR_0x8004, VAR_0x8005
	setvar VAR_0x8006, 0
	call_if_le VAR_0x8004, 14, Interstellar_Mauville_EventScript_PanAlongStreet
	delay 30
	setvar VAR_0x8004, 2
	special Interstellar_PowerFx
	@ Not fadedefaultbgm: after fadeoutbgm that waits for a paused song, and so does
	@ the next warp, for ever.
	playbgm MUS_RUSTBORO, FALSE
	playse SE_APPLAUSE
	applymovement 2, Interstellar_Mauville_Movement_Cheer
	applymovement 3, Interstellar_Mauville_Movement_Cheer
	applymovement 4, Interstellar_Mauville_Movement_Cheer
	applymovement 5, Interstellar_Mauville_Movement_Cheer
	applymovement 10, Interstellar_Mauville_Movement_Cheer
	applymovement 14, Interstellar_Mauville_Movement_Cheer
	applymovement 15, Interstellar_Mauville_Movement_Cheer
	waitmovement 0
	msgbox Interstellar_Mauville_Text_LampsAreBack, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8006, 1, Interstellar_Mauville_EventScript_PanBack
	releaseall
	end

Interstellar_Mauville_EventScript_PanAlongStreet::
	setvar VAR_0x8006, 1
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Interstellar_Mauville_Movement_PanAlongStreet
	waitmovement 0
	return

Interstellar_Mauville_EventScript_PanBack::
	applymovement LOCALID_CAMERA, Interstellar_Mauville_Movement_PanBack
	waitmovement 0
	special RemoveCameraObject
	return

Interstellar_Mauville_Movement_PanAlongStreet:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Interstellar_Mauville_Movement_PanBack:
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_up
	walk_faster_up
	step_end

Interstellar_Mauville_Movement_Cheer:
	jump_in_place_down
	delay_8
	jump_in_place_down
	delay_4
	jump_in_place_down
	step_end

Interstellar_Mauville_Text_HumBelow:
	.string "Something under the street hums.\p"
	.string "Then it swallows.$"

Interstellar_Mauville_Text_StreetGoesDark:
	.string "“The lamps! WATTSON! ALL the lamps!”\p"
	.string "“The CENTER's still lit! Get to the\n"
	.string "CENTER!”$"

Interstellar_Mauville_Text_Laugh:
	.string "“WAHAHAHA! There goes the last\n"
	.string "street!”$"

Interstellar_Mauville_Text_WattsonHandsNow:
	.string "WATTSON: You! I know that face!\p"
	.string "One of the two from LITTLEROOT! PROF.\n"
	.string "BIRCH had you on the news, back when\l"
	.string "the news worked!\p"
	.string "I'm WATTSON. That was my city going\n"
	.string "out. I need a pair of hands, and I need\l"
	.string "them NOW.\p"
	.string "You took that for daylight? There's\n"
	.string "been none over MAUVILLE since the sky\l"
	.string "broke. Lamps, kid. All lamps. MY lamps.\p"
	.string "Now something out of the rift is\n"
	.string "drinking my generator. Gulp, gulp, gulp!\p"
	.string "And there's PEOPLE sitting round it.\n"
	.string "Odd uniforms. Warming their hands, like\l"
	.string "it's a campfire!\p"
	.string "My GYM. End of this street, left. Follow\n"
	.string "the fat cable!\p"
	.string "I'll get the lift running!$"

Interstellar_Mauville_Text_LampsAreBack:
	.string "“They're on! They're ON!”\p"
	.string "“WATTSON did it! …No. Who's that by the\n"
	.string "GYM door?”\p"
	.string "“That's the kid! That's the kid who\n"
	.string "went down!”$"

MauvilleCity_EventScript_Boy::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_EventScript_Boy_Dark
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, MauvilleCity_EventScript_Boy_Relit
	msgbox MauvilleCity_Text_NurseHurtMonBackToHealth, MSGBOX_NPC
	end

MauvilleCity_EventScript_Maniac::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_EventScript_Maniac_Dark
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, MauvilleCity_EventScript_Maniac_Relit
	msgbox MauvilleCity_Text_AllSortsOfPeopleComeThrough, MSGBOX_NPC
	end

MauvilleCity_EventScript_Woman::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_EventScript_Woman_Dark
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, MauvilleCity_EventScript_Woman_Relit
	msgbox MauvilleCity_Text_RydelVeryGenerous, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoy::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_EventScript_RichBoy_Dark
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, MauvilleCity_EventScript_RichBoy_Relit
	msgbox MauvilleCity_Text_PokemonCanJumpYouOnBike, MSGBOX_NPC
	end

MauvilleCity_EventScript_CitySign::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_EventScript_CitySign_Dark
	msgbox MauvilleCity_Text_CitySign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GymSign::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_EventScript_GymSign_Dark
	msgbox MauvilleCity_Text_GymSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_BikeShopSign::
	msgbox MauvilleCity_Text_BikeShopSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GameCornerSign::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_EventScript_GameCornerSign_Dark
	msgbox MauvilleCity_Text_GameCornerSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_SchoolKidM::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_EventScript_SchoolKidM_Dark
	lock
	faceplayer
	goto_if_set FLAG_TV_EXPLAINED, MauvilleCity_EventScript_TVExplained
	msgbox MauvilleCity_Text_ExplainTV, MSGBOX_DEFAULT
	setflag FLAG_TV_EXPLAINED
	release
	end

MauvilleCity_EventScript_TVExplained::
	msgbox MauvilleCity_Text_BeenCheckingOutTV, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallysUncle::
	lock
	faceplayer
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_UncleAskPlayerToBattleWally
	msgbox MauvilleCity_Text_UncleHesTooPeppy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_UncleAskPlayerToBattleWally::
	msgbox MauvilleCity_Text_UncleCanYouBattleWally, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_Wally::
	lockall
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_WallyRequestBattleAgain
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWantToChallengeGym, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_UncleYourePushingIt, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_WallyWeCanBeatAnyone, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_Delay48
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWillYouBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_EventScript_BattleWallyPrompt::
	call_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_BattleWally
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_DeclineWallyBattle
	closemessage
	switch VAR_FACING
	case DIR_NORTH, MauvilleCity_EventScript_WallyAndUncleExitNorth
	case DIR_EAST, MauvilleCity_EventScript_WallyAndUncleExitEast
	end

MauvilleCity_EventScript_WallyAndUncleExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth1
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerFaceUncleNorth
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerNorth
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_WallyAndUncleExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast1
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerEast
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_DefeatedWally::
	removeobject LOCALID_MAUVILLE_WALLY
	removeobject LOCALID_MAUVILLE_WALLYS_UNCLE
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLYS_UNCLE
	setflag FLAG_DEFEATED_WALLY_MAUVILLE
	setvar VAR_WALLY_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottApproachPlayerNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottApproachPlayerEast
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MauvilleCity_Text_ScottYouDidntHoldBack, MSGBOX_DEFAULT
	closemessage
	addvar VAR_SCOTT_STATE, 1
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottExitNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottExitEast
	removeobject LOCALID_MAUVILLE_SCOTT
	releaseall
	end

MauvilleCity_EventScript_ScottApproachPlayerNorth::
	addobject LOCALID_MAUVILLE_SCOTT
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottApproachPlayerEast::
	setobjectxyperm LOCALID_MAUVILLE_SCOTT, 12, 13
	addobject LOCALID_MAUVILLE_SCOTT
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerEast
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitNorth
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitEast
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitEast
	waitmovement 0
	return

MauvilleCity_EventScript_BattleWally::
	msgbox MauvilleCity_Text_WallyHereICome, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_MAUVILLE, MauvilleCity_Text_WallyDefeat
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyIllGoBackToVerdanturf, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_ThankYouNotEnoughToBattle, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_UncleNoNeedToBeDown, MSGBOX_DEFAULT
	return

MauvilleCity_EventScript_DeclineWallyBattle::
	setflag FLAG_DECLINED_WALLY_BATTLE_MAUVILLE
	msgbox MauvilleCity_Text_WallyMyUncleWontKnowImStrong, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallyRequestBattleAgain::
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_WallyPleaseBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_Movement_WallyExitNorth1:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	step_end

MauvilleCity_Movement_WallyExitEast1:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallyExitNorth2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_WallyExitEast2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth2:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast2:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitNorth:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitEast:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast1:
	delay_16
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth1:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_WallysUncleExitNorth1:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

MauvilleCity_Movement_WallysUncleExitEast1:
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_PlayerFaceUncleNorth:
	delay_16
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerNorth:
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerEast:
	walk_right
	walk_up
	step_end

MauvilleCity_Movement_WallysUncleExitNorth2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallysUncleExitEast2:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_ScottApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

MauvilleCity_Movement_ScottExitNorth:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottExitEast:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_EventScript_RegisterWallyCall::
	lockall
	pokenavcall MauvilleCity_Text_WallyPokenavCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MauvilleCity_Text_RegisteredWally, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WALLY_MATCH_CALL
	clearflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	releaseall
	end

MauvilleCity_Text_UncleHesTooPeppy:
	.string "UNCLE: It's because of POKéMON that\n"
	.string "this boy's got more pep, I suppose…\l"
	.string "But he's become a bit too peppy…$"

MauvilleCity_Text_WallyWantToChallengeGym:
	.string "WALLY: Aww, UNCLE, please?\p"
	.string "I want to challenge this GYM and see\n"
	.string "how much better I've become.\p"
	.string "Please? May I, please?$"

MauvilleCity_Text_UncleYourePushingIt:
	.string "UNCLE: Now hold on, WALLY.\p"
	.string "Since you started living with POKéMON,\n"
	.string "you have grown quite a lot stronger.\p"
	.string "But don't you think you're pushing it\n"
	.string "to suddenly challenge a GYM?$"

MauvilleCity_Text_WallyWeCanBeatAnyone:
	.string "WALLY: I'm not pushing it.\p"
	.string "If I combine forces with RALTS,\n"
	.string "we can beat anyone!$"

MauvilleCity_Text_WallyWillYouBattleMe:
	.string "WALLY: Oh! Hi, {PLAYER}!\p"
	.string "I've gotten a lot stronger since\n"
	.string "we met.\p"
	.string "{PLAYER}, I want you and my UNCLE to\n"
	.string "understand that.\p"
	.string "{PLAYER}, please, will you have\n"
	.string "a battle with me?$"

MauvilleCity_Text_WallyMyUncleWontKnowImStrong:
	.string "WALLY: Oh… If you won't battle me,\n"
	.string "{PLAYER}, my UNCLE won't know that I've\l"
	.string "become really strong.$"

MauvilleCity_Text_UncleCanYouBattleWally:
	.string "UNCLE: {PLAYER}{KUN}, was it?\n"
	.string "On WALLY's behalf, can I ask you to\l"
	.string "battle with him just this once?\p"
	.string "I don't think he's going to listen to\n"
	.string "any reason the way he is now.$"

MauvilleCity_Text_WallyPleaseBattleMe:
	.string "WALLY: {PLAYER}, please!\n"
	.string "Battle with me, please.$"

MauvilleCity_Text_WallyHereICome:
	.string "WALLY: {PLAYER}, thank you.\p"
	.string "Okay… Here I come!$"

MauvilleCity_Text_WallyDefeat:
	.string "WALLY: … … … … … … …\p"
	.string "… … … … … … … …\p"
	.string "I lost…$"

MauvilleCity_Text_WallyIllGoBackToVerdanturf:
	.string "WALLY: UNCLE…\n"
	.string "I'll go back to VERDANTURF…$"

MauvilleCity_Text_ThankYouNotEnoughToBattle:
	.string "{PLAYER}, thank you.\n"
	.string "Being a TRAINER is tough, isn't it?\p"
	.string "It's not enough just to have POKéMON\n"
	.string "and make them battle. That isn't what\l"
	.string "being a real TRAINER is about.$"

MauvilleCity_Text_UncleNoNeedToBeDown:
	.string "UNCLE: WALLY, there's no need to be so\n"
	.string "down on yourself.\p"
	.string "Why, what's keeping you from becoming\n"
	.string "stronger and stronger?\p"
	.string "Come on, let's go home.\n"
	.string "Everyone's waiting for you.$"

MauvilleCity_Text_UncleVisitUsSometime:
	.string "UNCLE: {PLAYER}{KUN}, it just dawned on me\n"
	.string "that you must be the TRAINER who kept\l"
	.string "an eye out for WALLY when he caught\l"
	.string "his POKéMON.\p"
	.string "Why don't you visit us in VERDANTURF\n"
	.string "sometime?\l"
	.string "I'm sure WALLY would enjoy it.$"


MauvilleCity_Text_WallyPokenavCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "WALLY: Oh, hello, {PLAYER}!\p"
	.string "I just wanted to tell you that\n"
	.string "my uncle bought me a POKéNAV!\p"
	.string "Now I can get in touch with you\n"
	.string "anytime, {PLAYER}!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

MauvilleCity_Text_RegisteredWally:
	.string "Registered WALLY\n"
	.string "in the POKéNAV.$"

MauvilleCity_Text_ScottYouDidntHoldBack:
	.string "SCOTT: Hehe…\n"
	.string "I was watching that match!\p"
	.string "You're friends with that boy WALLY,\n"
	.string "aren't you?\p"
	.string "But you didn't hold anything back\n"
	.string "and beat him impressively.\p"
	.string "Yeah! That's what a real POKéMON\n"
	.string "battle is all about!\p"
	.string "I idolize TRAINERS like that!\p"
	.string "… … … … … …\n"
	.string "I'll be cheering for you!$"

MauvilleCity_Text_NurseHurtMonBackToHealth:
	.string "Battles are cool and stuff…\p"
	.string "But the POKéMON CENTER runs on\n"
	.string "WATTSON's grid now.\p"
	.string "If it browns out mid-heal, they say,\n"
	.string "just wait. It comes back.$"

MauvilleCity_Text_AllSortsOfPeopleComeThrough:
	.string "Roads north, south, east and west.\n"
	.string "All sorts of people came through.\p"
	.string "Now the east and west roads end in\n"
	.string "torn air.\p"
	.string "We get all sorts falling in,\n"
	.string "instead.$"

MauvilleCity_Text_RydelVeryGenerous:
	.string "Been to RYDEL'S CYCLES?\p"
	.string "He hands a bike to anyone who fell\n"
	.string "in from somewhere.\p"
	.string "A bike works in every year, he says.$"

MauvilleCity_Text_PokemonCanJumpYouOnBike:
	.string "Even on a BIKE, wild POKéMON jump\n"
	.string "you.\p"
	.string "Some from the wrong decade. A STARLY\n"
	.string "chased me. Never seen one before.$"

MauvilleCity_Text_CitySign:
	.string "MAUVILLE CITY\n"
	.string "“The bright and shiny city of fun!”$"

MauvilleCity_Text_GymSign:
	.string "MAUVILLE CITY POKéMON GYM\n"
	.string "LEADER: WATTSON\l"
	.string "“The cheerfully electrifying man!”$"

MauvilleCity_Text_BikeShopSign:
	.string "“Ride in gravel and shake up your\n"
	.string "soul!”\l"
	.string "RYDEL'S CYCLES$"

MauvilleCity_Text_GameCornerSign:
	.string "“The play spot for all!”\n"
	.string "MAUVILLE GAME CORNER$"

MauvilleCity_Text_ExplainTV:
	.string "Do you watch TV?\p"
	.string "Since the sky broke it shows programs\n"
	.string "nobody remembers making.\p"
	.string "I saw my friend on it. He's six.\n"
	.string "On TV he was forty.\p"
	.string "He seemed happy.$"

MauvilleCity_Text_BeenCheckingOutTV:
	.string "Hi, have you been checking out TVs?$"

MauvilleCity_EventScript_Boy_Dark::
	msgbox MauvilleCity_EventScript_Boy_DarkText, MSGBOX_NPC
	end

MauvilleCity_EventScript_Boy_DarkText:
	.string "I counted eleven streets. I counted\n"
	.string "them going out, too.\p"
	.string "The CENTER has WATTSON's cable. That's\n"
	.string "one light.\p"
	.string "One is a lot, tonight.$"

MauvilleCity_EventScript_Boy_Relit::
	msgbox MauvilleCity_EventScript_Boy_RelitText, MSGBOX_NPC
	end

MauvilleCity_EventScript_Boy_RelitText:
	.string "I went round and counted. Eleven\n"
	.string "streets. All on.\p"
	.string "I'm going round again.$"

MauvilleCity_EventScript_Maniac_Dark::
	msgbox MauvilleCity_EventScript_Maniac_DarkText, MSGBOX_NPC
	end

MauvilleCity_EventScript_Maniac_DarkText:
	.string "I sold candles at the crossroads for\n"
	.string "years. Nobody bought one.\p"
	.string "I'm out of candles.$"

MauvilleCity_EventScript_Maniac_Relit::
	msgbox MauvilleCity_EventScript_Maniac_RelitText, MSGBOX_NPC
	end

MauvilleCity_EventScript_Maniac_RelitText:
	.string "ROUTE 111 runs north out of town.\n"
	.string "ROUTE 112 turns west off it, to the\l"
	.string "cable car.\p"
	.string "The cable car's moving again! You can\n"
	.string "hear it from here.$"

MauvilleCity_EventScript_Woman_Dark::
	msgbox MauvilleCity_EventScript_Woman_DarkText, MSGBOX_NPC
	end

MauvilleCity_EventScript_Woman_DarkText:
	.string "You can see the rift now. I never could,\n"
	.string "past the lamps.\p"
	.string "It's awfully pretty. I don't like that\n"
	.string "it's pretty.$"

MauvilleCity_EventScript_Woman_Relit::
	msgbox MauvilleCity_EventScript_Woman_RelitText, MSGBOX_NPC
	end

MauvilleCity_EventScript_Woman_RelitText:
	.string "The lamps came on and everyone\n"
	.string "cheered. Then everyone went quiet and\l"
	.string "just looked at them.\p"
	.string "You're the one who went down. Thank\n"
	.string "you.$"

MauvilleCity_EventScript_RichBoy_Dark::
	msgbox MauvilleCity_EventScript_RichBoy_DarkText, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoy_DarkText:
	.string "That was the last street. My house is\n"
	.string "on the last street.\p"
	.string "My MINUN won't come out from under the\n"
	.string "bed.$"

MauvilleCity_EventScript_RichBoy_Relit::
	msgbox MauvilleCity_EventScript_RichBoy_RelitText, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoy_RelitText:
	.string "My house is on again! The fridge is\n"
	.string "humming!\p"
	.string "It's a good hum. Not the other one.$"

MauvilleCity_EventScript_SchoolKidM_Dark::
	msgbox MauvilleCity_EventScript_SchoolKidM_DarkText, MSGBOX_NPC
	end

MauvilleCity_EventScript_SchoolKidM_DarkText:
	.string "It went off in the middle of a program.\p"
	.string "It was still talking after the picture\n"
	.string "went. For a while.$"

MauvilleCity_EventScript_CitySign_Dark::
	msgbox MauvilleCity_EventScript_CitySign_DarkText, MSGBOX_SIGN
	end

MauvilleCity_EventScript_CitySign_DarkText:
	.string "“The bright and shiny city of fun!”\p"
	.string "It is hard to read in the dark.$"

MauvilleCity_EventScript_GymSign_Dark::
	msgbox MauvilleCity_EventScript_GymSign_DarkText, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GymSign_DarkText:
	.string "MAUVILLE CITY POKéMON GYM\n"
	.string "LEADER: WATTSON\p"
	.string "A note is taped over the rest: “COME\n"
	.string "IN. BRING ARMS.”$"

MauvilleCity_EventScript_GameCornerSign_Dark::
	msgbox MauvilleCity_EventScript_GameCornerSign_DarkText, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GameCornerSign_DarkText:
	.string "“The play spot for all!”\n"
	.string "MAUVILLE GAME CORNER\p"
	.string "The letters are dark. Someone has hung\n"
	.string "a lantern on the G.$"
