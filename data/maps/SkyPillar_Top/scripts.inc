SkyPillar_Top_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SkyPillar_Top_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, SkyPillar_Top_OnTransition
	.byte 0

@ Interstellar: the anchor of the Hoenn rift. The cracked-floor era never
@ happened here (VAR_SKY_PILLAR_STATE stays 0), so the top always loads the
@ clean layout. A KO clears the object for the scene only -- catching is the
@ one thing that removes it for good, exactly like the MEWTWO chamber.
SkyPillar_Top_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, SkyPillar_Top_EventScript_TryRemoveRayquaza
	end

SkyPillar_Top_EventScript_TryRemoveRayquaza::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

SkyPillar_Top_OnTransition:
	call_if_lt VAR_SKY_PILLAR_STATE, 2, SkyPillar_Top_EventScript_SetCleanLayout
	@ A full portal only exists during a crossing scene.
	setflag FLAG_INTERSTELLAR_SKYPILLAR_PORTAL_CLOSED
	@ The collapse tears open one by one in the scene; TEMP flags reset on every warp, so hide them here.
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	end

SkyPillar_Top_EventScript_SetCleanLayout::
	setmaplayoutindex LAYOUT_SKY_PILLAR_TOP_CLEAN
	return

Interstellar_EventScript_CorruptedRayquaza::
	lock
	faceplayer
	call_if_lt VAR_INTERSTELLAR_STATE, 15, Interstellar_SkyPillar_EventScript_RayquazaStirs
	call_if_ge VAR_INTERSTELLAR_STATE, 15, Interstellar_SkyPillar_EventScript_RayquazaRests
	closemessage
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	@ Defensive totem: a catch fight should run long, not end in a wipe (+1 Atk with priority Extreme Speed was estimated to sweep Lv 40 teams)
	settotemboost B_POSITION_OPPONENT_LEFT, 0, 1, 0, 0, 1
	@ setwildbattle clears the enemy party; createmon then gives the anchor its moves
	setwildbattle SPECIES_RAYQUAZA, 44
	createmon 1, 0, SPECIES_RAYQUAZA, 44, move1=MOVE_DRAGON_PULSE, move2=MOVE_AIR_SLASH, move3=MOVE_CRUNCH, move4=MOVE_EXTREME_SPEED
	setflag FLAG_INTERSTELLAR_SMART_WILD
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	waitstate
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag FLAG_INTERSTELLAR_SMART_WILD
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Interstellar_EventScript_RayquazaCaught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Interstellar_EventScript_RayquazaDefeated
	goto_if_ge VAR_INTERSTELLAR_STATE, 15, Interstellar_EventScript_RayquazaWatches
	msgbox Interstellar_SkyPillar_Text_StormStillTurns, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_RayquazaWatches::
	msgbox Interstellar_SkyPillar_Text_WatchesYouGo, MSGBOX_DEFAULT
	release
	end

Interstellar_SkyPillar_EventScript_RayquazaStirs::
	msgbox Interstellar_SkyPillar_Text_RayquazaStirs, MSGBOX_DEFAULT
	return

@ After ACT 2 the storm is gone and it is only here because it likes the view.
Interstellar_SkyPillar_EventScript_RayquazaRests::
	msgbox Interstellar_SkyPillar_Text_RayquazaRests, MSGBOX_DEFAULT
	return

Interstellar_SkyPillar_EventScript_BallGoesStill::
	msgbox Interstellar_SkyPillar_Text_BallGoesStill, MSGBOX_DEFAULT
	return

Interstellar_SkyPillar_EventScript_BallGoesStillQuiet::
	msgbox Interstellar_SkyPillar_Text_BallGoesStillQuiet, MSGBOX_DEFAULT
	return

Interstellar_SkyPillar_EventScript_RisesIntoStorm::
	msgbox Interstellar_SkyPillar_Text_RisesIntoStorm, MSGBOX_DEFAULT
	return

Interstellar_SkyPillar_EventScript_RisesIntoSky::
	msgbox Interstellar_SkyPillar_Text_RisesIntoSky, MSGBOX_DEFAULT
	return

Interstellar_EventScript_RayquazaCaught::
	setflag FLAG_INTERSTELLAR_RAYQUAZA_CAUGHT
	call_if_lt VAR_INTERSTELLAR_STATE, 15, Interstellar_SkyPillar_EventScript_BallGoesStill
	call_if_ge VAR_INTERSTELLAR_STATE, 15, Interstellar_SkyPillar_EventScript_BallGoesStillQuiet
	closemessage
	setvar VAR_0x8004, SPECIES_RAYQUAZA
	special Interstellar_SealCaughtBoss
	playfanfare MUS_OBTAIN_ITEM
	message Interstellar_SkyPillar_Text_VaultCustody
	waitfanfare
	waitmessage
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	goto Interstellar_EventScript_StormParts
	end

