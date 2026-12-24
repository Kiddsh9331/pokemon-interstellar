Interstellar_RiftChamber_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Interstellar_RiftChamber_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, Interstellar_RiftChamber_OnTransition
	.byte 0

@ A caught MEWTWO is in its ball: take it off the map before the field is drawn
@ again. After a KO it stays for its bow and leaves in the scene.
Interstellar_RiftChamber_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, Interstellar_RiftChamber_EventScript_TryRemoveMewtwo
	end

Interstellar_RiftChamber_EventScript_TryRemoveMewtwo::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

Interstellar_RiftChamber_OnTransition::
	@ While the anchor holds the mega-rift, only the broken ground behind it
	@ shows. The portal opens in the scene, when the text says so.
	call Interstellar_RiftChamber_EventScript_SyncRift
	@ The collapse tears are placed by the scene, never by the map. TEMP flags,
	@ so if the player ever walks back in here the room is whole again.
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	end

Interstellar_RiftChamber_EventScript_SyncRift::
	@ Three stages: a scar while the anchor holds, an open portal from the
	@ moment it lets go until the crossing is complete (the SLATEPORT arrival,
	@ state 9), and then the scar the travel flow reopens on demand.
	setflag FLAG_INTERSTELLAR_RIFT_PORTAL_CLOSED
	goto_if_ge VAR_INTERSTELLAR_STATE, 9, Common_EventScript_NopReturn
	goto_if_ge VAR_INTERSTELLAR_STATE, 7, Interstellar_RiftChamber_EventScript_SyncRiftLive
	goto_if_set FLAG_INTERSTELLAR_MEWTWO_CAUGHT, Interstellar_RiftChamber_EventScript_SyncRiftLive
	clearflag FLAG_INTERSTELLAR_KANTO_GATE_LOCKED
	return

Interstellar_RiftChamber_EventScript_SyncRiftLive::
	clearflag FLAG_INTERSTELLAR_RIFT_PORTAL_CLOSED
	setflag FLAG_INTERSTELLAR_KANTO_GATE_LOCKED
	return

Interstellar_EventScript_CorruptedMewtwo::
	lock
	faceplayer
	msgbox Interstellar_Text_MewtwoStirs, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	settotemboost B_POSITION_OPPONENT_LEFT, 1, 0, 0, 1
	@ setwildbattle clears the enemy party; createmon then gives the anchor its moves
	setwildbattle SPECIES_MEWTWO, 26
	createmon 1, 0, SPECIES_MEWTWO, 26, move1=MOVE_CONFUSION, move2=MOVE_SWIFT, move3=MOVE_ANCIENT_POWER, move4=MOVE_DISABLE
	setflag FLAG_INTERSTELLAR_SMART_WILD
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	waitstate
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag FLAG_INTERSTELLAR_SMART_WILD
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Interstellar_EventScript_MewtwoCaught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Interstellar_EventScript_MewtwoDefeated
	msgbox Interstellar_Text_RiftStillPulses, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_MewtwoCaught::
	setflag FLAG_INTERSTELLAR_MEWTWO_CAUGHT
	msgbox Interstellar_Text_BallGoesStill, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, SPECIES_MEWTWO
	special Interstellar_SealCaughtBoss
	playfanfare MUS_OBTAIN_ITEM
	message Interstellar_Text_VaultCustody
	waitfanfare
	waitmessage
	closemessage
	goto Interstellar_EventScript_RiftCollapse
	end

Interstellar_EventScript_MewtwoDefeated::
	@ Beating an anchor frees it just as catching it does (docs/story.md). It
	@ withdraws to heal. removeobject sets its hide flag, which is the CAUGHT
	@ flag, so take that back: it is still out there to be caught one day.
	msgbox Interstellar_Text_MewtwoCleansed, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_INTERSTELLAR_MEWTWO_CAUGHT
	@ With the flag clear, a camera step would spawn it again.
	setobjectxyperm LOCALID_INTERSTELLAR_MEWTWO, 127, 127
	fadescreenswapbuffers FADE_FROM_BLACK
	goto Interstellar_EventScript_RiftCollapse
	end

