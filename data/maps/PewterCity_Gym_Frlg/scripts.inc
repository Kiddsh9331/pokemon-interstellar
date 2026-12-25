PewterCity_Gym_Frlg_MapScripts::
	.byte 0

@ BROCK. Before the battle: his story once (with a scare from over MT. MOON), then straight to business on
@ a rematch. After it: three moods, on the BOULDERBADGE, on MISTY's badge and on the still sky after MEWTWO.
PewterCity_Gym_EventScript_Brock::
	famechecker FAMECHECKER_BROCK, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	call_if_unset FLAG_DEFEATED_BROCK, PewterCity_Gym_EventScript_BrockStory
	trainerbattle_single TRAINER_LEADER_BROCK, PewterCity_Gym_Text_BrockIntro, PewterCity_Gym_Text_BrockDefeat, PewterCity_Gym_EventScript_DefeatedBrock, NO_MUSIC
	goto_if_unset FLAG_GOT_TM39_FROM_BROCK, PewterCity_Gym_EventScript_GiveTM39
	goto_if_ge VAR_INTERSTELLAR_STATE, 7, PewterCity_Gym_EventScript_BrockStillSky
	goto_if_set FLAG_BADGE02_GET, PewterCity_Gym_EventScript_BrockAfterMisty
	msgbox PewterCity_Gym_Text_BrockPostBattle
	release
	end

PewterCity_Gym_EventScript_BrockAfterMisty::
	msgbox PewterCity_Gym_Text_BrockAfterMisty
	release
	end

PewterCity_Gym_EventScript_BrockStillSky::
	msgbox PewterCity_Gym_Text_BrockStillSky
	release
	end

PewterCity_Gym_EventScript_BrockStory::
	lock
	faceplayer
	goto_if_set FLAG_INTERSTELLAR_BROCK_STORY_TOLD, PewterCity_Gym_EventScript_BrockAgain
	setflag FLAG_INTERSTELLAR_BROCK_STORY_TOLD
	call_if_set FLAG_INTERSTELLAR_PEWTER_BROCK_MET, PewterCity_Gym_EventScript_BrockWeMet
	call_if_unset FLAG_INTERSTELLAR_PEWTER_BROCK_MET, PewterCity_Gym_EventScript_BrockFirstMeeting
	msgbox PewterCity_Gym_Text_BrockNursery
	closemessage
	delay 16
	playmoncry SPECIES_AERODACTYL, CRY_MODE_ECHO_END
	delay 24
	playse SE_THUNDER2
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	applymovement LOCALID_PEWTER_GYM_KABUTO, Common_Movement_ExclamationMark
	applymovement LOCALID_PEWTER_GYM_CRANIDOS, Common_Movement_ExclamationMark
	applymovement LOCALID_PEWTER_GYM_SHIELDON, PewterCity_Gym_Movement_Startled
	applymovement LOCALID_PEWTER_GYM_LILEEP, PewterCity_Gym_Movement_Startled
	waitmoncry
	playse SE_PIN
	applymovement LOCALID_PEWTER_GYM_BROCK, PewterCity_Gym_Movement_BrockLooksUp
	waitmovement 0
	msgbox PewterCity_Gym_Text_BrockShadow
	closemessage
	applymovement LOCALID_PEWTER_GYM_BROCK, PewterCity_Gym_Movement_BrockCountsHeads
	waitmovement 0
	msgbox PewterCity_Gym_Text_BrockEasy
	closemessage
	faceplayer
	delay 10
	msgbox PewterCity_Gym_Text_BrockWhyWeFight
	return

PewterCity_Gym_EventScript_BrockWeMet::
	msgbox PewterCity_Gym_Text_BrockWeMet
	return

PewterCity_Gym_EventScript_BrockFirstMeeting::
	msgbox PewterCity_Gym_Text_BrockFirstMeeting
	return

PewterCity_Gym_EventScript_BrockAgain::
	msgbox PewterCity_Gym_Text_BrockAgain
	return

PewterCity_Gym_Movement_Startled:
	emote_exclamation_mark
	jump_in_place_down
	step_end

