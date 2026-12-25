ViridianCity_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCity_OnTransition
	.byte 0

ViridianCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_VIRIDIAN_CITY
	call_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 0, ViridianCity_EventScript_SetOldManBlockingRoad
	call_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 1, ViridianCity_EventScript_SetOldManStandingByRoad
	call_if_ge VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 2, ViridianCity_EventScript_SetOldManNormal
	call_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR, 0, ViridianCity_EventScript_TryUnlockGym
	@ The rest of the flock, after the tear on ROUTE 1.
	setflag FLAG_TEMP_13
	call_if_set FLAG_INTERSTELLAR_ROUTE1_RIFT_DONE, Interstellar_Viridian_EventScript_ShowFlock
	end

Interstellar_Viridian_EventScript_ShowFlock::
	clearflag FLAG_TEMP_13
	return

ViridianCity_EventScript_SetOldManNormal::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_OLD_MAN_1
	return

ViridianCity_EventScript_SetOldManStandingByRoad::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_OLD_MAN_1
	setobjectxyperm LOCALID_TUTORIAL_MAN, 21, 8
	setobjectmovementtype LOCALID_TUTORIAL_MAN, MOVEMENT_TYPE_LOOK_AROUND
	return

ViridianCity_EventScript_SetOldManBlockingRoad::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_OLD_MAN_LYING_DOWN
	setobjectxyperm LOCALID_TUTORIAL_MAN, 21, 11
	setobjectmovementtype LOCALID_TUTORIAL_MAN, MOVEMENT_TYPE_FACE_DOWN
	return

ViridianCity_EventScript_TryUnlockGym::
	goto_if_unset FLAG_BADGE02_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE03_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE04_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE05_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE07_GET, Common_EventScript_NopReturn
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR, 1
	return

ViridianCity_EventScript_GymDoorLocked::
	lockall
	textcolor NPC_TEXT_COLOR_NEUTRAL
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	msgbox ViridianCity_Text_GymDoorsAreLocked
	closemessage
	applymovement LOCALID_PLAYER, ViridianCity_Movement_JumpDownLedge
	waitmovement 0
	releaseall
	end

ViridianCity_Movement_JumpDownLedge::
	jump_2_down
	step_end

ViridianCity_EventScript_CitySign::
	msgbox ViridianCity_Text_CitySign, MSGBOX_SIGN
	end

ViridianCity_EventScript_TrainerTips1::
	msgbox ViridianCity_Text_CatchMonsForEasierBattles, MSGBOX_SIGN
	end

ViridianCity_EventScript_TrainerTips2::
	msgbox ViridianCity_Text_MovesLimitedByPP, MSGBOX_SIGN
	end

ViridianCity_EventScript_GymSign::
	msgbox ViridianCity_Text_GymSign, MSGBOX_SIGN
	end

ViridianCity_EventScript_GymDoor::
	msgbox ViridianCity_Text_GymDoorsAreLocked, MSGBOX_SIGN
	end

ViridianCity_EventScript_Boy::
	goto_if_set FLAG_INTERSTELLAR_ROUTE1_RIFT_DONE, ViridianCity_EventScript_BoyAfterTear
	msgbox ViridianCity_Text_CanCarryMonsAnywhere, MSGBOX_NPC
	end

ViridianCity_EventScript_BoyAfterTear::
	msgbox Interstellar_Viridian_Text_BoyFlock, MSGBOX_NPC
	end

@ --- Interstellar: on-the-loose Pokémon and uneasy NPC (rift chaos flavor, no battle) ---

Interstellar_EventScript_ViridianLooseMon::
	lock
	faceplayer
	msgbox Interstellar_Text_ViridianLooseMon, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_ViridianUneasyWoman::
	goto_if_set FLAG_INTERSTELLAR_ROUTE1_RIFT_DONE, Interstellar_EventScript_ViridianUneasyWomanAfterTear
	msgbox Interstellar_Text_ViridianUneasyWoman, MSGBOX_NPC
	end

Interstellar_EventScript_ViridianUneasyWomanAfterTear::
	msgbox Interstellar_Viridian_Text_WomanFlock, MSGBOX_NPC
	end

Interstellar_Text_ViridianLooseMon::
	.string "A stray SHINX prowls between the\n"
	.string "buildings, sparking faintly with\l"
	.string "static.\p"
	.string "SHINX aren't native to KANTO.\n"
	.string "It doesn't seem to care.\p"
	.string "It flicks its tail at you, then\n"
	.string "slips off down an alley.$"

