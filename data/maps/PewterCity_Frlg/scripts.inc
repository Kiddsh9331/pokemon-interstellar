PewterCity_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PewterCity_OnTransition
	.byte 0

PewterCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_PEWTER_CITY
	setvar VAR_MAP_SCENE_PEWTER_CITY_MUSEUM_1F, 0
	@ The running-shoes aide is gone from the map entirely; Oak hands the shoes
	@ over in the prologue. May's Mt. Moon briefing moved to the start of ROUTE 3.
	@ The vanilla "follow me to the GYM" escort is suppressed -- InitKantoState
	@ pre-sets VAR_MAP_SCENE_PEWTER_CITY to 2, so its triggers can never fire.
	@ That NPC now holds the ROUTE 3 gate instead of standing in the road with
	@ nothing to do. TEMP flag, recomputed every load, so it cannot latch.
	call Interstellar_Pewter_EventScript_SyncBrock
	clearflag FLAG_TEMP_11
	goto_if_unset FLAG_DEFEATED_BROCK, PewterCity_OnTransition_End
	setflag FLAG_TEMP_11

PewterCity_OnTransition_End::
	end

@ BROCK is out in the road for the player's first walk up from ROUTE 2, and at
@ no other time: whoever starts anywhere else in town (a building, a save from
@ before this scene) finds him in the GYM, which never waits for this.
Interstellar_Pewter_EventScript_SyncBrock::
	setflag FLAG_INTERSTELLAR_HIDE_PEWTER_BROCK
	setvar VAR_TEMP_3, 1
	goto_if_set FLAG_DEFEATED_BROCK, Common_EventScript_NopReturn
	goto_if_set FLAG_INTERSTELLAR_PEWTER_BROCK_MET, Common_EventScript_NopReturn
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_lt VAR_0x8005, 36, Common_EventScript_NopReturn
	clearflag FLAG_INTERSTELLAR_HIDE_PEWTER_BROCK
	setvar VAR_TEMP_3, 2 @ arms the triggers, see ROUTE 1
	return

@ The road in from ROUTE 2 is four tiles wide at row 36. Wherever they come in,
@ the player ends up at (22,34), looking up at the road.
Interstellar_Pewter_EventScript_BrockTrigger::
	lockall
	setvar VAR_TEMP_3, 1
	goto_if_set FLAG_DEFEATED_BROCK, Interstellar_Pewter_EventScript_BrockSceneOver
	goto_if_set FLAG_INTERSTELLAR_PEWTER_BROCK_MET, Interstellar_Pewter_EventScript_BrockSceneOver
	hidefollower
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 20, Interstellar_Pewter_EventScript_PlayerFrom20
	call_if_eq VAR_0x8004, 21, Interstellar_Pewter_EventScript_PlayerFrom21
	call_if_eq VAR_0x8004, 22, Interstellar_Pewter_EventScript_PlayerFrom22
	call_if_eq VAR_0x8004, 23, Interstellar_Pewter_EventScript_PlayerFrom23
	playmoncry SPECIES_CRANIDOS, CRY_MODE_ENCOUNTER
	applymovement LOCALID_INTERSTELLAR_PEWTER_CRANIDOS, Interstellar_Pewter_Movement_CranidosPaws
	waitmovement 0
	waitmoncry
	msgbox Interstellar_Pewter_Text_KidItsComing, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_PEWTER_KID, Common_Movement_ExclamationMark
	applymovement LOCALID_INTERSTELLAR_PEWTER_GRANNY, Common_Movement_ExclamationMark
	waitmovement 0
	@ It puts its head down and runs at the boy. BROCK steps into the road.
	applymovement LOCALID_INTERSTELLAR_PEWTER_CRANIDOS, Interstellar_Pewter_Movement_CranidosCharges
	applymovement LOCALID_INTERSTELLAR_PEWTER_BROCK, Interstellar_Pewter_Movement_BrockStepsIn
	waitmovement 0
	waitmovement LOCALID_INTERSTELLAR_PEWTER_CRANIDOS
	playse SE_M_HEADBUTT
	applymovement LOCALID_INTERSTELLAR_PEWTER_BROCK, Interstellar_Pewter_Movement_BrockPushedBack
	applymovement LOCALID_INTERSTELLAR_PEWTER_CRANIDOS, Interstellar_Pewter_Movement_CranidosPushes
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	waitmovement 0
	delay 30
	msgbox Interstellar_Pewter_Text_BrockEasyNow, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_PEWTER_CRANIDOS, Interstellar_Pewter_Movement_CranidosCalms
	waitmovement 0
	playmoncry SPECIES_CRANIDOS, CRY_MODE_WEAK
	waitmoncry
	msgbox Interstellar_Pewter_Text_BrockNewToMeToo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_PEWTER_BROCK, Interstellar_Pewter_Movement_BrockToPlayer
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_PEWTER_CRANIDOS, Interstellar_Pewter_Movement_CranidosFollows
	waitmovement 0
	msgbox Interstellar_Pewter_Text_BrockTheTown, MSGBOX_DEFAULT
	msgbox Interstellar_Pewter_Text_BrockComeToGym, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_PEWTER_BROCK, Interstellar_Pewter_Movement_BrockLeaves
	applymovement LOCALID_INTERSTELLAR_PEWTER_CRANIDOS, Interstellar_Pewter_Movement_CranidosLeaves
	waitmovement 0
	removeobject LOCALID_INTERSTELLAR_PEWTER_BROCK
	removeobject LOCALID_INTERSTELLAR_PEWTER_CRANIDOS
	setflag FLAG_INTERSTELLAR_HIDE_PEWTER_BROCK
	setflag FLAG_INTERSTELLAR_PEWTER_BROCK_MET
