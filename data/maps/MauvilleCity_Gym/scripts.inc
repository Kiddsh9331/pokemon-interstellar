MauvilleCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_Gym_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, MauvilleCity_Gym_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MauvilleCity_Gym_OnFrame
	.byte 0

@ Interstellar: during the blackout (state 9) nobody battles for a badge here.
@ The gym's trainers are the city's battery: three of them crank dynamos, two
@ check whoever wants to go down, and WATTSON waits on the service lift. The
@ DYNAMO BADGE is won at the generator in NEW MAUVILLE. The electric barriers
@ are gone from the layout for good.
MauvilleCity_Gym_OnTransition:
	setvar VAR_TEMP_B, 1
	setvar VAR_TEMP_A, 0
	call_if_eq VAR_INTERSTELLAR_STATE, 9, Interstellar_MauvilleGym_EventScript_DarkIfUnseen
	call Interstellar_Mauville_EventScript_IndoorPower
	call_if_lt VAR_INTERSTELLAR_STATE, 12, Interstellar_MauvilleGym_EventScript_ArmLift
	clearflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
	call_if_eq VAR_INTERSTELLAR_STATE, 10, Interstellar_MauvilleGym_EventScript_WattsonIsBelow
	call_if_eq VAR_INTERSTELLAR_STATE, 11, Interstellar_MauvilleGym_EventScript_WattsonIsBelow
	call_if_ge VAR_INTERSTELLAR_STATE, 12, Interstellar_MauvilleGym_EventScript_CrewAtRest
	call_if_eq VAR_INTERSTELLAR_MAUVILLE_SCENE, 13, Interstellar_MauvilleGym_EventScript_CrewComesRunning
	end

@ The lift is coming up: the crew waits just out of sight, below the platform.
Interstellar_MauvilleGym_EventScript_CrewComesRunning::
	setobjectxyperm 2, 5, 9
	setobjectxyperm 3, 4, 9
	setobjectxyperm 5, 4, 10
	setobjectxyperm 7, 5, 10
	setobjectmovementtype 2, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype 3, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype 5, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype 7, MOVEMENT_TYPE_FACE_UP
	return

@ Someone who slipped past the scene in the street, or an older save.
Interstellar_MauvilleGym_EventScript_DarkIfUnseen::
	setflag FLAG_INTERSTELLAR_MAUVILLE_BLACKOUT_SEEN
	setflag FLAG_INTERSTELLAR_MAUVILLE_DARK
	return

Interstellar_MauvilleGym_EventScript_ArmLift::
	setvar VAR_TEMP_A, 1
	return

Interstellar_MauvilleGym_EventScript_WattsonIsBelow::
	setflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
	return

Interstellar_MauvilleGym_EventScript_CrewAtRest::
	setweather WEATHER_NONE
	setobjectmovementtype 3, MOVEMENT_TYPE_LOOK_AROUND
	setobjectmovementtype 5, MOVEMENT_TYPE_LOOK_AROUND
	setobjectmovementtype 7, MOVEMENT_TYPE_LOOK_AROUND
	return

MauvilleCity_Gym_OnLoad:
	call_if_lt VAR_INTERSTELLAR_STATE, 12, Interstellar_Mauville_EventScript_LayCable
	end

MauvilleCity_Gym_OnFrame:
	map_script_2 VAR_TEMP_B, 0, Interstellar_MauvilleGym_EventScript_Reload
	map_script_2 VAR_INTERSTELLAR_MAUVILLE_SCENE, 13, Interstellar_MauvilleGym_EventScript_BackUp
	.2byte 0

@ See Interstellar_Mauville_EventScript_ReloadCity.
Interstellar_MauvilleGym_EventScript_Reload::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	warpsilent MAP_MAUVILLE_CITY_GYM, VAR_0x8004, VAR_0x8005
	waitstate
	releaseall
	end