Interstellar_Text_ViridianUneasyWoman::
	.string "I keep seeing POKéMON that aren't\n"
	.string "supposed to exist yet, wandering\l"
	.string "right through town.\p"
	.string "Nobody's saying it out loud, but\n"
	.string "everyone's noticed. Something\l"
	.string "about the sky broke.$"

@ Other old man, not the tutorial old man
ViridianCity_EventScript_OldMan::
	lock
	faceplayer
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR, 1, ViridianCity_EventScript_OldManGymLeaderReturned
	msgbox ViridianCity_Text_GymClosedWonderWhoLeaderIs
	closemessage
	applymovement LOCALID_VIRIDIAN_OLD_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

ViridianCity_EventScript_OldManGymLeaderReturned::
	msgbox ViridianCity_Text_ViridiansGymLeaderReturned
	release
	end

ViridianCity_EventScript_TutorialOldMan::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, ViridianCity_EventScript_AskIfTeachyTVHelpful
	goto_if_ge VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 2, ViridianCity_EventScript_TutorialCompleted
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 1, ViridianCity_EventScript_TutorialStart
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 0, ViridianCity_EventScript_TutorialNotReady
	end

@ The coffee lesson never happens in this world, so nobody has his TEACHY TV.
ViridianCity_EventScript_AskIfTeachyTVHelpful::
	msgbox ViridianCity_Text_BackFromPewter
	release
	end

ViridianCity_EventScript_TutorialCompleted::
	msgbox ViridianCity_Text_WeakenMonsFirstToCatch
	release
	end

ViridianCity_EventScript_TutorialStart::
	call ViridianCity_EventScript_DoTutorialBattle
	release
	end

@ Unused
ViridianCity_EventScript_WatchToLearnBasics::
	msgbox ViridianCity_Text_WatchThatToLearnBasics
	release
	end

@ Unused. Starts battle after the post battle text, which is odd.
ViridianCity_EventScript_TutorialUnused::
	msgbox ViridianCity_Text_ThatWasEducationalTakeThis
	special StartOldManTutorialBattle
	waitstate
	release
	end

ViridianCity_EventScript_TutorialNotReady::
	msgbox ViridianCity_Text_ThisIsPrivateProperty
	closemessage
	release
	end

ViridianCity_EventScript_Youngster::
	lock
	faceplayer
	goto_if_set FLAG_INTERSTELLAR_ROUTE1_RIFT_DONE, Interstellar_Viridian_EventScript_YoungsterCounts
	msgbox ViridianCity_Text_WantToKnowAboutCaterpillarMons, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, ViridianCity_EventScript_YoungsterExplainCaterpillars
	goto_if_eq VAR_RESULT, NO, ViridianCity_EventScript_YoungsterDeclineExplanation
	end

ViridianCity_EventScript_YoungsterExplainCaterpillars::
	msgbox ViridianCity_Text_ExplainCaterpieWeedle
	release
	end

ViridianCity_EventScript_YoungsterDeclineExplanation::
	msgbox ViridianCity_Text_OhOkayThen
	release
	end

ViridianCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 0, ViridianCity_EventScript_WomanRoadBlocked
	msgbox ViridianCity_Text_GoShoppingInPewterOccasionally
	release
	end

ViridianCity_EventScript_WomanRoadBlocked::
	msgbox ViridianCity_Text_GrandpaHasntHadCoffeeYet
	closemessage
	applymovement LOCALID_VIRIDIAN_WOMAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

ViridianCity_EventScript_DreamEaterTutor::
	goto EventScript_DreamEaterTutor
	end

ViridianCity_EventScript_RoadBlocked::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	msgbox ViridianCity_Text_ThisIsPrivateProperty
	closemessage
	applymovement LOCALID_PLAYER, ViridianCity_Movement_WalkDown
	waitmovement 0
	releaseall
	end

ViridianCity_Movement_WalkDown::
	walk_down
	step_end

ViridianCity_EventScript_TutorialTriggerLeft::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_TUTORIAL_MAN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	call ViridianCity_EventScript_DoTutorialBattle
	release
	end

ViridianCity_EventScript_TutorialTriggerRight::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_TUTORIAL_MAN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	call ViridianCity_EventScript_DoTutorialBattle
	release
	end

ViridianCity_EventScript_DoTutorialBattle::
	msgbox ViridianCity_Text_ShowYouHowToCatchMons
	closemessage
	special StartOldManTutorialBattle
	waitstate
	lock
	faceplayer
	msgbox ViridianCity_Text_ThatWasEducationalTakeThis
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 2
	giveitem ITEM_TEACHY_TV
	msgbox ViridianCity_Text_WatchThatToLearnBasics
	return

