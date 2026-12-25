CeruleanCity_Gym_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, CeruleanCity_Gym_OnResume
	.byte 0

@ The rain is on the roof until the anchor under the cave lets go. Then the hall is quiet.
@ (A sound on its own player: the warp out, the START menu and battles stop it like outdoor rain.)
CeruleanCity_Gym_OnResume::
	goto_if_ge VAR_INTERSTELLAR_STATE, 7, CeruleanCity_Gym_OnResume_Quiet
	playse SE_RAIN
	end

CeruleanCity_Gym_OnResume_Quiet::
	end

@ MISTY. Before the battle: her story once, with a rescue call over the radio in the middle of it. After it:
@ still looking for one man, and once MEWTWO is free the river lets go and he is found.
CeruleanCity_Gym_EventScript_Misty::
	famechecker FAMECHECKER_MISTY, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	call_if_unset FLAG_DEFEATED_MISTY, CeruleanCity_Gym_EventScript_MistyStory
	trainerbattle_single TRAINER_LEADER_MISTY, CeruleanCity_Gym_Text_MistyIntro, CeruleanCity_Gym_Text_MistyDefeat, CeruleanCity_Gym_EventScript_MistyDefeated, NO_MUSIC
	goto_if_unset FLAG_GOT_TM03_FROM_MISTY, CeruleanCity_Gym_EventScript_GiveTM03
	goto_if_ge VAR_INTERSTELLAR_STATE, 7, CeruleanCity_Gym_EventScript_MistyStillWater
	msgbox CeruleanCity_Gym_Text_MistyPostBattle
	release
	end

CeruleanCity_Gym_EventScript_MistyStillWater::
	msgbox CeruleanCity_Gym_Text_MistyStillWater
	release
	end

CeruleanCity_Gym_EventScript_MistyStory::
	lock
	faceplayer
	goto_if_set FLAG_INTERSTELLAR_MISTY_STORY_TOLD, CeruleanCity_Gym_EventScript_MistyAgain
	setflag FLAG_INTERSTELLAR_MISTY_STORY_TOLD
	msgbox CeruleanCity_Gym_Text_MistyWetShoes
	closemessage
	delay 16
	playse SE_PC_ON
	delay 24
	playse SE_PC_ON
	applymovement LOCALID_CERULEAN_GYM_RADIO, CeruleanCity_Gym_Movement_RadioOperatorCalls
	applymovement LOCALID_CERULEAN_GYM_MISTY, CeruleanCity_Gym_Movement_MistyListens
	waitmovement 0
	msgbox CeruleanCity_Gym_Text_RadioCall
	closemessage
	applymovement LOCALID_CERULEAN_GYM_MISTY, CeruleanCity_Gym_Movement_MistyTurnsToPool
	waitmovement 0
	msgbox CeruleanCity_Gym_Text_MistyOrders
	closemessage
	playmoncry SPECIES_LAPRAS, CRY_MODE_NORMAL
	applymovement LOCALID_CERULEAN_GYM_LAPRAS, CeruleanCity_Gym_Movement_LaprasReady
	waitmovement 0
	waitmoncry
	applymovement LOCALID_CERULEAN_GYM_RADIO, CeruleanCity_Gym_Movement_RadioOperatorTurnsBack
	waitmovement 0
	faceplayer
	delay 10
	msgbox CeruleanCity_Gym_Text_MistyTheCount
	return

CeruleanCity_Gym_EventScript_MistyAgain::
	msgbox CeruleanCity_Gym_Text_MistyAgain
	return

CeruleanCity_Gym_Movement_RadioOperatorCalls:
	face_down
	emote_exclamation_mark
	step_end

CeruleanCity_Gym_Movement_RadioOperatorTurnsBack:
	face_up
	step_end

CeruleanCity_Gym_Movement_MistyListens:
	delay_16
	walk_in_place_faster_up
	delay_16
	step_end

CeruleanCity_Gym_Movement_MistyTurnsToPool:
	walk_in_place_faster_left
	delay_8
	step_end

CeruleanCity_Gym_Movement_LaprasReady:
	emote_exclamation_mark
	jump_in_place_left
	jump_in_place_left
	step_end

