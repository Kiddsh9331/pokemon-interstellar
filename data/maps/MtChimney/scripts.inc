MtChimney_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, MtChimney_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, MtChimney_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MtChimney_OnFrame
	.byte 0

MtChimney_OnFrame:
	map_script_2 VAR_TEMP_5, 0, Interstellar_MtChimney_EventScript_CheckForSwimmer
	.2byte 0

@ The river used to be shallow enough to wade in. A save made out there would
@ be stuck in deep water now, so the current brings it back to the station.
@ VAR_TEMP_5 is 1 in every save made since, and after every way in.
Interstellar_MtChimney_EventScript_CheckForSwimmer::
	setvar VAR_TEMP_5, 1
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_lt VAR_0x8004, 12, Interstellar_MtChimney_EventScript_NotSwimming
	goto_if_gt VAR_0x8004, 24, Interstellar_MtChimney_EventScript_NotSwimming
	@ The lake under the falls
	goto_if_lt VAR_0x8005, 11, Interstellar_MtChimney_EventScript_NotSwimming
	goto_if_le VAR_0x8005, 14, Interstellar_MtChimney_EventScript_WashedAshore
	goto_if_le VAR_0x8005, 17, Interstellar_MtChimney_EventScript_CheckLowerLake
	@ The river down to the bridge
	goto_if_lt VAR_0x8005, 23, Interstellar_MtChimney_EventScript_NotSwimming
	goto_if_eq VAR_0x8005, 23, Interstellar_MtChimney_EventScript_CheckTopStep
	goto_if_gt VAR_0x8005, 35, Interstellar_MtChimney_EventScript_NotSwimming
	goto_if_le VAR_0x8005, 31, Interstellar_MtChimney_EventScript_WashedAshore
	goto_if_ge VAR_0x8004, 23, Interstellar_MtChimney_EventScript_WashedAshore
Interstellar_MtChimney_EventScript_NotSwimming::
	end

Interstellar_MtChimney_EventScript_CheckLowerLake::
	goto_if_eq VAR_0x8004, 12, Interstellar_MtChimney_EventScript_NotSwimming
	goto_if_gt VAR_0x8004, 21, Interstellar_MtChimney_EventScript_NotSwimming
	goto Interstellar_MtChimney_EventScript_WashedAshore

Interstellar_MtChimney_EventScript_CheckTopStep::
	goto_if_lt VAR_0x8004, 21, Interstellar_MtChimney_EventScript_NotSwimming
Interstellar_MtChimney_EventScript_WashedAshore::
	lockall
	msgbox Interstellar_MtChimney_Text_WashedAshore, MSGBOX_DEFAULT
	closemessage
	warp MAP_MT_CHIMNEY, 18, 38
	waitstate
	releaseall
	end

MtChimney_OnTransition:
	@ Interstellar: no more ash on a mountain that grows gardens.
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 0
	call Interstellar_MtChimney_EventScript_SyncFlannery
	call Interstellar_MtChimney_EventScript_PlaceStandoff
	end

@ Who stands on the overlook. Leaders and gate only stay out in the open once
@ their scene has been seen and the battle after it was lost (SCENE 1).
@ This also runs on resume: Continue skips the transition script, and a save
@ made up here before these flags existed had MAXIE, ARCHIE and an open gate
@ pop in on the first step the camera took.
Interstellar_MtChimney_EventScript_SyncFlannery::
	setflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_FLANNERY
	setflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_LEADERS
	setflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_PORTAL
	clearflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_SCAR
	goto_if_lt VAR_INTERSTELLAR_STATE, 12, Interstellar_MtChimney_EventScript_SyncFlanneryDone
	goto_if_ge VAR_INTERSTELLAR_STATE, 13, Interstellar_MtChimney_EventScript_SyncFlanneryDone
	clearflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_FLANNERY
	goto_if_set FLAG_INTERSTELLAR_CHIMNEY_TAG_DONE, Interstellar_MtChimney_EventScript_SyncFlanneryDone
	goto_if_ne VAR_INTERSTELLAR_CHIMNEY_SCENE, 1, Interstellar_MtChimney_EventScript_SyncFlanneryDone
	clearflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_LEADERS
	clearflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_PORTAL
	setflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_SCAR
Interstellar_MtChimney_EventScript_SyncFlanneryDone::
	return

@ Lost the battle, came back: she never left her place in the line.
Interstellar_MtChimney_EventScript_PlaceStandoff::
	goto_if_ne VAR_INTERSTELLAR_CHIMNEY_SCENE, 1, Interstellar_MtChimney_EventScript_SyncFlanneryDone
	setobjectxyperm LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, 10, 6
	setobjectmovementtype LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, MOVEMENT_TYPE_FACE_RIGHT
	return

MtChimney_OnResume:
	call Interstellar_MtChimney_EventScript_SyncFlannery
	end

MtChimney_EventScript_Archie::
	lock
	faceplayer
	call_if_unset FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_ArchieGoStopTeamMagma
	call_if_set FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_ArchieBusyFighting
	closemessage
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag FLAG_EVIL_LEADER_PLEASE_STOP
	release
	end

MtChimney_EventScript_ArchieGoStopTeamMagma::
	msgbox MtChimney_Text_ArchieGoStopTeamMagma, MSGBOX_DEFAULT
	return

MtChimney_EventScript_ArchieBusyFighting::
	msgbox MtChimney_Text_ArchieIHaveMyHandsFull, MSGBOX_DEFAULT
	return

MtChimney_EventScript_Maxie::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox MtChimney_Text_MeteoriteWillActivateVolcano, MSGBOX_DEFAULT
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_Delay48
	waitmovement 0
	msgbox MtChimney_Text_MaxieIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_MAXIE_MT_CHIMNEY, MtChimney_Text_MaxieDefeat
	msgbox MtChimney_Text_MaxieYouHaventSeenLastOfMagma, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_MT_CHIMNEY_MAXIE
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_1
	removeobject LOCALID_MT_CHIMNEY_TABITHA
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_2
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_MAGMA
	fadescreenswapbuffers FADE_FROM_BLACK
	setobjectxyperm LOCALID_MT_CHIMNEY_ARCHIE, 10, 12
	addobject LOCALID_MT_CHIMNEY_ARCHIE
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_ArchieApproachPlayerEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_ArchieApproachPlayerNorth
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MtChimney_Text_ArchieThankYou, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_ArchieExitEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_ArchieExitNorth
	removeobject LOCALID_MT_CHIMNEY_ARCHIE
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_AQUA
	setflag FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY
	clearflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO
	clearflag FLAG_HIDE_MT_CHIMNEY_LAVA_COOKIE_LADY
	releaseall
	end

MtChimney_EventScript_ArchieApproachPlayerEast::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieApproachPlayerEast
	waitmovement 0
	return

MtChimney_EventScript_ArchieApproachPlayerNorth::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieApproachPlayerNorth
	waitmovement 0
	return

MtChimney_EventScript_ArchieExitEast::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieExitEast
	waitmovement 0
	return

MtChimney_EventScript_ArchieExitNorth::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieExitNorth
	waitmovement 0
	return

MtChimney_EventScript_LavaCookieLady::
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox MtChimney_Text_LavaCookiesJust200, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_DeclineLavaCookie
	checkmoney 200
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_NotEnoughMoney
	msgbox MtChimney_Text_ThankYouDear, MSGBOX_DEFAULT
	checkitemspace ITEM_LAVA_COOKIE
	call_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RemoveMoney
