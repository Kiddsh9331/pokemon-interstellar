SlateportCity_Mart_MapScripts::
	.byte 0

SlateportCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	interstellar_message_random gText_HowMayIServeYou, Interstellar_Text_SlateportCity_Mart_Welcome1, Interstellar_Text_SlateportCity_Mart_Welcome2
	waitmessage
	pokemart SlateportCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SlateportCity_Mart_Pokemart:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_HARBOR_MAIL
	pokemartlistend

SlateportCity_Mart_EventScript_BlackBelt::
	msgbox SlateportCity_Mart_Text_SomeItemsOnlyAtMart, MSGBOX_NPC
	end

SlateportCity_Mart_EventScript_Man::
	msgbox SlateportCity_Mart_Text_GreatBallIsBetter, MSGBOX_NPC
	end

SlateportCity_Mart_Text_SomeItemsOnlyAtMart:
	.string "The MARKET does have some interesting\n"
	.string "merchandise. One man sells key chains\l"
	.string "from cities I can't find.\p"
	.string "CASTELIA. LUMIOSE. HAU'OLI. I\n"
	.string "bought one of each.$"

SlateportCity_Mart_Text_GreatBallIsBetter:
	.string "An AEON BALL is made for POKéMON the\n"
	.string "rift has touched. They're hard to miss.\p"
	.string "Throw one at a POKéMON that's still\n"
	.string "well, and it bounces right off…$"