@ WATTSON's platform is the service lift.
Interstellar_MauvilleGym_EventScript_LiftPlate::
	lockall
	goto_if_ge VAR_INTERSTELLAR_STATE, 10, Interstellar_MauvilleGym_EventScript_RideAlone
	goto Interstellar_MauvilleGym_EventScript_WattsonReady

Interstellar_MauvilleGym_EventScript_WattsonReady::
	applymovement 1, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	call_if_unset FLAG_INTERSTELLAR_MAUVILLE_LIFT_OPEN, Interstellar_MauvilleGym_EventScript_WattsonExplains
	msgbox Interstellar_MauvilleGym_Text_Ready, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Interstellar_MauvilleGym_EventScript_RideWithWattson
	msgbox Interstellar_MauvilleGym_Text_NotReady, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

Interstellar_MauvilleGym_EventScript_WattsonExplains::
	msgbox Interstellar_MauvilleGym_Text_WattsonExplains, MSGBOX_DEFAULT
	setflag FLAG_INTERSTELLAR_MAUVILLE_LIFT_OPEN
	return

Interstellar_MauvilleGym_EventScript_RideWithWattson::
	msgbox Interstellar_MauvilleGym_Text_HoldOn, MSGBOX_DEFAULT
	closemessage
	setvar VAR_INTERSTELLAR_STATE, 10
	setvar VAR_INTERSTELLAR_MAUVILLE_SCENE, 1
	goto Interstellar_MauvilleGym_EventScript_LiftDrops

Interstellar_MauvilleGym_EventScript_RideAlone::
	msgbox Interstellar_MauvilleGym_Text_RideDown, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Interstellar_MauvilleGym_EventScript_RideAloneNow
	closemessage
	releaseall
	end

Interstellar_MauvilleGym_EventScript_RideAloneNow::
	closemessage
	setvar VAR_INTERSTELLAR_MAUVILLE_SCENE, 2
	goto Interstellar_MauvilleGym_EventScript_LiftDrops

Interstellar_MauvilleGym_EventScript_LiftDrops::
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

@ Back up with the badge.
Interstellar_MauvilleGym_EventScript_BackUp::
	lockall
	setvar VAR_INTERSTELLAR_MAUVILLE_SCENE, 0
	delay 20
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Interstellar_MauvilleGym_Movement_CameraToCrew
	applymovement 2, Interstellar_MauvilleGym_Movement_ShawnRunsUp
	applymovement 3, Interstellar_MauvilleGym_Movement_VivianRunsUp
	applymovement 5, Interstellar_MauvilleGym_Movement_KirkRunsUp
	applymovement 7, Interstellar_MauvilleGym_Movement_AngeloRunsUp
	waitmovement 0
	playse SE_APPLAUSE
	applymovement 2, Interstellar_Mauville_Movement_Cheer
	applymovement 3, Interstellar_Mauville_Movement_Cheer
	applymovement 5, Interstellar_Mauville_Movement_Cheer
	applymovement 7, Interstellar_Mauville_Movement_Cheer
	waitmovement 0
	msgbox Interstellar_MauvilleGym_Text_CrewCheers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, Interstellar_MauvilleGym_Movement_CameraBack
	applymovement 5, Interstellar_MauvilleGym_Movement_KirkGoes
	applymovement 7, Interstellar_MauvilleGym_Movement_AngeloGoes
	waitmovement 0
	special RemoveCameraObject
	applymovement 1, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox Interstellar_MauvilleGym_Text_WattsonOnToFlannery, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Interstellar_MauvilleGym_Movement_CameraToCrew:
	walk_slow_down
	walk_slow_down
	step_end

Interstellar_MauvilleGym_Movement_CameraBack:
	walk_up
	walk_up
	step_end

Interstellar_MauvilleGym_Movement_ShawnRunsUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_in_place_faster_up
	step_end

Interstellar_MauvilleGym_Movement_VivianRunsUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_in_place_faster_up
	step_end

