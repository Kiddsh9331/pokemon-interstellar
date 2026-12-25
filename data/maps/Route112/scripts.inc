Route112_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route112_OnTransition
	.byte 0

Route112_OnTransition:
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 0
	call Interstellar_Route112_EventScript_SyncPassScene
.if IS_FRLG
	call Interstellar_Route112_EventScript_SyncAsh	@ data/scripts/interstellar_ash.inc
.endif
	end

@ Interstellar: two MAYs meet the player at the JAGGED PASS steps, and neither
@ is standing there beforehand. The scene places both. The first comes down
@ the steps behind the player, so she must not be on the arrival tile. The
@ trigger is on y 48, not 47: the warp walks the player out onto 47 by itself,
@ and a forced step never fires a trigger.
Interstellar_Route112_EventScript_SyncPassScene::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	return

Route112_EventScript_MagmaGrunts::
	lockall
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	msgbox Route112_Text_LeaderGoingToAwakenThing, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	msgbox Route112_Text_YeahWeNeedMeteorite, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	msgbox Route112_Text_OhThatsWhyCrewWentToFallarbor, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	msgbox Route112_Text_CantLetAnyonePassUntilTheyreBack, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

Route112_EventScript_MtChimneyCableCarSign::
	msgbox Route112_Text_MtChimneyCableCarSign, MSGBOX_SIGN
	end

Route112_EventScript_MtChimneySign::
	msgbox Route112_Text_MtChimneySign, MSGBOX_SIGN
	end

Route112_EventScript_RouteSignLavaridge::
	msgbox Route112_Text_RouteSignLavaridge, MSGBOX_SIGN
	end

Route112_EventScript_Hiker::
	msgbox Route112_Text_NotEasyToGetBackToLavaridge, MSGBOX_NPC
	end

Route112_EventScript_Brice::
	trainerbattle_single TRAINER_BRICE, Route112_Text_BriceIntro, Route112_Text_BriceDefeat
	msgbox Route112_Text_BricePostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Trent::
	trainerbattle_single TRAINER_TRENT_1, Route112_Text_TrentIntro, Route112_Text_TrentDefeat, Route112_EventScript_RegisterTrent
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route112_EventScript_RematchTrent
	msgbox Route112_Text_TrentPostBattle, MSGBOX_DEFAULT
	release
	end

Route112_EventScript_RegisterTrent::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route112_Text_TrentRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_TRENT_1
	release
	end

Route112_EventScript_RematchTrent::
	trainerbattle_rematch TRAINER_TRENT_1, Route112_Text_TrentRematchIntro, Route112_Text_TrentRematchDefeat
	msgbox Route112_Text_TrentRematchPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Larry::
	trainerbattle_single TRAINER_LARRY, Route112_Text_LarryIntro, Route112_Text_LarryDefeat
	msgbox Route112_Text_LarryPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Carol::
	trainerbattle_single TRAINER_CAROL, Route112_Text_CarolIntro, Route112_Text_CarolDefeat
	msgbox Route112_Text_CarolPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Bryant::
	trainerbattle_single TRAINER_BRYANT, Route112_Text_BryantIntro, Route112_Text_BryantDefeat
	msgbox Route112_Text_BryantPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Shayla::
	trainerbattle_single TRAINER_SHAYLA, Route112_Text_ShaylaIntro, Route112_Text_ShaylaDefeat
	msgbox Route112_Text_ShaylaPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_Text_LeaderGoingToAwakenThing:
	.string "Hey, man, is our leader really going\n"
	.string "to awaken that thing?$"

Route112_Text_YeahWeNeedMeteorite:
	.string "Sounds like it, yeah. But I heard\n"
	.string "we need a METEORITE to do it.$"

Route112_Text_OhThatsWhyCrewWentToFallarbor:
	.string "Oh, I get it now. That's why the rest\n"
	.string "of the crew went out to FALLARBOR.$"

Route112_Text_CantLetAnyonePassUntilTheyreBack:
	.string "You got it. And until they come back,\n"
	.string "we're not to let anyone pass, right.$"

Route112_Text_NotEasyToGetBackToLavaridge:
	.string "Only one way up the mountain: the\n"
	.string "cable car. WATTSON put it on his\l"
	.string "grid.\p"
	.string "Only one way down: your own two\n"
	.string "feet.\p"
	.string "Good knees, I hope?$"

Route112_Text_MtChimneyCableCarSign:
	.string "MT. CHIMNEY CABLE CAR\n"
	.string "“A short walk {UP_ARROW} way!”$"

Route112_Text_MtChimneySign:
	.string "MT. CHIMNEY\p"
	.string "“For LAVARIDGE TOWN or the summit,\n"
	.string "please take the CABLE CAR.”$"

