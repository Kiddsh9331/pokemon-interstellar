Route3_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Interstellar_Route3_OnTransition
	.byte 0

@ ---------------------------------------------------------------------------
@ MAY, twice, both after BROCK. Just inside the road the shadow from the forest
@ goes over and she runs after it. At the far end, below MT. MOON, a tear opens
@ on HOENN and shuts in her face, and she wants a battle before she goes in.
@ All hide flags here are TEMP flags, worked out again on every load.
@   VAR_INTERSTELLAR_KANTO_SCENE 1: the tear has been seen, only the battle is
@   left (the player lost it, or walked off).
@ ---------------------------------------------------------------------------
Interstellar_Route3_OnTransition::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setvar VAR_TEMP_1, 1
	setvar VAR_TEMP_2, 1
	goto_if_unset FLAG_DEFEATED_BROCK, Interstellar_Route3_OT_End
	@ A save that is already past MT. MOON: she is on ROUTE 4, or gone.
	goto_if_set FLAG_INTERSTELLAR_RIVAL4_DONE, Interstellar_Route3_OT_End
	goto_if_set FLAG_INTERSTELLAR_GARY_MT_MOON_DONE, Interstellar_Route3_OT_End
	call_if_unset FLAG_INTERSTELLAR_MAY_ROUTE3_DONE, Interstellar_Route3_OT_MayAtTheStart
	call_if_unset FLAG_INTERSTELLAR_MAY_ROUTE3_BATTLE_DONE, Interstellar_Route3_OT_MayAtTheMountain
Interstellar_Route3_OT_End::
	end

Interstellar_Route3_OT_MayAtTheStart::
	clearflag FLAG_TEMP_11
	setvar VAR_TEMP_1, 2 @ arms the triggers, see ROUTE 1
	return

Interstellar_Route3_OT_MayAtTheMountain::
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	setvar VAR_TEMP_2, 2
	return

@ Column 4, rows 9-11: the whole width of the road.
Interstellar_Route3_EventScript_GlimpseTrigger::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_unset FLAG_DEFEATED_BROCK, Interstellar_Route3_EventScript_GlimpseOver
	goto_if_set FLAG_INTERSTELLAR_MAY_ROUTE3_DONE, Interstellar_Route3_EventScript_GlimpseOver
	setvar VAR_0x8004, 1
	special Interstellar_WingedShadow
	delay 30
	playmoncry SPECIES_AERODACTYL, CRY_MODE_ENCOUNTER
	delay 30
	applymovement LOCALID_INTERSTELLAR_MAY_ROUTE3, Interstellar_Route3_Movement_MayWatchesItGo
	waitmovement 0
	waitmoncry
	applymovement LOCALID_INTERSTELLAR_MAY_ROUTE3, Interstellar_Route3_Movement_MayTurnsToPlayer
	waitmovement 0
	msgbox Interstellar_Route3_Text_MayGlimpse, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_MAY_ROUTE3, Interstellar_Route3_Movement_MayRunsAfterIt
	waitmovement 0
	removeobject LOCALID_INTERSTELLAR_MAY_ROUTE3
	setflag FLAG_INTERSTELLAR_MAY_ROUTE3_DONE
Interstellar_Route3_EventScript_GlimpseOver::
	releaseall
	end