Interstellar_MauvilleGym_Movement_KirkRunsUp:
	delay_16
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Interstellar_MauvilleGym_Movement_AngeloRunsUp:
	delay_16
	delay_8
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

@ Out of the aisle again, it is only two tiles wide.
Interstellar_MauvilleGym_Movement_KirkGoes:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_in_place_faster_right
	step_end

Interstellar_MauvilleGym_Movement_AngeloGoes:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_in_place_faster_left
	step_end

MauvilleCity_Gym_EventScript_Wattson::
	lock
	faceplayer
	goto_if_lt VAR_INTERSTELLAR_STATE, 12, Interstellar_MauvilleGym_EventScript_WattsonReady
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_Gym_EventScript_WattsonRematch
	goto_if_unset FLAG_RECEIVED_TM_SHOCK_WAVE, MauvilleCity_Gym_EventScript_GiveShockWave2
	goto_if_unset FLAG_BADGE04_GET, Interstellar_MauvilleGym_EventScript_WattsonPointsOn
	msgbox MauvilleCity_Gym_Text_WattsonPostBattle, MSGBOX_DEFAULT
	release
	end

Interstellar_MauvilleGym_EventScript_WattsonPointsOn::
	msgbox Interstellar_MauvilleGym_Text_WattsonPointsOn, MSGBOX_DEFAULT
	release
	end

MauvilleCity_Gym_EventScript_GiveShockWave2::
	giveitem ITEM_TM_SHOCK_WAVE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox MauvilleCity_Gym_Text_ExplainShockWave, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_SHOCK_WAVE
	release
	end

MauvilleCity_Gym_EventScript_GiveShockWave::
	giveitem ITEM_TM_SHOCK_WAVE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox MauvilleCity_Gym_Text_ExplainShockWave, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_SHOCK_WAVE
	return

MauvilleCity_Gym_EventScript_WattsonRematch::
	trainerbattle_rematch_double TRAINER_LEADER_WATTSON, MauvilleCity_Gym_Text_WattsonPreRematch, MauvilleCity_Gym_Text_WattsonRematchDefeat, MauvilleCity_Gym_Text_WattsonRematchNeedTwoMons
	msgbox MauvilleCity_Gym_Text_WattsonPostRematch, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE03_GET, MauvilleCity_Gym_EventScript_GymStatueCertified
	goto MauvilleCity_Gym_EventScript_GymStatue
	end

MauvilleCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE03_GET, MauvilleCity_Gym_EventScript_GymStatueCertified
	goto MauvilleCity_Gym_EventScript_GymStatue
	end

MauvilleCity_Gym_EventScript_GymStatueCertified::
	msgbox MauvilleCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

MauvilleCity_Gym_EventScript_GymStatue::
	msgbox MauvilleCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

MauvilleCity_Gym_EventScript_Ben::
	trainerbattle_single TRAINER_INTERSTELLAR_GYM_BEN, MauvilleCity_Gym_Text_BenIntro, MauvilleCity_Gym_Text_BenDefeat
	msgbox MauvilleCity_Gym_Text_BenPostBattle, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_Shawn::
	trainerbattle_single TRAINER_INTERSTELLAR_GYM_SHAWN, MauvilleCity_Gym_Text_ShawnIntro, MauvilleCity_Gym_Text_ShawnDefeat
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, MauvilleCity_Gym_EventScript_ShawnLightsOn
	msgbox MauvilleCity_Gym_Text_ShawnPostBattle, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_ShawnLightsOn::
	msgbox MauvilleCity_Gym_Text_ShawnLightsOn, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_Kirk::
	goto_if_lt VAR_INTERSTELLAR_STATE, 12, MauvilleCity_Gym_EventScript_KirkCranking
	trainerbattle_single TRAINER_INTERSTELLAR_GYM_KIRK, MauvilleCity_Gym_Text_KirkIntro, MauvilleCity_Gym_Text_KirkDefeat
	msgbox MauvilleCity_Gym_Text_KirkPostBattle, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_KirkCranking::
	msgbox MauvilleCity_Gym_Text_KirkCranking, MSGBOX_NPC
	end

