Route1_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Interstellar_Route1_OnTransition
	.byte 0

@ The tear on the road and the WOOLOO that came out of it. TEMP flags, worked
@ out again on every load; the WOOLOO stays once the scene has played.
Interstellar_Route1_OnTransition::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	goto_if_unset FLAG_INTERSTELLAR_ROUTE1_RIFT_DONE, Interstellar_Route1_OnTransition_Arm
	clearflag FLAG_TEMP_12
	end

@ Armed here with a 2, not by a var that is still 0: a save from before this
@ scene that wakes up on the map does not know its objects yet.
Interstellar_Route1_OnTransition_Arm::
	setvar VAR_TEMP_1, 2
	end

@ The road out of PALLET is two tiles wide here, (12,36) and (13,36).
Interstellar_Route1_EventScript_TearTrigger::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_INTERSTELLAR_ROUTE1_RIFT_DONE, Interstellar_Route1_EventScript_TearDone
	playse SE_THUNDER
	clearflag FLAG_TEMP_13
	addobject LOCALID_INTERSTELLAR_R1_SCAR
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	playse SE_M_TELEPORT
	removeobject LOCALID_INTERSTELLAR_R1_SCAR
	clearflag FLAG_TEMP_11
	addobject LOCALID_INTERSTELLAR_R1_TEAR
	delay 24
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 16
	@ Out it comes. The template says where it grazes later, so start it on the tear.
	playse SE_FALL
	setobjectxyperm LOCALID_INTERSTELLAR_R1_WOOLOO, 13, 33
	clearflag FLAG_TEMP_12
	addobject LOCALID_INTERSTELLAR_R1_WOOLOO
	applymovement LOCALID_INTERSTELLAR_R1_WOOLOO, Interstellar_Route1_Movement_WoolooTumblesOut
	waitmovement 0
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 12, Interstellar_Route1_EventScript_WoolooToColumn12
	playse SE_M_HEADBUTT
	applymovement LOCALID_INTERSTELLAR_R1_WOOLOO, Interstellar_Route1_Movement_WoolooBump
	waitmovement 0
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
	waitmoncry
	msgbox Interstellar_Route1_Text_VoiceWooloo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R1_WOOLOO, Interstellar_Route1_Movement_WoolooListens
	waitmovement 0
	msgbox Interstellar_Route1_Text_VoiceYourRain, MSGBOX_DEFAULT
	closemessage
	@ It shuts in the middle of a word.
	playse SE_M_TELEPORT
	removeobject LOCALID_INTERSTELLAR_R1_TEAR
	clearflag FLAG_TEMP_13
	addobject LOCALID_INTERSTELLAR_R1_SCAR
	delay 30
	removeobject LOCALID_INTERSTELLAR_R1_SCAR
	delay 40
	applymovement LOCALID_INTERSTELLAR_R1_WOOLOO, Interstellar_Route1_Movement_WoolooGoesToLook
	waitmovement 0
	delay 40
	msgbox Interstellar_Route1_Text_JustARoad, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R1_WOOLOO, Interstellar_Route1_Movement_WoolooGrazes
	waitmovement 0
	setobjectxyperm LOCALID_INTERSTELLAR_R1_WOOLOO, 16, 33
	setflag FLAG_INTERSTELLAR_ROUTE1_RIFT_DONE
Interstellar_Route1_EventScript_TearDone::
	releaseall
	end

Interstellar_Route1_EventScript_WoolooToColumn12::
	applymovement LOCALID_INTERSTELLAR_R1_WOOLOO, Common_Movement_WalkLeftFast
	waitmovement 0
	return

Interstellar_Route1_EventScript_Wooloo::
	lock
	faceplayer
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
	msgbox Interstellar_Route1_Text_Wooloo, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Interstellar_Route1_Movement_WoolooTumblesOut:
	jump_2_down
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	step_end

Interstellar_Route1_Movement_WoolooBump:
	jump_in_place_down
	delay_8
	step_end

Interstellar_Route1_Movement_WoolooListens:
	face_up
	delay_16
	emote_question_mark
	delay_16
	step_end

Interstellar_Route1_Movement_WoolooGoesToLook:
	walk_up
	delay_16
	face_left
	delay_16
	face_right
	delay_16
	face_up
	step_end