CeruleanCity_Gym_EventScript_MistyDefeated::
	famechecker FAMECHECKER_MISTY, 1
	setflag FLAG_DEFEATED_MISTY
	setflag FLAG_BADGE02_GET
	setrespawn HEAL_LOCATION_CERULEAN_CITY
	set_gym_trainers_frlg 2
	msgbox CeruleanCity_Gym_Text_MistyWhatISaw
	goto CeruleanCity_Gym_EventScript_GiveTM03
	end

CeruleanCity_Gym_EventScript_GiveTM03::
	msgbox CeruleanCity_Gym_Text_ExplainCascadeBadge
	checkitemspace ITEM_TM03
	goto_if_eq VAR_RESULT, FALSE, CeruleanCity_Gym_EventScript_NoRoomForTM03
	giveitem_msg CeruleanCity_Gym_Text_ReceivedTM03FromMisty, ITEM_TM03
	setflag FLAG_GOT_TM03_FROM_MISTY
	msgbox CeruleanCity_Gym_Text_ExplainTM03
	goto_if_ge VAR_INTERSTELLAR_STATE, 7, CeruleanCity_Gym_EventScript_MistyStillWater
	msgbox CeruleanCity_Gym_Text_MistyWhereNext
	release
	end

CeruleanCity_Gym_EventScript_NoRoomForTM03::
	msgbox CeruleanCity_Gym_Text_BetterMakeRoomForThis
	release
	end

CeruleanCity_Gym_EventScript_Diana::
	trainerbattle_single TRAINER_PICNICKER_DIANA, CeruleanCity_Gym_Text_DianaIntro, CeruleanCity_Gym_Text_DianaDefeat
	goto_if_ge VAR_INTERSTELLAR_STATE, 7, CeruleanCity_Gym_EventScript_DianaStillWater
	msgbox CeruleanCity_Gym_Text_DianaPostBattle, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_EventScript_DianaStillWater::
	msgbox CeruleanCity_Gym_Text_DianaStillWater, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_EventScript_Luis::
	trainerbattle_single TRAINER_SWIMMER_MALE_LUIS, CeruleanCity_Gym_Text_LuisIntro, CeruleanCity_Gym_Text_LuisDefeat
	famechecker FAMECHECKER_MISTY, 2
	goto_if_set FLAG_BADGE02_GET, CeruleanCity_Gym_EventScript_LuisAfterMisty
	msgbox CeruleanCity_Gym_Text_LuisPostBattle, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_EventScript_LuisAfterMisty::
	msgbox CeruleanCity_Gym_Text_LuisAfterMisty, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_EventScript_Tess::
	trainerbattle_single TRAINER_INTERSTELLAR_CERULEAN_GYM_2, CeruleanCity_Gym_Text_TessIntro, CeruleanCity_Gym_Text_TessDefeat
	msgbox CeruleanCity_Gym_Text_TessPostBattle, MSGBOX_AUTOCLOSE
	end

@ The people on the deck.
CeruleanCity_Gym_EventScript_RadioOperator::
	lock
	faceplayer
	call_if_lt VAR_INTERSTELLAR_STATE, 7, CeruleanCity_Gym_EventScript_RadioOperatorBusy
	call_if_ge VAR_INTERSTELLAR_STATE, 7, CeruleanCity_Gym_EventScript_RadioOperatorQuiet
	closemessage
	applymovement LOCALID_CERULEAN_GYM_RADIO, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

CeruleanCity_Gym_EventScript_RadioOperatorBusy::
	msgbox CeruleanCity_Gym_Text_RadioOperator
	return

CeruleanCity_Gym_EventScript_RadioOperatorQuiet::
	msgbox CeruleanCity_Gym_Text_RadioOperatorQuiet
	return

CeruleanCity_Gym_EventScript_OldWoman::
	msgbox CeruleanCity_Gym_Text_OldWoman, MSGBOX_NPC
	end

CeruleanCity_Gym_EventScript_LittleGirl::
	lock
	faceplayer
	msgbox CeruleanCity_Gym_Text_LittleGirl
	closemessage
	playmoncry SPECIES_MARILL, CRY_MODE_NORMAL
	waitmoncry
	release
	end

CeruleanCity_Gym_EventScript_Poliwhirl::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_POLIWHIRL, CRY_MODE_NORMAL
	msgbox CeruleanCity_Gym_Text_Poliwhirl
	waitmoncry
	release
	end