Interstellar_EventScript_RayquazaDefeated::
	@ Beaten is not the same as caught. It rises into its own storm and
	@ comes back down whenever the player does.
	call_if_lt VAR_INTERSTELLAR_STATE, 15, Interstellar_SkyPillar_EventScript_RisesIntoStorm
	call_if_ge VAR_INTERSTELLAR_STATE, 15, Interstellar_SkyPillar_EventScript_RisesIntoSky
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	@ removeobject set the CAUGHT flag, its hide flag. It was not caught, and it
	@ has to be there when the player comes back. With the flag clear, the next
	@ camera step would spawn it again, so its template sits out of view until
	@ the map is loaded anew.
	clearflag FLAG_INTERSTELLAR_RAYQUAZA_CAUGHT
	setobjectxyperm LOCALID_INTERSTELLAR_RAYQUAZA, 127, 127
	fadescreenswapbuffers FADE_FROM_BLACK
	goto Interstellar_EventScript_StormParts
	end

@ ---------------------------------------------------------------------------
@ Either way the anchor is cleansed and the storm lets go of the tower.
@ ---------------------------------------------------------------------------
Interstellar_EventScript_StormParts::
	@ A rematch after ACT 2: the sky is already open, and the summit has already
	@ come apart once.
	goto_if_ge VAR_INTERSTELLAR_STATE, 15, Interstellar_EventScript_StormAlreadyGone
	playse SE_THUNDER
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox Interstellar_SkyPillar_Text_StormOpens, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ STEVEN comes up the last stairs, late and out of breath, through the gap
	@ in the boulders where the player's follower may be standing.
	hidefollower
	clearflag FLAG_INTERSTELLAR_HIDE_SKYPILLAR_STEVEN
	addobject LOCALID_INTERSTELLAR_SP_STEVEN
	applymovement LOCALID_INTERSTELLAR_SP_STEVEN, Interstellar_SkyPillar_Movement_StevenApproach
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Interstellar_SkyPillar_Text_StevenWatched, MSGBOX_DEFAULT
	call_if_unset FLAG_INTERSTELLAR_RAYQUAZA_CAUGHT, Interstellar_SkyPillar_EventScript_StevenItWentUp
	call_if_set FLAG_INTERSTELLAR_RAYQUAZA_CAUGHT, Interstellar_SkyPillar_EventScript_StevenInTheBall
	msgbox Interstellar_SkyPillar_Text_StevenItRemembered, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ Letting go of the anchor costs the summit, exactly as it cost the chamber
	@ under CERULEAN: tears open one after another, each nearer, until the last
	@ one opens at your back and takes you.
	playse SE_M_EARTHQUAKE
	call Interstellar_SkyPillar_EventScript_Rumble
	msgbox Interstellar_SkyPillar_Text_SummitComesApart, MSGBOX_DEFAULT
	msgbox Interstellar_SkyPillar_Text_StevenToMe, MSGBOX_DEFAULT
	closemessage

	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_INTERSTELLAR_SP_STEVEN
	@ In front of the tile the gate will open on, with their back to it
	setobjectxy LOCALID_PLAYER, 14, 9
	turnobject LOCALID_PLAYER, DIR_SOUTH
	clearflag FLAG_TEMP_11
	addobject 5
	fadescreenswapbuffers FADE_FROM_WHITE
	call Interstellar_SkyPillar_EventScript_Rumble

	fadescreenswapbuffers FADE_TO_WHITE
	clearflag FLAG_TEMP_12
	addobject 6
	fadescreenswapbuffers FADE_FROM_WHITE
	call Interstellar_SkyPillar_EventScript_Rumble

	fadescreenswapbuffers FADE_TO_WHITE
	clearflag FLAG_TEMP_13
	addobject 7
	fadescreenswapbuffers FADE_FROM_WHITE
	call Interstellar_SkyPillar_EventScript_Rumble

	fadescreenswapbuffers FADE_TO_WHITE
	clearflag FLAG_TEMP_14
	addobject 8
	fadescreenswapbuffers FADE_FROM_WHITE
	call Interstellar_SkyPillar_EventScript_Rumble

	@ ...and then a whole one opens, directly behind you.
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	clearflag FLAG_INTERSTELLAR_SKYPILLAR_PORTAL_CLOSED
	addobject LOCALID_INTERSTELLAR_SP_GATE
	fadescreenswapbuffers FADE_FROM_WHITE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	msgbox Interstellar_SkyPillar_Text_PulledThrough, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 14
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	removeobject 5
	removeobject 6
	removeobject 7
	removeobject 8
	clearflag FLAG_INTERSTELLAR_SKYPILLAR_SCAR_HIDDEN
	setflag FLAG_INTERSTELLAR_SKYPILLAR_PORTAL_CLOSED
	setvar VAR_INTERSTELLAR_STATE, 15
	fadescreenspeed FADE_TO_WHITE, 1
	msgbox Interstellar_SkyPillar_Text_FarSideWontHold, MSGBOX_DEFAULT
	closemessage
	warp MAP_SLATEPORT_CITY, 19, 41
	waitstate
	releaseall
	end