Interstellar_Route1_Movement_WoolooGrazes:
	walk_slow_right
	walk_slow_right
	face_down
	step_end

Interstellar_Route1_Text_VoiceWooloo::
	.string "“WOOLOO! Oi! Come back here!”$"

Interstellar_Route1_Text_VoiceYourRain::
	.string "“…Hullo? Is somebody there?\p"
	.string "“Blimey. You've got our rain.\p"
	.string "“You couldn't shoo him back over,\n"
	.string "could you? He only listens to--”$"

Interstellar_Route1_Text_JustARoad::
	.string "The road is just a road again.\p"
	.string "WOOLOO looks at the spot where home\n"
	.string "was a moment ago.\p"
	.string "Then it starts on the grass.$"

Interstellar_Route1_Text_Wooloo::
	.string "WOOLOO has found the good grass.\p"
	.string "Every now and then it stops and looks\n"
	.string "up the road, as if somebody called.$"

Route1_EventScript_MartClerk::
	lock
	faceplayer
	goto_if_set FLAG_GOT_POTION_ON_ROUTE_1, Route1_EventScript_AlreadyGotPotion
	msgbox Route1_Text_WorkAtPokeMartTakeSample
	textcolor NPC_TEXT_COLOR_NEUTRAL
	checkitemspace ITEM_POTION
	goto_if_eq VAR_RESULT, FALSE, EventScript_BagIsFull
	bufferitemname STR_VAR_2, ITEM_POTION
	playfanfare MUS_LEVEL_UP
	message gText_ObtainedTheItem
	waitmessage
	waitfanfare
	additem ITEM_POTION
	msgbox Route1_Text_PutPotionAway
	call EventScript_RestorePrevTextColor
	setflag FLAG_GOT_POTION_ON_ROUTE_1
	release
	end

Route1_EventScript_AlreadyGotPotion::
	msgbox Route1_Text_ComeSeeUsIfYouNeedPokeBalls
	release
	end

Route1_EventScript_Boy::
	msgbox Route1_Text_CanJumpFromLedges, MSGBOX_NPC
	end

@ --- Interstellar: on-the-loose Pokémon and uneasy NPC (rift chaos flavor, no battle) ---

Interstellar_EventScript_Route1LooseMon::
	lock
	faceplayer
	msgbox Interstellar_Text_Route1LooseMon, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_Route1UneasyKid::
	msgbox Interstellar_Text_Route1UneasyKid, MSGBOX_NPC
	end

Interstellar_Text_Route1LooseMon::
	.string "A GIRAFARIG steps out of the tall\n"
	.string "grass, blinks at you, and just…\l"
	.string "stands there.\p"
	.string "It shouldn't be anywhere near\n"
	.string "KANTO. It doesn't seem to know\l"
	.string "that.\p"
	.string "It watches you a moment longer,\n"
	.string "then wanders back into the grass.$"

Interstellar_Text_Route1UneasyKid::
	.string "Did you see that GIRAFARIG?\p"
	.string "My dad says POKéMON like that\n"
	.string "don't live anywhere near here.\p"
	.string "Ever since the sky did that\n"
	.string "weird folding thing, stuff's been\l"
	.string "showing up that shouldn't.$"

Route1_EventScript_RouteSign::
	msgbox Route1_Text_RouteSign, MSGBOX_SIGN
	end

Route1_Text_WorkAtPokeMartTakeSample::
	.string "Hi! The MART is still open, even\n"
	.string "with the roads flickering out.\p"
	.string "VIRIDIAN needs supplies and people\n"
	.string "need to keep moving. Take this.$"

Route1_Text_ComeSeeUsIfYouNeedPokeBalls::
	.string "If the wild POKéMON look wrong,\n"
	.string "don't assume they are hostile.\p"
	.string "Come to the MART if you need more\n"
	.string "AEON BALLS or a safe place to ask.$"

Route1_Text_PutPotionAway::
	.string "{PLAYER} put the POTION away in\n"
	.string "the BAG's ITEMS POCKET.$"

Route1_Text_CanJumpFromLedges::
	.string "The ledges still go down. The sky\n"
	.string "doesn't always agree anymore.\p"
	.string "If the air begins to hum, get off\n"
	.string "the road and find solid ground.$"

Route1_Text_RouteSign::
	.string "ROUTE 1\n"
	.string "PALLET TOWN - VIRIDIAN CITY$"
