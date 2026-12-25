ViridianForest_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianForest_OnTransition
	.byte 0

ViridianForest_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_VIRIDIAN_FOREST
	goto_if_set FLAG_INTERSTELLAR_FOREST_SHADOW_DONE, Interstellar_ViridianForest_EventScript_NobodyAtThePond
	setvar VAR_TEMP_1, 2 @ arms the trigger, see ROUTE 1
	end

Interstellar_ViridianForest_EventScript_NobodyAtThePond::
	setflag FLAG_TEMP_11
	end

@ ---------------------------------------------------------------------------
@ The forest remembers how old it is. Everybody walks through the shallow pond
@ between the two halves of the forest, x 24-26 and rows 23-25; the trigger is
@ column 25. The rain stops, the small ones at the water run, and something
@ very large goes over. Then it is an ordinary wet forest again.
@ ---------------------------------------------------------------------------
Interstellar_ViridianForest_EventScript_ShadowTrigger::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_INTERSTELLAR_FOREST_SHADOW_DONE, Interstellar_ViridianForest_EventScript_ShadowDone
	fadeoutbgm 1
	playse SE_RAIN_STOP
	setweather WEATHER_SUNNY
	doweather
	delay 50
	msgbox Interstellar_ViridianForest_Text_RainStops, MSGBOX_DEFAULT
	closemessage
	delay 20
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 5
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_VF_PIKACHU, Common_Movement_ExclamationMark
	applymovement LOCALID_INTERSTELLAR_VF_SEEDOT, Common_Movement_ExclamationMark
	applymovement LOCALID_INTERSTELLAR_VF_CATERPIE, Common_Movement_ExclamationMark
	waitmovement 0
	delay 36 @ until the "!" is gone; it does not leave the screen with them
	@ Into the long grass, as fast as each of them can.
	playse SE_FLEE
	applymovement LOCALID_INTERSTELLAR_VF_PIKACHU, Interstellar_ViridianForest_Movement_PikachuRuns
	applymovement LOCALID_INTERSTELLAR_VF_SEEDOT, Interstellar_ViridianForest_Movement_SeedotRuns
	applymovement LOCALID_INTERSTELLAR_VF_CATERPIE, Interstellar_ViridianForest_Movement_CaterpieRuns
	delay 40
	setvar VAR_0x8004, 0
	special Interstellar_WingedShadow
	delay 34
	playmoncry SPECIES_AERODACTYL, CRY_MODE_ENCOUNTER
	delay 50
	waitmovement 0
	waitmoncry
	removeobject LOCALID_INTERSTELLAR_VF_PIKACHU
	removeobject LOCALID_INTERSTELLAR_VF_SEEDOT
	removeobject LOCALID_INTERSTELLAR_VF_CATERPIE
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 40
	playse SE_RAIN
	resetweather
	doweather
	fadeinbgm 2
	delay 50
	msgbox Interstellar_ViridianForest_Text_RainComesBack, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_INTERSTELLAR_FOREST_SHADOW_DONE
Interstellar_ViridianForest_EventScript_ShadowDone::
	releaseall
	end

Interstellar_ViridianForest_Movement_PikachuRuns:
	walk_faster_left
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

Interstellar_ViridianForest_Movement_SeedotRuns:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Interstellar_ViridianForest_Movement_CaterpieRuns:
	delay_8
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Interstellar_ViridianForest_Text_RainStops::
	.string "The rain stops. All of it, at once.\p"
	.string "Nothing sings. Nothing moves.$"

Interstellar_ViridianForest_Text_RainComesBack::
	.string "The rain comes back, as if somebody\n"
	.string "had only just remembered it.\p"
	.string "Whatever that was, it was here before\n"
	.string "the trees were.$"

ViridianForest_EventScript_Youngster::
	msgbox ViridianForest_Text_FriendsItchingToBattle, MSGBOX_NPC
	end

ViridianForest_EventScript_Boy::
	msgbox ViridianForest_Text_RanOutOfPokeBalls, MSGBOX_NPC
	end

ViridianForest_EventScript_TrainerTips1::
	msgbox ViridianForest_Text_AvoidGrassyAreasWhenWeak, MSGBOX_SIGN
	end

ViridianForest_EventScript_TrainerTips2::
	msgbox ViridianForest_Text_UseAntidoteForPoison, MSGBOX_SIGN
	end

ViridianForest_EventScript_TrainerTips3::
	msgbox ViridianForest_Text_ContactOakViaPCToRatePokedex, MSGBOX_SIGN
	end