Interstellar_Pewter_EventScript_BrockSceneOver::
	releaseall
	end

Interstellar_Pewter_EventScript_PlayerFrom20::
	applymovement LOCALID_PLAYER, Interstellar_Pewter_Movement_PlayerFrom20
	waitmovement 0
	return

Interstellar_Pewter_EventScript_PlayerFrom21::
	applymovement LOCALID_PLAYER, Interstellar_Pewter_Movement_PlayerFrom21
	waitmovement 0
	return

Interstellar_Pewter_EventScript_PlayerFrom22::
	applymovement LOCALID_PLAYER, Interstellar_Pewter_Movement_PlayerFrom22
	waitmovement 0
	return

Interstellar_Pewter_EventScript_PlayerFrom23::
	applymovement LOCALID_PLAYER, Interstellar_Pewter_Movement_PlayerFrom23
	waitmovement 0
	return

Interstellar_Pewter_EventScript_Brock::
	msgbox Interstellar_Pewter_Text_BrockComeToGym, MSGBOX_NPC
	end

Interstellar_Pewter_EventScript_Kid::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_BROCK, Interstellar_Pewter_EventScript_KidBadge
	goto_if_unset FLAG_INTERSTELLAR_PEWTER_BROCK_MET, Interstellar_Pewter_EventScript_KidWaiting
	msgbox Interstellar_Pewter_Text_KidAfter, MSGBOX_DEFAULT
	release
	end

Interstellar_Pewter_EventScript_KidWaiting::
	msgbox Interstellar_Pewter_Text_KidWaiting, MSGBOX_DEFAULT
	release
	end

Interstellar_Pewter_EventScript_KidBadge::
	msgbox Interstellar_Pewter_Text_KidBadge, MSGBOX_DEFAULT
	release
	end

Interstellar_Pewter_EventScript_Granny::
	msgbox Interstellar_Pewter_Text_Granny, MSGBOX_NPC
	end

Interstellar_Pewter_Movement_PlayerFrom20:
	walk_up
	walk_right
	walk_right
	walk_up
	step_end

Interstellar_Pewter_Movement_PlayerFrom21:
	walk_up
	walk_right
	walk_up
	step_end

Interstellar_Pewter_Movement_PlayerFrom22:
	walk_up
	walk_up
	step_end