CeruleanCity_Gym_EventScript_Board::
	lockall
	goto_if_ge VAR_INTERSTELLAR_STATE, 7, CeruleanCity_Gym_EventScript_BoardAllFound
	msgbox CeruleanCity_Gym_Text_Board
	releaseall
	end

CeruleanCity_Gym_EventScript_BoardAllFound::
	msgbox CeruleanCity_Gym_Text_BoardAllFound
	releaseall
	end

CeruleanCity_Gym_EventScript_Radio::
	msgbox CeruleanCity_Gym_Text_Radio, MSGBOX_SIGN
	end

CeruleanCity_Gym_EventScript_Crates::
	msgbox CeruleanCity_Gym_Text_Crates, MSGBOX_SIGN
	end

CeruleanCity_Gym_EventScript_Cot::
	msgbox CeruleanCity_Gym_Text_Cot, MSGBOX_SIGN
	end

CeruleanCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_MISTY, CeruleanCity_Gym_EventScript_GymGuyPostVictory
	msgbox CeruleanCity_Gym_Text_GymGuyAdvice
	release
	end

CeruleanCity_Gym_EventScript_GymGuyPostVictory::
	msgbox CeruleanCity_Gym_Text_WeMakePrettyGoodTeam
	release
	end

CeruleanCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, CeruleanCity_Gym_EventScript_GymStatuePostVictory
	msgbox CeruleanCity_Gym_Text_GymStatue
	releaseall
	end

CeruleanCity_Gym_EventScript_GymStatuePostVictory::
	msgbox CeruleanCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

CeruleanCity_Gym_Text_MistyWetShoes::
	.string "MISTY: Wet shoes. Good. The dry\n"
	.string "ones only come to look.\p"
	.string "This is a GYM and a lifeboat\n"
	.string "station. We do badges between\l"
	.string "calls.\p"
	.string "The river didn't rise, you know.\n"
	.string "It moved over. It remembers an\l"
	.string "older bed.\p"
	.string "There's a street on that bed now.\n"
	.string "People were asleep on it.$"

CeruleanCity_Gym_Text_RadioCall::
	.string "RADIO: …north bank. Two on a roof,\n"
	.string "and a MEOWTH. Water's at the\l"
	.string "gutter. Over.$"

CeruleanCity_Gym_Text_MistyOrders::
	.string "MISTY: Rope, not the boat! It\n"
	.string "can't turn in the lane!\p"
	.string "LAPRAS, you're up in ten!$"

CeruleanCity_Gym_Text_MistyTheCount::
	.string "MISTY: That'll make forty-three.\n"
	.string "I keep the count on the board.\p"
	.string "There's one I can't find. The old\n"
	.string "man who taught me to swim.\p"
	.string "He'd say the river's showing off.\n"
	.string "I'd like to hear him say it.$"

CeruleanCity_Gym_Text_MistyAgain::
	.string "MISTY: You dried off. Good.\n"
	.string "I haven't.$"

CeruleanCity_Gym_Text_MistyIntro::
	.string "I've got ten minutes. You want to\n"
	.string "go in that cave? Then show me you\l"
	.string "can read water!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

CeruleanCity_Gym_Text_MistyDefeat::
	.string "…The pool went flat.\n"
	.string "It never does that for me.\p"
	.string "All right. The CASCADEBADGE.\p"
	.string "{FONT_NORMAL}{PLAYER} received the CASCADEBADGE\n"
	.string "from MISTY!{PAUSE_MUSIC}{PLAY_BGM}{MUS_OBTAIN_BADGE}{PAUSE 0xFE}{PAUSE 0x56}{RESUME_MUSIC}\p"
	.string "{FONT_FEMALE}My swimmers get theirs when they\n"
	.string "bring somebody home. You're\l"
	.string "getting yours early.$"

CeruleanCity_Gym_Text_MistyWhatISaw::
	.string "MISTY: You didn't fight the\n"
	.string "current. You waited, and then you\l"
	.string "moved.\p"
	.string "That's most of rescue. The rest\n"
	.string "is towels.$"