PewterCity_Gym_Movement_BrockLooksUp:
	walk_in_place_faster_up
	delay_16
	delay_16
	delay_16
	step_end

PewterCity_Gym_Movement_BrockCountsHeads:
	walk_in_place_faster_left
	delay_16
	delay_16
	walk_in_place_faster_right
	delay_16
	delay_16
	step_end

PewterCity_Gym_EventScript_DefeatedBrock::
	famechecker FAMECHECKER_BROCK, 1
	setflag FLAG_DEFEATED_BROCK
	setflag FLAG_BADGE01_GET
	setvar VAR_MAP_SCENE_PEWTER_CITY, 1
	setflag FLAG_HIDE_PEWTER_CITY_GYM_GUIDE
	set_gym_trainers_frlg 1
	msgbox PewterCity_Gym_Text_BrockWhatISaw
	goto PewterCity_Gym_EventScript_GiveTM39
	end

PewterCity_Gym_EventScript_GiveTM39::
	msgbox PewterCity_Gym_Text_TakeThisWithYou
	checkitemspace ITEM_TM39
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Gym_EventScript_NoRoomForTM39
	giveitem_msg PewterCity_Gym_Text_ReceivedTM39FromBrock, ITEM_TM39
	setflag FLAG_GOT_TM39_FROM_BROCK
	msgbox PewterCity_Gym_Text_ExplainTM39
	msgbox PewterCity_Gym_Text_BrockWhereNext
	release
	end

PewterCity_Gym_EventScript_NoRoomForTM39::
	msgbox PewterCity_Gym_Text_DontHaveRoomForThis
	release
	end

PewterCity_Gym_EventScript_Liam::
	trainerbattle_single TRAINER_CAMPER_LIAM, PewterCity_Gym_Text_LiamIntro, PewterCity_Gym_Text_LiamDefeat
	msgbox PewterCity_Gym_Text_LiamPostBattle, MSGBOX_AUTOCLOSE
	end

PewterCity_Gym_EventScript_Owen::
	trainerbattle_single TRAINER_INTERSTELLAR_PEWTER_GYM_2, PewterCity_Gym_Text_OwenIntro, PewterCity_Gym_Text_OwenDefeat
	msgbox PewterCity_Gym_Text_OwenPostBattle, MSGBOX_AUTOCLOSE
	end

@ The patients.
PewterCity_Gym_EventScript_Kabuto::
	lock
	waitse
	playmoncry SPECIES_KABUTO, CRY_MODE_NORMAL
	msgbox PewterCity_Gym_Text_Kabuto
	waitmoncry
	release
	end

PewterCity_Gym_EventScript_Lileep::
	lock
	waitse
	playmoncry SPECIES_LILEEP, CRY_MODE_NORMAL
	msgbox PewterCity_Gym_Text_Lileep
	waitmoncry
	release
	end

PewterCity_Gym_EventScript_Cranidos::
	lock
	waitse
	playmoncry SPECIES_CRANIDOS, CRY_MODE_WEAK
	msgbox PewterCity_Gym_Text_Cranidos
	waitmoncry
	release
	end

PewterCity_Gym_EventScript_Shieldon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SHIELDON, CRY_MODE_NORMAL
	msgbox PewterCity_Gym_Text_Shieldon
	waitmoncry
	release
	end

PewterCity_Gym_EventScript_Skeleton::
	msgbox PewterCity_Gym_Text_Skeleton, MSGBOX_SIGN
	end

PewterCity_Gym_EventScript_Crates::
	msgbox PewterCity_Gym_Text_Crates, MSGBOX_SIGN
	end

PewterCity_Gym_EventScript_Fire::
	msgbox PewterCity_Gym_Text_Fire, MSGBOX_SIGN
	end

PewterCity_Gym_EventScript_Bedroll::
	msgbox PewterCity_Gym_Text_Bedroll, MSGBOX_SIGN
	end

PewterCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_BROCK, PewterCity_Gym_EventScript_GymGuyPostVictory
	msgbox PewterCity_Gym_Text_LetMeTakeYouToTheTop, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PewterCity_Gym_EventScript_GymGuyTakeMeToTop
	goto_if_eq VAR_RESULT, NO, PewterCity_Gym_EventScript_GymGuyDontTakeMeToTop
	end

PewterCity_Gym_EventScript_GymGuyPostVictory::
	msgbox PewterCity_Gym_Text_YoureChampMaterial
	release
	end

PewterCity_Gym_EventScript_GymGuyTakeMeToTop::
	msgbox PewterCity_Gym_Text_LetsGetHappening
	goto PewterCity_Gym_EventScript_GymGuyAdvice
	end

PewterCity_Gym_EventScript_GymGuyDontTakeMeToTop::
	msgbox PewterCity_Gym_Text_ItsFreeLetsGetHappening
	goto PewterCity_Gym_EventScript_GymGuyAdvice
	end

PewterCity_Gym_EventScript_GymGuyAdvice::
	msgbox PewterCity_Gym_Text_TryDifferentPartyOrders
	release
	end

PewterCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, PewterCity_Gym_EventScript_GymStatuePostVictory
	msgbox PewterCity_Gym_Text_GymStatue
	releaseall
	end

PewterCity_Gym_EventScript_GymStatuePostVictory::
	msgbox PewterCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

PewterCity_Gym_Text_BrockFirstMeeting::
	.string "I'm BROCK. You're the kid who\n"
	.string "fell out of the sky.\p"
	.string "Mind the snow. Mind the straw.\n"
	.string "Mostly mind the straw.$"

PewterCity_Gym_Text_BrockWeMet::
	.string "You came in out of the cold.\n"
	.string "Good. I said I'd be here.\p"
	.string "I'm always here, these days.$"

PewterCity_Gym_Text_BrockNursery::
	.string "This was a GYM. Then the fossils\n"
	.string "in the MUSEUM woke up, all in one\l"
	.string "night, and the MUSEUM has no fire.\p"
	.string "So I carried them over. Eleven\n"
	.string "trips, in the snow.\p"
	.string "They woke up hungry. A hundred\n"
	.string "million years is a long time to\l"
	.string "wait for breakfast.\p"
	.string "That's my bed, by the fire. If I\n"
	.string "sleep at home, they cry.$"

PewterCity_Gym_Text_BrockShadow::
	.string "BROCK: …There. That one.\p"
	.string "Every night, the same wings over\n"
	.string "MT. MOON. Round and round.\p"
	.string "It's looking for a cliff that\n"
	.string "fell into the sea before there\l"
	.string "were people.$"

PewterCity_Gym_Text_BrockEasy::
	.string "Easy. Easy, all of you.\n"
	.string "It's a big sky. It isn't angry.$"

PewterCity_Gym_Text_BrockWhyWeFight::
	.string "Half of PEWTER has packed. The\n"
	.string "other half asks me if it's safe.\p"
	.string "And OAK wants a kid to walk under\n"
	.string "those wings, to the cave past\l"
	.string "CERULEAN.\p"
	.string "I won't send you on a promise.\n"
	.string "I'd rather lose to you.$"

PewterCity_Gym_Text_BrockAgain::
	.string "BROCK: Back on your feet. Good.\p"
	.string "The little ones were worried.\n"
	.string "So was I, a bit.$"

PewterCity_Gym_Text_BrockIntro::
	.string "Rock doesn't run. I've held this\n"
	.string "spot since the first snow.\p"
	.string "Make me take one step back!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PewterCity_Gym_Text_BrockDefeat::
	.string "…One step.\n"
	.string "Huh. I'd forgotten the floor\l"
	.string "goes on behind me.\p"
	.string "Here. The BOULDERBADGE.\p"
	.string "{FONT_NORMAL}{PLAYER} received the BOULDERBADGE\n"
	.string "from BROCK!{PAUSE_MUSIC}{PLAY_BGM}{MUS_OBTAIN_BADGE}{PAUSE 0xFE}{PAUSE 0x56}{RESUME_MUSIC}\p"
	.string "{FONT_MALE}It used to mean you're strong.\n"
	.string "This winter it means people can\l"
	.string "lean on you.$"