@ ---------------------------------------------------------------------------
@ Whatever happened to the anchor, letting go of it costs the chamber. Tears
@ open one after another, each nearer than the last, until one opens under the
@ player and takes them across.
@ ---------------------------------------------------------------------------
Interstellar_EventScript_RiftCollapse::
	@ STEVEN has been at the cave mouth the whole time. He never comes in;
	@ there is no room for him in what happens next.
	delay 30
	msgbox Interstellar_Text_StevenItWorked, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_M_EARTHQUAKE
	call Interstellar_EventScript_CollapseRumble
	msgbox Interstellar_Text_ChamberComesApart, MSGBOX_DEFAULT
	closemessage

	fadescreenspeed FADE_TO_WHITE, 5
	clearflag FLAG_TEMP_11
	addobject LOCALID_INTERSTELLAR_COLLAPSE_SCAR_1
	fadescreenspeed FADE_FROM_WHITE, 5
	call Interstellar_EventScript_CollapseRumble

	fadescreenspeed FADE_TO_WHITE, 5
	clearflag FLAG_TEMP_12
	addobject LOCALID_INTERSTELLAR_COLLAPSE_SCAR_2
	fadescreenspeed FADE_FROM_WHITE, 5
	call Interstellar_EventScript_CollapseRumble

	fadescreenspeed FADE_TO_WHITE, 4
	clearflag FLAG_TEMP_13
	addobject LOCALID_INTERSTELLAR_COLLAPSE_SCAR_3
	fadescreenspeed FADE_FROM_WHITE, 4
	call Interstellar_EventScript_CollapseRumble

	fadescreenspeed FADE_TO_WHITE, 3
	clearflag FLAG_TEMP_14
	addobject LOCALID_INTERSTELLAR_COLLAPSE_SCAR_4
	fadescreenspeed FADE_FROM_WHITE, 3
	call Interstellar_EventScript_CollapseRumble

	@ ...and then a whole one opens, out of the scar the anchor left.
	playse SE_M_TELEPORT
	fadescreenspeed FADE_TO_WHITE, 2
	removeobject LOCALID_INTERSTELLAR_KANTO_RIFT_SCAR
	clearflag FLAG_INTERSTELLAR_RIFT_PORTAL_CLOSED
	addobject LOCALID_INTERSTELLAR_KANTO_RIFT_PORTAL
	fadescreenspeed FADE_FROM_WHITE, 2
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	msgbox Interstellar_Text_PulledThrough, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 14
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	removeobject LOCALID_INTERSTELLAR_COLLAPSE_SCAR_1
	removeobject LOCALID_INTERSTELLAR_COLLAPSE_SCAR_2
	removeobject LOCALID_INTERSTELLAR_COLLAPSE_SCAR_3
	removeobject LOCALID_INTERSTELLAR_COLLAPSE_SCAR_4
	setflag FLAG_INTERSTELLAR_KANTO_GATE_LOCKED
	call Interstellar_RiftChamber_EventScript_SetCrossed
	fadescreenspeed FADE_TO_WHITE, 1
	warp MAP_SLATEPORT_CITY, 18, 38
	waitstate
	releaseall
	end

@ Only ever forward: a later visit must not rewind ACT 2 to the arrival.
Interstellar_RiftChamber_EventScript_SetCrossed::
	goto_if_ge VAR_INTERSTELLAR_STATE, 8, Common_EventScript_NopReturn
	setvar VAR_INTERSTELLAR_STATE, 8
	return

Interstellar_EventScript_CollapseRumble::
	playse SE_MUD_BALL
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

Interstellar_EventScript_KantoRiftScar::
	lock
	goto_if_lt VAR_INTERSTELLAR_STATE, 7, Interstellar_EventScript_KantoRiftScarHeld
	msgbox Interstellar_Text_KantoRiftScar, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Interstellar_EventScript_KantoRiftScarWait
	closemessage
	setflag FLAG_INTERSTELLAR_KANTO_GATE_LOCKED
	clearflag FLAG_INTERSTELLAR_RIFT_PORTAL_CLOSED
	removeobject LOCALID_INTERSTELLAR_KANTO_RIFT_SCAR
	addobject LOCALID_INTERSTELLAR_KANTO_RIFT_PORTAL
	goto Interstellar_EventScript_KantoCrossOut
	end