@ The only way up from the road to MT. MOON is (71,8) and (72,8); the triggers
@ are the tiles above them, on row 7. The player ends up at (71,5).
Interstellar_Route3_EventScript_MayNorthTrigger::
	lockall
	setvar VAR_TEMP_2, 1
	goto_if_unset FLAG_DEFEATED_BROCK, Interstellar_Route3_EventScript_MayNorthOver
	goto_if_set FLAG_INTERSTELLAR_MAY_ROUTE3_BATTLE_DONE, Interstellar_Route3_EventScript_MayNorthOver
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 71, Interstellar_Route3_EventScript_PlayerFrom71
	call_if_eq VAR_0x8004, 72, Interstellar_Route3_EventScript_PlayerFrom72
	goto_if_ge VAR_INTERSTELLAR_KANTO_SCENE, 1, Interstellar_Route3_EventScript_MayAgain
	playmoncry SPECIES_ROCKRUFF, CRY_MODE_ENCOUNTER
	applymovement LOCALID_INTERSTELLAR_R3_ROCKRUFF, Interstellar_Route3_Movement_RockruffBarks
	waitmovement 0
	waitmoncry
	msgbox Interstellar_Route3_Text_MayIHearItToo, MSGBOX_DEFAULT
	closemessage
	playse SE_POKENAV_CALL
	applymovement LOCALID_INTERSTELLAR_MAY_R3_NORTH, Common_Movement_ExclamationMark
	waitmovement 0
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 14
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	playse SE_THUNDER
	fadescreenswapbuffers FADE_TO_WHITE
	clearflag FLAG_TEMP_14
	addobject LOCALID_INTERSTELLAR_R3_GATE
	fadescreenswapbuffers FADE_FROM_WHITE
	delay 30
	playse SE_FALL
	clearflag FLAG_TEMP_15
	addobject LOCALID_INTERSTELLAR_R3_LUNATONE
	applymovement LOCALID_INTERSTELLAR_R3_LUNATONE, Interstellar_Route3_Movement_LunatoneFallsOut
	waitmovement 0
	msgbox Interstellar_Route3_Text_MayThatsSlateport, MSGBOX_DEFAULT
	closemessage
	@ She runs for it. It shuts one step before she is there.
	applymovement LOCALID_INTERSTELLAR_MAY_R3_NORTH, Interstellar_Route3_Movement_MayRunsForIt
	delay 10
	playse SE_M_TELEPORT
	removeobject LOCALID_INTERSTELLAR_R3_GATE
	waitmovement 0
	delay 70
	msgbox Interstellar_Route3_Text_MaySmelledTheSea, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_LUNATONE, CRY_MODE_NORMAL
	applymovement LOCALID_INTERSTELLAR_R3_LUNATONE, Interstellar_Route3_Movement_LunatoneTurns
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_MAY_R3_NORTH, Common_Movement_FaceRight
	waitmovement 0
	waitmoncry
	msgbox Interstellar_Route3_Text_MayLunatone, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R3_LUNATONE, Interstellar_Route3_Movement_LunatoneDriftsOff
	waitmovement 0
	removeobject LOCALID_INTERSTELLAR_R3_LUNATONE
	setvar VAR_INTERSTELLAR_KANTO_SCENE, 1
	applymovement LOCALID_INTERSTELLAR_MAY_R3_NORTH, Interstellar_Route3_Movement_MayToPlayer
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_R3_ROCKRUFF, Interstellar_Route3_Movement_RockruffJoins
	waitmovement 0
	msgbox Interstellar_Route3_Text_MayShowMe, MSGBOX_DEFAULT
	goto Interstellar_Route3_EventScript_MayBattle

@ Back after losing: she stands at (69,4) again.
Interstellar_Route3_EventScript_MayAgain::
	applymovement LOCALID_INTERSTELLAR_MAY_R3_NORTH, Interstellar_Route3_Movement_MayToPlayerAgain
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_R3_ROCKRUFF, Interstellar_Route3_Movement_RockruffJoins
	waitmovement 0
	msgbox Interstellar_Route3_Text_MayAgain, MSGBOX_DEFAULT
	goto Interstellar_Route3_EventScript_MayBattle

@ Spoken to instead, by somebody who came down from ROUTE 4.
Interstellar_Route3_EventScript_MayNorth::
	lockall
	faceplayer
	setvar VAR_TEMP_2, 1
	goto_if_eq VAR_INTERSTELLAR_KANTO_SCENE, 0, Interstellar_Route3_EventScript_MayFirstWords
	msgbox Interstellar_Route3_Text_MayAgain, MSGBOX_DEFAULT
	goto Interstellar_Route3_EventScript_MayBattle

Interstellar_Route3_EventScript_MayFirstWords::
	msgbox Interstellar_Route3_Text_MayFirstWords, MSGBOX_DEFAULT
Interstellar_Route3_EventScript_MayBattle::
	closemessage
	switch VAR_STARTER_MON
	case 0, Interstellar_Route3_EventScript_MayGrass
	case 1, Interstellar_Route3_EventScript_MayFire
	trainerbattle_no_intro TRAINER_INTERSTELLAR_MAY_ROUTE3_WATER, Interstellar_Route3_Text_MayDefeat
	goto Interstellar_Route3_EventScript_MayAfterBattle

Interstellar_Route3_EventScript_MayGrass::
	trainerbattle_no_intro TRAINER_INTERSTELLAR_MAY_ROUTE3_GRASS, Interstellar_Route3_Text_MayDefeat
	goto Interstellar_Route3_EventScript_MayAfterBattle

Interstellar_Route3_EventScript_MayFire::
	trainerbattle_no_intro TRAINER_INTERSTELLAR_MAY_ROUTE3_FIRE, Interstellar_Route3_Text_MayDefeat
	goto Interstellar_Route3_EventScript_MayAfterBattle

Interstellar_Route3_EventScript_MayAfterBattle::
	msgbox Interstellar_Route3_Text_MayHeal, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	msgbox Interstellar_Route3_Text_MayDeal, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Interstellar_Route3_Text_MayNod, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_MAY_R3_NORTH, Interstellar_Route3_Movement_MayGoesIn
	applymovement LOCALID_INTERSTELLAR_R3_ROCKRUFF, Interstellar_Route3_Movement_RockruffGoesIn
	waitmovement 0
	removeobject LOCALID_INTERSTELLAR_MAY_R3_NORTH
	removeobject LOCALID_INTERSTELLAR_R3_ROCKRUFF
	setflag FLAG_INTERSTELLAR_MAY_ROUTE3_BATTLE_DONE