PewterCity_Gym_Text_BrockWhatISaw::
	.string "BROCK: Know what I watched? Not\n"
	.string "the hits.\p"
	.string "Your POKéMON look back at you\n"
	.string "before they move. Every time.\p"
	.string "The little ones do that now. It\n"
	.string "took me a month and a lot of stew.$"

PewterCity_Gym_Text_TakeThisWithYou::
	.string "Take this with you, too.$"

PewterCity_Gym_Text_ReceivedTM39FromBrock::
	.string "{PLAYER} received TM39\n"
	.string "from BROCK.$"

PewterCity_Gym_Text_ExplainTM39::
	.string "TM39 is ROCK TOMB. It drops\n"
	.string "boulders on the foe and slows it\l"
	.string "down.\p"
	.string "Slow is good. Things that are\n"
	.string "slow get to think.$"

PewterCity_Gym_Text_BrockWhereNext::
	.string "Now the bad part. MT. MOON is\n"
	.string "loud at night.\p"
	.string "It isn't the ZUBAT. Something\n"
	.string "under it hums, and the rock has\l"
	.string "started humming back.\p"
	.string "A girl with a scanner went up\n"
	.string "that way. MAY. She asked if you'd\l"
	.string "been through. Twice.\p"
	.string "Past the mountain, MISTY is\n"
	.string "keeping CERULEAN above water.\l"
	.string "Tell her PEWTER still stands.$"

PewterCity_Gym_Text_BrockPostBattle::
	.string "BROCK: They ate. All of them.\n"
	.string "First quiet evening since the\l"
	.string "snow came.\p"
	.string "Keep to the lamps in MT. MOON. If\n"
	.string "the wall hums, take another wall.\p"
	.string "If you catch up with MAY, tell her\n"
	.string "there's stew. And tell MISTY\l"
	.string "we're still standing.$"

PewterCity_Gym_Text_BrockAfterMisty::
	.string "BROCK: MISTY sent word. “Your kid\n"
	.string "hits like a floodgate.”\p"
	.string "From her, that's a love letter.\p"
	.string "So it's the cave now. People call\n"
	.string "the thing in there a monster.\p"
	.string "They said that about CRANIDOS.\n"
	.string "CRANIDOS was cold, and hungry,\l"
	.string "and a long way from home.\p"
	.string "Look at it that way first. Then\n"
	.string "hit it as hard as you have to.$"

PewterCity_Gym_Text_BrockStillSky::
	.string "BROCK: The wings stopped circling.\p"
	.string "Last night it came down on the\n"
	.string "ridge, tucked its head in, and\l"
	.string "slept. So I did, too. At home.\p"
	.string "I was back here by four. The\n"
	.string "floor's better, it turns out.\p"
	.string "They're not turning back to stone.\n"
	.string "PEWTER voted. They stay.\p"
	.string "And you've got that look. You're\n"
	.string "going on.\p"
	.string "Then go steady, {PLAYER}. A wall's\n"
	.string "only worth building if somebody\l"
	.string "gets to walk away from it.$"

PewterCity_Gym_Text_DontHaveRoomForThis::
	.string "You don't have room for this.$"

PewterCity_Gym_Text_LiamIntro::
	.string "Stop right there, kid!\p"
	.string "You're ten thousand YEARS from\n"
	.string "facing BROCK!\p"
	.string "…Give or take. Time's been\n"
	.string "slippery around here lately.$"

PewterCity_Gym_Text_LiamDefeat::
	.string "Darn!\p"
	.string "Maybe it was only a thousand.$"

PewterCity_Gym_Text_LiamPostBattle::
	.string "I do the night shift with the\n"
	.string "CRANIDOS. It butts the wall when\l"
	.string "it dreams.\p"
	.string "BROCK gets up every time. Every\n"
	.string "single time. He thinks we don't\l"
	.string "notice.$"

PewterCity_Gym_Text_OwenIntro::
	.string "Careful of the straw!\p"
	.string "I brushed a DOME FOSSIL at the\n"
	.string "MUSEUM for two years. One morning\l"
	.string "it brushed back.\p"
	.string "It's shy with strangers. A battle\n"
	.string "helps. Would you mind?$"