MauvilleCity_Gym_EventScript_Vivian::
	goto_if_lt VAR_INTERSTELLAR_STATE, 12, MauvilleCity_Gym_EventScript_VivianCranking
	trainerbattle_single TRAINER_INTERSTELLAR_GYM_VIVIAN, MauvilleCity_Gym_Text_VivianIntro, MauvilleCity_Gym_Text_VivianDefeat
	msgbox MauvilleCity_Gym_Text_VivianPostBattle, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_VivianCranking::
	msgbox MauvilleCity_Gym_Text_VivianCranking, MSGBOX_NPC
	end

MauvilleCity_Gym_EventScript_Angelo::
	goto_if_lt VAR_INTERSTELLAR_STATE, 12, MauvilleCity_Gym_EventScript_AngeloCranking
	trainerbattle_single TRAINER_INTERSTELLAR_GYM_ANGELO, MauvilleCity_Gym_Text_AngeloIntro, MauvilleCity_Gym_Text_AngeloDefeat
	msgbox MauvilleCity_Gym_Text_AngeloPostBattle, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_AngeloCranking::
	msgbox MauvilleCity_Gym_Text_AngeloCranking, MSGBOX_NPC
	end

Interstellar_MauvilleGym_EventScript_Magnemite::
	lock
	faceplayer
	playmoncry SPECIES_MAGNEMITE, CRY_MODE_NORMAL
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, Interstellar_MauvilleGym_EventScript_MagnemiteRests
	msgbox Interstellar_MauvilleGym_Text_MagnemiteWorks, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Interstellar_MauvilleGym_EventScript_MagnemiteRests::
	msgbox Interstellar_MauvilleGym_Text_MagnemiteRests, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MauvilleCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, MauvilleCity_Gym_EventScript_GymGuidePostVictory
	msgbox MauvilleCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

MauvilleCity_Gym_EventScript_GymGuidePostVictory::
	msgbox MauvilleCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

MauvilleCity_Gym_Text_BenIntro:
	.string "Stop there! Two went down already and\n"
	.string "came back up on their hands!\p"
	.string "WATTSON says nobody rides the lift who\n"
	.string "can't stand up to ME first!$"

MauvilleCity_Gym_Text_BenDefeat:
	.string "You can stand. You can really stand!$"

MauvilleCity_Gym_Text_BenPostBattle:
	.string "The two we sent down? They're fine.\n"
	.string "Their POKéMON were asleep before they\l"
	.string "threw the first ball.\p"
	.string "Something down there bites back.$"

MauvilleCity_Gym_Text_ShawnIntro:
	.string "Last check, and it's a real one.\p"
	.string "I hold this cable up. If you can knock\n"
	.string "me down, you can go down. Fair?$"

MauvilleCity_Gym_Text_ShawnDefeat:
	.string "Down I go. Down YOU go.$"

MauvilleCity_Gym_Text_ShawnPostBattle:
	.string "The lift's right behind me. The old\n"
	.string "man's been at the lever for ten\l"
	.string "minutes.\p"
	.string "He laughs louder when he's worried.\n"
	.string "You'll hear.$"

MauvilleCity_Gym_Text_ShawnLightsOn:
	.string "The lift's right behind me. Nobody has\n"
	.string "touched the lever since you came up.\p"
	.string "The old man still laughs. Just not\n"
	.string "as loud. That's how I know.$"

MauvilleCity_Gym_Text_KirkIntro:
	.string "No more cranking! My arms want a\n"
	.string "different kind of electric!$"

MauvilleCity_Gym_Text_KirkDefeat:
	.string "Plugged in, amped up, over-driven! And\n"
	.string "out!$"

MauvilleCity_Gym_Text_KirkPostBattle:
	.string "I wrote it on the crank. It has one\n"
	.string "verse. It goes round and round.$"

