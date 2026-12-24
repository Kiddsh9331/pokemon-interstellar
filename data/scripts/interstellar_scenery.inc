@ ---------------------------------------------------------------------------
@ Interstellar: scenery Pokemon (after Heart & Soul). A few wild Pokemon from
@ each area's own encounter table wander the map; talking to one gets its cry.
@ ---------------------------------------------------------------------------

Interstellar_EventScript_SceneryMon::
	lock
	faceplayer
	special Interstellar_GetTalkedMonSpecies
	playmoncry VAR_0x8004, CRY_MODE_NORMAL
	bufferspeciesname STR_VAR_1, VAR_0x8004
	msgbox Interstellar_Text_SceneryMon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Interstellar_Text_SceneryMon:
	.string "The wild {STR_VAR_1} eyes you,\n"
	.string "then goes back to what it was doing.$"

@ ---------------------------------------------------------------------------
@ Interstellar: aggressive Pokemon. Most of them mind their own business; some
@ no longer know which year they are in, and see a threat in anyone. The object
@ has a trainer type and a sight range, so the engine does the spotting, the
@ "!" and the walk up. Win, catch it or run: it is gone until the map is entered
@ again, so give each one a FLAG_TEMP_ that nothing else on the map uses.
@ ---------------------------------------------------------------------------

Interstellar_EventScript_AggressiveMon::
	lock
	faceplayer
	specialvar VAR_RESULT, Interstellar_IsMonKeptAway
	goto_if_eq VAR_RESULT, TRUE, Interstellar_EventScript_AggressiveMonKeptAway
	special Interstellar_GetTalkedMonSpecies
	bufferspeciesname STR_VAR_1, VAR_0x8004
	waitse
	playmoncry VAR_0x8004, CRY_MODE_ENCOUNTER
	random 4
	switch VAR_RESULT
	case 0, Interstellar_EventScript_AggressiveMon1
	case 1, Interstellar_EventScript_AggressiveMon2
	case 2, Interstellar_EventScript_AggressiveMon3
	message Interstellar_Text_AggressiveMon4
	goto Interstellar_EventScript_AggressiveMonBattle

Interstellar_EventScript_AggressiveMon1::
	message Interstellar_Text_AggressiveMon1
	goto Interstellar_EventScript_AggressiveMonBattle

Interstellar_EventScript_AggressiveMon2::
	message Interstellar_Text_AggressiveMon2
	goto Interstellar_EventScript_AggressiveMonBattle

Interstellar_EventScript_AggressiveMon3::
	message Interstellar_Text_AggressiveMon3
	goto Interstellar_EventScript_AggressiveMonBattle

Interstellar_EventScript_AggressiveMonBattle::
	waitmessage
	waitmoncry
	delay 30
	closemessage
	special Interstellar_StartAggressiveMonBattle
	waitstate
	release
	end

Interstellar_EventScript_AggressiveMonKeptAway::
	special Interstellar_GetTalkedMonSpecies
	playmoncry VAR_0x8004, CRY_MODE_NORMAL
	bufferspeciesname STR_VAR_1, VAR_0x8004
	msgbox Interstellar_Text_AggressiveMonKeptAway, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Interstellar_Text_AggressiveMon1:
	.string "The wild {STR_VAR_1} took you for\n"
	.string "something out of a rift!$"

Interstellar_Text_AggressiveMon2:
	.string "The wild {STR_VAR_1} doesn't know\n"
	.string "this place. It blames you!$"

Interstellar_Text_AggressiveMon3:
	.string "Rift light runs over {STR_VAR_1}.\n"
	.string "It charges!$"

Interstellar_Text_AggressiveMon4:
	.string "The wild {STR_VAR_1} won't let you\n"
	.string "come one step closer!$"

Interstellar_Text_AggressiveMonKeptAway:
	.string "The wild {STR_VAR_1} bares its teeth,\n"
	.string "but the REPEL holds it off.$"
