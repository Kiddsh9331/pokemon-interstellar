Route111_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Route111_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, Route111_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, Route111_OnResume
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, Route111_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route111_OnFrame
	.byte 0

Route111_OnLoad:
	call_if_unset FLAG_REGI_DOORS_OPENED, Route111_EventScript_CloseDesertRuins
	call_if_eq VAR_MIRAGE_TOWER_STATE, 1, Route111_EventScript_ShowTemporaryMirageTower
	end

Route111_EventScript_CloseDesertRuins::
	setmetatile 29, 86, METATILE_General_RockWall_RockBase, TRUE
	setmetatile 29, 87, METATILE_General_RockWall_SandBase, TRUE
	return

@ Show Mirage Tower just prior to disintegration. Mirage Tower is otherwise handled by the map layout
Route111_EventScript_ShowTemporaryMirageTower::
	setmetatile 18, 53, METATILE_Mauville_MirageTower_Tile0, FALSE
	setmetatile 19, 53, METATILE_Mauville_MirageTower_Tile1, FALSE
	setmetatile 20, 53, METATILE_Mauville_MirageTower_Tile2, FALSE
	setmetatile 18, 54, METATILE_Mauville_MirageTower_Tile3, FALSE
	setmetatile 19, 54, METATILE_Mauville_MirageTower_Tile4, FALSE
	setmetatile 20, 54, METATILE_Mauville_MirageTower_Tile5, FALSE
	setmetatile 18, 55, METATILE_Mauville_MirageTower_Tile6, FALSE
	setmetatile 19, 55, METATILE_Mauville_MirageTower_Tile7, FALSE
	setmetatile 20, 55, METATILE_Mauville_MirageTower_Tile8, FALSE
	setmetatile 18, 56, METATILE_Mauville_MirageTower_Tile9, FALSE
	setmetatile 19, 56, METATILE_Mauville_MirageTower_TileA, FALSE
	setmetatile 20, 56, METATILE_Mauville_MirageTower_TileB, FALSE
	setmetatile 18, 57, METATILE_Mauville_MirageTower_TileC, FALSE
	setmetatile 19, 57, METATILE_Mauville_MirageTower_TileD, FALSE
	setmetatile 20, 57, METATILE_Mauville_MirageTower_TileE, FALSE
	setmetatile 18, 58, METATILE_Mauville_MirageTower_TileF, FALSE
	setmetatile 19, 58, METATILE_Mauville_MirageTower_Tile10, FALSE
	setmetatile 20, 58, METATILE_Mauville_MirageTower_Tile11, FALSE
	return

Route111_OnTransition:
	setvar VAR_TRAINER_HILL_IS_ACTIVE, 0
	special SetMirageTowerVisibility
	call_if_unset FLAG_MIRAGE_TOWER_VISIBLE, Route111_EventScript_SetLayoutNoMirageTower
	call_if_eq VAR_MIRAGE_TOWER_STATE, 1, Route111_EventScript_SetFallingPlayerGfx
	call_if_eq VAR_MIRAGE_TOWER_STATE, 2, Route111_EventScript_SetMirageTowerGone
	call Route111_EventScript_CheckSetSandstorm
	call Interstellar_Route111_EventScript_SyncRoad
	call_if_set FLAG_INTERSTELLAR_ROAD_TV_DONE, Interstellar_Route111_EventScript_CrewOffTheRoad
	end

@ Interstellar: the vanilla WINSTRATE run and the GABBY & TY battles do not play
@ here. Their trainer numbers belong to KANTO trainers in this build. Also run
@ on resume, because Continue skips the transition script.
Route111_OnResume:
	call Interstellar_Route111_EventScript_SyncRoad
	end

Interstellar_Route111_EventScript_SyncRoad::
	setflag FLAG_HIDE_ROUTE_111_VICTORIA_WINSTRATE
	setflag FLAG_HIDE_ROUTE_111_VIVI_WINSTRATE
	setflag FLAG_HIDE_ROUTE_111_VICKY_WINSTRATE
	clearflag FLAG_HIDE_ROUTE_111_GABBY_AND_TY_1
	setflag FLAG_HIDE_ROUTE_111_GABBY_AND_TY_2
	setflag FLAG_HIDE_ROUTE_111_GABBY_AND_TY_3
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	return

Interstellar_Route111_EventScript_CrewOffTheRoad::
	setobjectxyperm LOCALID_ROUTE111_GABBY_1, 9, 85
	setobjectxyperm LOCALID_ROUTE111_TY_1, 9, 84
	setobjectmovementtype LOCALID_ROUTE111_GABBY_1, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_ROUTE111_TY_1, MOVEMENT_TYPE_FACE_LEFT
	return

Route111_EventScript_SetFallingPlayerGfx::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Route111_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, FEMALE, Route111_EventScript_SetFallingPlayerGfxFemale
	return

Route111_EventScript_SetFallingPlayerGfxMale::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

Route111_EventScript_SetFallingPlayerGfxFemale::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

Route111_EventScript_CheckSetSandstorm::
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_lt VAR_TEMP_1, 34, Route111_EventScript_EndCheckSetSandstorm
	goto_if_gt VAR_TEMP_1, 107, Route111_EventScript_EndCheckSetSandstorm
	goto_if_gt VAR_TEMP_1, 72, Route111_EventScript_SetSandstorm
	goto_if_gt VAR_TEMP_0, 2000, Route111_EventScript_EndCheckSetSandstorm
	goto_if_lt VAR_TEMP_0, 8, Route111_EventScript_EndCheckSetSandstorm
Route111_EventScript_SetSandstorm::
	setweather WEATHER_RAIN
Route111_EventScript_EndCheckSetSandstorm::
	return

Route111_EventScript_SetWinstratesNotDefeated::
	clearflag FLAG_HIDE_ROUTE_111_VICTOR_WINSTRATE
	setflag FLAG_HIDE_ROUTE_111_VICTORIA_WINSTRATE
	setflag FLAG_HIDE_ROUTE_111_VIVI_WINSTRATE
	setflag FLAG_HIDE_ROUTE_111_VICKY_WINSTRATE
	cleartrainerflag TRAINER_VICTOR
	cleartrainerflag TRAINER_VICTORIA
	cleartrainerflag TRAINER_VIVI
	end