Interstellar_Route3_EventScript_MayNorthOver::
	releaseall
	end

Interstellar_Route3_EventScript_PlayerFrom71::
	applymovement LOCALID_PLAYER, Interstellar_Route3_Movement_PlayerFrom71
	waitmovement 0
	return

Interstellar_Route3_EventScript_PlayerFrom72::
	applymovement LOCALID_PLAYER, Interstellar_Route3_Movement_PlayerFrom72
	waitmovement 0
	return

@ On ROUTE 4 as well.
Interstellar_EventScript_MaysRockruff::
	lock
	faceplayer
	playmoncry SPECIES_ROCKRUFF, CRY_MODE_NORMAL
	msgbox Interstellar_Text_MaysRockruff, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Interstellar_Route3_Movement_MayWatchesItGo:
	delay_16
	face_right
	delay_16
	delay_16
	step_end

Interstellar_Route3_Movement_MayTurnsToPlayer:
	face_left
	emote_exclamation_mark
	delay_16
	step_end

Interstellar_Route3_Movement_MayRunsAfterIt:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Interstellar_Route3_Movement_PlayerFrom71:
	walk_up
	walk_up
	step_end

Interstellar_Route3_Movement_PlayerFrom72:
	walk_up
	walk_left
	walk_up
	step_end

Interstellar_Route3_Movement_RockruffBarks:
	jump_in_place_up
	jump_in_place_up
	step_end

Interstellar_Route3_Movement_LunatoneFallsOut:
	jump_2_right
	face_left
	step_end

Interstellar_Route3_Movement_MayRunsForIt:
	walk_fast_right
	walk_fast_right
	walk_in_place_fast_up
	step_end

Interstellar_Route3_Movement_LunatoneTurns:
	face_right
	delay_16
	face_left
	delay_16
	step_end

Interstellar_Route3_Movement_LunatoneDriftsOff:
	face_right
	delay_16
	walk_slow_up
	walk_slow_up
	walk_up
	walk_up
	walk_up
	step_end

Interstellar_Route3_Movement_MayToPlayer:
	delay_16
	face_down
	step_end

Interstellar_Route3_Movement_MayToPlayerAgain:
	emote_exclamation_mark
	walk_right
	walk_right
	face_down
	step_end

Interstellar_Route3_Movement_RockruffJoins:
	walk_fast_right
	walk_fast_right
	face_down
	step_end

Interstellar_Route3_Movement_MayGoesIn:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Interstellar_Route3_Movement_RockruffGoesIn:
	delay_8
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Interstellar_Route3_Text_MayGlimpse::
	.string "MAY: {PLAYER}! Did you see that?!\p"
	.string "It's been over my head since the\n"
	.string "forest, and it's going where the\l"
	.string "scanner says to go. MT. MOON!\p"
	.string "Can't stop! Catch up!$"

Interstellar_Route3_Text_MayIHearItToo::
	.string "MAY: I know, boy. I hear it, too.$"

Interstellar_Route3_Text_MayThatsSlateport::
	.string "MAY: The sea…\p"
	.string "That's the SLATEPORT lighthouse.\n"
	.string "{PLAYER}, that's HOME!$"

Interstellar_Route3_Text_MaySmelledTheSea::
	.string "MAY: …I could smell the salt.$"

Interstellar_Route3_Text_MayLunatone::
	.string "MAY: That's a LUNATONE. They live in\n"
	.string "METEOR FALLS. DAD took me once.\p"
	.string "It looks as lost as I feel.$"

Interstellar_Route3_Text_MayShowMe::
	.string "MAY: So it can happen. A tear can open\n"
	.string "on home.\p"
	.string "It opens where the world is worst, and\n"
	.string "that mountain is full of holes. So\l"
	.string "that's where I'm going.\p"
	.string "I'd like you behind me in there. Not\n"
	.string "because we're friends. Because you're\l"
	.string "good. You ARE good, aren't you?\p"
	.string "We're four now. ROCKRUFF found me in\n"
	.string "PEWTER. He barks a second before the\l"
	.string "scanner does.\p"
	.string "Show me I'm not dragging you into\n"
	.string "something. Everything you've got!$"

Interstellar_Route3_Text_MayAgain::
	.string "MAY: Back on your feet? Good. I wasn't\n"
	.string "going in without you.\p"
	.string "Once more. Same four, no mercy.$"

Interstellar_Route3_Text_MayFirstWords::
	.string "MAY: There you are! Before we go in,\n"
	.string "show me what you've got.\p"
	.string "There's four of us now. No mercy!$"

