ViridianCity_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

ViridianCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_VIRIDIAN_CITY
	end

ViridianCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

ViridianCity_PokemonCenter_1F_EventScript_Boy::
	msgbox ViridianCity_PokemonCenter_1F_Text_PokeCenterInEveryTown, MSGBOX_NPC
	end

ViridianCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox ViridianCity_PokemonCenter_1F_Text_FeelFreeToUsePC, MSGBOX_NPC
	end

ViridianCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox ViridianCity_PokemonCenter_1F_Text_PokeCentersHealMons, MSGBOX_NPC
	end

ViridianCity_PokemonCenter_1F_Text_FeelFreeToUsePC::
	.string "Please feel free to use that\n"
	.string "PC in the corner.\p"
	.string "It used to say it was BILL's. This\n"
	.string "morning it said LANETTE's.\p"
	.string "It still finds my POKéMON. That's\n"
	.string "all I ask of it.$"

ViridianCity_PokemonCenter_1F_Text_PokeCenterInEveryTown::
	.string "There's a POKéMON CENTER in every town\n"
	.string "ahead. They charge no money.\p"
	.string "I counted on the way here. One of\n"
	.string "them hasn't been built yet. They\l"
	.string "healed me anyway.$"

ViridianCity_PokemonCenter_1F_Text_PokeCentersHealMons::
	.string "Some wild POKéMON don't wait in the\n"
	.string "grass anymore. They spot you, and\l"
	.string "they charge.\p"
	.string "Walk around behind them, or use a REPEL.\p"
	.string "They aren't mean. They woke up in\n"
	.string "the wrong century.$"