Interstellar_Pewter_Movement_PlayerFrom23:
	walk_up
	walk_left
	walk_up
	step_end

Interstellar_Pewter_Movement_CranidosPaws:
	walk_in_place_fast_left
	walk_in_place_fast_left
	walk_left
	walk_in_place_fast_left
	walk_in_place_fast_left
	step_end

Interstellar_Pewter_Movement_CranidosCharges:
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	step_end

Interstellar_Pewter_Movement_BrockStepsIn:
	walk_fast_down
	walk_fast_down
	face_right
	step_end

Interstellar_Pewter_Movement_BrockPushedBack:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	step_end

Interstellar_Pewter_Movement_CranidosPushes:
	walk_fast_left
	walk_in_place_fast_left
	walk_in_place_fast_left
	walk_in_place_left
	step_end

Interstellar_Pewter_Movement_CranidosCalms:
	delay_16
	walk_in_place_left
	delay_16
	emote_question_mark
	delay_16
	step_end

Interstellar_Pewter_Movement_BrockToPlayer:
	delay_16
	walk_down
	walk_right
	walk_right
	face_down
	step_end

Interstellar_Pewter_Movement_CranidosFollows:
	walk_right
	face_down
	step_end

Interstellar_Pewter_Movement_BrockLeaves:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ Out of BROCK's way first, or he walks through it.
Interstellar_Pewter_Movement_CranidosLeaves:
	walk_right
	delay_16
	delay_16
	delay_16
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

Interstellar_Pewter_Text_KidItsComing::
	.string "KID: It's coming back! BROCK!$"

Interstellar_Pewter_Text_BrockEasyNow::
	.string "BROCK: Got you. Easy, now. Easy.\p"
	.string "Nobody's chasing you.$"

Interstellar_Pewter_Text_BrockNewToMeToo::
	.string "BROCK: There we are. The snow's new\n"
	.string "to me, too.$"

Interstellar_Pewter_Text_BrockTheTown::
	.string "BROCK: You came through the forest.\n"
	.string "Then you've seen the shadow.\p"
	.string "That's an AERODACTYL. The MUSEUM had\n"
	.string "two. The night the sky broke, one of\l"
	.string "them left by the roof.\p"
	.string "They're waking up. They don't know\n"
	.string "what snow is, or a street, or a\l"
	.string "window. So they run at things.\p"
	.string "Somebody has to stand there.\p"
	.string "This little one isn't even ours. It\n"
	.string "walked out of some other town's\l"
	.string "museum. A town I've never heard of.$"

Interstellar_Pewter_Text_BrockComeToGym::
	.string "BROCK: OAK called about you. You want\n"
	.string "the road to MT. MOON, and everything\l"
	.string "that scares them comes down from it.\p"
	.string "I don't let people up there until I've\n"
	.string "stood in front of them myself.\p"
	.string "So come to the GYM, west of here.\n"
	.string "Knock the snow off first.$"

Interstellar_Pewter_Text_KidWaiting::
	.string "BROCK's in the GYM. He's got one of\n"
	.string "the old POKéMON in there with him.\p"
	.string "It's scared of the light switch.$"

Interstellar_Pewter_Text_KidAfter::
	.string "BROCK let it run right into him! He\n"
	.string "says it was only scared.\p"
	.string "…I was, too.$"

Interstellar_Pewter_Text_KidBadge::
	.string "You beat BROCK? And he's still\n"
	.string "standing?\p"
	.string "He's ALWAYS still standing.$"

Interstellar_Pewter_Text_Granny::
	.string "I paid ¥50 to see those bones, when\n"
	.string "I was a girl.\p"
	.string "They were quieter then.$"

@ The gate out to ROUTE 3 is four tiles wide, so one body cannot plug it. The
@ guard holds the middle and these triggers turn the player back on the rest.
Interstellar_Pewter_EventScript_RoadGuardTrigger::
	lockall
	goto_if_set FLAG_DEFEATED_BROCK, Interstellar_Pewter_EventScript_RoadOpen
	applymovement LOCALID_PEWTER_GYM_GUIDE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Interstellar_Pewter_Text_RoadGuard, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Interstellar_Pewter_Movement_TurnBack
	waitmovement 0
	releaseall
	end

