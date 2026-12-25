MauvilleCity_Mart_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_Mart_OnTransition
	.byte 0

MauvilleCity_Mart_OnTransition:
	call Interstellar_Mauville_EventScript_IndoorPower
	end

MauvilleCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	call_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_Mart_EventScript_ClerkByCandle
	interstellar_message_random gText_HowMayIServeYou, Interstellar_Text_MauvilleCity_Mart_Welcome1, Interstellar_Text_MauvilleCity_Mart_Welcome2
	waitmessage
	pokemart MauvilleCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
MauvilleCity_Mart_Pokemart:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	.2byte ITEM_GUARD_SPEC
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_X_ACCURACY
	pokemartlistend

MauvilleCity_Mart_EventScript_ExpertM::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_Mart_EventScript_ExpertM_Dark
	msgbox MauvilleCity_Mart_Text_ItemsToTemporarilyElevateStats, MSGBOX_NPC
	end

MauvilleCity_Mart_EventScript_Man::
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_DARK, MauvilleCity_Mart_EventScript_Man_Dark
	msgbox MauvilleCity_Mart_Text_DecisionsDetermineBattle, MSGBOX_NPC
	end

MauvilleCity_Mart_Text_ItemsToTemporarilyElevateStats:
	.string "X ATTACK and X DEFEND raise a POKéMON's\n"
	.string "stats in battle.\p"
	.string "There used to be a third box, X SPECIAL.\n"
	.string "Now there are two boxes, and the clerk\l"
	.string "and I don't discuss it.$"

MauvilleCity_Mart_Text_DecisionsDetermineBattle:
	.string "Use a certain move, or use an item\n"
	.string "instead… A TRAINER's decisions\l"
	.string "decide the battle.\p"
	.string "I fought a girl who fell in last week. Her\n"
	.string "POKéMON decided to become enormous. I\l"
	.string "had no answer to that.$"

MauvilleCity_Mart_EventScript_ExpertM_Dark::
	msgbox MauvilleCity_Mart_EventScript_ExpertM_DarkText, MSGBOX_NPC
	end

MauvilleCity_Mart_EventScript_ExpertM_DarkText:
	.string "I'm not shopping. I'm standing where\n"
	.string "the light is.$"

MauvilleCity_Mart_EventScript_Man_Dark::
	msgbox MauvilleCity_Mart_EventScript_Man_DarkText, MSGBOX_NPC
	end

MauvilleCity_Mart_EventScript_Man_DarkText:
	.string "They want a hand at the GYM. I went. A\n"
	.string "boy knocked me flat at the door.\p"
	.string "He said that was the test.$"

MauvilleCity_Mart_EventScript_ClerkByCandle::
	msgbox MauvilleCity_Mart_Text_ByCandle, MSGBOX_DEFAULT
	return

MauvilleCity_Mart_Text_ByCandle:
	.string "We're open! The till is a shoebox and\n"
	.string "the sign runs on a bicycle, but we're\l"
	.string "open!$"