Route111_EventScript_SetLayoutNoMirageTower::
	setmaplayoutindex LAYOUT_ROUTE111_NO_MIRAGE_TOWER
	return

Route111_EventScript_SetMirageTowerGone::
	setvar VAR_MIRAGE_TOWER_STATE, 3
	return

Route111_OnWarp:
	map_script_2 VAR_MIRAGE_TOWER_STATE, 1, Route111_EventScript_HidePlayerForMirageTower
	.2byte 0

Route111_EventScript_HidePlayerForMirageTower::
	hideobjectat LOCALID_PLAYER, MAP_LITTLEROOT_TOWN
	end

Route111_OnFrame:
	map_script_2 VAR_MIRAGE_TOWER_STATE, 1, Route111_EventScript_MirageTowerDisappear
	.2byte 0

Route111_EventScript_MirageTowerDisappear::
	lockall
	special StartMirageTowerShake
	delay 24
	playse SE_FALL
	addobject LOCALID_ROUTE111_PLAYER_FALLING
	special StartPlayerDescendMirageTower
	showobjectat LOCALID_PLAYER, MAP_LITTLEROOT_TOWN
	removeobject LOCALID_ROUTE111_PLAYER_FALLING
	delay 16
	turnobject LOCALID_PLAYER, DIR_NORTH
	delay 16
	special StartMirageTowerDisintegration
	special StartMirageTowerFossilFallAndSink
	setvar VAR_MIRAGE_TOWER_STATE, 2
	clearflag FLAG_HIDE_DESERT_UNDERPASS_FOSSIL
	goto_if_set FLAG_CHOSE_CLAW_FOSSIL, Route111_EventScript_RootFossilDisappeared
	msgbox Route111_Text_ClawFossilDisappeared, MSGBOX_DEFAULT
	releaseall
	end

Route111_EventScript_RootFossilDisappeared::
	msgbox Route111_Text_RootFossilDisappeared, MSGBOX_DEFAULT
	releaseall
	end

@ Unused
Route111_Movement_PlayerFall::
	lock_anim
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Route111_EventScript_Girl::
	lock
	faceplayer
	dotimebasedevents
	goto_if_set FLAG_DAILY_ROUTE_111_RECEIVED_BERRY, Route111_EventScript_ReceivedBerry
	msgbox Route111_Text_WateredPlantsEveryDayTakeBerry, MSGBOX_DEFAULT
	giveitem ITEM_RAZZ_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_ROUTE_111_RECEIVED_BERRY
	special GetPlayerBigGuyGirlString
	msgbox Route111_Text_GoingToTryToMakeDifferentColorBerries, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_ReceivedBerry::
	msgbox Route111_Text_WhatColorBerriesToLookForToday, MSGBOX_DEFAULT
	release
	end

@ Unused
Route111_EventScript_ViciousSandstormTriggerUp::
	lockall
	setvar VAR_0x8004, 0
	goto Route111_EventScript_ViciousSandstormTrigger
	end

Route111_EventScript_ViciousSandstormTriggerDown::
	lockall
	setvar VAR_0x8004, 1
	goto Route111_EventScript_ViciousSandstormTrigger
	end

Route111_EventScript_ViciousSandstormTriggerLeft::
	lockall
	setvar VAR_0x8004, 2
	goto Route111_EventScript_ViciousSandstormTrigger
	end

@ Unused
Route111_EventScript_ViciousSandstormTriggerRight::
	lockall
	setvar VAR_0x8004, 3
	goto Route111_EventScript_ViciousSandstormTrigger
	end

Route111_EventScript_ViciousSandstormTrigger::
	checkitem ITEM_GO_GOGGLES
	goto_if_eq VAR_RESULT, FALSE, Route111_EventScript_PreventRouteAccess
	setvar VAR_TEMP_3, 1
	releaseall
	end

Route111_EventScript_PreventRouteAccess::
	msgbox Route111_Text_BrineInYourEyes, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8004, 0, Route111_EventScript_PushUpFromRoute
	call_if_eq VAR_0x8004, 1, Route111_EventScript_PushDownFromRoute
	call_if_eq VAR_0x8004, 2, Route111_EventScript_PushLeftFromRoute
	call_if_eq VAR_0x8004, 3, Route111_EventScript_PushRightFromRoute
	releaseall
	end

Route111_EventScript_PushUpFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushUpFromRoute
	waitmovement 0
	return

Route111_EventScript_PushDownFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushDownFromRoute
	waitmovement 0
	return

Route111_EventScript_PushLeftFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushLeftFromRoute
	waitmovement 0
	return

Route111_EventScript_PushRightFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushRightFromRoute
	waitmovement 0
	return

Route111_Movement_PushUpFromRoute:
	walk_up
	step_end

Route111_Movement_PushDownFromRoute:
	walk_down
	step_end

Route111_Movement_PushLeftFromRoute:
	walk_left
	step_end

Route111_Movement_PushRightFromRoute:
	walk_right
	step_end

Route111_EventScript_SunTrigger::
	setweather WEATHER_SUNNY
	fadenewbgm MUS_ROUTE110
	doweather
	setvar VAR_TEMP_3, 0
	end

Route111_EventScript_SandstormTrigger::
	setweather WEATHER_RAIN
	fadenewbgm MUS_DESERT
	doweather
	end

