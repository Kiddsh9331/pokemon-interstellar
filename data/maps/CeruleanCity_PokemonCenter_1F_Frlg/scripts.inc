CeruleanCity_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeruleanCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

CeruleanCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_CERULEAN_CITY
	end

CeruleanCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

CeruleanCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox CeruleanCity_PokemonCenter_1F_Text_EveryoneCallsBillPokemaniac, MSGBOX_NPC
	end

CeruleanCity_PokemonCenter_1F_EventScript_Rocker::
	msgbox CeruleanCity_PokemonCenter_1F_Text_BillDoesWhateverForRareMons, MSGBOX_NPC
	end

CeruleanCity_PokemonCenter_1F_EventScript_Youngster::
	lock
	faceplayer
	famechecker FAMECHECKER_BILL, 1
	msgbox CeruleanCity_PokemonCenter_1F_Text_BillCollectsRareMons
	release
	end

CeruleanCity_PokemonCenter_1F_EventScript_Lass::
	msgbox CeruleanCity_PokemonCenter_1F_Text_TryTradingUpstairs, MSGBOX_NPC
	end

CeruleanCity_PokemonCenter_1F_Text_BillDoesWhateverForRareMons::
	.string "That BILL! He and OAK are building\n"
	.string "something with a needle on it.\p"
	.string "He asked his PC friends for help. One\n"
	.string "answered from SINNOH.\p"
	.string "Nobody here has ever heard\n"
	.string "of a SINNOH.$"

CeruleanCity_PokemonCenter_1F_Text_EveryoneCallsBillPokemaniac::
	.string "BILL invented the POKéMON Storage\n"
	.string "System. So did somebody called LANETTE.\l"
	.string "So did somebody called BEBE.\p"
	.string "They wrote each other angry letters for\n"
	.string "a day. Now they have a newsletter.$"

CeruleanCity_PokemonCenter_1F_Text_BillCollectsRareMons::
	.string "BILL's book on EEVEE has three pages\n"
	.string "at the back, one for each evolution.\p"
	.string "He looked last week, and there were\n"
	.string "eight. He had to sit down.$"

CeruleanCity_PokemonCenter_1F_Text_TryTradingUpstairs::
	.string "Why don't you go upstairs and try\n"
	.string "trading POKéMON with your friends?\p"
	.string "A boy up there traded with himself. He\n"
	.string "was older, and he drove a hard bargain.$"