PewterCity_Gym_Text_OwenDefeat::
	.string "It came out of its shell!\n"
	.string "Literally! Let me write that down.$"

PewterCity_Gym_Text_OwenPostBattle::
	.string "The label said EXTINCT. I've\n"
	.string "crossed it out.\p"
	.string "In pencil. BROCK says we don't\n"
	.string "know how long the sky will let us\l"
	.string "keep them.$"

PewterCity_Gym_Text_Kabuto::
	.string "KABUTO: Kuu!\p"
	.string "It taps the rim of the pool, all\n"
	.string "the way round. It's looking for\l"
	.string "the rest of the sea.$"

PewterCity_Gym_Text_Lileep::
	.string "LILEEP: Liii…\p"
	.string "It leans toward the fire like a\n"
	.string "flower to the sun.\p"
	.string "The plants came out of the same\n"
	.string "rift. Nobody has a name for them.$"

PewterCity_Gym_Text_Cranidos::
	.string "CRANIDOS mumbles in its sleep.\p"
	.string "The dent in the wall is exactly\n"
	.string "as high as its head.$"

PewterCity_Gym_Text_Shieldon::
	.string "SHIELDON: Shii!\p"
	.string "It noses your hand, finds no\n"
	.string "food, and forgives you.$"

PewterCity_Gym_Text_Skeleton::
	.string "It walked out of a rift like this,\n"
	.string "without the rest, and stopped here.\p"
	.string "The card says: “KEEPER OF THE\n"
	.string "HALL. Do not feed. It tries.”$"

PewterCity_Gym_Text_Crates::
	.string "PEWTER MUSEUM OF SCIENCE\n"
	.string "FRAGILE - DEAD ROCK\p"
	.string "“DEAD” has been crossed out.\n"
	.string "There are air holes now.$"

PewterCity_Gym_Text_Fire::
	.string "The only fire in town that's\n"
	.string "never been out since the snow.\p"
	.string "A pot of stew the size of a\n"
	.string "SNORLAX has been and gone.$"

PewterCity_Gym_Text_Bedroll::
	.string "BROCK's bed. Four sets of small\n"
	.string "bite marks, and one very old\l"
	.string "blanket.$"

PewterCity_Gym_Text_LetMeTakeYouToTheTop::
	.string "Hiya!\n"
	.string "Still dreaming big? Even NOW?\p"
	.string "…Good. Somebody should.\p"
	.string "The fossils woke up, half the\n"
	.string "GYM's a pond, and BROCK still\l"
	.string "takes every challenger who walks\l"
	.string "in from the snow.\p"
	.string "Know why? A broken world needs a\n"
	.string "champ MORE, not less.\p"
	.string "I'm no TRAINER, but I can talk\n"
	.string "you to the top!$"

PewterCity_Gym_Text_LetsGetHappening::
	.string "All right!\n"
	.string "Let's get happening!$"

PewterCity_Gym_Text_TryDifferentPartyOrders::
	.string "The first POKéMON out in a match is\n"
	.string "at the left of the POKéMON LIST.\p"
	.string "BROCK's are rock, and some of them\n"
	.string "are older than rock.\p"
	.string "WATER and GRASS wear them down.\n"
	.string "Put one of those in front!$"

PewterCity_Gym_Text_ItsFreeLetsGetHappening::
	.string "It's a free service!\n"
	.string "Let's get happening!$"

PewterCity_Gym_Text_YoureChampMaterial::
	.string "Just as I thought!\n"
	.string "You're POKéMON champ material!\p"
	.string "Did you see him, though? He took\n"
	.string "one step back, and then he sat\l"
	.string "down. First time in weeks.$"

PewterCity_Gym_Text_GymStatue::
	.string "PEWTER POKéMON GYM\n"
	.string "LEADER: BROCK\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

PewterCity_Gym_Text_GymStatuePlayerWon::
	.string "PEWTER POKéMON GYM\n"
	.string "LEADER: BROCK\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"