.if OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_OFF
	giveitem ITEM_LAVA_COOKIE
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_BagIsFull
	hidemoneybox
	release
	end

MtChimney_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	hidemoneybox
	release
	end
.else
	hidemoneybox
	giveitem ITEM_LAVA_COOKIE
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_BagIsFull
	release
	end

MtChimney_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end
.endif @ OW_SHOW_ITEM_DESCRIPTIONS


MtChimney_EventScript_RemoveMoney::
	removemoney 200
	updatemoneybox
	return

MtChimney_EventScript_DeclineLavaCookie::
	msgbox MtChimney_Text_OhFineThen, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

MtChimney_EventScript_NotEnoughMoney::
	msgbox MtChimney_Text_YouveNotGotTheMoney, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

MtChimney_Movement_ArchieApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	step_end

MtChimney_Movement_ArchieExitEast:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_ArchieApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

MtChimney_Movement_ArchieExitNorth:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused1:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused2:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused3:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused4:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused5:
	delay_16
	delay_16
	delay_16
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused6:
	delay_16
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused7:
	delay_16
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused8:
	delay_16
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_down
	step_end

MtChimney_Movement_Unused9:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused10:
	walk_down
	step_end

MtChimney_Movement_Unused11:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused12:
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused13:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused14:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	face_right
	step_end

MtChimney_Movement_Unused15:
	walk_left
	walk_in_place_faster_right
	delay_16
	step_end

MtChimney_EventScript_BusyAquaGrunt1::
	msgbox MtChimney_Text_MagmaOutnumbersUs, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyAquaGrunt2::
	msgbox MtChimney_Text_LessHabitatForWaterPokemon, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyAquaGrunt3::
	msgbox MtChimney_Text_MagmasNameSimilar, MSGBOX_SIGN
	end

MtChimney_EventScript_Tabitha::
	trainerbattle_single TRAINER_TABITHA_MT_CHIMNEY, MtChimney_Text_TabithaIntro, MtChimney_Text_TabithaDefeat
	msgbox MtChimney_Text_TabithaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_2, MtChimney_Text_Grunt2Intro, MtChimney_Text_Grunt2Defeat
	msgbox MtChimney_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_BusyMagmaGrunt1::
	msgbox MtChimney_Text_TeamAquaAlwaysMessingWithPlans, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt2::
	msgbox MtChimney_Text_MeteoritesPackAmazingPower, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt3::
	msgbox MtChimney_Text_YouBetterNotMessWithUs, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt4::
	msgbox MtChimney_Text_AquasNameSimilar, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt5::
	msgbox MtChimney_Text_DouseThemInFire, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt6::
	msgbox MtChimney_Text_KeepMakingMoreLand, MSGBOX_SIGN
	end

MtChimney_EventScript_MagmaPoochyena::
	msgbox MtChimney_Text_Bufoh, MSGBOX_SIGN
	end

MtChimney_EventScript_AquaPoochyena::
	msgbox MtChimney_Text_Bushaa, MSGBOX_SIGN
	end

MtChimney_EventScript_MeteoriteMachineUnused::
	lockall
	goto_if_unset FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, MtChimney_EventScript_MachineOn
	goto_if_set FLAG_RECEIVED_METEORITE, MtChimney_EventScript_MachineOff
	msgbox MtChimney_Text_RemoveTheMeteorite, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_LeaveMeteoriteAlone
	msgbox MtChimney_Text_PlayerRemovedMeteorite, MSGBOX_DEFAULT
	giveitem ITEM_METEORITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_METEORITE
	releaseall
	end

MtChimney_EventScript_LeaveMeteoriteAlone::
	msgbox MtChimney_Text_PlayerLeftMeteorite, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOff::
	msgbox MtChimney_Text_MachineMakesNoResponse, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOn::
	msgbox MtChimney_Text_MeteoriteFittedOnMachine, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_RouteSign::
	msgbox MtChimney_Text_RouteSign, MSGBOX_SIGN
	end

MtChimney_EventScript_Shelby::
	trainerbattle_single TRAINER_SHELBY_1, MtChimney_Text_ShelbyIntro, MtChimney_Text_ShelbyDefeat, MtChimney_EventScript_DefeatedShelby
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RematchShelby
	msgbox MtChimney_Text_ShelbyPostBattle, MSGBOX_DEFAULT
	release
	end

MtChimney_EventScript_DefeatedShelby::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtChimney_Text_ShelbyRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_SHELBY_1
	release
	end

MtChimney_EventScript_RematchShelby::
	trainerbattle_rematch TRAINER_SHELBY_1, MtChimney_Text_ShelbyRematchIntro, MtChimney_Text_ShelbyRematchDefeat
	msgbox MtChimney_Text_ShelbyPostRematch, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Melissa::
	trainerbattle_single TRAINER_MELISSA, MtChimney_Text_MelissaIntro, MtChimney_Text_MelissaDefeat
	msgbox MtChimney_Text_MelissaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Sheila::
	trainerbattle_single TRAINER_SHEILA, MtChimney_Text_SheilaIntro, MtChimney_Text_SheilaDefeat
	msgbox MtChimney_Text_SheilaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Shirley::
	trainerbattle_single TRAINER_SHIRLEY, MtChimney_Text_ShirleyIntro, MtChimney_Text_ShirleyDefeat
	msgbox MtChimney_Text_ShirleyPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_1, MtChimney_Text_Grunt1Intro, MtChimney_Text_Grunt1Defeat
	msgbox MtChimney_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Sawyer::
	trainerbattle_single TRAINER_SAWYER_1, MtChimney_Text_SawyerIntro, MtChimney_Text_SawyerDefeat, MtChimney_EventScript_SawyerDefeated
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_SawyerRematch
	msgbox MtChimney_Text_SawyerPostBattle, MSGBOX_DEFAULT
	release
	end

MtChimney_EventScript_SawyerDefeated::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtChimney_Text_SawyerRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_SAWYER_1
	release
	end

MtChimney_EventScript_SawyerRematch::
	trainerbattle_rematch TRAINER_SAWYER_1, MtChimney_Text_SawyerRematchIntro, MtChimney_Text_SawyerRematchDefeat
	msgbox MtChimney_Text_SawyerPostRematch, MSGBOX_AUTOCLOSE
	end

MtChimney_Text_MeteoriteWillActivateVolcano:
	.string "The power contained in the METEORITE…\p"
	.string "By amplifying its power with this\n"
	.string "machine, MT. CHIMNEY's volcanic\l"
	.string "activity will instantly intensify…\p"
	.string "Its energy will grow deep inside\n"
	.string "the crater and…\l"
	.string "Fufufu…$"