Interstellar_Pewter_EventScript_RoadOpen::
	releaseall
	end

Interstellar_Pewter_EventScript_RoadGuard::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_BROCK, Interstellar_Pewter_EventScript_GuardStandsDown
	msgbox Interstellar_Pewter_Text_RoadGuard, MSGBOX_DEFAULT
	release
	end

Interstellar_Pewter_EventScript_GuardStandsDown::
	msgbox Interstellar_Pewter_Text_RoadGuardDone, MSGBOX_DEFAULT
	release
	end

Interstellar_Pewter_Movement_TurnBack:
	walk_left
	step_end

Interstellar_Pewter_Text_RoadGuard::
	.string "Whoa. Not that way.\p"
	.string "ROUTE 3 runs east to MT. MOON, and\n"
	.string "MT. MOON runs on to the cave where\l"
	.string "the ANCHOR sits.\p"
	.string "That thing is holding every rift\n"
	.string "in KANTO open. People have walked\l"
	.string "in there and come back wrong.\p"
	.string "BROCK is the wall this city has.\n"
	.string "Beat him, and I'll believe you can\l"
	.string "stand in front of it.\p"
	.string "Until then, nobody goes past me.$"

Interstellar_Pewter_Text_RoadGuardDone::
	.string "BOULDERBADGE. All right.\p"
	.string "Road's yours. Keep to the middle\n"
	.string "and don't touch the black seams.$"

@ Impossible to speak to this NPC from a facing dir != DIR_EAST normally, so they arent checked
@ Additionally, no movement script exists for facing DIR_SOUTH, which would necessitate walking out of bounds
PewterCity_EventScript_GymGuide::
	lock
	faceplayer
	msgbox PewterCity_Text_BrocksLookingForChallengersFollowMe
	closemessage
	playbgm MUS_FOLLOW_ME, 0
	call_if_eq VAR_FACING, DIR_EAST, PewterCity_EventScript_WalkToGymEast
	msgbox PewterCity_Text_GoTakeOnBrock
	closemessage
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GymGuideExit
	waitmovement 0
	fadedefaultbgm
	removeobject LOCALID_PEWTER_GYM_GUIDE
	clearflag FLAG_HIDE_PEWTER_CITY_GYM_GUIDE
	release
	end

PewterCity_EventScript_WalkToGymEast::
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWaitForGuideEast
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideMoveToLeadEast
	waitmovement 0
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWalkToGymEast
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideWalkToGymEast
	waitmovement 0
	return

@ Unused
PewterCity_EventScript_WalkToGymWest::
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWaitForGuideWest
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideMoveToLeadWest
	waitmovement 0
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWalkToGymWest
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideWalkToGymWest
	waitmovement 0
	return

@ Unused
PewterCity_EventScript_WalkToGymNorth::
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWaitForGuideNorth
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideMoveToLeadNorth
	waitmovement 0
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWalkToGymNorth
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideWalkToGymNorth
	waitmovement 0
	return

.macro walk_to_gym
	walk_left
	walk_left
	walk_left
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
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
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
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
.endm

.macro walk_to_gym_alt
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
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
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
.endm

PewterCity_Movement_PlayerWaitForGuideEast::
	delay_16
	delay_16
	delay_4
	walk_in_place_faster_down
	step_end

PewterCity_Movement_PlayerWalkToGymEast::
	walk_down
	walk_to_gym
	step_end

PewterCity_Movement_PlayerWaitForGuideWest::
	delay_16
	step_end

PewterCity_Movement_PlayerWalkToGymWest::
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_to_gym_alt
	step_end

PewterCity_Movement_PlayerWaitForGuideNorth::
	delay_16
	step_end

PewterCity_Movement_PlayerWalkToGymNorth::
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_to_gym_alt
	step_end

PewterCity_Movement_GuideMoveToLeadEast::
	walk_down
	walk_left
	walk_in_place_faster_up
	walk_in_place_up
	step_end