ViridianCity_Text_CanCarryMonsAnywhere::
	.string "Those AEON BALLS at your waist!\n"
	.string "You have POKéMON, don't you?\p"
	.string "Mine won't come out of its ball today.\n"
	.string "It can hear something I can't.$"

ViridianCity_Text_GymClosedWonderWhoLeaderIs::
	.string "This POKéMON GYM is always closed.\p"
	.string "This morning the lights were on, so\n"
	.string "I knocked.\p"
	.string "“Five more minutes,” said somebody.\n"
	.string "It was my voice.$"

ViridianCity_Text_ViridiansGymLeaderReturned::
	.string "VIRIDIAN GYM's LEADER returned!$"

ViridianCity_Text_WantToKnowAboutCaterpillarMons::
	.string "Want to know how to tell the bugs in\n"
	.string "the forest apart?$"

ViridianCity_Text_OhOkayThen::
	.string "Oh, okay then!$"

ViridianCity_Text_ExplainCaterpieWeedle::
	.string "CATERPIE has no poison,\n"
	.string "but WEEDLE does.\p"
	.string "The one as long as a bus, I don't\n"
	.string "know. It wasn't in my book.$"

ViridianCity_Text_GrandpaHasntHadCoffeeYet::
	.string "Oh, Grandpa!\n"
	.string "Don't be so mean!\p"
	.string "I'm so sorry.\n"
	.string "He hasn't had his coffee yet.$"

ViridianCity_Text_GoShoppingInPewterOccasionally::
	.string "I go shopping in PEWTER CITY now and\n"
	.string "then, through VIRIDIAN FOREST.\p"
	.string "It used to take me twenty minutes.\n"
	.string "Last time it took until dark.\p"
	.string "The trees had moved closer together.\n"
	.string "And they were OLD.$"

ViridianCity_Text_ThisIsPrivateProperty::
	.string "I absolutely forbid you from\n"
	.string "going through here!\p"
	.string "This is private property!$"

ViridianCity_Text_ShowYouHowToCatchMons::
	.string "Well, now, I've had my coffee, and\n"
	.string "that's what I need to get going!\p"
	.string "Hm?\n"
	.string "What is that red box you have?\p"
	.string "Ah, so you're working on your\n"
	.string "POKéDEX.\p"
	.string "Then let me give you a word of\n"
	.string "advice.\p"
	.string "Whenever you catch a POKéMON,\n"
	.string "the POKéDEX automatically updates\l"
	.string "its data.\p"
	.string "…You don't know how to catch\n"
	.string "a POKéMON?\p"
	.string "I suppose I had better show you\n"
	.string "then!$"

ViridianCity_Text_ThatWasEducationalTakeThis::
	.string "There! Now tell me, that was\n"
	.string "educational, was it not?\p"
	.string "And here, take this, too.$"

ViridianCity_Text_WatchThatToLearnBasics::
	.string "If there's something you don't\n"
	.string "understand, watch that.\p"
	.string "It will teach you about the basics\n"
	.string "of being a POKéMON TRAINER.$"

ViridianCity_Text_WeakenMonsFirstToCatch::
	.string "Well, now, I've had my coffee, and\n"
	.string "that's what I need to get going!\p"
	.string "I had it this morning. Then it was\n"
	.string "this morning again, so I had another.\p"
	.string "Filling your POKéDEX, are you?\p"
	.string "Weaken a POKéMON before you throw\n"
	.string "a ball. The lit-up ones hold best.$"

ViridianCity_Text_BackFromPewter::
	.string "Back from PEWTER, are you? I can tell\n"
	.string "by the snow on your shoes.\p"
	.string "In my day we had the seasons one at\n"
	.string "a time, and we were glad of it.$"

ViridianCity_Text_CitySign::
	.string "VIRIDIAN CITY \n"
	.string "The green city under a broken sky$"

ViridianCity_Text_CatchMonsForEasierBattles::
	.string "EMERGENCY NOTICE\p"
	.string "Rift-touched POKéMON may look or\n"
	.string "sound unfamiliar.\p"
	.string "Keep a varied team. No one knows\n"
	.string "which traits will hold after a tear.$"

ViridianCity_Text_MovesLimitedByPP::
	.string "TRAINER TIPS\p"
	.string "The battle moves of POKéMON are\n"
	.string "limited by their POWER POINTS, PP.\p"
	.string "To replenish PP, rest your tired\n"
	.string "POKéMON at a POKéMON CENTER.$"

ViridianCity_Text_GymSign::
	.string "VIRIDIAN CITY POKéMON GYM$"