MtChimney_Text_MaxieIntro:
	.string "MAXIE: Hm?\n"
	.string "Who are you?\p"
	.string "… … … … … …\n"
	.string "… … … … … …\p"
	.string "I'd heard ARCHIE bemoaning a child\n"
	.string "who's been meddling in TEAM AQUA's\l"
	.string "affairs.\p"
	.string "It must be you he meant.\p"
	.string "Humph! So you're thinking of\n"
	.string "interfering with us, TEAM MAGMA?\p"
	.string "Now you listen.\n"
	.string "Long ago, living things used the\l"
	.string "land to live and grow.\p"
	.string "That is why land is all important!\n"
	.string "It is the cradle of all!\p"
	.string "That is why TEAM MAGMA is dedicated\n"
	.string "to the expansion of the land mass.\p"
	.string "It is for further advancement of\n"
	.string "humankind and POKéMON!\p"
	.string "And for that, we need the power of\n"
	.string "what sleeps within this mountain…\p"
	.string "Oh! There was no need for you to\n"
	.string "learn that much.\p"
	.string "But, no matter!\n"
	.string "I'll teach you the consequences of\l"
	.string "meddling in our grand design!$"

MtChimney_Text_MaxieDefeat:
	.string "What?!\p"
	.string "I, MAXIE, was caught off guard?!$"

MtChimney_Text_MaxieYouHaventSeenLastOfMagma:
	.string "MAXIE: But, enough.\n"
	.string "I will back off this time.\p"
	.string "But don't think that this is the last\n"
	.string "you've seen of TEAM MAGMA.\p"
	.string "Fufufu…\p"
	.string "Even without the METEORITE, if we\n"
	.string "obtain that ORB… Fufufu…$"

MtChimney_Text_TabithaIntro:
	.string "Hehehe!\p"
	.string "So you've come all the way here!\p"
	.string "But you're too late!\n"
	.string "I've already delivered the METEORITE\l"
	.string "from METEOR FALLS to the BOSS!$"

MtChimney_Text_TabithaDefeat:
	.string "Hehehe…\p"
	.string "Even though I've lost, if our leader\n"
	.string "awakens that thing…$"

MtChimney_Text_TabithaPostBattle:
	.string "BOSS, hurry!\n"
	.string "Give it the METEORITE's energy!\p"
	.string "Hehehe…$"

MtChimney_Text_Grunt2Intro:
	.string "We of TEAM MAGMA are working hard for\n"
	.string "everyone's sake.\p"
	.string "Like, if that thing's power made more\n"
	.string "land, there'd be more places to live.\p"
	.string "Everyone'd be happy!$"

MtChimney_Text_Grunt2Defeat:
	.string "Hunh?\n"
	.string "What do you mean I lost?$"

MtChimney_Text_Grunt2PostBattle:
	.string "Our BOSS says, “It will make everyone\n"
	.string "happy.”\p"
	.string "But why does everyone keep getting\n"
	.string "in our way?$"

MtChimney_Text_Grunt1Intro:
	.string "If there were more land, I'd be able\n"
	.string "to get a big house of my own!\p"
	.string "I'm going to build it on hardened lava!$"

MtChimney_Text_Grunt1Defeat:
	.string "My dream of a big house…$"

MtChimney_Text_Grunt1PostBattle:
	.string "A kid like you, you ought to be\n"
	.string "splashing about in the waves!$"

MtChimney_Text_TeamAquaAlwaysMessingWithPlans:
	.string "That annoying TEAM AQUA…\n"
	.string "They always mess with our plans!$"

MtChimney_Text_MeteoritesPackAmazingPower:
	.string "METEORITES pack amazing power!$"

MtChimney_Text_YouBetterNotMessWithUs:
	.string "You'd better not mess with us!\p"
	.string "We're trying to awaken that thing\n"
	.string "for the benefit of everyone!$"

MtChimney_Text_AquasNameSimilar:
	.string "We're TEAM MAGMA!\p"
	.string "They're TEAM AQUA!\p"
	.string "It totally annoys me that they'd\n"
	.string "use a name like ours!$"

MtChimney_Text_DouseThemInFire:
	.string "Yeah!\n"
	.string "Douse them in fire!$"

MtChimney_Text_KeepMakingMoreLand:
	.string "We're going to keep making more land!$"

MtChimney_Text_Bufoh:
	.string "Bufoh!$"

MtChimney_Text_ArchieGoStopTeamMagma:
	.string "ARCHIE: Grr, {PLAYER}!\n"
	.string "I should've guessed you'd show up!\p"
	.string "See for yourself what the fanatics\n"
	.string "of TEAM MAGMA are up to!\p"
	.string "They're trying to inject the stolen\n"
	.string "METEORITE's power into the volcano!\p"
	.string "Doing something like that will cause\n"
	.string "the volcano's eruption!$"

MtChimney_Text_ArchieIHaveMyHandsFull:
	.string "ARCHIE: Grrr…\p"
	.string "I want to stop that MAXIE,\n"
	.string "but I can't!\p"
	.string "Not when I have my hands full battling\n"
	.string "three opponents at once!$"

MtChimney_Text_ArchieThankYou:
	.string "ARCHIE: {PLAYER}!\n"
	.string "Thank you!\p"
	.string "With your help, we thwarted TEAM\n"
	.string "MAGMA's destructive plan!\p"
	.string "But… You…\n"
	.string "Whose side are you on?\p"
	.string "Ah, it doesn't matter.\p"
	.string "We will remain vigilant and keep up\n"
	.string "our pursuit of TEAM MAGMA.\p"
	.string "{PLAYER}, we shall meet again!$"

MtChimney_Text_MagmaOutnumbersUs:
	.string "Darn… TEAM MAGMA outnumbers us!\n"
	.string "We can't keep up with them!$"

MtChimney_Text_LessHabitatForWaterPokemon:
	.string "If they expand the land, there'll be\n"
	.string "less habitats for WATER POKéMON!$"

MtChimney_Text_MagmasNameSimilar:
	.string "We're TEAM AQUA!\p"
	.string "They're TEAM MAGMA!\p"
	.string "It burns me up that they'd use such\n"
	.string "a confusing name!$"

MtChimney_Text_Bushaa:
	.string "Bushaa!$"

MtChimney_Text_LavaCookiesJust200:
	.string "LAVA COOKIES are MT. CHIMNEY's local\n"
	.string "specialty.\p"
	.string "Try one. It's just ¥200.$"

MtChimney_Text_ThankYouDear:
	.string "Thank you, dear!$"

MtChimney_Text_YouveNotGotTheMoney:
	.string "Oh, dear. You can't buy a thing if\n"
	.string "you've not got the money.$"

MtChimney_Text_OhFineThen:
	.string "Oh, fine then.$"

MtChimney_Text_MeteoriteFittedOnMachine:
	.string "A METEORITE is fitted on a mysterious\n"
	.string "machine…\p"
	.string "The machine seems to be storing\n"
	.string "energy in the METEORITE.$"

MtChimney_Text_RemoveTheMeteorite:
	.string "A METEORITE is fitted on a mysterious\n"
	.string "machine…\p"
	.string "Do you want to remove the METEORITE?$"

MtChimney_Text_PlayerRemovedMeteorite:
	.string "{PLAYER} removed the METEORITE from\n"
	.string "the mysterious machine.$"

MtChimney_Text_PlayerLeftMeteorite:
	.string "{PLAYER} left the METEORITE where\n"
	.string "it was.$"

MtChimney_Text_MachineMakesNoResponse:
	.string "This mysterious machine…\n"
	.string "It makes no response whatsoever.$"

MtChimney_Text_ShelbyIntro:
	.string "I've been to the hot springs and\n"
	.string "refreshed my tired bones.\l"
	.string "Right now I'm feeling strong!$"