Route111_EventScript_Victor::
	lock
	faceplayer
	setflag FLAG_LANDMARK_WINSTRATE_FAMILY
	msgbox Route111_Text_BattleOurFamily, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route111_EventScript_BattleWinstrates
	msgbox Route111_Text_IsThatSo, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_BattleWinstrates::
	msgbox Route111_Text_VictorIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VICTOR, Route111_Text_VictorDefeat
	applymovement LOCALID_ROUTE111_VICTOR, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	msgbox Route111_Text_VictorPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VICTOR, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VICTOR
	call Route111_EventScript_CloseWinstrateDoor
	applymovement LOCALID_PLAYER, Route111_Movement_WaitForNextWinstrate
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	addobject LOCALID_ROUTE111_VICTORIA
	applymovement LOCALID_ROUTE111_VICTORIA, Route111_Movement_WinstrateExitHouse
	waitmovement 0
	call Route111_EventScript_CloseWinstrateDoor
	msgbox Route111_Text_VictoriaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VICTORIA, Route111_Text_VictoriaDefeat
	applymovement LOCALID_ROUTE111_VICTORIA, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	msgbox Route111_Text_VictoriaPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VICTORIA, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VICTORIA
	call Route111_EventScript_CloseWinstrateDoor
	applymovement LOCALID_PLAYER, Route111_Movement_WaitForNextWinstrate
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	addobject LOCALID_ROUTE111_VIVI
	applymovement LOCALID_ROUTE111_VIVI, Route111_Movement_WinstrateExitHouse
	waitmovement 0
	call Route111_EventScript_CloseWinstrateDoor
	msgbox Route111_Text_ViviIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VIVI, Route111_Text_ViviDefeat
	applymovement LOCALID_ROUTE111_VIVI, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	msgbox Route111_Text_ViviPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VIVI, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VIVI
	call Route111_EventScript_CloseWinstrateDoor
	applymovement LOCALID_PLAYER, Route111_Movement_WaitForNextWinstrate
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	addobject LOCALID_ROUTE111_VICKY
	applymovement LOCALID_ROUTE111_VICKY, Route111_Movement_WinstrateExitHouse
	waitmovement 0
	call Route111_EventScript_CloseWinstrateDoor
	msgbox Route111_Text_VickyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VICKY, Route111_Text_VickyDefeat
	msgbox Route111_Text_VickyPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VICKY, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	applymovement LOCALID_ROUTE111_VICKY, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VICKY
	call Route111_EventScript_CloseWinstrateDoor
	release
	end

Route111_EventScript_OpenWinstrateDoor::
	opendoor 13, 113
	waitdooranim
	return

Route111_EventScript_CloseWinstrateDoor::
	closedoor 13, 113
	waitdooranim
	return

Route111_Movement_WinstrateEnterHouse:
	walk_in_place_faster_up
	walk_up
	step_end

Route111_Movement_WinstrateExitHouse:
	walk_down
	step_end

Route111_Movement_WaitForNextWinstrate:
	delay_16
	delay_16
	delay_16
	step_end

Route111_EventScript_RouteSignMauville::
	msgbox Route111_Text_RouteSignMauville, MSGBOX_SIGN
	end

Route111_EventScript_WinstrateHouseSign::
	msgbox Route111_Text_WinstrateHouseSign, MSGBOX_SIGN
	end

Route111_EventScript_RouteSign112::
	msgbox Route111_Text_RouteSign112, MSGBOX_SIGN
	end

Route111_EventScript_RouteSign113::
	msgbox Route111_Text_RouteSign113, MSGBOX_SIGN
	end

Route111_EventScript_OldLadysRestStopSign::
	msgbox Route111_Text_OldLadysRestStopSign, MSGBOX_SIGN
	end

Route111_EventScript_TrainerTipsSpAtkSpDef::
	msgbox Route111_Text_TrainerTipsSpAtkSpDef, MSGBOX_SIGN
	end

Route111_EventScript_Man1::
	msgbox Route111_Text_ToughToKeepWinningUpTheRanks, MSGBOX_NPC
	end

Route111_EventScript_Man2::
	msgbox Route111_Text_WinstrateFamilyDestroyedMe, MSGBOX_NPC
	end

Route111_EventScript_Hiker::
	lock
	faceplayer
	goto_if_eq VAR_MIRAGE_TOWER_STATE, 3, Route111_EventScript_HikerMirageTowerGone
	goto_if_eq VAR_MIRAGE_TOWER_STATE, 2, Route111_EventScript_HikerMirageTowerDisintegrated
	goto_if_set FLAG_MIRAGE_TOWER_VISIBLE, Route111_EventScript_HikerMirageTowerVisible
	msgbox Route111_Text_ShouldBeMirageTowerAroundHere, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_HikerMirageTowerGone::
	msgbox Route111_Text_MirageTowerHasntBeenSeenSince, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_HikerMirageTowerDisintegrated::
	msgbox Route111_Text_ThatWasShockingSandRainedDown, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_HikerMirageTowerVisible::
	msgbox Route111_Text_MirageTowerClearlyVisible, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_RockSmashTipFatMan::
	lockall
	applymovement LOCALID_ROUTE111_ROCK_SMASH_MAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Route111_Text_MauvilleUncleToldMeToTakeRockSmash, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_ROCK_SMASH_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

Route111_EventScript_Drew::
	trainerbattle_single TRAINER_DREW, Route111_Text_DrewIntro, Route111_Text_DrewDefeat
	msgbox Route111_Text_DrewPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Heidi::
	trainerbattle_single TRAINER_HEIDI, Route111_Text_HeidiIntro, Route111_Text_HeidiDefeat
	msgbox Route111_Text_HeidiPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Beau::
	trainerbattle_single TRAINER_BEAU, Route111_Text_BeauIntro, Route111_Text_BeauDefeat
	msgbox Route111_Text_BeauPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Becky::
	trainerbattle_single TRAINER_BECKY, Route111_Text_BeckyIntro, Route111_Text_BeckyDefeat
	msgbox Route111_Text_BeckyPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Dusty::
	trainerbattle_single TRAINER_DUSTY_1, Route111_Text_DustyIntro, Route111_Text_DustyDefeat, Route111_EventScript_RegisterDusty
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route111_EventScript_RematchDusty
	msgbox Route111_Text_DustyPostBattle, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_RegisterDusty::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route111_Text_DustyRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_DUSTY_1
	release
	end