PewterCity_Movement_GuideWalkToGymEast::
	walk_to_gym
	walk_right
	walk_in_place_faster_left
	step_end

PewterCity_Movement_GuideMoveToLeadWest::
	walk_in_place_right
	step_end

PewterCity_Movement_GuideWalkToGymWest::
	walk_left
	walk_left
	walk_left
	walk_left
	walk_to_gym_alt
	walk_right
	walk_in_place_faster_left
	step_end

PewterCity_Movement_GuideMoveToLeadNorth::
	walk_in_place_down
	step_end

PewterCity_Movement_GuideWalkToGymNorth::
	walk_left
	walk_left
	walk_left
	walk_left
	walk_to_gym_alt
	walk_right
	walk_in_place_faster_left
	step_end

PewterCity_Movement_GymGuideExit::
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

PewterCity_EventScript_GymGuideTriggerTop::
	lockall
	setvar VAR_TEMP_1, 0
	goto PewterCity_EventScript_GymGuideTrigger
	end

PewterCity_EventScript_GymGuideTriggerMid::
	lockall
	setvar VAR_TEMP_1, 1
	goto PewterCity_EventScript_GymGuideTrigger
	end

PewterCity_EventScript_GymGuideTriggerBottom::
	lockall
	setvar VAR_TEMP_1, 2
	goto PewterCity_EventScript_GymGuideTrigger
	end

@ This trigger is inaccessible and its corresponding movement script isnt linked
PewterCity_EventScript_GymGuideTriggerRight::
	lockall
	setvar VAR_TEMP_1, 3
	goto PewterCity_EventScript_GymGuideTrigger
	end

PewterCity_EventScript_GymGuideTrigger::
	textcolor NPC_TEXT_COLOR_MALE
	msgbox PewterCity_Text_BrocksLookingForChallengersFollowMe
	closemessage
	playbgm MUS_FOLLOW_ME, 0
	call_if_eq VAR_TEMP_1, 0, PewterCity_EventScript_WalkToGymTop
	call_if_eq VAR_TEMP_1, 1, PewterCity_EventScript_WalkToGymMid
	call_if_eq VAR_TEMP_1, 2, PewterCity_EventScript_WalkToGymBottom
	msgbox PewterCity_Text_GoTakeOnBrock
	closemessage
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GymGuideExit
	waitmovement 0
	fadedefaultbgm
	removeobject LOCALID_PEWTER_GYM_GUIDE
	clearflag FLAG_HIDE_PEWTER_CITY_GYM_GUIDE
	releaseall
	end

PewterCity_EventScript_WalkToGymTop::
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideMoveToLeadTop
	waitmovement 0
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWalkToGymTop
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideWalkToGymTop
	waitmovement 0
	return

PewterCity_EventScript_WalkToGymMid::
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideMoveToLeadMid
	waitmovement 0
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWalkToGymMid
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideWalkToGymMid
	waitmovement 0
	return

PewterCity_EventScript_WalkToGymBottom::
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideMoveToLeadBottom
	waitmovement 0
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWalkToGymBottom
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideWalkToGymBottom
	waitmovement 0
	return

@ Unused
PewterCity_EventScript_WalkToGymRight::
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideApproachPlayerRight
	waitmovement 0
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWalkToGymRight
	applymovement LOCALID_PEWTER_GYM_GUIDE, PewterCity_Movement_GuideWalkToGymRight
	waitmovement 0
	return

PewterCity_Movement_PlayerWalkToGymTop::
	walk_left
	walk_to_gym
	step_end

PewterCity_Movement_PlayerWalkToGymMid::
	walk_up
	walk_left
	walk_to_gym
	step_end

PewterCity_Movement_PlayerWalkToGymBottom::
	walk_up
	walk_up
	walk_left
	walk_to_gym
	step_end

PewterCity_Movement_PlayerWalkToGymRight::
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_to_gym_alt
	step_end