MtChimney_Text_ShelbyDefeat:
	.string "Oh, my goodness.\n"
	.string "Now, aren't you something!$"

MtChimney_Text_ShelbyPostBattle:
	.string "Well, well, I've lost. I can't call\n"
	.string "myself an EXPERT now, can I?$"

MtChimney_Text_ShelbyRegister:
	.string "Thank you, child. It was fun, as if\n"
	.string "I were battling my own grandchild.\p"
	.string "Please, come see me again for\n"
	.string "a rematch.$"

MtChimney_Text_ShelbyRematchIntro:
	.string "If you can mesh your heart with those\n"
	.string "of your POKéMON, why, you should be\l"
	.string "able to achieve great things.$"

MtChimney_Text_ShelbyRematchDefeat:
	.string "Oh, my goodness.\n"
	.string "Now, aren't you something!$"

MtChimney_Text_ShelbyPostRematch:
	.string "Perhaps your heart has become one\n"
	.string "with the hearts of your POKéMON.$"

MtChimney_Text_MelissaIntro:
	.string "I've got the fire in me, baby.\n"
	.string "I can't stand it! I have to battle!$"

MtChimney_Text_MelissaDefeat:
	.string "Ooh, that was a scorching-hot match!$"

MtChimney_Text_MelissaPostBattle:
	.string "The heat of MT. CHIMNEY warms\n"
	.string "me up, baby!$"

MtChimney_Text_SheilaIntro:
	.string "I've finally made it to MT. CHIMNEY.\n"
	.string "I want to make my POKéMON battle!$"

MtChimney_Text_SheilaDefeat:
	.string "The way you battle…\n"
	.string "It's like a MT. CHIMNEY eruption!$"

MtChimney_Text_SheilaPostBattle:
	.string "Like I said, I've finally made it to\n"
	.string "MT. CHIMNEY. It would be a shame if\l"
	.string "I only do a little sightseeing…\p"
	.string "I want to get in some battles and buy\n"
	.string "COOKIES as souvenirs.$"

MtChimney_Text_ShirleyIntro:
	.string "Since I bathed in the hot springs,\n"
	.string "I've been feeling great!\l"
	.string "I'm sure I'm going to win!$"

MtChimney_Text_ShirleyDefeat:
	.string "Yowch!\n"
	.string "I'm getting a chill out of the water.$"

MtChimney_Text_ShirleyPostBattle:
	.string "I'll have to take another dip in the\n"
	.string "hot springs. Want to join me?\p"
	.string "Just joking!$"

MtChimney_Text_SawyerIntro:
	.string "This is one fine mountain! Plenty of\n"
	.string "hot people around for company!$"

MtChimney_Text_SawyerDefeat:
	.string "Oh, you're a real firebrand, too!$"

MtChimney_Text_SawyerPostBattle:
	.string "I think I need a dip in LAVARIDGE\n"
	.string "HOT SPRING with the locals!$"

MtChimney_Text_SawyerRegister:
	.string "I like little fireballs like you.\n"
	.string "Let me register you in my POKéNAV.$"

MtChimney_Text_SawyerRematchIntro:
	.string "I'm happily surrounded by hot people\n"
	.string "around these parts. I won't lose!$"

MtChimney_Text_SawyerRematchDefeat:
	.string "Gosh, you're still the same\n"
	.string "firebrand as before!$"

MtChimney_Text_SawyerPostRematch:
	.string "Actually, it really is hot here.\n"
	.string "I'm overdressed for these parts.$"

@ ---------------------------------------------------------------------------
@ Interstellar: the crater is the setpiece of the act. FLANNERY is up here
@ between badge three and the walk back down (states 12-13), taking notes
@ on the ecosystem that ate her family volcano.
@ ---------------------------------------------------------------------------
Interstellar_MtChimney_EventScript_BowlReveal::
	lockall
	setvar VAR_TEMP_3, 1
	msgbox Interstellar_MtChimney_Text_BowlReveal, MSGBOX_DEFAULT
	releaseall
	end

@ Nobody gets past FLANNERY's camp without her: both tiles of the path are
@ triggers. She talks once, the scar opens once. After a lost battle the four
@ of them are still standing there, and it goes straight to the fight.
Interstellar_MtChimney_EventScript_OverlookTrigger::
	lockall
	setvar VAR_TEMP_4, 1
	goto_if_ne VAR_INTERSTELLAR_STATE, 12, Interstellar_MtChimney_EventScript_OverlookClear
	hidefollower
	goto_if_set FLAG_INTERSTELLAR_CHIMNEY_TAG_DONE, Interstellar_MtChimney_EventScript_OnlyTheBadgeTalk
	goto_if_eq VAR_INTERSTELLAR_CHIMNEY_SCENE, 1, Interstellar_MtChimney_EventScript_Standoff
	goto Interstellar_MtChimney_EventScript_OverlookScene
	end

Interstellar_MtChimney_EventScript_OverlookClear::
	releaseall
	end

@ Talking to her is only possible once the scene is over.
Interstellar_EventScript_FlanneryChimney::
	lock
	faceplayer
	goto_if_eq VAR_INTERSTELLAR_STATE, 12, Interstellar_MtChimney_EventScript_TalkedEarly
	msgbox Interstellar_MtChimney_Text_FlanneryHeadsDown, MSGBOX_DEFAULT
	release
	end

@ A save from an older version can stand right next to her in state 12.
Interstellar_MtChimney_EventScript_TalkedEarly::
	goto_if_set FLAG_INTERSTELLAR_CHIMNEY_TAG_DONE, Interstellar_MtChimney_EventScript_BadgeTalk
	msgbox Interstellar_MtChimney_Text_FlanneryAFewStepsBack, MSGBOX_DEFAULT
	release
	end