Route112_Text_RouteSignLavaridge:
	.string "ROUTE 112\n"
	.string "{LEFT_ARROW} LAVARIDGE TOWN$"


@ ---------------------------------------------------------------------------
@ Interstellar: the foot of JAGGED PASS. The cable car is the way up, so the
@ player arrives here from above, on the way down to LAVARIDGE. The first MAY
@ climbed out of a different timeline entirely. The second is the real one.
@ ---------------------------------------------------------------------------
Interstellar_Route112_EventScript_PassTrigger::
	lockall
	goto_if_lt VAR_INTERSTELLAR_STATE, 12, Interstellar_Route112_EventScript_PassClear
	goto_if_set FLAG_INTERSTELLAR_WRONG_RIVAL_DONE, Interstellar_Route112_EventScript_PassClear
	@ The player's follower stands on the very tile she appears on.
	hidefollower
	playse SE_EXIT
	clearflag FLAG_TEMP_11
	addobject LOCALID_INTERSTELLAR_WRONG_MAY
	delay 20
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_WRONG_MAY, Common_Movement_ExclamationMark
	waitmovement 0
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 6, Interstellar_Route112_EventScript_WrongMayShiftLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Interstellar_Route112_Text_WrongMayIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_INTERSTELLAR_WRONGRIVAL, Interstellar_Route112_Text_WrongMayDefeat
	msgbox Interstellar_Route112_Text_WrongMayAfter, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_INTERSTELLAR_WRONG_MAY
	setflag FLAG_TEMP_11
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Interstellar_Route112_Text_WrongMayGone, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_INTERSTELLAR_WRONG_RIVAL_DONE
	setvar VAR_TEMP_2, 1
	goto_if_set FLAG_INTERSTELLAR_RIVAL_AFTERMATH_DONE, Interstellar_Route112_EventScript_PassDone
	@ An old save past badge four: the real MAY has moved on to SKY PILLAR.
	goto_if_ge VAR_INTERSTELLAR_STATE, 14, Interstellar_Route112_EventScript_PassDone
	@ ...and the real one, up from the LAVARIDGE side at a run.
	delay 40
	clearflag FLAG_TEMP_12
	addobject LOCALID_INTERSTELLAR_R112_MAY
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 6, Interstellar_Route112_EventScript_MayBesidePlayer
	call_if_eq VAR_0x8004, 7, Interstellar_Route112_EventScript_MayBelowPlayer
	msgbox Interstellar_Text_MayRattled, MSGBOX_DEFAULT
	call Interstellar_EventScript_MayWhereFlannery
	msgbox Interstellar_Text_MayBadgeCase, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_INTERSTELLAR_RIVAL_AFTERMATH_DONE
	@ She goes up after the readings. She is on the pass if the player follows.
	call_if_eq VAR_0x8004, 6, Interstellar_Route112_EventScript_MayExitBeside
	call_if_eq VAR_0x8004, 7, Interstellar_Route112_EventScript_MayExitBelow
	playse SE_EXIT
	removeobject LOCALID_INTERSTELLAR_R112_MAY
	setflag FLAG_TEMP_12
Interstellar_Route112_EventScript_PassDone::
	releaseall
	end

@ Player at (6,48): she stops next to them at (7,48).
Interstellar_Route112_EventScript_MayBesidePlayer::
	applymovement LOCALID_INTERSTELLAR_R112_MAY, Interstellar_Route112_Movement_MayBesidePlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

@ Player at (7,48): she stops below them at (7,49).
Interstellar_Route112_EventScript_MayBelowPlayer::
	applymovement LOCALID_INTERSTELLAR_R112_MAY, Interstellar_Route112_Movement_MayBelowPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

Interstellar_Route112_EventScript_MayExitBeside::
	applymovement LOCALID_INTERSTELLAR_R112_MAY, Interstellar_Route112_Movement_MayExitBeside
	waitmovement 0
	return

Interstellar_Route112_EventScript_MayExitBelow::
	applymovement LOCALID_INTERSTELLAR_R112_MAY, Interstellar_Route112_Movement_MayExitBelow
	waitmovement 0
	return

Interstellar_Route112_EventScript_WrongMayShiftLeft::
	applymovement LOCALID_INTERSTELLAR_WRONG_MAY, Interstellar_Route112_Movement_WrongMayLeft
	waitmovement 0
	return

Interstellar_Route112_EventScript_PassClear::
	setvar VAR_TEMP_2, 1
	releaseall
	end

Interstellar_Route112_Movement_MayBesidePlayer:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_left
	step_end

Interstellar_Route112_Movement_MayBelowPlayer:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

@ (7,48) -> (7,46), the steps
Interstellar_Route112_Movement_MayExitBeside:
	walk_up
	walk_up
	step_end

