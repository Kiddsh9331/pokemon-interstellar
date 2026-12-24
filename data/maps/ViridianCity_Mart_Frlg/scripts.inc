ViridianCity_Mart_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ViridianCity_Mart_OnLoad
	.byte 0

ViridianCity_Mart_OnLoad::
	@ The Interstellar opening already establishes Oak and the player's field
	@ kit. FireRed's Parcel fetch-quest is fully removed: no scene trigger,
	@ no parcel item, ever - even for an existing demo save.
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_MART, 1
	removeitem ITEM_OAKS_PARCEL
	goto_if_unset FLAG_SYS_POKEDEX_GET, ViridianCity_Mart_EventScript_HideQuestionnaire
	end

ViridianCity_Mart_EventScript_HideQuestionnaire::
	setmetatile 1, 3, METATILE_Mart_CounterMid_Top, 1
	setmetatile 1, 4, METATILE_Mart_CounterMid_Bottom, 1
	end

ViridianCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	interstellar_message_random gText_HowMayIServeYou, Interstellar_Text_ViridianCity_Mart_Welcome1, Interstellar_Text_ViridianCity_Mart_Welcome2
	waitmessage
	pokemart ViridianCity_Mart_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
ViridianCity_Mart_Items::
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_NONE
	release
	end

ViridianCity_Mart_EventScript_SayHiToOak::
	msgbox ViridianCity_Mart_Text_SayHiToOakForMe
	release
	end

ViridianCity_Mart_EventScript_Woman::
	msgbox ViridianCity_Mart_Text_ShopDoesGoodBusinessInAntidotes, MSGBOX_NPC
	end

ViridianCity_Mart_EventScript_Youngster::
	msgbox ViridianCity_Mart_Text_GotToBuySomePotions, MSGBOX_NPC
	end

ViridianCity_Mart_Text_SayHiToOakForMe::
	.string "Okay, thanks! Please say hi to\n"
	.string "PROF. OAK for me, too.$"

ViridianCity_Mart_Text_ShopDoesGoodBusinessInAntidotes::
	.string "This shop used to live off ANTIDOTES.\p"
	.string "Now people come in for rope, lamps, and\n"
	.string "a calendar they can trust.$"

ViridianCity_Mart_Text_GotToBuySomePotions::
	.string "I've got to buy some POTIONS.\p"
	.string "The label says one price, the till\n"
	.string "says another, and grandma swears\l"
	.string "it was half that.\p"
	.string "I think they're all right.$"