Interstellar_EventScript_StormAlreadyGone::
	release
	end

Interstellar_SkyPillar_EventScript_StevenItWentUp::
	msgbox Interstellar_SkyPillar_Text_StevenItWentUp, MSGBOX_DEFAULT
	return

Interstellar_SkyPillar_EventScript_StevenInTheBall::
	msgbox Interstellar_SkyPillar_Text_StevenInTheBall, MSGBOX_DEFAULT
	return

@ (15,11) -> (15,8). (15,10) is a boulder, so he takes the gap at x 14.
Interstellar_SkyPillar_Movement_StevenApproach:
	walk_left
	walk_up
	walk_up
	walk_up
	walk_right
	face_up
	step_end

Interstellar_EventScript_StevenSkyPillar::
	lock
	faceplayer
	msgbox Interstellar_SkyPillar_Text_StevenFerryOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Interstellar_EventScript_StevenStays
	msgbox Interstellar_SkyPillar_Text_StevenSkarmory, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_M_WING_ATTACK
	waitse
	warp MAP_SLATEPORT_CITY, 19, 41
	waitstate
	release
	end

Interstellar_EventScript_StevenStays::
	msgbox Interstellar_SkyPillar_Text_StevenStays, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_SkyPillarScar::
	lock
	msgbox Interstellar_SkyPillar_Text_ScarWestward, MSGBOX_DEFAULT
	release
	end

Interstellar_SkyPillar_Text_RayquazaStirs:
	.string "It is coiled around the summit\n"
	.string "like a scar around a wound.\p"
	.string "The storm turns overhead in a\n"
	.string "slow, patient spiral. It has\l"
	.string "been holding the sky shut for\l"
	.string "a long time.\p"
	.string "It fought the falling star alone,\n"
	.string "and the wound it could not close\l"
	.string "closed around it instead.\p"
	.string "The guardian of the sky opens\n"
	.string "one eye.$"

Interstellar_SkyPillar_Text_RayquazaRests:
	.string "It has come back down to the\n"
	.string "summit, coiled in the open air.\p"
	.string "Nothing turns overhead. The sky is\n"
	.string "just the sky.\p"
	.string "The guardian of it opens one eye.$"

Interstellar_SkyPillar_Text_WatchesYouGo:
	.string "RAYQUAZA watches you go.\p"
	.string "It is in no hurry. It has the\n"
	.string "whole sky back.$"

Interstellar_SkyPillar_Text_BallGoesStillQuiet:
	.string "The ball rocks once… twice…\p"
	.string "…and goes still.$"

Interstellar_SkyPillar_Text_RisesIntoSky:
	.string "RAYQUAZA circles the pillar\n"
	.string "once, unhurried.\p"
	.string "Then it goes up, into clear sky.$"

Interstellar_SkyPillar_Text_StormStillTurns:
	.string "The storm still turns.\p"
	.string "The anchor waits. It has nowhere\n"
	.string "else to be.$"

Interstellar_SkyPillar_Text_BallGoesStill:
	.string "The ball rocks once… twice…\p"
	.string "…and goes still.\p"
	.string "Through its shell, a last curl of\n"
	.string "violet bleeds out and scatters\l"
	.string "on the wind.$"

Interstellar_SkyPillar_Text_VaultCustody:
	.string "The dormant ball was entrusted\n"
	.string "to the RIFT VAULT.\p"
	.string "Inside, faint and slow, its glow\n"
	.string "pulses once.\p"
	.string "Some promises outrank sleep.$"