ViridianForest_EventScript_TrainerTips4::
	msgbox ViridianForest_Text_CantCatchOwnedMons, MSGBOX_SIGN
	end

ViridianForest_EventScript_TrainerTips5::
	msgbox ViridianForest_Text_WeakenMonsBeforeCapture, MSGBOX_SIGN
	end

ViridianForest_EventScript_ExitSign::
	msgbox ViridianForest_Text_LeavingViridianForest, MSGBOX_SIGN
	end

ViridianForest_EventScript_Rick::
	trainerbattle_single TRAINER_BUG_CATCHER_RICK, ViridianForest_Text_RickIntro, ViridianForest_Text_RickDefeat
	msgbox ViridianForest_Text_RickPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Doug::
	trainerbattle_single TRAINER_BUG_CATCHER_DOUG, ViridianForest_Text_DougIntro, ViridianForest_Text_DougDefeat
	msgbox ViridianForest_Text_DougPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Sammy::
	trainerbattle_single TRAINER_BUG_CATCHER_SAMMY, ViridianForest_Text_SammyIntro, ViridianForest_Text_SammyDefeat
	msgbox ViridianForest_Text_SammyPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Anthony::
	trainerbattle_single TRAINER_BUG_CATCHER_ANTHONY, ViridianForest_Text_AnthonyIntro, ViridianForest_Text_AnthonyDefeat
	msgbox ViridianForest_Text_AnthonyPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Charlie::
	trainerbattle_single TRAINER_BUG_CATCHER_CHARLIE, ViridianForest_Text_CharlieIntro, ViridianForest_Text_CharlieDefeat
	msgbox ViridianForest_Text_CharliePostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Derek::
	trainerbattle_single TRAINER_BUG_CATCHER_DEREK, ViridianForest_Text_DerekIntro, ViridianForest_Text_DerekDefeat
	msgbox ViridianForest_Text_DerekPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Penny::
	trainerbattle_single TRAINER_LASS_PENNY_FOREST, ViridianForest_Text_PennyIntro, ViridianForest_Text_PennyDefeat
	msgbox ViridianForest_Text_PennyPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Cole::
	trainerbattle_single TRAINER_YOUNGSTER_COLE_FOREST, ViridianForest_Text_ColeIntro, ViridianForest_Text_ColeDefeat
	msgbox ViridianForest_Text_ColePostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_EventScript_Tess::
	trainerbattle_single TRAINER_BUG_CATCHER_TESS, ViridianForest_Text_TessIntro, ViridianForest_Text_TessDefeat
	msgbox ViridianForest_Text_TessPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianForest_Text_FriendsItchingToBattle::
	.string "I came here with some friends to\n"
	.string "catch us some BUG POKéMON!\p"
	.string "We keep finding ones nobody has a\n"
	.string "name for. We take turns naming them.$"

ViridianForest_Text_RickIntro::
	.string "Hey! You have POKéMON!\p"
	.string "Quick, battle me, while mine are still\n"
	.string "the bugs I came in with!$"

ViridianForest_Text_RickDefeat::
	.string "No!\nCATERPIE can't hack it!$"

ViridianForest_Text_RickPostBattle::
	.string "Ssh! You'll scare the bugs away.\p"
	.string "You'll wake the big ones, too.\n"
	.string "So, SSH.$"

ViridianForest_Text_DougIntro::
	.string "Yo! Listen to that!\p"
	.string "No birds. Not one! It's way too quiet\n"
	.string "in here. Let's make some noise!$"

ViridianForest_Text_DougDefeat::
	.string "Huh?\n"
	.string "I ran out of POKéMON!$"

ViridianForest_Text_DougPostBattle::
	.string "That totally stinks! I'm going to\n"
	.string "catch something bigger.\p"
	.string "…Not THAT big. Did you see those\n"
	.string "footprints?$"

ViridianForest_Text_SammyIntro::
	.string "Hey, wait up! What's the hurry?\n"
	.string "The forest isn't going anywhere.\p"
	.string "…It did on Tuesday, though.$"

ViridianForest_Text_SammyDefeat::
	.string "I give!\n"
	.string "You're good at this!$"

ViridianForest_Text_SammyPostBattle::
	.string "I dropped something under the big\n"
	.string "fern. Then I went back for it.\p"
	.string "The fern was gone. It's not even that\n"
	.string "I'm lost. The FERN is lost.$"

ViridianForest_Text_AnthonyIntro::
	.string "I might be little, but I won't like\n"
	.string "it if you go easy on me!$"

