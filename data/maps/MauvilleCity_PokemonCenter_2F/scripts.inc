MauvilleCity_PokemonCenter_2F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CableClub_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, CableClub_OnWarp
	map_script MAP_SCRIPT_ON_LOAD, CableClub_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_PokemonCenter_2F_OnTransition
	.byte 0

MauvilleCity_PokemonCenter_2F_OnTransition:
	call Interstellar_Mauville_EventScript_IndoorPower
	goto CableClub_OnTransition
	end

@ The below 3 are unused and leftover from RS
MauvilleCity_PokemonCenter_2F_EventScript_Colosseum::
	call CableClub_EventScript_Colosseum
	end

MauvilleCity_PokemonCenter_2F_EventScript_TradeCenter::
	call CableClub_EventScript_TradeCenter
	end

MauvilleCity_PokemonCenter_2F_EventScript_RecordCorner::
	call CableClub_EventScript_RecordCorner
	end

MauvilleCity_PokemonCenter_2F_EventScript_Youngster::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_PokemonCenter_2F_EventScript_Youngster_Dark
	msgbox MauvilleCity_PokemonCenter_2F_Text_Youngster, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_2F_Text_Youngster:
	.string "Did you know that you can link battle\n"
	.string "at the COLOSSEUM here?\p"
	.string "They put up your record on the wall\n"
	.string "for everyone to see.\p"
	.string "It's embarrassing if you lose more\n"
	.string "often than you win…$"

MauvilleCity_PokemonCenter_2F_EventScript_Youngster_Dark::
	msgbox MauvilleCity_PokemonCenter_2F_EventScript_Youngster_DarkText, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_2F_EventScript_Youngster_DarkText:
	.string "The COLOSSEUM is dark. The ladies here\n"
	.string "say come back when the lamps do.\p"
	.string "They're still smiling. How do they do\n"
	.string "that?$"
