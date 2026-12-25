MauvilleCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

MauvilleCity_PokemonCenter_1F_OnTransition:
	call Interstellar_Mauville_EventScript_IndoorPower
	setrespawn HEAL_LOCATION_MAUVILLE_CITY
	call Common_EventScript_UpdateBrineyLocation
	goto MauvilleCity_PokemonCenter_1F_EventScript_SetMauvilleOldManGfx
	end

MauvilleCity_PokemonCenter_1F_EventScript_SetMauvilleOldManGfx::
	special SetMauvilleOldManObjEventGfx
	end

MauvilleCity_PokemonCenter_1F_EventScript_Nurse::
	call_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_PokemonCenter_1F_EventScript_NurseOnCable
	setvar VAR_0x800B, LOCALID_MAUVILLE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_Woman1::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_PokemonCenter_1F_EventScript_Woman1_Dark
	msgbox MauvilleCity_PokemonCenter_1F_Text_ManOverThereSaysWeirdThings, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_1F_EventScript_Woman2::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_PokemonCenter_1F_EventScript_Woman2_Dark
	goto_if_ge VAR_INTERSTELLAR_STATE, 12, MauvilleCity_PokemonCenter_1F_EventScript_Woman2_Relit
	msgbox MauvilleCity_PokemonCenter_1F_Text_MyDataUpdatedFromRecordCorner, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_1F_EventScript_Youngster::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_PokemonCenter_1F_EventScript_Youngster_Dark
	msgbox MauvilleCity_PokemonCenter_1F_Text_RecordCornerSoundsFun, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_1F_Text_ManOverThereSaysWeirdThings:
	.string "That man over there, he says weird\n"
	.string "things!\p"
	.string "He's funny in a weird way.\n"
	.string "I doubt I'll forget about him!$"

MauvilleCity_PokemonCenter_1F_Text_MyDataUpdatedFromRecordCorner:
	.string "When I accessed the RECORD CORNER,\n"
	.string "the data for what's hot in DEWFORD\l"
	.string "got updated.\p"
	.string "It's a place called PALDEA. Nobody in\n"
	.string "DEWFORD can tell me why.$"

MauvilleCity_PokemonCenter_1F_Text_RecordCornerSoundsFun:
	.string "A RECORD CORNER opened upstairs in\n"
	.string "the POKéMON CENTER.\p"
	.string "I don't know what it's about, but it\n"
	.string "sounds fun. I'll go check it out!$"

MauvilleCity_PokemonCenter_1F_EventScript_Woman1_Dark::
	msgbox MauvilleCity_PokemonCenter_1F_EventScript_Woman1_DarkText, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_1F_EventScript_Woman1_DarkText:
	.string "The machine dims when somebody up the\n"
	.string "street gets tired.\p"
	.string "Then it gets bright again. Somebody\n"
	.string "took over.$"

MauvilleCity_PokemonCenter_1F_EventScript_Woman2_Dark::
	msgbox MauvilleCity_PokemonCenter_1F_EventScript_Woman2_DarkText, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_1F_EventScript_Woman2_DarkText:
	.string "There are eleven POKéMON in the back.\n"
	.string "All of them on that one cable.\p"
	.string "I keep looking at the plug.$"

MauvilleCity_PokemonCenter_1F_EventScript_Woman2_Relit::
	msgbox MauvilleCity_PokemonCenter_1F_EventScript_Woman2_RelitText, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_1F_EventScript_Woman2_RelitText:
	.string "All eleven are asleep. The good kind of\n"
	.string "asleep.$"

MauvilleCity_PokemonCenter_1F_EventScript_Youngster_Dark::
	msgbox MauvilleCity_PokemonCenter_1F_EventScript_Youngster_DarkText, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_1F_EventScript_Youngster_DarkText:
	.string "I asked the nurse if I could help. She\n"
	.string "gave me a candle and said “hold this”.\p"
	.string "I'm holding it.$"

MauvilleCity_PokemonCenter_1F_EventScript_NurseOnCable::
	lock
	faceplayer
	msgbox MauvilleCity_PokemonCenter_1F_Text_NurseOnCable, MSGBOX_DEFAULT
	return

MauvilleCity_PokemonCenter_1F_Text_NurseOnCable:
	.string "We're on WATTSON's cable tonight. The\n"
	.string "lamps are off, but the machine still\l"
	.string "works.$"