MauvilleCity_Gym_Text_KirkCranking:
	.string "Round and round! That's the CENTER's\n"
	.string "incubator I'm holding up, whoa-yeah!\p"
	.string "If I stop, the nurse shouts across the\n"
	.string "street. If she shouts, I crank.$"

MauvilleCity_Gym_Text_VivianIntro:
	.string "Now that my hands are free, how about\n"
	.string "a proper gym battle?$"

MauvilleCity_Gym_Text_VivianDefeat:
	.string "Shocking. In a good way.$"

MauvilleCity_Gym_Text_VivianPostBattle:
	.string "My arms still go round when I sleep.\n"
	.string "MAGNEMITE thinks it's a game.$"

MauvilleCity_Gym_Text_VivianCranking:
	.string "This one is the healing machine. That's\n"
	.string "why it's me. I don't stop.\p"
	.string "We're the gym's trainers. Tonight we're\n"
	.string "its battery.$"

MauvilleCity_Gym_Text_AngeloIntro:
	.string "The lights are back, and I LOVE shiny\n"
	.string "things! Battle me!$"

MauvilleCity_Gym_Text_AngeloDefeat:
	.string "Oh… My eyes are frazzled…$"

MauvilleCity_Gym_Text_AngeloPostBattle:
	.string "WATTSON's forehead shines again. All is\n"
	.string "right in MAUVILLE.$"

MauvilleCity_Gym_Text_AngeloCranking:
	.string "I crank, and somewhere a lamp gets\n"
	.string "shiny. I can't see it from here.\p"
	.string "People tell me it's nice.$"

MauvilleCity_Gym_Text_GymGuideAdvice:
	.string "Hey, how's it going, CHAMPION-bound\n"
	.string "{PLAYER}?\p"
	.string "No gym battle tonight. No traps, no\n"
	.string "beams. Every spark in the house goes\l"
	.string "down this cable to the CENTER.\p"
	.string "WATTSON's on his platform at the back.\n"
	.string "It's the service lift. It always was.\p"
	.string "ELECTRIC types bite. GROUND types\n"
	.string "laugh. That still holds, wherever he\l"
	.string "fights you.$"

MauvilleCity_Gym_Text_GymGuidePostVictory:
	.string "Whoa, you're electrifying!\p"
	.string "You went down for a badge and came up\n"
	.string "with a city!$"

Interstellar_MauvilleGym_Text_WattsonExplains:
	.string "WATTSON: There you are! See my crew?\n"
	.string "Those are gym trainers. Tonight\l"
	.string "they're a battery.\p"
	.string "That buys the CENTER its lamps. For an\n"
	.string "hour. Maybe two, KIRK has good arms.\p"
	.string "The generator's straight below us, in\n"
	.string "NEW MAUVILLE. Something from the rift\l"
	.string "has its straw in her.\p"
	.string "I can hold the breakers, or I can deal\n"
	.string "with visitors. I can't do both. That's\l"
	.string "the pair of hands.$"

Interstellar_MauvilleGym_Text_Ready:
	.string "WATTSON: One lift, one way down. Ready,\n"
	.string "kid?$"

Interstellar_MauvilleGym_Text_NotReady:
	.string "WATTSON: Then the CENTER first! It's\n"
	.string "at the other end of the cable! I'll keep\l"
	.string "my hand on the lever.$"

Interstellar_MauvilleGym_Text_HoldOn:
	.string "WATTSON: WAHAHAHA! Hold on to your\n"
	.string "hat!$"

Interstellar_MauvilleGym_Text_RideDown:
	.string "The lift hums under your feet.\p"
	.string "Ride down to NEW MAUVILLE?$"

Interstellar_MauvilleGym_Text_CrewCheers:
	.string "SHAWN: It's holding! Nobody's cranking,\n"
	.string "and it's HOLDING!\p"
	.string "VIVIAN: I can't feel my arms! It's\n"
	.string "wonderful!\p"
	.string "KIRK: Nine hours, one song. Tonight I\n"
	.string "finally get to stop singing it.$"