@ The open portal is touchable while the crossing is pending: stepping through
@ IS the crossing -- same staging as the reopened scar. An older save may still
@ stand in front of a portal with the anchor in place, and that one refuses.
Interstellar_EventScript_KantoRiftPortalTouch::
	lock
	goto_if_set FLAG_INTERSTELLAR_MEWTWO_CAUGHT, Interstellar_EventScript_KantoPortalOffer
	goto_if_ge VAR_INTERSTELLAR_STATE, 7, Interstellar_EventScript_KantoPortalOffer
Interstellar_EventScript_KantoRiftScarHeld::
	msgbox Interstellar_Text_PortalAnchorHolds, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_KantoPortalOffer::
	msgbox Interstellar_Text_PortalStandsOpen, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Interstellar_EventScript_KantoRiftScarWait
	closemessage
	goto Interstellar_EventScript_KantoCrossOut
	end

Interstellar_EventScript_KantoCrossOut::
	playse SE_THUNDER
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	delay 30
	fadescreenspeed FADE_TO_WHITE, 2
	call Interstellar_RiftChamber_EventScript_SetCrossed
	warp MAP_SLATEPORT_CITY, 18, 38
	waitstate
	release
	end

Interstellar_EventScript_KantoRiftScarWait::
	msgbox Interstellar_Text_KantoRiftScarWait, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_RiftBlight::
	lock
	faceplayer
	msgbox Interstellar_Text_RiftBlight, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_ForestRiftScar::
	lock
	faceplayer
	msgbox Interstellar_Text_ForestRiftScar, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_PalletRiftScar::
	lock
	faceplayer
	msgbox Interstellar_Text_PalletRiftScar, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_Route1RiftScar::
	lock
	faceplayer
	msgbox Interstellar_Text_Route1RiftScar, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_MtMoonRiftScar::
	lock
	faceplayer
	msgbox Interstellar_Text_MtMoonRiftScar, MSGBOX_DEFAULT
	release
	end

Interstellar_EventScript_CeruleanRiftScar::
	lock
	faceplayer
	msgbox Interstellar_Text_CeruleanRiftScar, MSGBOX_DEFAULT
	release
	end

Interstellar_RiftChamber_EventScript_ExitTrigger::
	lockall
	msgbox Interstellar_Text_LeaveRift, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Interstellar_RiftChamber_EventScript_StepBack
	closemessage
	warp MAP_CERULEAN_CITY, 9, 14
	waitstate
	releaseall
	end

Interstellar_RiftChamber_EventScript_StepBack::
	closemessage
	applymovement LOCALID_PLAYER, Interstellar_RiftChamber_Movement_StepUp
	waitmovement 0
	releaseall
	end

Interstellar_RiftChamber_Movement_StepUp:
	walk_up
	step_end

Interstellar_Text_RiftBlight:
	.string "The ground has split into black\n"
	.string "glass and cold, unfamiliar stone.\p"
	.string "The air around it hums one note\n"
	.string "below anything you can hear.$"

Interstellar_Text_MewtwoStirs:
	.string "Something in the dark uncoils.\p"
	.string "Violet light crawls the walls\n"
	.string "like frost. A pressure like a\l"
	.string "held breath fills the chamber.\p"
	.string "The creature turns.\n"
	.string "Its eyes are two rifts, opening.$"

Interstellar_Text_BallGoesStill:
	.string "The ball snaps shut-- and the\n"
	.string "violet light pours OUT of it,\l"
	.string "thinning, dissolving.\p"
	.string "Inside, something sleeps deeper\n"
	.string "than sleep.$"

Interstellar_Text_VaultCustody:
	.string "The cleansed anchor is beyond\n"
	.string "exhaustion. Its power will not\l"
	.string "wake until every rift is sealed.\p"
	.string "Its AEON BALL was entrusted\n"
	.string "to the RIFT VAULT.$"