Interstellar_MtChimney_EventScript_OverlookScene::
	@ Older saves can have any of these standing here already.
	removeobject LOCALID_INTERSTELLAR_CHIMNEY_MAXIE
	removeobject LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE
	removeobject LOCALID_INTERSTELLAR_CHIMNEY_GATE
	delay 20
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, Interstellar_MtChimney_Movement_FlanneryNotices
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_FlanneryGardenIntro, MSGBOX_DEFAULT
	closemessage

	@ The scar on the shore was never quite closed. It opens for two men who
	@ have already lived through all of this, and are not the men who did it.
	call Interstellar_MtChimney_EventScript_Rumble
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_ScarSplits, MSGBOX_DEFAULT
	closemessage
	playse SE_THUNDER
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_INTERSTELLAR_CHIMNEY_SCAR
	clearflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_PORTAL
	addobject LOCALID_INTERSTELLAR_CHIMNEY_GATE
	fadescreenswapbuffers FADE_FROM_WHITE
	call Interstellar_MtChimney_EventScript_Rumble

	@ You and FLANNERY both go for a better look.
	getplayerxy VAR_0x8004, VAR_0x8005
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, Interstellar_MtChimney_Movement_FlanneryToTheRim
	call_if_eq VAR_0x8004, 9, Interstellar_MtChimney_EventScript_PlayerCloserFromLeft
	call_if_ne VAR_0x8004, 9, Interstellar_MtChimney_EventScript_PlayerCloserFromRight
	waitmovement 0
	delay 30

	@ MAXIE first. He comes out of the light and knows exactly where he is.
	clearflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_LEADERS
	setobjectxyperm LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, 14, 7
	playse SE_M_TELEPORT
	addobject LOCALID_INTERSTELLAR_CHIMNEY_MAXIE
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Interstellar_MtChimney_Movement_ComeThrough
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Interstellar_MtChimney_Movement_MaxieLooksRound
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_MaxieMtChimney, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Interstellar_MtChimney_Movement_MaxieMakesRoom
	waitmovement 0

	setobjectxyperm LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE, 14, 7
	playse SE_M_TELEPORT
	addobject LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE, Interstellar_MtChimney_Movement_ComeThrough
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE, Interstellar_MtChimney_Movement_ArchieLooksRound
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_ArchieCold, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE, Interstellar_MtChimney_Movement_ArchieToMaxie
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_MaxieSettled, MSGBOX_DEFAULT
	msgbox Interstellar_MtChimney_Text_ArchieWhyHere, MSGBOX_DEFAULT
	closemessage
	setobjectxyperm LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, 12, 6
	setobjectxyperm LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE, 12, 7

	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, Interstellar_MtChimney_Movement_FlanneryStepsIn
	applymovement LOCALID_PLAYER, Interstellar_MtChimney_Movement_PlayerStepsIn
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_FlanneryMyMountain, MSGBOX_DEFAULT
	closemessage

	@ And then, with nobody meaning it to, the old quarrel starts up again.
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Interstellar_MtChimney_Movement_MaxieLooksAtTheFalls
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_MaxieMeteoriteGone, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_ArchieHandOff, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_MaxieOldHabits, MSGBOX_DEFAULT
	msgbox Interstellar_MtChimney_Text_ArchieOldest, MSGBOX_DEFAULT
	closemessage
	setvar VAR_INTERSTELLAR_CHIMNEY_SCENE, 1
	msgbox Interstellar_MtChimney_Text_FlanneryNotOnMyRim, MSGBOX_DEFAULT
	closemessage
	goto Interstellar_MtChimney_EventScript_FlanneryHealsFirst
	end

@ The short version, for a player who lost and climbed back up.
Interstellar_MtChimney_EventScript_Standoff::
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 9, Interstellar_MtChimney_EventScript_PlayerCloserFromLeft
	call_if_ne VAR_0x8004, 9, Interstellar_MtChimney_EventScript_PlayerCloserFromRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Interstellar_MtChimney_Movement_PlayerStepsIn
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_FlanneryStillHere, MSGBOX_DEFAULT
	closemessage
Interstellar_MtChimney_EventScript_FlanneryHealsFirst::
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_FlanneryHoldStill, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	msgbox Interstellar_MtChimney_Text_FlanneryWithMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
Interstellar_MtChimney_EventScript_TagChooseParty::
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	goto_if_ne VAR_RESULT, 0, Interstellar_MtChimney_EventScript_DoTagBattle
	msgbox Interstellar_MtChimney_Text_FlanneryPickThree, MSGBOX_DEFAULT
	closemessage
	goto Interstellar_MtChimney_EventScript_TagChooseParty

@ Both men are "Multi Party: Half" in trainers_frlg.party. Without that the
@ choice of three is ignored, the party comes back with copies in it, and a
@ defeat counts as a win.
Interstellar_MtChimney_EventScript_DoTagBattle::
	multi_2_vs_2 TRAINER_INTERSTELLAR_CHIMNEY_MAXIE, Interstellar_MtChimney_Text_MaxieLose, TRAINER_INTERSTELLAR_CHIMNEY_ARCHIE, Interstellar_MtChimney_Text_ArchieLose, PARTNER_FLANNERY
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Interstellar_MtChimney_EventScript_TagWon
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

Interstellar_MtChimney_EventScript_TagWon::
	setflag FLAG_INTERSTELLAR_CHIMNEY_TAG_DONE
	setvar VAR_INTERSTELLAR_CHIMNEY_SCENE, 2
	delay 20
	msgbox Interstellar_MtChimney_Text_MaxieItsOver, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_ArchieNotThoseMen, MSGBOX_DEFAULT
	msgbox Interstellar_MtChimney_Text_MaxieBackThrough, MSGBOX_DEFAULT
	closemessage
	@ ARCHIE goes first and waits in the light. MAXIE looks back once.
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE, Interstellar_MtChimney_Movement_ArchieIntoTheGate
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Interstellar_MtChimney_Movement_MaxieToTheGate
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_MaxieLastLook, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE, Interstellar_MtChimney_Movement_GoThrough
	waitmovement 0
	removeobject LOCALID_INTERSTELLAR_CHIMNEY_ARCHIE
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Interstellar_MtChimney_Movement_MaxieIntoTheGate
	waitmovement 0
	playse SE_M_TELEPORT
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_MAXIE, Interstellar_MtChimney_Movement_GoThrough
	waitmovement 0
	removeobject LOCALID_INTERSTELLAR_CHIMNEY_MAXIE
	delay 20
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_INTERSTELLAR_CHIMNEY_GATE
	clearflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_SCAR
	addobject LOCALID_INTERSTELLAR_CHIMNEY_SCAR
	fadescreenswapbuffers FADE_FROM_WHITE
	call Interstellar_MtChimney_EventScript_Rumble
	delay 30
	@ The notebook is right behind her.
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, Interstellar_MtChimney_Movement_FlanneryWrites
	waitmovement 0
	msgbox Interstellar_MtChimney_Text_FlanneryWritingThatDown, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
Interstellar_MtChimney_EventScript_BadgeTalk::
	msgbox Interstellar_MtChimney_Text_FlanneryBadgePart, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	msgbox Interstellar_MtChimney_Text_FlanneryPatchedUp, MSGBOX_DEFAULT
	closemessage
	setvar VAR_INTERSTELLAR_STATE, 13
	clearflag FLAG_INTERSTELLAR_FLANNERY_AWAY
	@ She stays put for now. The hide flag has her gone the next time you climb up.
	setflag FLAG_INTERSTELLAR_HIDE_CHIMNEY_FLANNERY
	releaseall
	end

@ Won in an older version, but left before the badge talk.
Interstellar_MtChimney_EventScript_OnlyTheBadgeTalk::
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_CHIMNEY_FLANNERY, Interstellar_MtChimney_Movement_FlanneryNotices
	waitmovement 0
	goto Interstellar_MtChimney_EventScript_BadgeTalk
	end

Interstellar_MtChimney_EventScript_Rumble::
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

Interstellar_MtChimney_EventScript_PlayerCloserFromLeft::
	applymovement LOCALID_PLAYER, Interstellar_MtChimney_Movement_PlayerCloserFromLeft
	return

Interstellar_MtChimney_EventScript_PlayerCloserFromRight::
	applymovement LOCALID_PLAYER, Interstellar_MtChimney_Movement_PlayerCloserFromRight
	return

Interstellar_MtChimney_Movement_FlanneryNotices:
	emote_exclamation_mark
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

@ (9,10) -> (10,8)
Interstellar_MtChimney_Movement_PlayerCloserFromLeft:
	walk_right
Interstellar_MtChimney_Movement_PlayerCloserFromRight:
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

@ (9,7) -> (10,7)
Interstellar_MtChimney_Movement_FlanneryToTheRim:
	walk_right
	step_end

@ In the gate, at (14,7): thin as a reflection first, then solid.
Interstellar_MtChimney_Movement_ComeThrough:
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
	delay_16
	walk_slow_left
	step_end