@ ---------------------------------------------------------------------------
@ MAY, for the first time since the fall. (21,16) and (22,16) are the only two
@ tiles that lead north, between the city sign and the hedge. She stands at
@ (22,14). Losing to her is allowed: she patches the player up either way.
@ ---------------------------------------------------------------------------
Interstellar_Viridian_EventScript_May::
Interstellar_Viridian_EventScript_MayTrigger::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Interstellar_Viridian_Text_MayAlone, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_MAY_VIRIDIAN, Interstellar_Viridian_Movement_MayNotices
	waitmovement 0
	msgbox Interstellar_Viridian_Text_MayIsThatYou, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 21, Interstellar_Viridian_EventScript_MayRuns21
	call_if_eq VAR_0x8004, 22, Interstellar_Viridian_EventScript_MayRuns22
	msgbox Interstellar_Viridian_Text_MayReunion, MSGBOX_DEFAULT
	closemessage
	switch VAR_STARTER_MON
	case 0, Interstellar_Viridian_EventScript_MayGrass
	case 1, Interstellar_Viridian_EventScript_MayFire
	trainerbattle_earlyrival TRAINER_INTERSTELLAR_MAY_VIRIDIAN_WATER, RIVAL_BATTLE_HEAL_AFTER, Interstellar_Viridian_Text_MayDefeat, Interstellar_Viridian_Text_MayVictory
	goto Interstellar_Viridian_EventScript_MayAfterBattle

Interstellar_Viridian_EventScript_MayGrass::
	trainerbattle_earlyrival TRAINER_INTERSTELLAR_MAY_VIRIDIAN_GRASS, RIVAL_BATTLE_HEAL_AFTER, Interstellar_Viridian_Text_MayDefeat, Interstellar_Viridian_Text_MayVictory
	goto Interstellar_Viridian_EventScript_MayAfterBattle

Interstellar_Viridian_EventScript_MayFire::
	trainerbattle_earlyrival TRAINER_INTERSTELLAR_MAY_VIRIDIAN_FIRE, RIVAL_BATTLE_HEAL_AFTER, Interstellar_Viridian_Text_MayDefeat, Interstellar_Viridian_Text_MayVictory
	goto Interstellar_Viridian_EventScript_MayAfterBattle

@ VAR_RESULT is TRUE when the player lost.
Interstellar_Viridian_EventScript_MayAfterBattle::
	call_if_eq VAR_RESULT, FALSE, Interstellar_Viridian_EventScript_MayYouWon
	call_if_eq VAR_RESULT, TRUE, Interstellar_Viridian_EventScript_MayYouLost
	msgbox Interstellar_Viridian_Text_MayHoldStill, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	delay 20
	@ The scanner has an opinion about the forest.
	playse SE_POKENAV_CALL
	applymovement LOCALID_INTERSTELLAR_MAY_VIRIDIAN, Interstellar_Viridian_Movement_MayReadsScanner
	waitmovement 0
	waitse
	msgbox Interstellar_Viridian_Text_MayForestIsOld, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_MAY_VIRIDIAN, Interstellar_Viridian_Movement_MayTurnsToGo
	waitmovement 0
	msgbox Interstellar_Viridian_Text_MayDontVanish, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_MAY_VIRIDIAN, Interstellar_Viridian_Movement_MayLeavesForRoute2
	waitmovement 0
	setvar VAR_INTERSTELLAR_MAY_VIRIDIAN_SCENE, 1
	setflag FLAG_INTERSTELLAR_MAY_VIRIDIAN_DONE
	removeobject LOCALID_INTERSTELLAR_MAY_VIRIDIAN
	releaseall
	end

Interstellar_Viridian_EventScript_MayYouWon::
	msgbox Interstellar_Viridian_Text_MayYouWon, MSGBOX_DEFAULT
	return

Interstellar_Viridian_EventScript_MayYouLost::
	msgbox Interstellar_Viridian_Text_MayYouLost, MSGBOX_DEFAULT
	return

Interstellar_Viridian_EventScript_MayRuns21::
	applymovement LOCALID_INTERSTELLAR_MAY_VIRIDIAN, Interstellar_Viridian_Movement_MayTo21
	waitmovement 0
	return

Interstellar_Viridian_EventScript_MayRuns22::
	applymovement LOCALID_INTERSTELLAR_MAY_VIRIDIAN, Interstellar_Viridian_Movement_MayTo22
	waitmovement 0
	return