PewterCity_Movement_GuideMoveToLeadTop::
	walk_left
	walk_down
	walk_in_place_faster_right
	walk_in_place_right
	step_end

PewterCity_Movement_GuideMoveToLeadMid::
	walk_down
	walk_in_place_down
	step_end

PewterCity_Movement_GuideMoveToLeadBottom::
	walk_down
	walk_down
	walk_in_place_down
	step_end

PewterCity_Movement_GuideApproachPlayerRight::
	walk_down
	walk_down
	walk_right
	walk_down
	walk_right
	walk_in_place_right
	step_end

PewterCity_Movement_GuideWalkToGymTop::
	walk_to_gym
	walk_right
	walk_in_place_faster_left
	step_end

PewterCity_Movement_GuideWalkToGymMid::
	walk_left
	walk_to_gym
	walk_right
	walk_in_place_faster_left
	step_end

PewterCity_Movement_GuideWalkToGymBottom::
	walk_up
	walk_left
	walk_to_gym
	walk_right
	walk_in_place_faster_left
	step_end

PewterCity_Movement_GuideWalkToGymRight::
	walk_left
	walk_left
	walk_left
	walk_up
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_to_gym_alt
	walk_right
	walk_in_place_faster_left
	step_end

PewterCity_EventScript_Lass::
	msgbox PewterCity_Text_ClefairyCameFromMoon, MSGBOX_NPC
	end

PewterCity_EventScript_MuseumGuide::
	lock
	faceplayer
	msgbox PewterCity_Text_DidYouCheckOutMuseum, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PewterCity_EventScript_CheckedOutMuseum
	msgbox PewterCity_Text_ReallyYouHaveToGo
	closemessage
	delay 10
	playbgm MUS_FOLLOW_ME, 0
	call_if_eq VAR_FACING, DIR_NORTH, PewterCity_EventScript_LeadToMuseumNorth
	call_if_eq VAR_FACING, DIR_SOUTH, PewterCity_EventScript_LeadToMuseumSouth
	call_if_eq VAR_FACING, DIR_WEST, PewterCity_EventScript_LeadToMuseumWest
	call_if_eq VAR_FACING, DIR_EAST, PewterCity_EventScript_LeadToMuseumEast
	msgbox PewterCity_Text_ThisIsTheMuseum
	closemessage
	delay 10
	applymovement LOCALID_PEWTER_MUSEUM_GUIDE, PewterCity_Movement_MuseumGuideExit
	waitmovement 0
	fadedefaultbgm
	removeobject LOCALID_PEWTER_MUSEUM_GUIDE
	clearflag FLAG_HIDE_PEWTER_MUSEUM_GUIDE
	release
	end

PewterCity_EventScript_LeadToMuseumNorth::
	applymovement LOCALID_PEWTER_MUSEUM_GUIDE, PewterCity_Movement_GuideWalkToMuseumNorth
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWalkToMuseumNorth
	waitmovement 0
	return

PewterCity_EventScript_LeadToMuseumSouth::
	applymovement LOCALID_PEWTER_MUSEUM_GUIDE, PewterCity_Movement_GuideWalkToMuseumSouth
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWalkToMuseumSouth
	waitmovement 0
	return

PewterCity_EventScript_LeadToMuseumWest::
	applymovement LOCALID_PEWTER_MUSEUM_GUIDE, PewterCity_Movement_GuideWalkToMuseumWest
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWalkToMuseumWest
	waitmovement 0
	return

PewterCity_EventScript_LeadToMuseumEast::
	applymovement LOCALID_PEWTER_MUSEUM_GUIDE, PewterCity_Movement_GuideWalkToMuseumEast
	applymovement LOCALID_PLAYER, PewterCity_Movement_PlayerWalkToMuseumEast
	waitmovement 0
	return

PewterCity_EventScript_CheckedOutMuseum::
	msgbox PewterCity_Text_WerentThoseFossilsAmazing
	release
	end

.macro walk_to_museum
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
.endm

.macro walk_to_museum_south
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
.endm

PewterCity_Movement_PlayerWalkToMuseumNorth::
	walk_up
	walk_to_museum
	delay_8
	walk_in_place_faster_up
	step_end