Interstellar_MauvilleGym_Text_WattsonOnToFlannery:
	.string "WATTSON: Lamps come back in blocks.\n"
	.string "The gym first, the streets last.\p"
	.string "So go out the front. Best seat in the\n"
	.string "house, and you paid for it.\p"
	.string "And then get up that mountain, kid.\n"
	.string "FLANNERY's in LAVARIDGE. The rift took\l"
	.string "her volcano and left her a garden.\p"
	.string "North out of town, up ROUTE 111. Then\n"
	.string "west, ROUTE 112, to the cable car.\p"
	.string "It runs on my grid. So as of tonight, it\n"
	.string "runs!$"

Interstellar_MauvilleGym_Text_WattsonPointsOn:
	.string "WATTSON: Wahahahah! Still here,\n"
	.string "youngster?\p"
	.string "North up ROUTE 111, then west on ROUTE\n"
	.string "112. Ride the cable car over the\l"
	.string "mountain.\p"
	.string "FLANNERY will pretend she isn't glad of\n"
	.string "a challenger. She is.$"

Interstellar_MauvilleGym_Text_MagnemiteWorks:
	.string "MAGNEMITE pushes a little lightning\n"
	.string "into the cable. Then a little more.$"

Interstellar_MauvilleGym_Text_MagnemiteRests:
	.string "MAGNEMITE hums. It is off duty.$"

MauvilleCity_Gym_Text_ReceivedDynamoBadge:
	.string "{PLAYER} received the DYNAMO BADGE\n"
	.string "from WATTSON.$"

MauvilleCity_Gym_Text_ExplainDynamoBadgeTakeThis:
	.string "With the DYNAMO BADGE, POKéMON can\n"
	.string "use ROCK SMASH out of battle.\p"
	.string "And, it will make your POKéMON a little\n"
	.string "bit faster, too.\p"
	.string "Hmm…\n"
	.string "You should take this, too!$"

MauvilleCity_Gym_Text_ExplainShockWave:
	.string "That TM34 there contains SHOCK WAVE.\p"
	.string "It's a trustworthy move that never\n"
	.string "misses! You can count on it!\p"
	.string "… … … … … …$"

MauvilleCity_Gym_Text_WattsonPostBattle:
	.string "I swell with optimism, seeing a promising\n"
	.string "young TRAINER like you!$"

MauvilleCity_Gym_Text_GymStatue:
	.string "MAUVILLE CITY POKéMON GYM$"

MauvilleCity_Gym_Text_GymStatueCertified:
	.string "MAUVILLE CITY POKéMON GYM\p"
	.string "WATTSON'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

MauvilleCity_Gym_Text_WattsonPreRematch:
	.string "WATTSON: Ah-ha! Here at last!\n"
	.string "I know what you want.\l"
	.string "You want to battle my POKéMON!\p"
	.string "Wahahahaha!\p"
	.string "I'll make sparks fly from you!\n"
	.string "Don't say I didn't warn you!$"

MauvilleCity_Gym_Text_WattsonRematchDefeat:
	.string "Oof…\n"
	.string "Our batteries ran dry…$"

MauvilleCity_Gym_Text_WattsonPostRematch:
	.string "WATTSON: We'll have to recharge our\n"
	.string "batteries again.\p"
	.string "When we're fully charged up, we'll\n"
	.string "gladly accept your challenge.\p"
	.string "So, come back again sometime,\n"
	.string "won't you?$"

MauvilleCity_Gym_Text_WattsonRematchNeedTwoMons:
	.string "WATTSON: Ah-ha! Here at last!\n"
	.string "I know what you want.\l"
	.string "You want to battle my POKéMON!\p"
	.string "Wahahahaha!\p"
	.string "Oops! Wait!\n"
	.string "You've only one POKéMON with you!\p"
	.string "Come see me with two or more\n"
	.string "POKéMON, all right?$"