Route111_EventScript_RematchDusty::
	trainerbattle_rematch TRAINER_DUSTY_1, Route111_Text_DustyRematchIntro, Route111_Text_DustyRematchDefeat
	msgbox Route111_Text_DustyPostRematch, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Travis::
	trainerbattle_single TRAINER_TRAVIS, Route111_Text_TravisIntro, Route111_Text_TravisDefeat
	msgbox Route111_Text_TravisPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Irene::
	trainerbattle_single TRAINER_IRENE, Route111_Text_IreneIntro, Route111_Text_IreneDefeat
	msgbox Route111_Text_IrenePostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Daisuke::
	trainerbattle_single TRAINER_DAISUKE, Route111_Text_DaisukeIntro, Route111_Text_DaisukeDefeat
	msgbox Route111_Text_DaisukePostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Wilton::
	trainerbattle_single TRAINER_WILTON_1, Route111_Text_WiltonIntro, Route111_Text_WiltonDefeat, Route111_EventScript_RegisterWilton
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route111_EventScript_RematchWilton
	msgbox Route111_Text_WiltonPostBattle, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_RegisterWilton::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route111_Text_WiltonRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_WILTON_1
	release
	end

Route111_EventScript_RematchWilton::
	trainerbattle_rematch TRAINER_WILTON_1, Route111_Text_WiltonRematchIntro, Route111_Text_WiltonRematchDefeat
	msgbox Route111_Text_WiltonPostRematch, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Brooke::
	trainerbattle_single TRAINER_BROOKE_1, Route111_Text_BrookeIntro, Route111_Text_BrookeDefeat, Route111_EventScript_RegisterBrooke
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route111_EventScript_RematchBrooke
	msgbox Route111_Text_BrookePostBattle, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_RegisterBrooke::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route111_Text_BrookeRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_BROOKE_1
	release
	end

Route111_EventScript_RematchBrooke::
	trainerbattle_rematch TRAINER_BROOKE_1, Route111_Text_BrookeRematchIntro, Route111_Text_BrookeRematchDefeat
	msgbox Route111_Text_BrookePostRematch, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Hayden::
	trainerbattle_single TRAINER_HAYDEN, Route111_Text_HaydenIntro, Route111_Text_HaydenDefeat
	msgbox Route111_Text_HaydenPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Bianca::
	trainerbattle_single TRAINER_BIANCA, Route111_Text_BiancaIntro, Route111_Text_BiancaDefeat
	msgbox Route111_Text_BiancaPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Tyron::
	trainerbattle_single TRAINER_TYRON, Route111_Text_TyronIntro, Route111_Text_TyronDefeat
	msgbox Route111_Text_TyronPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Celina::
	trainerbattle_single TRAINER_CELINA, Route111_Text_CelinaIntro, Route111_Text_CelinaDefeat
	msgbox Route111_Text_CelinaPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Celia::
	trainerbattle_single TRAINER_CELIA, Route111_Text_CeliaIntro, Route111_Text_CeliaDefeat
	msgbox Route111_Text_CeliaPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Bryan::
	trainerbattle_single TRAINER_BRYAN, Route111_Text_BryanIntro, Route111_Text_BryanDefeat
	msgbox Route111_Text_BryanPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Branden::
	trainerbattle_single TRAINER_BRANDEN, Route111_Text_BrandenIntro, Route111_Text_BrandenDefeat
	msgbox Route111_Text_BrandenPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_TrainerHillSign::
	msgbox Route111_Text_TrainerHillSign, MSGBOX_SIGN
	end

Route111_Text_BattleOurFamily:
	.string "Hello! I take it you're a traveler.\p"
	.string "How's this? What do you say to taking\n"
	.string "on our family of four in a series of\l"
	.string "POKéMON battles?$"

Route111_Text_IsThatSo:
	.string "Is that so?\n"
	.string "Drop in, if you change your mind!$"

Route111_Text_VictorIntro:
	.string "That's the spirit! I like you!$"

Route111_Text_VictorDefeat:
	.string "Aiyah!\n"
	.string "You're a lot tougher than I expected!$"

Route111_Text_VictorPostBattle:
	.string "Hey, all!\n"
	.string "I've found a pretty strong TRAINER!$"

Route111_Text_VictoriaIntro:
	.string "Oh, my goodness! Aren't you young?\p"
	.string "You must be quite the TRAINER to beat\n"
	.string "my husband, though.\p"
	.string "It's my turn to battle now!$"

Route111_Text_VictoriaDefeat:
	.string "Oh, gosh!\n"
	.string "I can't get over how strong you are!$"

Route111_Text_VictoriaPostBattle:
	.string "There's a strong TRAINER here!\n"
	.string "This one's really strong!$"

Route111_Text_ViviIntro:
	.string "You're stronger than Mommy? Wow!\p"
	.string "But I'm strong, too!\n"
	.string "Really! Honestly!$"

Route111_Text_ViviDefeat:
	.string "Huh? Did I just lose?$"

Route111_Text_ViviPostBattle:
	.string "This stinks…\p"
	.string "…Snivel… Grandma!$"

Route111_Text_VickyIntro:
	.string "How dare you make my granddaughter\n"
	.string "cry!\p"
	.string "For that, I'm going to smack you!\n"
	.string "Prepare to lose!$"

Route111_Text_VickyDefeat:
	.string "Kwah! You are strong…\n"
	.string "My granddaughter was right…$"

Route111_Text_VickyPostBattle:
	.string "If you're not in any hurry,\n"
	.string "visit with us awhile.$"

Route111_Text_ToughToKeepWinningUpTheRanks:
	.string "Keep raising your POKéMON.\p"
	.string "The marsh out here breeds them\n"
	.string "strange and strong.\p"
	.string "A LEAGUE is coming, they say. One for\n"
	.string "everybody, from every year.$"

Route111_Text_WinstrateFamilyDestroyedMe:
	.string "I challenged the WINSTRATE family.\p"
	.string "Four matches in the rain. They\n"
	.string "destroyed me.\p"
	.string "The sky breaks and that family just\n"
	.string "keeps training. Unreal.$"