PewterCity_Movement_GuideWalkToMuseumNorth::
	walk_to_museum
	walk_left
	walk_in_place_faster_up
	step_end

PewterCity_Movement_PlayerWalkToMuseumSouth::
	delay_16
	delay_16
	walk_left
	walk_to_museum_south
	delay_8
	walk_in_place_faster_up
	step_end

PewterCity_Movement_GuideWalkToMuseumSouth::
	walk_left
	walk_up
	walk_to_museum_south
	walk_left
	walk_in_place_faster_up
	step_end

PewterCity_Movement_PlayerWalkToMuseumWest::
	walk_left
	walk_to_museum
	delay_8
	walk_in_place_faster_up
	step_end

PewterCity_Movement_GuideWalkToMuseumWest::
	walk_to_museum
	walk_left
	walk_in_place_faster_up
	step_end

PewterCity_Movement_PlayerWalkToMuseumEast::
	walk_right
	walk_to_museum
	delay_8
	walk_in_place_faster_up
	step_end

PewterCity_Movement_GuideWalkToMuseumEast::
	walk_to_museum
	walk_left
	walk_in_place_faster_up
	step_end

PewterCity_Movement_MuseumGuideExit::
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

PewterCity_EventScript_FatMan::
	lock
	faceplayer
	famechecker FAMECHECKER_BROCK, 2
	msgbox PewterCity_Text_BrockOnlySeriousTrainerHere
	release
	end

PewterCity_EventScript_BugCatcher::
	lock
	faceplayer
	msgbox PewterCity_Text_DoYouKnowWhatImDoing, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PewterCity_EventScript_KnowWhatTheyreDoing
	msgbox PewterCity_Text_SprayingRepelToKeepWildMonsOut
	release
	end

PewterCity_EventScript_KnowWhatTheyreDoing::
	msgbox PewterCity_Text_ThatsRightItsHardWork
	release
	end

PewterCity_EventScript_TrainerTips::
	msgbox PewterCity_Text_TrainerTipsEarningEXP, MSGBOX_SIGN
	end

PewterCity_EventScript_PoliceNotice::
	msgbox PewterCity_Text_CallPoliceIfInfoOnThieves, MSGBOX_SIGN
	end

PewterCity_EventScript_MuseumSign::
	msgbox PewterCity_Text_MuseumOfScience, MSGBOX_SIGN
	end

PewterCity_EventScript_GymSign::
	lockall
	famechecker FAMECHECKER_BROCK, 0
	msgbox PewterCity_Text_GymSign
	releaseall
	end

PewterCity_EventScript_CitySign::
	msgbox PewterCity_Text_CitySign, MSGBOX_SIGN
	end


@ Unused
PewterCity_Movement_WalkInPlaceLeft::
	walk_in_place_left
	step_end

Text_DreamEaterTeach::
	.string "Yawn!\n"
	.string "I must have dozed off in the rain.\p"
	.string "I had this weird dream about\n"
	.string "a DROWZEE eating my dream.\p"
	.string "And…\n"
	.string "I learned how to eat dreams…\p"
	.string "Oogh, this is too spooky!\p"
	.string "Let me teach it to a POKéMON so\n"
	.string "I can forget about it!$"

Text_DreamEaterDeclined::
	.string "…Snore…$"

Text_DreamEaterWhichMon::
	.string "Which POKéMON wants to learn\n"
	.string "DREAM EATER?$"

Text_DreamEaterTaught::
	.string "…ZZZ…\n"
	.string "I…can't eat…anymore…$"

PewterCity_Text_ClefairyCameFromMoon::
	.string "CLEFAIRY came from the moon. That's\n"
	.string "what the rumor is.\p"
	.string "Last winter I'd have laughed. Now I'd\n"
	.string "only ask which moon.$"

PewterCity_Text_BrockOnlySeriousTrainerHere::
	.string "There aren't many serious\n"
	.string "TRAINERS here. BROCK isn't like\l"
	.string "the rest, not one bit.\p"
	.string "He hasn't slept since the fossils woke\n"
	.string "up. One was afraid of the snow. He sat\l"
	.string "with it all night.$"