CeruleanCity_Gym_Text_ExplainCascadeBadge::
	.string "The badge makes POKéMON up to\n"
	.string "Lv. 30 obey, even traded ones.\p"
	.string "And you can use CUT out of battle\n"
	.string "now, for small trees.\p"
	.string "Take my favorite TM, too.$"

CeruleanCity_Gym_Text_ReceivedTM03FromMisty::
	.string "{PLAYER} received TM03\n"
	.string "from MISTY.$"

CeruleanCity_Gym_Text_ExplainTM03::
	.string "TM03 teaches WATER PULSE.\n"
	.string "Use it on an aquatic POKéMON!$"

CeruleanCity_Gym_Text_MistyWhereNext::
	.string "Now listen. No, listen. In the\n"
	.string "pipes. That hum.\p"
	.string "It's the cave behind the city.\n"
	.string "Every river we have is running\l"
	.string "TO it.\p"
	.string "STEVEN's been out on the west bank\n"
	.string "for days, talking to rocks. He\l"
	.string "knows a way across.\p"
	.string "Whatever's in there, it's holding\n"
	.string "on to something. People do that,\l"
	.string "too, right before they go under.\p"
	.string "Go and get it, {PLAYER}.$"

CeruleanCity_Gym_Text_BetterMakeRoomForThis::
	.string "You better make room for this!$"

CeruleanCity_Gym_Text_MistyPostBattle::
	.string "MISTY: Forty-three. The MEOWTH\n"
	.string "bit two of my swimmers. It's fine.\p"
	.string "Still one name on the board. I go\n"
	.string "out again at six.\p"
	.string "You take the cave. STEVEN is on\n"
	.string "the west bank. If the hum stops,\l"
	.string "I'll know it was you.$"

CeruleanCity_Gym_Text_MistyStillWater::
	.string "MISTY: Shh. Hear that?\p"
	.string "…Exactly. It stopped pulling. It's\n"
	.string "just lying there now. I think it's\l"
	.string "embarrassed.\p"
	.string "And we found him! Out where the\n"
	.string "river used to be, in a chair, with\l"
	.string "a fishing rod.\p"
	.string "“What kept you?” he says.\p"
	.string "Forty-four. I counted twice, and\n"
	.string "then I sat down for a while.\p"
	.string "You're going through that gate,\n"
	.string "aren't you?\p"
	.string "Then swim across it, {PLAYER}, not\n"
	.string "against it. That's all I know.\l"
	.string "It's always been enough.$"

CeruleanCity_Gym_Text_DianaIntro::
	.string "What? You? In the middle of a\n"
	.string "flood watch?\p"
	.string "I've been up two nights folding\n"
	.string "blankets. I could use a win!$"

CeruleanCity_Gym_Text_DianaDefeat::
	.string "Overwhelmed…\n"
	.string "like the north bank levee!$"

CeruleanCity_Gym_Text_DianaPostBattle::
	.string "Watch the lane ropes. They're\n"
	.string "tied straight.\p"
	.string "By noon they all bend north,\n"
	.string "toward the cave. Every day. And\l"
	.string "there's no current in a pool.$"

CeruleanCity_Gym_Text_DianaStillWater::
	.string "The lane ropes are hanging\n"
	.string "straight. I keep looking at them.$"

CeruleanCity_Gym_Text_LuisIntro::
	.string "Splash!\p"
	.string "Nobody gets past the first buoy!\n"
	.string "House rule! …The house is under\l"
	.string "water, but it's still a rule!$"

CeruleanCity_Gym_Text_LuisDefeat::
	.string "That can't be!$"

CeruleanCity_Gym_Text_LuisPostBattle::
	.string "MISTY pulled six families off\n"
	.string "their rooftops last week and\l"
	.string "STILL made time to train.\p"
	.string "She won't lose to someone like\n"
	.string "you!\p"
	.string "…Probably.$"

CeruleanCity_Gym_Text_LuisAfterMisty::
	.string "You beat MISTY? In a flood?\p"
	.string "She'll be out on the north bank by\n"
	.string "now, telling the river about you.$"

CeruleanCity_Gym_Text_TessIntro::
	.string "Hold this rope a second? Thanks.\p"
	.string "I've been in the water since five.\n"
	.string "A battle counts as a break!$"