Interstellar_Route3_Text_MayDefeat::
	.string "Okay. Okay! I feel better\n"
	.string "about this already.$"

Interstellar_Route3_Text_MayHeal::
	.string "MAY: Good. That was good. Now hold\n"
	.string "still, everybody.$"

Interstellar_Route3_Text_MayDeal::
	.string "MAY: I'll go ahead and mark the turns.\n"
	.string "If the cave starts to change, follow\l"
	.string "the blue light.\p"
	.string "And if a tear shuts between us, we\n"
	.string "both keep walking. Deal?$"

Interstellar_Route3_Text_MayNod::
	.string "…That was a question. You nod.\p"
	.string "Good. See you on the other side.$"

Interstellar_Text_MaysRockruff::
	.string "ROCKRUFF leans against your leg. Its\n"
	.string "ears never leave the mountain.$"

Route3_EventScript_Youngster::
	msgbox Route3_Text_TunnelFromCeruleanTiring, MSGBOX_NPC
	end

Route3_EventScript_RouteSign::
	msgbox Route3_Text_RouteSign, MSGBOX_SIGN
	end

Route3_Text_TunnelFromCeruleanTiring::
	.string "I came from CERULEAN, but the road\n"
	.string "changed behind me twice.\p"
	.string "MT. MOON is worse. Every echo in\n"
	.string "there sounds like a different year.$"

Route3_Text_ColtonIntro::
	.string "Hey! You're the trainer everyone\n"
	.string "says looks like somebody else!$"

Route3_Text_ColtonDefeat::
	.string "You beat me again!$"

Route3_Text_ColtonPostBattle::
	.string "The rift keeps dropping POKéMON from\n"
	.string "places my guidebook never listed.$"

Route3_Text_BenIntro::
	.string "Hi! I was hiding from the sky when\n"
	.string "I saw the tear over MT. MOON.\p"
	.string "Battling helps me stop listening to\n"
	.string "it. Let's go!$"

Route3_Text_BenDefeat::
	.string "I don't believe it!$"

Route3_Text_BenPostBattle::
	.string "It's quieter now, isn't it?\p"
	.string "…No. You just get used to it.$"

Route3_Text_JaniceIntro::
	.string "You looked at me, didn't you?\p"
	.string "Everyone else only looks at the sky.\n"
	.string "Come on, then!$"

Route3_Text_JaniceDefeat::
	.string "You're mean!$"

Route3_Text_JanicePostBattle::
	.string "My PIDGEY won't fly east anymore.\n"
	.string "When we go that way, they walk.$"

Route3_Text_GregIntro::
	.string "Are you a TRAINER? Quick, then, before\n"
	.string "one of mine turns into something\l"
	.string "else!$"

Route3_Text_GregDefeat::
	.string "If I had new POKéMON, I would've\n"
	.string "won!$"

Route3_Text_GregPostBattle::
	.string "I opened a BOX on the PC, and there\n"
	.string "was a WEEDLE in it that I haven't\l"
	.string "caught yet.\p"
	.string "I left it there. I'll get to it.$"

Route3_Text_SallyIntro::
	.string "You've got sand in your shoes. There's\n"
	.string "no beach for miles!\p"
	.string "Who ARE you?$"

Route3_Text_SallyDefeat::
	.string "Be nice!$"

Route3_Text_SallyPostBattle::
	.string "There was a boat up on the ridge this\n"
	.string "morning. A whole boat!\p"
	.string "Then it was only the ridge.$"

Route3_Text_CalvinIntro::
	.string "Hey! You're not wearing shorts!\n"
	.string "What's wrong with you?$"

Route3_Text_CalvinDefeat::
	.string "Lost!\n"
	.string "Lost! Lost!$"

Route3_Text_CalvinPostBattle::
	.string "I always wear shorts, even in winter.\p"
	.string "It was summer when I left the house.$"

Route3_Text_JamesIntro::
	.string "I'll battle you with the POKéMON\n"
	.string "I just caught.\p"
	.string "They ran right into my net. They were\n"
	.string "running from something.$"

Route3_Text_JamesDefeat::
	.string "Done like dinner!$"

Route3_Text_JamesPostBattle::
	.string "Everything is coming down from\n"
	.string "MT. MOON. Nothing goes up.\p"
	.string "Only you. And a girl with a dog.$"

Route3_Text_RobinIntro::
	.string "Eek! Did you touch me?\p"
	.string "…Then who did?$"

Route3_Text_RobinDefeat::
	.string "That's it?$"

Route3_Text_RobinPostBattle::
	.string "ROUTE 4 is at the foot of MT. MOON.\p"
	.string "You can't miss it. It's the part\n"
	.string "that hums.$"

Route3_Text_RouteSign::
	.string "ROUTE 3\n"
	.string "MT. MOON AHEAD -- RIFT WARNING$"