PewterCity_Text_DidYouCheckOutMuseum::
	.string "Did you check out the MUSEUM?$"

PewterCity_Text_WerentThoseFossilsAmazing::
	.string "Weren't those fossils from\n"
	.string "MT. MOON amazing?\p"
	.string "One of them looked back at me.$"

PewterCity_Text_ReallyYouHaveToGo::
	.string "Really?\n"
	.string "You absolutely have to go!$"

PewterCity_Text_ThisIsTheMuseum::
	.string "This is it, the MUSEUM.\p"
	.string "You have to pay to get in, but it's\n"
	.string "worth it. See you around!$"

PewterCity_Text_DoYouKnowWhatImDoing::
	.string "Psssst!\n"
	.string "Do you know what I'm doing?$"

PewterCity_Text_ThatsRightItsHardWork::
	.string "That's right!\n"
	.string "It's hard work!$"

PewterCity_Text_SprayingRepelToKeepWildMonsOut::
	.string "I'm spraying REPEL to keep wild POKéMON\n"
	.string "out of my garden!\p"
	.string "The tulips came up from a spring\n"
	.string "we haven't had yet. I'd like to\l"
	.string "see it through.$"

PewterCity_Text_BrocksLookingForChallengersFollowMe::
	.string "You're a TRAINER, right?\p"
	.string "BROCK's looking for new\n"
	.string "challengers. Follow me!$"

PewterCity_Text_GoTakeOnBrock::
	.string "If you have the right stuff,\n"
	.string "go take on BROCK!$"

PewterCity_Text_TrainerTipsEarningEXP::
	.string "TRAINER TIPS\p"
	.string "All POKéMON that appear in battle,\n"
	.string "however briefly, earn EXP Points.$"

PewterCity_Text_CallPoliceIfInfoOnThieves::
	.string "NOTICE!\p"
	.string "The MUSEUM's fossils are awake.\n"
	.string "Please do not chase them.\p"
	.string "Call the PEWTER POLICE if one\n"
	.string "follows you home.$"

PewterCity_Text_MuseumOfScience::
	.string "PEWTER MUSEUM OF SCIENCE$"

PewterCity_Text_GymSign::
	.string "PEWTER CITY POKéMON GYM\n"
	.string "LEADER: BROCK\l"
	.string "The Rock-Solid POKéMON TRAINER!$"

PewterCity_Text_CitySign::
	.string "PEWTER CITY\n"
	.string "A Stone Gray City\p"
	.string "Someone has added: “Snow not included.”$"

PewterCity_Text_OhPlayer::
	.string "Oh, {PLAYER}{KUN}!$"

PewterCity_Text_AskedToDeliverThis::
	.string "I'm glad I caught up to you.\n"
	.string "I'm PROF. OAK's AIDE.\p"
	.string "I've been asked to deliver this,\n"
	.string "so here you go.$"

PewterCity_Text_ReceivedRunningShoesFromAide::
	.string "{PLAYER} received the\n"
	.string "RUNNING SHOES from the AIDE.$"

PewterCity_Text_SwitchedShoesWithRunningShoes::
	.string "{PLAYER} switched shoes with the\n"
	.string "RUNNING SHOES.$"

PewterCity_Text_ExplainRunningShoes::
	.string "Press the B Button to run.\n"
	.string "But only where there's room to run!$"

PewterCity_Text_MustBeGoingBackToLab::
	.string "Well, I must be going back to\n"
	.string "the LAB.\p"
	.string "Bye-bye!$"

PewterCity_Text_RunningShoesLetterFromMom::
	.string "There's a letter attached…\p"
	.string "Dear {PLAYER},\p"
	.string "Here is a pair of RUNNING SHOES\n"
	.string "for my beloved challenger.\p"
	.string "Remember, I'll always cheer for\n"
	.string "you! Don't ever give up!\p"
	.string "From Mom$"