Interstellar_MtChimney_Movement_GoThrough:
	set_invisible
	delay_2
	set_visible
	delay_4
	set_invisible
	delay_4
	set_visible
	delay_2
	set_invisible
	delay_16
	step_end

Interstellar_MtChimney_Movement_MaxieLooksRound:
	delay_16
	face_up
	delay_16
	delay_16
	face_down
	delay_16
	delay_16
	face_left
	delay_16
	step_end

@ (13,7) -> (12,6)
Interstellar_MtChimney_Movement_MaxieMakesRoom:
	walk_up
	walk_left
	step_end

Interstellar_MtChimney_Movement_ArchieLooksRound:
	delay_16
	face_down
	delay_16
	delay_16
	face_up
	delay_16
	delay_16
	face_left
	step_end

@ (13,7) -> (12,7)
Interstellar_MtChimney_Movement_ArchieToMaxie:
	walk_left
	face_up
	step_end

@ (10,7) -> (10,6), and you take her place
Interstellar_MtChimney_Movement_FlanneryStepsIn:
	walk_fast_up
	walk_in_place_faster_right
	step_end

@ (10,8) -> (10,7)
Interstellar_MtChimney_Movement_PlayerStepsIn:
	delay_8
	walk_up
	walk_in_place_faster_right
	step_end

Interstellar_MtChimney_Movement_MaxieLooksAtTheFalls:
	walk_in_place_faster_up
	delay_16
	delay_16
	walk_in_place_faster_right
	delay_16
	step_end

@ (12,7) -> (14,7)
Interstellar_MtChimney_Movement_ArchieIntoTheGate:
	walk_right
	walk_right
	delay_8
	face_left
	step_end

@ (12,6) -> (13,7)
Interstellar_MtChimney_Movement_MaxieToTheGate:
	walk_right
	walk_down
	delay_16
	face_up
	delay_16
	delay_16
	step_end

Interstellar_MtChimney_Movement_MaxieIntoTheGate:
	walk_right
	face_left
	delay_16
	step_end

Interstellar_MtChimney_Movement_FlanneryWrites:
	walk_in_place_faster_left
	delay_16
	delay_16
	walk_in_place_left
	walk_in_place_left
	delay_16
	step_end

@ ---------------------------------------------------------------------------
@ Interstellar: what is left of the volcano, and what FLANNERY brought up here.
@ ---------------------------------------------------------------------------
Interstellar_MtChimney_EventScript_SignOverlook::
	msgbox Interstellar_MtChimney_Text_SignOverlook, MSGBOX_SIGN
	end

Interstellar_MtChimney_EventScript_SignPass::
	msgbox Interstellar_MtChimney_Text_SignPass, MSGBOX_SIGN
	end

Interstellar_MtChimney_EventScript_Notebook::
	msgbox Interstellar_MtChimney_Text_Notebook, MSGBOX_SIGN
	end

Interstellar_MtChimney_EventScript_Tripod::
	msgbox Interstellar_MtChimney_Text_Tripod, MSGBOX_SIGN
	end

Interstellar_MtChimney_EventScript_Ember::
	msgbox Interstellar_MtChimney_Text_Ember, MSGBOX_SIGN
	end

Interstellar_MtChimney_EventScript_Tent::
	msgbox Interstellar_MtChimney_Text_Tent, MSGBOX_SIGN
	end

Interstellar_MtChimney_EventScript_CraterSign::
	msgbox Interstellar_MtChimney_Text_CraterSign, MSGBOX_SIGN
	end

Interstellar_MtChimney_EventScript_Vent::
	msgbox Interstellar_MtChimney_Text_Vent, MSGBOX_SIGN
	end

Interstellar_MtChimney_EventScript_Pipe::
	msgbox Interstellar_MtChimney_Text_Pipe, MSGBOX_SIGN
	end

Interstellar_MtChimney_EventScript_BoardsHiker::
	msgbox Interstellar_MtChimney_Text_BoardsHiker, MSGBOX_NPC
	end

@ Neither of them minds an audience, so no faceplayer here.
Interstellar_MtChimney_EventScript_VentTorkoal::
	lock
	playmoncry SPECIES_TORKOAL, CRY_MODE_NORMAL
	msgbox Interstellar_MtChimney_Text_VentTorkoal, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Interstellar_MtChimney_EventScript_Masquerain::
	lock
	faceplayer
	playmoncry SPECIES_MASQUERAIN, CRY_MODE_NORMAL
	msgbox Interstellar_MtChimney_Text_Masquerain, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Interstellar_MtChimney_EventScript_RimScar::
	msgbox Interstellar_MtChimney_Text_RimScar, MSGBOX_SIGN
	end

Interstellar_MtChimney_EventScript_RimGate::
	msgbox Interstellar_MtChimney_Text_RimGate, MSGBOX_SIGN
	end

Interstellar_MtChimney_EventScript_GalacticGrunt::
	trainerbattle_single TRAINER_INTERSTELLAR_SUMMIT_GALACTIC, Interstellar_MtChimney_Text_GalacticIntro, Interstellar_MtChimney_Text_GalacticDefeat
	msgbox Interstellar_MtChimney_Text_GalacticPost, MSGBOX_AUTOCLOSE
	end

Interstellar_MtChimney_EventScript_MagmaGruntF::
	trainerbattle_single TRAINER_INTERSTELLAR_SUMMIT_MAGMA_F, Interstellar_MtChimney_Text_MagmaFIntro, Interstellar_MtChimney_Text_MagmaFDefeat
	msgbox Interstellar_MtChimney_Text_MagmaFPost, MSGBOX_AUTOCLOSE
	end

Interstellar_MtChimney_EventScript_AquaGruntF::
	trainerbattle_single TRAINER_INTERSTELLAR_SUMMIT_AQUA_F, Interstellar_MtChimney_Text_AquaFIntro, Interstellar_MtChimney_Text_AquaFDefeat
	msgbox Interstellar_MtChimney_Text_AquaFPost, MSGBOX_AUTOCLOSE
	end

Interstellar_MtChimney_EventScript_RocketGruntM::
	trainerbattle_single TRAINER_INTERSTELLAR_SUMMIT_ROCKET, Interstellar_MtChimney_Text_RocketMIntro, Interstellar_MtChimney_Text_RocketMDefeat
	msgbox Interstellar_MtChimney_Text_RocketMPost, MSGBOX_AUTOCLOSE
	end

Interstellar_MtChimney_EventScript_AquaGrunt::
	trainerbattle_single TRAINER_INTERSTELLAR_CHIMNEY_AQUA, Interstellar_MtChimney_Text_AquaIntro, Interstellar_MtChimney_Text_AquaDefeat
	msgbox Interstellar_MtChimney_Text_AquaPost, MSGBOX_AUTOCLOSE
	end

Interstellar_MtChimney_EventScript_RocketGrunt::
	trainerbattle_single TRAINER_INTERSTELLAR_CHIMNEY_ROCKET, Interstellar_MtChimney_Text_RocketIntro, Interstellar_MtChimney_Text_RocketDefeat
	msgbox Interstellar_MtChimney_Text_RocketPost, MSGBOX_AUTOCLOSE
	end