Route111_Text_RouteSignMauville:
	.string "ROUTE 111\n"
	.string "{DOWN_ARROW} MAUVILLE CITY$"

Route111_Text_WinstrateHouseSign:
	.string "THE WINSTRATES' HOUSE\p"
	.string "“Four hearts that beat as one!”\p"
	.string "The four has been scratched out,\n"
	.string "and painted back in. Twice.$"

Route111_Text_RouteSign112:
	.string "ROUTE 111\n"
	.string "{LEFT_ARROW} ROUTE 112, MT. CHIMNEY$"

Route111_Text_RouteSign113:
	.string "ROUTE 111\n"
	.string "{LEFT_ARROW} ROUTE 113$"

Route111_Text_OldLadysRestStopSign:
	.string "OLD LADY'S REST STOP\n"
	.string "“Come in and rest your tired bones.”$"

Route111_Text_TrainerTipsSpAtkSpDef:
	.string "TRAINER TIPS\p"
	.string "If the road is longer than it was\n"
	.string "yesterday, it isn't you.\p"
	.string "Do not count the milestones.$"

Route111_Text_ShouldBeMirageTowerAroundHere:
	.string "There was a tower of sand out here.\n"
	.string "You could see it, some days.\p"
	.string "Then the desert turned to marsh and\n"
	.string "the tower was gone for good.\p"
	.string "Maybe it was only ever a day that\n"
	.string "hadn't happened.$"

Route111_Text_MirageTowerClearlyVisible:
	.string "There! The tower of sand!\p"
	.string "It's back, and it isn't even wet.\p"
	.string "Some days it's here. Some days it\n"
	.string "was never here. I bring lunch\l"
	.string "either way.$"

Route111_Text_ThatWasShockingSandRainedDown:
	.string "Whoa…\n"
	.string "That was shocking.\p"
	.string "Sand rained down in chunks all of\n"
	.string "a sudden.\p"
	.string "What was it like inside?\n"
	.string "Were there sandy ghosts and such?$"

Route111_Text_MirageTowerHasntBeenSeenSince:
	.string "Since I spoke to you, the tower of sand\n"
	.string "hasn't been seen.\p"
	.string "Perhaps it really was\n"
	.string "the MIRAGE TOWER…$"

Route111_Text_ClawFossilDisappeared:
	.string "The CLAW FOSSIL disappeared into\n"
	.string "the sand…$"

Route111_Text_RootFossilDisappeared:
	.string "The ROOT FOSSIL disappeared into\n"
	.string "the sand…$"

Route111_Text_MauvilleUncleToldMeToTakeRockSmash:
	.string "My uncle in MAUVILLE told me to\n"
	.string "bring ROCK SMASH up here.\p"
	.string "He didn't tell me the boulders\n"
	.string "would have barnacles on them.\p"
	.string "He lives across from the bike shop,\n"
	.string "if you want one too. ROCK SMASH.\l"
	.string "Not a barnacle.$"

Route111_Text_TrainerHillSign:
	.string "{RIGHT_ARROW} TRAINER HILL\p"
	.string "“CLOSED. The third floor now comes\n"
	.string "before the second. Sorry!”$"

Route111_Text_BrineInYourEyes:
	.string "Salt rain, straight in the eyes.\n"
	.string "You can't see a step ahead.\p"
	.string "GOGGLES would help out here.$"

@ ---------------------------------------------------------------------------
@ Interstellar: the road up. Everybody out here has lost something small to the
@ sky, and gets on with it.
@ ---------------------------------------------------------------------------

@ The WINSTRATES are four. Five came down for breakfast.
Interstellar_Route111_EventScript_Victor::
	trainerbattle_single TRAINER_INTERSTELLAR_ROAD_A, Interstellar_Route111_Text_VictorIntro, Interstellar_Route111_Text_VictorDefeat
	msgbox Interstellar_Route111_Text_VictorPost, MSGBOX_AUTOCLOSE
	end

Interstellar_Route111_EventScript_Vera::
	lock
	faceplayer
	goto_if_set FLAG_INTERSTELLAR_ROAD_VERA_GIFT, Interstellar_Route111_EventScript_VeraAfter
	goto_if_defeated TRAINER_INTERSTELLAR_ROAD_A, Interstellar_Route111_EventScript_VeraGift
	msgbox Interstellar_Route111_Text_Vera, MSGBOX_DEFAULT
	release
	end

Interstellar_Route111_EventScript_VeraGift::
	msgbox Interstellar_Route111_Text_VeraGift, MSGBOX_DEFAULT
	giveitem ITEM_MACHO_BRACE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_INTERSTELLAR_ROAD_VERA_GIFT
	msgbox Interstellar_Route111_Text_VeraAfter, MSGBOX_DEFAULT
	release
	end

Interstellar_Route111_EventScript_VeraAfter::
	msgbox Interstellar_Route111_Text_VeraAfter, MSGBOX_DEFAULT
	release
	end

Interstellar_Route111_EventScript_WinstrateDoor::
	msgbox Interstellar_Route111_Text_WinstrateDoor, MSGBOX_SIGN
	end

Interstellar_Route111_EventScript_TrainerHillDoor::
	msgbox Interstellar_Route111_Text_TrainerHillDoor, MSGBOX_SIGN
	end

@ The marsh has a tide now. It brings things.
Interstellar_Route111_EventScript_Fisherman::
	lock
	faceplayer
	msgbox Interstellar_Route111_Text_FishermanFound, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_INTERSTELLAR_R111_FISHERMAN, DIR_EAST
	delay 30
	msgbox Interstellar_Route111_Text_FishermanDate, MSGBOX_DEFAULT
	release
	end

Interstellar_Route111_EventScript_WashedUpSign::
	msgbox Interstellar_Route111_Text_WashedUpSign, MSGBOX_SIGN
	end