Interstellar_SkyPillar_Text_RisesIntoStorm:
	.string "The corruption tears away like\n"
	.string "old bandages.\p"
	.string "RAYQUAZA circles the pillar\n"
	.string "once. It looks at you-- long,\l"
	.string "unhurried, remembering.\p"
	.string "Then it rises, up, into the\n"
	.string "heart of its own storm.$"

Interstellar_SkyPillar_Text_StormOpens:
	.string "The spiral overhead slows…\n"
	.string "hesitates…\p"
	.string "…and opens.\p"
	.string "For the first time since the sky\n"
	.string "broke, the sun touches the top\l"
	.string "of the SKY PILLAR.$"

Interstellar_SkyPillar_Text_StevenWatched:
	.string "STEVEN: I watched it from the\n"
	.string "stormline. The moment it let go.$"

Interstellar_SkyPillar_Text_StevenItWentUp:
	.string "STEVEN: It circled once. Looked\n"
	.string "down. Then it went up, not away.$"

Interstellar_SkyPillar_Text_StevenInTheBall:
	.string "STEVEN: It was already in the\n"
	.string "ball. The storm opened anyway.$"

Interstellar_SkyPillar_Text_StevenToMe:
	.string "STEVEN: {PLAYER}, get back from\n"
	.string "the edge! SKARMORY, to me!$"

Interstellar_SkyPillar_Text_StevenItRemembered:
	.string "STEVEN: …It remembered something.\p"
	.string "Or someone.$"

Interstellar_SkyPillar_Text_GateCrystallizes:
	.string "Light races along the summit\n"
	.string "stones and knots itself into\l"
	.string "a standing scar.\p"
	.string "The rift here is stable now.\n"
	.string "A door, not a wound.$"

Interstellar_SkyPillar_Text_StevenWestward:
	.string "STEVEN: The readings through the\n"
	.string "gate run westward in time.\p"
	.string "Old wood. Incense. A tower that\n"
	.string "burned somewhere else, and here\l"
	.string "never did.\p"
	.string "JOHTO, or I am no geologist.\p"
	.string "Rest first. You have earned a\n"
	.string "region's worth of it.\p"
	.string "When you need the sky, my\n"
	.string "SKARMORY knows the way down.$"

Interstellar_SkyPillar_Text_StevenFerryOffer:
	.string "STEVEN: SKARMORY can have you in\n"
	.string "SLATEPORT before the spray dries.\p"
	.string "Shall we?$"

Interstellar_SkyPillar_Text_StevenSkarmory:
	.string "STEVEN: Hold on tight.$"

Interstellar_SkyPillar_Text_StevenStays:
	.string "STEVEN: Take your time.\p"
	.string "Not many people get to stand in\n"
	.string "this much quiet.$"

Interstellar_SkyPillar_Text_ScarWestward:
	.string "The scar hums, westward in time.\p"
	.string "Old wood. Incense. Bells.\n"
	.string "JOHTO waits on the far side.\p"
	.string "…This is where ACT 2 ends.\p"
	.string "Your save file carries forward\n"
	.string "into ACT 3.\p"
	.string "Thank you for playing\n"
	.string "POKéMON INTERSTELLAR!$"

Interstellar_SkyPillar_Text_SummitComesApart:
	.string "The summit stones split.\p"
	.string "Light comes up through the cracks,\n"
	.string "and every crack is a door.$"

Interstellar_SkyPillar_Text_PulledThrough:
	.string "The wind turns around.\p"
	.string "It goes the wrong way-- into the\n"
	.string "tear at your back-- and takes you\l"
	.string "with it.$"

Interstellar_SkyPillar_Text_FarSideWontHold:
	.string "Westward in time. Old wood.\n"
	.string "Incense. Bells.\p"
	.string "JOHTO, for one breath-- and then\n"
	.string "the far side will not hold, and\l"
	.string "the tear throws you back onto\l"
	.string "salt air.\p"
	.string "SLATEPORT.\p"
	.string "…This is where ACT 2 ends.\p"
	.string "Your save file carries forward\n"
	.string "into ACT 3.\p"
	.string "Thank you for playing\n"
	.string "POKéMON INTERSTELLAR!$"

@ Local copies: the chamber versions live in the FRLG-only script block, this map is built for both targets.
Interstellar_SkyPillar_EventScript_Rumble::
	playse SE_MUD_BALL
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

Interstellar_SkyPillar_EventScript_Blight::
	msgbox Interstellar_SkyPillar_Text_Blight, MSGBOX_SIGN
	end

Interstellar_SkyPillar_Text_Blight:
	.string "A tear the size of a hand.\n"
	.string "It hums. The stones around it\l"
	.string "are warm.$"