Interstellar_Text_MewtwoCleansed:
	.string "The corrupted aura shatters\n"
	.string "like old glass.\p"
	.string "For a moment, the creature simply\n"
	.string "breathes.\p"
	.string "Then it inclines its head--\n"
	.string "almost a bow-- and recedes into\l"
	.string "the deeper dark to heal.\p"
	.string "It is free.\n"
	.string "Perhaps, someday, it will let\l"
	.string "you prove yourself again.$"

Interstellar_Text_StevenItWorked:
	.string "A voice carries in from the cave\n"
	.string "mouth, half swallowed by stone.\p"
	.string "STEVEN: Ha ha! It WORKED!\p"
	.string "The rain has stopped, {PLAYER}!\n"
	.string "All over CERULEAN! It just--\p"
	.string "...Wait. What is that sound?$"

Interstellar_Text_ChamberComesApart:
	.string "The floor answers with a sound\n"
	.string "like a held breath letting go.\p"
	.string "Something that was holding this\n"
	.string "room together has stopped.$"

Interstellar_Text_PulledThrough:
	.string "The last tear opens wide enough\n"
	.string "to walk through-- and does not\l"
	.string "wait to be walked through.\p"
	.string "{PLAYER} is pulled off their feet.$"

Interstellar_Text_RiftStillPulses:
	.string "The rift pulses on, unbroken.\n"
	.string "The anchor waits.$"

Interstellar_Text_RiftCrystallizes:
	.string "The rift convulses--\p"
	.string "then folds in on itself, leaving\n"
	.string "only a small, star-shaped scar\l"
	.string "in the stone.\p"
	.string "It is quiet now. Not closed--\n"
	.string "only waiting.$"

Interstellar_Text_KantoRiftScar:
	.string "The scar trembles. For a moment,\n"
	.string "warm sunlight leaks through its\l"
	.string "black center.\p"
	.string "Pull it open and cross to HOENN?$"

Interstellar_Text_KantoRiftScarWait:
	.string "The scar rests in the stone.\n"
	.string "It will not open by itself.$"

Interstellar_Text_ForestRiftScar:
	.string "The rain bends toward a black\n"
	.string "scar between the trees.\p"
	.string "It is no gate--only the husk\n"
	.string "of a wound that never quite\l"
	.string "closed.\p"
	.string "The forest is growing around it.$"

Interstellar_Text_PalletRiftScar:
	.string "The wound you fell through has\n"
	.string "left a second shadow by the sea.\p"
	.string "It gives off no heat. Only a low,\n"
	.string "unbroken pressure behind the eyes.$"

Interstellar_Text_Route1RiftScar:
	.string "Grass leans away from the dark\n"
	.string "oval as if a storm is coming.\p"
	.string "For a moment, something moves on\n"
	.string "the other side of the black glass.$"

Interstellar_Text_MtMoonRiftScar:
	.string "A dark fold trembles in the\n"
	.string "cave air.\p"
	.string "Moonstone dust orbits it in\n"
	.string "tiny, impossible circles.\p"
	.string "Something ancient is stirring\n"
	.string "beneath MT. MOON.$"

Interstellar_Text_CeruleanRiftScar:
	.string "Rain vanishes into the black\n"
	.string "spiral before it can touch it.\p"
	.string "CERULEAN's water has been pulled\n"
	.string "out of its old paths by rift\l"
	.string "pressure.$"

Interstellar_Text_LeaveRift:
	.string "The way back to CERULEAN shimmers\n"
	.string "at the cave mouth.\p"
	.string "Leave the rift chamber?$"

Interstellar_Text_PortalAnchorHolds:
	.string "The rift convulses around the\n"
	.string "anchor's grip.\p"
	.string "While it holds, nothing crosses\n"
	.string "this and lives.$"

Interstellar_Text_PortalStandsOpen:
	.string "The rift stands open. Warm light\n"
	.string "spills from the far side--\l"
	.string "salt, sun, somewhere else.\p"
	.string "Step through?$"