Interstellar_MtChimney_EventScript_Todd::
	trainerbattle_single TRAINER_INTERSTELLAR_CHIMNEY_TODD, Interstellar_MtChimney_Text_ToddIntro, Interstellar_MtChimney_Text_ToddDefeat
	msgbox Interstellar_MtChimney_Text_ToddPost, MSGBOX_AUTOCLOSE
	end

Interstellar_MtChimney_EventScript_Mimi::
	trainerbattle_single TRAINER_INTERSTELLAR_CHIMNEY_MIMI, Interstellar_MtChimney_Text_MimiIntro, Interstellar_MtChimney_Text_MimiDefeat
	msgbox Interstellar_MtChimney_Text_MimiPost, MSGBOX_AUTOCLOSE
	end

Interstellar_MtChimney_Text_AquaIntro:
	.string "More sea! That was the entire\n"
	.string "plan!\p"
	.string "So here's a sea on top of a\n"
	.string "volcano, and I hate it.$"

Interstellar_MtChimney_Text_AquaDefeat:
	.string "It's cold up here.\n"
	.string "The sea shouldn't be cold.$"

Interstellar_MtChimney_Text_AquaPost:
	.string "We wanted more water. Not…\n"
	.string "instead.\p"
	.string "Don't tell anyone I cried about\n"
	.string "a lake with a MAGMA kid.$"

Interstellar_MtChimney_Text_RocketIntro:
	.string "Three years we waited to rebuild\n"
	.string "TEAM ROCKET.\p"
	.string "I climbed all this way for radio\n"
	.string "signal. There's no tower.\p"
	.string "There's no GOLDENROD.$"

Interstellar_MtChimney_Text_RocketDefeat:
	.string "The radio only plays weather now.$"

Interstellar_MtChimney_Text_RocketPost:
	.string "Someone else's summer, on every\n"
	.string "channel.\p"
	.string "It's not a bad show, honestly.$"

Interstellar_MtChimney_Text_FlanneryPatchedUp:
	.string "FLANNERY: There. Good as new.\p"
	.string "I've two more pages of notes, then I'm\n"
	.string "heading down the pass.\p"
	.string "Beat me to the GYM if you can.$"

Interstellar_MtChimney_Text_FlanneryHeadsDown:
	.string "FLANNERY: Two more pages and I'm gone.\p"
	.string "Don't wait up. The GYM is open\n"
	.string "whether I'm standing in it or not.$"

Interstellar_MtChimney_Text_ToddIntro:
	.string "I pitched my tent in a forest.\n"
	.string "I woke up on a volcano!\p"
	.string "That is NOT what the brochure\n"
	.string "said!$"

Interstellar_MtChimney_Text_ToddDefeat:
	.string "The tent stays.\n"
	.string "I have nowhere else to be.$"

Interstellar_MtChimney_Text_ToddPost:
	.string "The HERACROSS like the vines.\p"
	.string "So... home, I guess.$"

Interstellar_MtChimney_Text_MimiIntro:
	.string "The flowers bloom at the wrong\n"
	.string "altitude and nobody TELLS them!\p"
	.string "Isn't it wonderful?$"

Interstellar_MtChimney_Text_MimiDefeat:
	.string "Petals everywhere!$"

Interstellar_MtChimney_Text_MimiPost:
	.string "GRANDMA says the mountain is\n"
	.string "dreaming.\p"
	.string "I hope it doesn't wake up\n"
	.string "embarrassed.$"

Interstellar_MtChimney_Text_FlanneryMyMountain:
	.string "FLANNERY: Started?\p"
	.string "This is MY mountain. Nothing\n"
	.string "starts here without me.$"

Interstellar_MtChimney_Text_MaxieMeteoriteGone:
	.string "MAXIE: The meteorite is gone. The\n"
	.string "machine is gone.\p"
	.string "If this is the day I came for\n"
	.string "them… then this is the day I take\l"
	.string "them back.$"

Interstellar_MtChimney_Text_ArchieHandOff:
	.string "ARCHIE: Then it's the day I stop\n"
	.string "you. Hand off the ball, MAXIE.$"

Interstellar_MtChimney_Text_MaxieOldHabits:
	.string "MAXIE: Old habits, ARCHIE.$"

Interstellar_MtChimney_Text_ArchieOldest:
	.string "ARCHIE: The oldest.$"

Interstellar_MtChimney_Text_MaxieLose:
	.string "Old habits lose, too.$"

Interstellar_MtChimney_Text_ArchieLose:
	.string "Heh. Told you, MAXIE.$"

Interstellar_MtChimney_Text_MaxieItsOver:
	.string "MAXIE: …It's over.\p"
	.string "It was over before we fell.$"

Interstellar_MtChimney_Text_ArchieNotThoseMen:
	.string "ARCHIE: We're not those men.\p"
	.string "The hole just remembered us\n"
	.string "wrong.$"

Interstellar_MtChimney_Text_MaxieBackThrough:
	.string "MAXIE: The tear hums the way the\n"
	.string "meteorite did.\p"
	.string "We go back through it.\n"
	.string "Together, this time.$"

Interstellar_MtChimney_Text_FlanneryWritingThatDown:
	.string "FLANNERY: …I'm writing that one\n"
	.string "down.$"

Interstellar_MtChimney_Text_RimScar:
	.string "The tear on the shore, sealed to a\n"
	.string "scar.\p"
	.string "It's still warm. Ash-warm.$"

Interstellar_MtChimney_Text_RimGate:
	.string "The tear stands open. Through it:\n"
	.string "rain, a handshake, a harbor at\l"
	.string "peace.\p"
	.string "Somebody's better year.$"

Interstellar_MtChimney_Text_GalacticIntro:
	.string "The blueprints said a lake would\n"
	.string "be here.\p"
	.string "Not this one. Not yet.$"

Interstellar_MtChimney_Text_GalacticDefeat:
	.string "A decade early. Figures.$"

Interstellar_MtChimney_Text_GalacticPost:
	.string "Where I'm from, this mountain is\n"
	.string "one page in a report I haven't\l"
	.string "written yet.$"

Interstellar_MtChimney_Text_MagmaFIntro:
	.string "Everyone up here keeps saying\n"
	.string "“garden.”\p"
	.string "I keep saying “volcano.”\n"
	.string "Fight me.$"

Interstellar_MtChimney_Text_MagmaFDefeat:
	.string "…Garden.$"

Interstellar_MtChimney_Text_MagmaFPost:
	.string "Fine. Garden.\p"
	.string "I'm not saying it twice.$"

Interstellar_MtChimney_Text_AquaFIntro:
	.string "The boss said the sea would rise.\p"
	.string "He never said it would CLIMB.$"

Interstellar_MtChimney_Text_AquaFDefeat:
	.string "It climbed without us.$"

Interstellar_MtChimney_Text_AquaFPost:
	.string "I'm going to sit by the lake and\n"
	.string "not think about anything.$"

Interstellar_MtChimney_Text_RocketMIntro:
	.string "My crew went into MT. MOON for\n"
	.string "fossils.\p"
	.string "I came out on a volcano.\n"
	.string "Fossils don't grow here.$"

Interstellar_MtChimney_Text_RocketMDefeat:
	.string "Wrong mountain. Wrong everything.$"

Interstellar_MtChimney_Text_RocketMPost:
	.string "Three timelines, and I still can't\n"
	.string "find the exit.$"