Interstellar_Route111_EventScript_RuinManiac::
	trainerbattle_single TRAINER_INTERSTELLAR_ROAD_B, Interstellar_Route111_Text_RuinManiacIntro, Interstellar_Route111_Text_RuinManiacDefeat
	msgbox Interstellar_Route111_Text_RuinManiacPost, MSGBOX_AUTOCLOSE
	end

Interstellar_Route111_EventScript_Swimmer::
	trainerbattle_single TRAINER_INTERSTELLAR_ROAD_C, Interstellar_Route111_Text_SwimmerIntro, Interstellar_Route111_Text_SwimmerDefeat
	msgbox Interstellar_Route111_Text_SwimmerPost, MSGBOX_AUTOCLOSE
	end

Interstellar_Route111_EventScript_Runner::
	trainerbattle_single TRAINER_INTERSTELLAR_ROAD_E, Interstellar_Route111_Text_RunnerIntro, Interstellar_Route111_Text_RunnerDefeat
	msgbox Interstellar_Route111_Text_RunnerPost, MSGBOX_AUTOCLOSE
	end

@ GABBY and TY film a tear, and the other side films back.
Interstellar_Route111_EventScript_FilmTrigger::
	lockall
	setvar VAR_TEMP_4, 1
	goto_if_set FLAG_INTERSTELLAR_ROAD_TV_DONE, Interstellar_Route111_EventScript_NothingToSee
	setflag FLAG_INTERSTELLAR_ROAD_TV_DONE
	playse SE_PIN
	applymovement LOCALID_ROUTE111_GABBY_1, Interstellar_Route111_Movement_GabbyShush
	waitmovement 0
	msgbox Interstellar_Route111_Text_GabbyShush, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_GABBY_1, Common_Movement_WalkInPlaceFasterLeft
	@ One step up, so the whole tear fits in the picture.
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 5, Interstellar_Route111_EventScript_CloserFromTheEdge
	call_if_ne VAR_0x8004, 5, Interstellar_Route111_EventScript_Closer
	waitmovement 0
	delay 20
	call Interstellar_Route111_EventScript_Rumble
	playse SE_THUNDER
	fadescreenswapbuffers FADE_TO_WHITE
	clearflag FLAG_TEMP_14
	addobject LOCALID_INTERSTELLAR_R111_TV_TEAR
	fadescreenswapbuffers FADE_FROM_WHITE
	delay 20
	msgbox Interstellar_Route111_Text_GabbyLive, MSGBOX_DEFAULT
	closemessage
	delay 20
	clearflag FLAG_HIDE_ROUTE_111_GABBY_AND_TY_2
	addobject LOCALID_ROUTE111_GABBY_2
	addobject LOCALID_ROUTE111_TY_2
	playse SE_M_TELEPORT
	applymovement LOCALID_ROUTE111_GABBY_2, Interstellar_Route111_Movement_Flicker
	applymovement LOCALID_ROUTE111_TY_2, Interstellar_Route111_Movement_Flicker
	waitmovement 0
	delay 20
	playse SE_PIN
	applymovement LOCALID_ROUTE111_GABBY_1, Common_Movement_ExclamationMark
	applymovement LOCALID_ROUTE111_TY_1, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Interstellar_Route111_Text_WhoIsFilming, MSGBOX_DEFAULT
	closemessage
	@ Both GABBYs do the same thing at the same time.
	applymovement LOCALID_ROUTE111_GABBY_1, Interstellar_Route111_Movement_GabbyWaves
	applymovement LOCALID_ROUTE111_GABBY_2, Interstellar_Route111_Movement_OtherGabbyWaves
	waitmovement 0
	msgbox Interstellar_Route111_Text_SameSentence, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_GABBY_2, Interstellar_Route111_Movement_Fade
	applymovement LOCALID_ROUTE111_TY_2, Interstellar_Route111_Movement_Fade
	waitmovement 0
	removeobject LOCALID_ROUTE111_GABBY_2
	removeobject LOCALID_ROUTE111_TY_2
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_INTERSTELLAR_R111_TV_TEAR
	fadescreenswapbuffers FADE_FROM_WHITE
	delay 40
	applymovement LOCALID_ROUTE111_GABBY_1, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_ROUTE111_TY_1, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Interstellar_Route111_Text_DidWeGetThat, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_GABBY_1, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Interstellar_Route111_Text_BothShots, MSGBOX_DEFAULT
	closemessage
	@ ...and out of the road.
	applymovement LOCALID_ROUTE111_TY_1, Interstellar_Route111_Movement_OffTheRoad
	applymovement LOCALID_ROUTE111_GABBY_1, Interstellar_Route111_Movement_OffTheRoad
	waitmovement 0
	setobjectxyperm LOCALID_ROUTE111_GABBY_1, 9, 85
	setobjectxyperm LOCALID_ROUTE111_TY_1, 9, 84
	releaseall
	end

Interstellar_Route111_EventScript_CloserFromTheEdge::
	applymovement LOCALID_PLAYER, Interstellar_Route111_Movement_CloserFromTheEdge
	return

Interstellar_Route111_EventScript_Closer::
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	return

Interstellar_Route111_EventScript_NothingToSee::
	releaseall
	end

Interstellar_Route111_EventScript_Gabby::
	msgbox Interstellar_Route111_Text_Gabby, MSGBOX_NPC
	end

Interstellar_Route111_EventScript_Ty::
	msgbox Interstellar_Route111_Text_Ty, MSGBOX_NPC
	end

