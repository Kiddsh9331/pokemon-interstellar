SlateportCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SlateportCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

SlateportCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_SLATEPORT_CITY
	call Common_EventScript_UpdateBrineyLocation
	end

SlateportCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_SLATEPORT_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

SlateportCity_PokemonCenter_1F_EventScript_Sailor::
	msgbox SlateportCity_PokemonCenter_1F_Text_RaiseDifferentTypesOfPokemon, MSGBOX_NPC
	end

SlateportCity_PokemonCenter_1F_EventScript_Woman::
	msgbox SlateportCity_PokemonCenter_1F_Text_TradedMonWithFriend, MSGBOX_NPC
	end

SlateportCity_PokemonCenter_1F_Text_RaiseDifferentTypesOfPokemon:
	.string "Want a tip for battling? Raise different\n"
	.string "kinds of POKéMON in a balanced manner.\p"
	.string "I met one with a type my chart doesn't\n"
	.string "have. Small, pink, very polite. My dragon\l"
	.string "couldn't scratch it.$"

SlateportCity_PokemonCenter_1F_Text_TradedMonWithFriend:
	.string "I trade POKéMON with a friend over the\n"
	.string "wireless. She lives in SINNOH, she says.\p"
	.string "She asked me what it was like,\n"
	.string "back in the old days.\p"
	.string "Last night I got a stranger. A girl,\n"
	.string "shouting over a lot of water.\p"
	.string "“Forty-four! He was FISHING!”\p"
	.string "Then she laughed, and then she cried.\n"
	.string "I didn't know what to say, so I said\l"
	.string "“Over.”$"