ViridianForest_Text_AnthonyDefeat::
	.string "Oh, boo.\n"
	.string "Nothing went right.$"

ViridianForest_Text_AnthonyPostBattle::
	.string "I lost some of my allowance…\p"
	.string "The path was straight when I came in.\n"
	.string "I'd like to lose THIS path instead.$"

ViridianForest_Text_CharlieIntro::
	.string "Did you know that POKéMON evolve?\p"
	.string "In here it's more like the whole forest\n"
	.string "does. Backward!$"

ViridianForest_Text_CharlieDefeat::
	.string "Oh!\n"
	.string "I lost!$"

ViridianForest_Text_CharliePostBattle::
	.string "Did you see it go over? The wings\n"
	.string "came first.\p"
	.string "I counted to nine before the tail.$"

ViridianForest_Text_RanOutOfPokeBalls::
	.string "I threw an AEON BALL at everything\n"
	.string "that moved, and I ran out.\p"
	.string "They slide right off the POKéMON that\n"
	.string "belong here. The ones from the tears,\l"
	.string "they hold like glue.$"

ViridianForest_Text_AvoidGrassyAreasWhenWeak::
	.string "TRAINER TIPS\p"
	.string "If your POKéMON are weak and you\n"
	.string "want to avoid battles, stay away\l"
	.string "from tall grass!\p"
	.string "Someone has added: “It's taller than\n"
	.string "the sign now.”$"

ViridianForest_Text_UseAntidoteForPoison::
	.string "For poison, use ANTIDOTE!\n"
	.string "Get it at POKéMON MARTS!$"

ViridianForest_Text_ContactOakViaPCToRatePokedex::
	.string "TRAINER TIPS\p"
	.string "Contact PROF. OAK via a PC to\n"
	.string "get your POKéDEX evaluated!$"

ViridianForest_Text_CantCatchOwnedMons::
	.string "TRAINER TIPS\p"
	.string "You can't catch a POKéMON that\n"
	.string "belongs to someone else.\p"
	.string "Throw AEON BALLS only at wild\n"
	.string "POKéMON to catch them!$"

ViridianForest_Text_WeakenMonsBeforeCapture::
	.string "TRAINER TIPS\p"
	.string "Weaken POKéMON before attempting\n"
	.string "capture!\p"
	.string "When healthy, they may escape!$"

ViridianForest_Text_LeavingViridianForest::
	.string "LEAVING VIRIDIAN FOREST\n"
	.string "PEWTER CITY AHEAD$"

ViridianForest_Text_DerekIntro::
	.string "Whoa, look at this bug! It came\n"
	.string "crawling right out of that black\l"
	.string "crack in the air!\p"
	.string "It's mine now. Let's see what it\n"
	.string "can do!$"

ViridianForest_Text_DerekDefeat::
	.string "It doesn't fight like anything I've\n"
	.string "ever seen…$"

ViridianForest_Text_DerekPostBattle::
	.string "That KRICKETOT wasn't from around\n"
	.string "here. Neither was that crack it\l"
	.string "fell out of.$"

ViridianForest_Text_PennyIntro::
	.string "This little pond bug skated right\n"
	.string "out of the rift scar over there!\p"
	.string "I don't know what it is, but it's\n"
	.string "battle-ready!$"

ViridianForest_Text_PennyDefeat::
	.string "Aw! It slipped right past my\n"
	.string "SURSKIT'S guard!$"

ViridianForest_Text_PennyPostBattle::
	.string "The whole forest smells different\n"
	.string "since these scars opened up.$"

ViridianForest_Text_ColeIntro::
	.string "Check it out! This thing rolled out\n"
	.string "of a rift scar like it owned the\l"
	.string "place!$"

ViridianForest_Text_ColeDefeat::
	.string "Whoa!\n"
	.string "That VENONAT means business!$"

ViridianForest_Text_ColePostBattle::
	.string "It's not even scared of the scar\n"
	.string "it came from. Weird little guy.$"

ViridianForest_Text_TessIntro::
	.string "Found this one clinging to the\n"
	.string "edge of a scar, chewing on the\l"
	.string "bark like it belonged here.\p"
	.string "Let's battle!$"

ViridianForest_Text_TessDefeat::
	.string "That NINCADA dug clean through my\n"
	.string "strategy!$"

ViridianForest_Text_TessPostBattle::
	.string "More of these scars keep opening.\n"
	.string "More bugs keep coming through.$"