@ The warm-blooded half of MT. CHIMNEY moves out.
Interstellar_Route111_EventScript_CaravanTrigger::
	lockall
	setvar VAR_TEMP_5, 1
	goto_if_set FLAG_INTERSTELLAR_ROAD_CARAVAN_DONE, Interstellar_Route111_EventScript_NothingToSee
	setflag FLAG_INTERSTELLAR_ROAD_CARAVAN_DONE
	hidefollower
	msgbox Interstellar_Route111_Text_RangerMakeRoom, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 11, Interstellar_Route111_EventScript_StepAside
	call_if_eq VAR_0x8004, 12, Interstellar_Route111_EventScript_LookLeft
	call_if_lt VAR_0x8004, 11, Interstellar_Route111_EventScript_LookRight
	@ Only now: they wait above the edge of the picture, and a step of the
	@ camera would take the last two away again.
	clearflag FLAG_TEMP_15
	addobject LOCALID_INTERSTELLAR_R111_RANGER
	addobject LOCALID_INTERSTELLAR_R111_NUMEL
	addobject LOCALID_INTERSTELLAR_R111_SLUGMA
	addobject LOCALID_INTERSTELLAR_R111_TORKOAL
	applymovement LOCALID_INTERSTELLAR_R111_RANGER, Interstellar_Route111_Movement_CaravanComesDown
	applymovement LOCALID_INTERSTELLAR_R111_NUMEL, Interstellar_Route111_Movement_CaravanComesDown
	applymovement LOCALID_INTERSTELLAR_R111_SLUGMA, Interstellar_Route111_Movement_CaravanComesDown
	applymovement LOCALID_INTERSTELLAR_R111_TORKOAL, Interstellar_Route111_Movement_CaravanComesDown
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_R111_RANGER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Interstellar_Route111_Text_RangerSpringsCold, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R111_RANGER, Interstellar_Route111_Movement_CaravanThreeSteps
	applymovement LOCALID_INTERSTELLAR_R111_NUMEL, Interstellar_Route111_Movement_CaravanThreeSteps
	applymovement LOCALID_INTERSTELLAR_R111_SLUGMA, Interstellar_Route111_Movement_CaravanThreeSteps
	applymovement LOCALID_INTERSTELLAR_R111_TORKOAL, Interstellar_Route111_Movement_CaravanThreeSteps
	waitmovement 0
	@ TORKOAL is last in line and stops to look at you.
	applymovement LOCALID_INTERSTELLAR_R111_TORKOAL, Common_Movement_FacePlayer
	waitmovement 0
	delay 30
	playmoncry SPECIES_TORKOAL, CRY_MODE_NORMAL
	msgbox Interstellar_Route111_Text_TorkoalSteam, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	applymovement LOCALID_INTERSTELLAR_R111_RANGER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Interstellar_Route111_Text_RangerFirstInNineDays, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R111_RANGER, Interstellar_Route111_Movement_CaravanLeaves
	applymovement LOCALID_INTERSTELLAR_R111_NUMEL, Interstellar_Route111_Movement_CaravanLeaves
	applymovement LOCALID_INTERSTELLAR_R111_SLUGMA, Interstellar_Route111_Movement_CaravanLeaves
	applymovement LOCALID_INTERSTELLAR_R111_TORKOAL, Interstellar_Route111_Movement_CaravanLeaves
	waitmovement 0
	removeobject LOCALID_INTERSTELLAR_R111_RANGER
	removeobject LOCALID_INTERSTELLAR_R111_NUMEL
	removeobject LOCALID_INTERSTELLAR_R111_SLUGMA
	removeobject LOCALID_INTERSTELLAR_R111_TORKOAL
	setflag FLAG_TEMP_15
	releaseall
	end

Interstellar_Route111_EventScript_StepAside::
	applymovement LOCALID_PLAYER, Interstellar_Route111_Movement_StepAside
	waitmovement 0
	return

Interstellar_Route111_EventScript_LookLeft::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

Interstellar_Route111_EventScript_LookRight::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

Interstellar_Route111_EventScript_Rumble::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

Interstellar_Route111_Movement_GabbyShush:
	emote_exclamation_mark
	delay_16
	walk_in_place_faster_down
	step_end

Interstellar_Route111_Movement_Flicker:
	set_invisible
	delay_8
	set_visible
	delay_2
	set_invisible
	delay_4
	set_visible
	delay_4
	set_invisible
	delay_2
	set_visible
	step_end

Interstellar_Route111_Movement_Fade:
	set_invisible
	delay_4
	set_visible
	delay_4
	set_invisible
	delay_4
	set_visible
	delay_2
	set_invisible
	delay_8
	step_end

Interstellar_Route111_Movement_GabbyWaves:
	jump_in_place_left
	delay_16
	walk_in_place_left
	walk_in_place_left
	step_end

Interstellar_Route111_Movement_OtherGabbyWaves:
	jump_in_place_right
	delay_16
	walk_in_place_right
	walk_in_place_right
	step_end

@ (11,84) -> (9,84) and (11,85) -> (9,85), to where the tear was
Interstellar_Route111_Movement_OffTheRoad:
	walk_left
	walk_left
	step_end

@ (5,87) -> (6,86)
Interstellar_Route111_Movement_CloserFromTheEdge:
	walk_right
	walk_up
	step_end

Interstellar_Route111_Movement_StepAside:
	walk_left
	face_right
	step_end

@ (11,74) -> (11,80)
Interstellar_Route111_Movement_CaravanComesDown:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Interstellar_Route111_Movement_CaravanThreeSteps:
	walk_down
	walk_down
	walk_down
	step_end

Interstellar_Route111_Movement_CaravanLeaves:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Interstellar_Route111_Text_VictorIntro:
	.string "VICTOR: There are four of us\n"
	.string "WINSTRATES. VICTORIA, VIVI, VICKY\l"
	.string "and me.\p"
	.string "This morning, five of us came down\n"
	.string "for breakfast.\p"
	.string "She knows all our birthdays. She\n"
	.string "says she's my little sister.\p"
	.string "I can't think. Battle me, please?$"

Interstellar_Route111_Text_VictorDefeat:
	.string "VICTOR: Still can't think.$"

Interstellar_Route111_Text_VictorPost:
	.string "VICTOR: She laid the table without\n"
	.string "asking where the plates were.\p"
	.string "Five plates. We've always had five\n"
	.string "plates. I never once asked why.$"

Interstellar_Route111_Text_Vera:
	.string "I'm VERA WINSTRATE. The youngest.\p"
	.string "The wallpaper's right. The creaky\n"
	.string "stair is right. VICTOR snores\l"
	.string "right.\p"
	.string "They just skip me when they count.$"