Interstellar_Viridian_EventScript_Wooloo::
	lock
	faceplayer
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
	msgbox Interstellar_Viridian_Text_Wooloo, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Interstellar_Viridian_EventScript_YoungsterCounts::
	msgbox Interstellar_Viridian_Text_YoungsterCounts, MSGBOX_DEFAULT
	release
	end

Interstellar_Viridian_Movement_MayNotices:
	face_down
	emote_exclamation_mark
	delay_16
	step_end

Interstellar_Viridian_Movement_MayTo21:
	walk_fast_down
	walk_fast_left
	face_down
	step_end

Interstellar_Viridian_Movement_MayTo22:
	walk_fast_down
	step_end

Interstellar_Viridian_Movement_MayReadsScanner:
	emote_exclamation_mark
	delay_16
	face_up
	delay_16
	delay_16
	step_end

Interstellar_Viridian_Movement_MayTurnsToGo:
	walk_up
	walk_up
	delay_16
	face_down
	step_end

Interstellar_Viridian_Movement_MayLeavesForRoute2:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Interstellar_Viridian_Text_MayAlone::
	.string "MAY: ROUTE 1, closed. The forest, not\n"
	.string "closed. The forest, REALLY not…$"

Interstellar_Viridian_Text_MayIsThatYou::
	.string "MAY: …{PLAYER}?$"

Interstellar_Viridian_Text_MayReunion::
	.string "MAY: Wait. Say something only you\n"
	.string "would say.\p"
	.string "…Nothing. Not a word. It's you!\p"
	.string "I woke up on a beach. It was the wrong\n"
	.string "beach. The sun was on the wrong side\l"
	.string "of the sea.\p"
	.string "No LITTLEROOT. No DAD. Just his\n"
	.string "scanner, and it won't stop beeping.\p"
	.string "I'm fine. I've been fine all day.\p"
	.string "I'm not even alone. This one rolled\n"
	.string "into me on ROUTE 1. The bird was\l"
	.string "asleep in my bag. It's from SINNOH.\p"
	.string "…My hands won't stop shaking.\p"
	.string "Could we just battle? Like at home?\n"
	.string "One normal thing. Please.$"

Interstellar_Viridian_Text_MayDefeat::
	.string "There. That was normal.\n"
	.string "That was SO normal.$"

Interstellar_Viridian_Text_MayVictory::
	.string "I won? …I won! No, no, no.\n"
	.string "Don't you dare faint on me, too.$"

Interstellar_Viridian_Text_MayYouWon::
	.string "MAY: Still annoying to battle.\n"
	.string "Good. Never change.$"

Interstellar_Viridian_Text_MayYouLost::
	.string "MAY: I don't care who won. I just had\n"
	.string "to see you get up again.$"

Interstellar_Viridian_Text_MayHoldStill::
	.string "Now hold still, all of you. A nurse\n"
	.string "showed me this an hour ago.$"

Interstellar_Viridian_Text_MayForestIsOld::
	.string "MAY: There it goes. It says the forest\n"
	.string "is old today.\p"
	.string "Not big. Not dangerous. Just…\n"
	.string "a hundred million years old.\p"
	.string "And on the far side there's a man\n"
	.string "called BROCK, holding PEWTER\l"
	.string "together. I want to ask him how.$"

Interstellar_Viridian_Text_MayDontVanish::
	.string "MAY: There's only the one road, so\n"
	.string "you're coming, too. Aren't you?\p"
	.string "Don't you vanish again, {PLAYER}.$"

Interstellar_Viridian_Text_Wooloo::
	.string "WOOLOO has a flower in its mouth and\n"
	.string "no idea where it is.$"

Interstellar_Viridian_Text_YoungsterCounts::
	.string "I'm counting the WOOLOO, in case\n"
	.string "somebody comes to fetch them.\p"
	.string "There's nine. Or eleven. I keep\n"
	.string "falling asleep.$"

ViridianCity_Text_GymDoorsAreLocked::
	.string "VIRIDIAN GYM's doors are locked…$"

Interstellar_Viridian_Text_BoyFlock::
	.string "A hole opened over the MART and it\n"
	.string "rained WOOLOO. Honest!\p"
	.string "One of them went in by the door and\n"
	.string "came out by the door.\p"
	.string "It didn't buy anything. There's wool\n"
	.string "on everything.$"

Interstellar_Viridian_Text_WomanFlock::
	.string "Somebody keeps calling, down by\n"
	.string "ROUTE 1. A boy, I think.\p"
	.string "“WOOLOO! WOOLOO!” And there's\n"
	.string "nobody there.\p"
	.string "I called back that they're all right,\n"
	.string "and that we'd feed them.\p"
	.string "I don't know if it got through.$"