@ (7,49) -> (6,49) -> (6,46), round the player
Interstellar_Route112_Movement_MayExitBelow:
	walk_left
	walk_up
	walk_up
	walk_up
	step_end

Interstellar_Route112_Movement_WrongMayLeft:
	walk_left
	face_down
	step_end

Interstellar_Route112_Text_WrongMayIntro:
	.string "MAY: {PLAYER}?\p"
	.string "No. Stop. You are not {PLAYER}.\p"
	.string "{PLAYER} is in MAHOGANY, sitting\n"
	.string "out the storm. We picked up badge\l"
	.string "five together last week.\p"
	.string "The pass does this. It wears the\n"
	.string "faces you miss.\p"
	.string "...My scanner says there are two\n"
	.string "of ME on this mountain, too.\p"
	.string "I hate this mountain.\p"
	.string "If you are wearing my best\n"
	.string "friend's face--\p"
	.string "then you get what the face earns!$"

Interstellar_Route112_Text_WrongMayDefeat:
	.string "You even win like the real one.$"

Interstellar_Route112_Text_WrongMayAfter:
	.string "MAY: That settled nothing.\p"
	.string "A copy would fight like that.\n"
	.string "{PLAYER} fights like that.\p"
	.string "Stay off my mountain, whatever\n"
	.string "you are. I have readings to chase.\p"
	.string "...If you ARE real, and there are\n"
	.string "two worlds' worth of us walking\l"
	.string "around one map--\p"
	.string "No. Not thinking about it.$"

Interstellar_Route112_Text_WrongMayGone:
	.string "She climbs into the spray without\n"
	.string "looking back.\p"
	.string "A JOHTO badge case, five badges\n"
	.string "lit, swings at her hip.$"

@ ---------------------------------------------------------------------------
@ Interstellar: a MAGMA grunt and the only campfire on the mountain. It has
@ never been lit.
@ ---------------------------------------------------------------------------
Interstellar_Route112_EventScript_WetFireGrunt::
	trainerbattle_single TRAINER_INTERSTELLAR_ROAD_D, Interstellar_Route112_Text_WetFireIntro, Interstellar_Route112_Text_WetFireDefeat, Interstellar_Route112_EventScript_WetFireGivesUp
	msgbox Interstellar_Route112_Text_WetFirePost, MSGBOX_AUTOCLOSE
	end

Interstellar_Route112_EventScript_WetFireGivesUp::
	msgbox Interstellar_Route112_Text_WetFireLastMatch, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R112_WET_FIRE_GRUNT, Interstellar_Route112_Movement_WetFireTriesAgain
	waitmovement 0
	playse SE_FAILURE
	delay 40
	msgbox Interstellar_Route112_Text_WetFireOut, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R112_WET_FIRE_GRUNT, Interstellar_Route112_Movement_WetFireLooksAtTheFalls
	waitmovement 0
	msgbox Interstellar_Route112_Text_WetFirePretty, MSGBOX_DEFAULT
	release
	end

Interstellar_Route112_EventScript_WetFire::
	msgbox Interstellar_Route112_Text_WetFire, MSGBOX_SIGN
	end

Interstellar_Route112_Movement_WetFireTriesAgain:
	walk_in_place_faster_left
	delay_16
	walk_in_place_left
	walk_in_place_left
	delay_16
	step_end

Interstellar_Route112_Movement_WetFireLooksAtTheFalls:
	walk_in_place_faster_down
	delay_16
	delay_16
	walk_in_place_faster_up
	delay_16
	delay_16
	step_end

Interstellar_Route112_Text_WetFireIntro:
	.string "TEAM MAGMA can light anything!\p"
	.string "Volcanoes! Forests, by accident!\n"
	.string "One wet log? One WET LOG?\p"
	.string "Stop looking at me!$"

Interstellar_Route112_Text_WetFireDefeat:
	.string "I'm out too, then.$"

Interstellar_Route112_Text_WetFireLastMatch:
	.string "Last match. Watch this.$"

Interstellar_Route112_Text_WetFireOut:
	.string "Pfft.\p"
	.string "…You saw that, right? For a second\n"
	.string "it was nearly a fire.$"

Interstellar_Route112_Text_WetFirePretty:
	.string "We wanted the land to grow. And up\n"
	.string "there it's growing like crazy.\p"
	.string "Nobody told me it would be green.$"

Interstellar_Route112_Text_WetFirePost:
	.string "It's pretty, all right? The water.\n"
	.string "I said it.\p"
	.string "Don't tell the AQUA lot.$"

Interstellar_Route112_Text_WetFire:
	.string "Wet logs, stacked with real care.\p"
	.string "Forty burnt matches, in a neat\n"
	.string "little row.$"