Interstellar_Route111_Text_VeraGift:
	.string "VERA: He battles like he's saying\n"
	.string "sorry. That's him, all right.\p"
	.string "At my house, whoever beats VICTOR\n"
	.string "gets a prize. House rules.$"

Interstellar_Route111_Text_VeraAfter:
	.string "VERA: VICKY asked me how I take my\n"
	.string "tea. My VICKY never had to ask.\p"
	.string "But she asked.$"

Interstellar_Route111_Text_WinstrateDoor:
	.string "Voices behind the door. Somebody\n"
	.string "is counting chairs.$"

Interstellar_Route111_Text_TrainerHillDoor:
	.string "It's locked. A note on the glass:\p"
	.string "“If you hear yourself on the stairs,\n"
	.string "please let yourself pass.”$"

Interstellar_Route111_Text_FishermanFound:
	.string "The tide left this behind. We don't\n"
	.string "have a tide. We don't have a sea!\p"
	.string "A town sign, look. “…LEAF TOWN:\n"
	.string "Fresh and free!” Never heard of it.$"

Interstellar_Route111_Text_FishermanDate:
	.string "The rust says forty years in salt\n"
	.string "water. The painter wrote a date on\l"
	.string "the back.\p"
	.string "It's next spring.\p"
	.string "I'll keep it standing. Somebody's\n"
	.string "going to come looking for home.$"

Interstellar_Route111_Text_WashedUpSign:
	.string "The first letters are gone.\p"
	.string "“…LEAF TOWN\n"
	.string "Fresh and free!”$"

Interstellar_Route111_Text_RuinManiacIntro:
	.string "There's a desert under this marsh!\n"
	.string "I have the map right here.\p"
	.string "The map is from last year. The\n"
	.string "marsh is from before that. Don't\l"
	.string "ask. Dig, or battle!$"

Interstellar_Route111_Text_RuinManiacDefeat:
	.string "Down to the bedrock!$"

Interstellar_Route111_Text_RuinManiacPost:
	.string "I dug three meters and found my\n"
	.string "own lunch box. Older than me.\p"
	.string "The sandwich was still warm.$"

Interstellar_Route111_Text_SwimmerIntro:
	.string "I was doing laps off SLATEPORT.\n"
	.string "I dived. One breath.\p"
	.string "I came up in that puddle. Which way\n"
	.string "is the sea? No? Fine, battle!$"

Interstellar_Route111_Text_SwimmerDefeat:
	.string "Cold. Very cold.$"

Interstellar_Route111_Text_SwimmerPost:
	.string "I tried going back down. It's\n"
	.string "ankle deep.\p"
	.string "My towel is still on the beach.$"

Interstellar_Route111_Text_RunnerIntro:
	.string "Same road, every day, nine years.\p"
	.string "Today it has two extra bends and I\n"
	.string "still beat my time. Keep up!$"

Interstellar_Route111_Text_RunnerDefeat:
	.string "Second place, huh.$"

Interstellar_Route111_Text_RunnerPost:
	.string "Somebody ran past me at dawn. My\n"
	.string "shoes, my stride.\p"
	.string "He waved. He was winning.$"

Interstellar_Route111_Text_GabbyShush:
	.string "GABBY: Shh! We're live in three.\n"
	.string "TY, tell me you have this.\p"
	.string "TY: Rolling.$"

Interstellar_Route111_Text_GabbyLive:
	.string "GABBY: This is GABBY, on ROUTE 111,\n"
	.string "where the sky has just come open\l"
	.string "at knee height.\p"
	.string "We can see a beach. We can see--$"

Interstellar_Route111_Text_WhoIsFilming:
	.string "TY: …GABBY. There's a crew in\n"
	.string "there.\p"
	.string "GABBY: Whose crew?\p"
	.string "TY: Ours.$"

Interstellar_Route111_Text_SameSentence:
	.string "The other GABBY talks into her\n"
	.string "microphone. There's no sound.\p"
	.string "It looks like the same sentence.$"

Interstellar_Route111_Text_DidWeGetThat:
	.string "GABBY: Did we get that?\p"
	.string "TY: We got them getting us.\p"
	.string "GABBY: Then it's on the evening\n"
	.string "news. Somebody's evening, anyway.$"

Interstellar_Route111_Text_BothShots:
	.string "GABBY: You were in the picture,\n"
	.string "by the way.\p"
	.string "Both pictures.$"

Interstellar_Route111_Text_Gabby:
	.string "GABBY: She had my jacket. She had\n"
	.string "my hair on a good day.\p"
	.string "And a better sky behind her. I'm\n"
	.string "not jealous. I'm a journalist.$"

Interstellar_Route111_Text_Ty:
	.string "TY: The tape is eleven seconds\n"
	.string "longer than the scene was.\p"
	.string "In the last eleven, it's us. From\n"
	.string "the front.$"

Interstellar_Route111_Text_RangerMakeRoom:
	.string "Voice: Room on the road, please!\n"
	.string "Warm ones coming through!$"

Interstellar_Route111_Text_RangerSpringsCold:
	.string "RANGER: Thanks. LAVARIDGE RANGER,\n"
	.string "a long way off my mountain.\p"
	.string "These live on hot stones. There\n"
	.string "aren't any. They've slept in one\l"
	.string "big heap for a week.\p"
	.string "WATTSON says the generator under\n"
	.string "MAUVILLE runs warm all night. So:\l"
	.string "left foot, right foot.$"

Interstellar_Route111_Text_TorkoalSteam:
	.string "The TORKOAL breathes out. One thin\n"
	.string "curl of steam.$"

Interstellar_Route111_Text_RangerFirstInNineDays:
	.string "RANGER: That's his first in nine\n"
	.string "days! Come on, old man.\p"
	.string "If you meet FLANNERY up there, tell\n"
	.string "her nobody's missing. She counts\l"
	.string "them at night. She thinks we don't\l"
	.string "know.$"