CeruleanCity_Gym_Text_TessDefeat::
	.string "That was NOT a break!$"

CeruleanCity_Gym_Text_TessPostBattle::
	.string "Monday I tied my rope to a lamp\n"
	.string "post. Tuesday the post stood in a\l"
	.string "field, and there was no city yet.\p"
	.string "I swam back very fast.\p"
	.string "Now I tie it to LAPRAS.$"

CeruleanCity_Gym_Text_RadioOperator::
	.string "North bank, say again? …Copy.\n"
	.string "Rope's on its way.\p"
	.string "Some of the voices on this set\n"
	.string "aren't from this year. One of them\l"
	.string "wants a doctor for a RAPIDASH and\l"
	.string "cart.\p"
	.string "I write them all down. You never\n"
	.string "know which roof comes back.$"

CeruleanCity_Gym_Text_RadioOperatorQuiet::
	.string "Not a peep since this morning.\p"
	.string "I keep the set on. It's nice,\n"
	.string "hearing nobody need anything.$"

CeruleanCity_Gym_Text_OldWoman::
	.string "My house is under the river. The\n"
	.string "river says it was there first.\p"
	.string "I told it I pay the taxes.$"

CeruleanCity_Gym_Text_LittleGirl::
	.string "The water came up the stairs, so\n"
	.string "I went up the stairs. Then there\l"
	.string "weren't any more stairs.\p"
	.string "MARILL came in through the window\n"
	.string "and I held on to its tail.\p"
	.string "It's a very good tail.$"

CeruleanCity_Gym_Text_Poliwhirl::
	.string "POLIWHIRL: Rrroli!\p"
	.string "It's counting the blankets. It\n"
	.string "gets to ten and looks at its\l"
	.string "hands.$"

CeruleanCity_Gym_Text_Board::
	.string "A map of CERULEAN, with two rivers\n"
	.string "drawn on it: ours, and one marked\l"
	.string "“HERS, 300 YRS AGO?”\p"
	.string "FOUND: 41, crossed out. 43.\n"
	.string "NOT FOUND: 1.\p"
	.string "Next to the 1, somebody has drawn\n"
	.string "a small fish.$"

CeruleanCity_Gym_Text_BoardAllFound::
	.string "A map of CERULEAN, with one river\n"
	.string "drawn on it.\p"
	.string "FOUND: 44. NOT FOUND: 0.\p"
	.string "The zero has been drawn over so\n"
	.string "many times it went through the\l"
	.string "paper.$"

CeruleanCity_Gym_Text_Radio::
	.string "RADIO: …krrk… is it still raining\n"
	.string "where you are? Over.\p"
	.string "RADIO: …krrk… what year is it\n"
	.string "where you are? Over.$"

CeruleanCity_Gym_Text_Crates::
	.string "Soup, blankets, candles, and one\n"
	.string "box marked “GYM TROPHIES - THROW\l"
	.string "OUT IF WE NEED THE BOX.”$"

CeruleanCity_Gym_Text_Cot::
	.string "A cot, still warm. Somebody has\n"
	.string "folded the blanket very neatly.$"

CeruleanCity_Gym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "Lifeboat in the pool, soup on the\n"
	.string "deck, a door with a PSYDUCK on\l"
	.string "it… some GYM, huh?\p"
	.string "The advice still stands: MISTY\n"
	.string "is a WATER pro.\p"
	.string "GRASS-types drink her attacks.\n"
	.string "ELECTRIC-types zap the pool.\p"
	.string "One more thing. If the water\n"
	.string "flinches mid-battle…\p"
	.string "…that's not MISTY doing it.$"

CeruleanCity_Gym_Text_WeMakePrettyGoodTeam::
	.string "You beat MISTY!\n"
	.string "See, what'd I tell ya?\p"
	.string "She laughed, too. Did you hear?\n"
	.string "The whole deck went quiet.\p"
	.string "You and me, kid, we make a pretty\n"
	.string "darn-good team!$"

CeruleanCity_Gym_Text_GymStatue::
	.string "CERULEAN POKéMON GYM\n"
	.string "LEADER: MISTY\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

CeruleanCity_Gym_Text_GymStatuePlayerWon::
	.string "CERULEAN POKéMON GYM\n"
	.string "LEADER: MISTY\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"