MtChimney_Text_RouteSign:
	.string "MT. CHIMNEY, SUMMIT\p"
	.string "OVERLOOK: over the bridge, then up\n"
	.string "the steps.\p"
	.string "Please keep off the water. It\n"
	.string "leaves the mountain quickly.$"

Interstellar_MtChimney_Text_SignOverlook:
	.string "OVERLOOK\n"
	.string "Follow the path.$"

Interstellar_MtChimney_Text_SignPass:
	.string "{DOWN_ARROW} JAGGED PASS\n"
	.string "LAVARIDGE TOWN, on foot$"

Interstellar_MtChimney_Text_BowlReveal:
	.string "Spray drifts over the rim.\p"
	.string "Where the mountain's fire was, a\n"
	.string "garden hangs from the crater walls,\l"
	.string "drinking a waterfall.\p"
	.string "And under the water, faint as a\n"
	.string "pulse: warmth.$"

Interstellar_MtChimney_Text_FlanneryGardenIntro:
	.string "FLANNERY: Don't say it.\p"
	.string "Everyone says it. “It's beautiful,\n"
	.string "FLANNERY.” And it is.\p"
	.string "My family kept this volcano for\n"
	.string "four generations. One morning it\l"
	.string "forgot all of us.\p"
	.string "Now there's a waterfall where my\n"
	.string "grandfather's fire was, and it\l"
	.string "doesn't even have the decency\l"
	.string "to be ugly.\p"
	.string "…A MASQUERAIN landed on my arm\n"
	.string "yesterday. At this altitude.\p"
	.string "I took notes for three hours.$"

Interstellar_MtChimney_Text_FlanneryAFewStepsBack:
	.string "FLANNERY: Shh. That scar on the\n"
	.string "shore is humming.\p"
	.string "Take a few steps back down the\n"
	.string "path, then come up slowly.$"

Interstellar_MtChimney_Text_ScarSplits:
	.string "The scar on the shore splits with\n"
	.string "a sound like tearing cloth.$"

Interstellar_MtChimney_Text_MaxieMtChimney:
	.string "MAXIE: …MT. CHIMNEY.\p"
	.string "No. MT. CHIMNEY is on fire.$"

Interstellar_MtChimney_Text_ArchieCold:
	.string "ARCHIE: MAXIE. Why is the crater\n"
	.string "cold?$"

Interstellar_MtChimney_Text_MaxieSettled:
	.string "MAXIE: We settled this. Years ago.\p"
	.string "SOOTOPOLIS, in the rain. You shook\n"
	.string "my hand. You said we were done.$"

Interstellar_MtChimney_Text_ArchieWhyHere:
	.string "ARCHIE: I remember.\p"
	.string "So why are we standing where it\n"
	.string "started?$"

Interstellar_MtChimney_Text_FlanneryNotOnMyRim:
	.string "FLANNERY: You two want to re-run\n"
	.string "the worst day of your lives?\p"
	.string "Not on my rim.$"

Interstellar_MtChimney_Text_FlanneryStillHere:
	.string "FLANNERY: There you are.\p"
	.string "They haven't moved. Neither have I.\n"
	.string "Anger that old is patient.$"

Interstellar_MtChimney_Text_FlanneryHoldStill:
	.string "FLANNERY: Hold still a second.\p"
	.string "Grandpa's rule: nobody fights hurt\n"
	.string "on this mountain.$"

Interstellar_MtChimney_Text_FlanneryWithMe:
	.string "FLANNERY: Three of yours, three of\n"
	.string "mine.\p"
	.string "You. With me.$"

Interstellar_MtChimney_Text_FlanneryPickThree:
	.string "FLANNERY: They're not going\n"
	.string "anywhere. Neither are we.\p"
	.string "Pick your three.$"

Interstellar_MtChimney_Text_MaxieLastLook:
	.string "MAXIE: …It is a good lake.\p"
	.string "ARCHIE: Don't tell me that. Tell\n"
	.string "me at home.$"

Interstellar_MtChimney_Text_FlanneryBadgePart:
	.string "FLANNERY: So. You're climbing with\n"
	.string "a fresh DYNAMO BADGE, which makes\l"
	.string "you mine next.\p"
	.string "Good. I'm the LAVARIDGE leader.\n"
	.string "I guard what's left of the fire.\p"
	.string "Have a proper look around first.\n"
	.string "Then come down the pass. I'll be\l"
	.string "at the gym, deciding whether fire\l"
	.string "still means anything up here.\p"
	.string "You're going to help me decide.\p"
	.string "Now hold still. Nobody walks off\n"
	.string "my mountain hurt, either.$"

Interstellar_MtChimney_Text_Notebook:
	.string "FLANNERY's field notes.\p"
	.string "“Day 1. The crater is full of\n"
	.string "water. I hate it.”\p"
	.string "“Day 4. Eleven kinds of flower.\n"
	.string "None of them grow above the tree\l"
	.string "line. Told them so.”\p"
	.string "“Day 9. The lake is 2 degrees\n"
	.string "warmer at the bottom. CHECK AGAIN.”\p"
	.string "“CHECK AGAIN” is underlined three\n"
	.string "times.$"

Interstellar_MtChimney_Text_Tripod:
	.string "A measuring scope, aimed at the\n"
	.string "middle of the lake.\p"
	.string "Far down in the dark blue, a speck\n"
	.string "of orange. It blinks. Or you do.$"

Interstellar_MtChimney_Text_Ember:
	.string "A lantern with a single ember in\n"
	.string "it. The label says GRANDPA.\p"
	.string "The glow leans toward the lake.\n"
	.string "There is no wind.$"

Interstellar_MtChimney_Text_Tent:
	.string "A bedroll, six empty tea cups and\n"
	.string "a spare LAVARIDGE GYM key.\p"
	.string "She has been up here for days.$"

Interstellar_MtChimney_Text_CraterSign:
	.string "“DANGER! ACTIVE CRATER.\n"
	.string "Do not lean over the rim.”\p"
	.string "Below it, in pencil: “It misses\n"
	.string "being dangerous. Be nice. -F.”$"

Interstellar_MtChimney_Text_Vent:
	.string "An old steam vent. Stone cold, with\n"
	.string "moss growing in its throat.$"

Interstellar_MtChimney_Text_Pipe:
	.string "A pipe, half buried. The stamp says\n"
	.string "LAVARIDGE HOT SPRINGS, LINE 1.\p"
	.string "It drips. The drops are cold.$"

Interstellar_MtChimney_Text_BoardsHiker:
	.string "Stay on the boards and the steps,\n"
	.string "friend. The river goes over the\l"
	.string "edge, and so did my hat.\p"
	.string "The girl from LAVARIDGE marked the\n"
	.string "whole way up. She said the mountain\l"
	.string "used to need a guide. Now it needs\l"
	.string "a lifeguard.$"

Interstellar_MtChimney_Text_VentTorkoal:
	.string "The TORKOAL blows into the cold\n"
	.string "vent. Waits. Blows again.\p"
	.string "The LOTAD thinks it's a game, and\n"
	.string "is winning.$"

Interstellar_MtChimney_Text_Masquerain:
	.string "The MASQUERAIN has page 14 of\n"
	.string "somebody's notes all to itself.\p"
	.string "It seems to be posing.$"

Interstellar_MtChimney_Text_WashedAshore:
	.string "The river is deeper than it was.\p"
	.string "The current has you, and it knows\n"
	.string "the way down to the bridge.$"
