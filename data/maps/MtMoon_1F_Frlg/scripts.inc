MtMoon_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtMoon_1F_OnTransition
	.byte 0

MtMoon_1F_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_MT_MOON_1F
	end

@ --- Interstellar: CLEFAIRY dance round a stone in the moonlight. Three of the four
@ are only moonlight; the last one is real, and stays. The three share the scene's own
@ flag as their hide flag. Triggers close the hall off on both sides of the stone, so
@ the scene plays whichever way you come. ---

MtMoon_1F_EventScript_MoonDance::
	lockall
	setvar VAR_INTERSTELLAR_MOON_SCENE, 1
	goto_if_set FLAG_INTERSTELLAR_MOON_DANCE_SEEN, MtMoon_1F_EventScript_MoonDanceOver
	delay 30
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_1, Common_Movement_ExclamationMark
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_2, Common_Movement_ExclamationMark
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_3, Common_Movement_ExclamationMark
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_4, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	msgbox MtMoon_1F_Text_DancersStop, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_1, MtMoon_1F_Movement_LookUp
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_2, MtMoon_1F_Movement_LookUp
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_3, MtMoon_1F_Movement_LookUp
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_4, MtMoon_1F_Movement_LookUp
	waitmovement 0
	playse SE_M_MOONLIGHT
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_1, MtMoon_1F_Movement_OnlyMoonlight
	delay 16
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_2, MtMoon_1F_Movement_OnlyMoonlight
	delay 16
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_3, MtMoon_1F_Movement_OnlyMoonlight
	waitmovement LOCALID_INTERSTELLAR_MOON_DANCER_3
	waitmovement LOCALID_INTERSTELLAR_MOON_DANCER_2
	waitmovement LOCALID_INTERSTELLAR_MOON_DANCER_1
	removeobject LOCALID_INTERSTELLAR_MOON_DANCER_1
	removeobject LOCALID_INTERSTELLAR_MOON_DANCER_2
	removeobject LOCALID_INTERSTELLAR_MOON_DANCER_3
	setflag FLAG_INTERSTELLAR_MOON_DANCE_SEEN
	waitse
	delay 40
	applymovement LOCALID_INTERSTELLAR_MOON_DANCER_4, MtMoon_1F_Movement_LooksForThem
	waitmovement 0
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	waitmoncry
	msgbox MtMoon_1F_Text_OneStays, MSGBOX_DEFAULT
	closemessage
MtMoon_1F_EventScript_MoonDanceOver::
	releaseall
	end

MtMoon_1F_EventScript_MoonDancer::
	lock
	faceplayer
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	msgbox MtMoon_1F_Text_LastDancer, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MtMoon_1F_Movement_LookUp:
	delay_16
	face_up
	delay_16
	delay_16
	step_end

MtMoon_1F_Movement_OnlyMoonlight:
	jump_in_place_up
	set_invisible
	delay_2
	set_visible
	delay_8
	set_invisible
	delay_4
	set_visible
	delay_4
	set_invisible
	delay_8
	set_visible
	delay_2
	set_invisible
	step_end

MtMoon_1F_Movement_LooksForThem:
	face_left
	delay_16
	delay_8
	face_right
	delay_16
	delay_8
	face_left
	delay_16
	face_down
	delay_16
	delay_16
	step_end

MtMoon_1F_Text_DancersStop:
	.string "The CLEFAIRY have stopped dancing.\n"
	.string "They look up, where the light is.$"

MtMoon_1F_Text_OneStays:
	.string "Three of them were only moonlight.\p"
	.string "The last one looks at the places\n"
	.string "where they stood. Then it takes up\l"
	.string "the dance again, and leaves room.$"

MtMoon_1F_Text_LastDancer:
	.string "CLEFAIRY holds out a hand to where\n"
	.string "the next one ought to be.\p"
	.string "It waits one beat, and spins.$"

MtMoon_1F_EventScript_MoonStone::
	msgbox MtMoon_1F_Text_MoonStone, MSGBOX_SIGN
	end

MtMoon_1F_Text_MoonStone:
	.string "The stone is as cold as winter.\p"
	.string "There is one set of footprints\n"
	.string "around it, going round and round.$"

MtMoon_1F_EventScript_MoonLake::
	msgbox MtMoon_1F_Text_MoonLake, MSGBOX_SIGN
	end

MtMoon_1F_Text_MoonLake:
	.string "Something fell here once, and the\n"
	.string "hole filled up with water.\p"
	.string "A full moon lies in it. Above you\n"
	.string "there is only rock.$"

MtMoon_1F_EventScript_ZubatSign::
	msgbox MtMoon_1F_Text_ZubatIsABloodsucker, MSGBOX_SIGN
	end

MtMoon_1F_EventScript_Marcos::
	trainerbattle_single TRAINER_HIKER_MARCOS, MtMoon_1F_Text_MarcosIntro, MtMoon_1F_Text_MarcosDefeat
	msgbox MtMoon_1F_Text_MarcosPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Josh::
	trainerbattle_single TRAINER_YOUNGSTER_JOSH, MtMoon_1F_Text_JoshIntro, MtMoon_1F_Text_JoshDefeat
	msgbox MtMoon_1F_Text_JoshPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Miriam::
	trainerbattle_single TRAINER_LASS_MIRIAM, MtMoon_1F_Text_MiriamIntro, MtMoon_1F_Text_MiriamDefeat
	msgbox MtMoon_1F_Text_MiriamPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Iris::
	trainerbattle_single TRAINER_LASS_IRIS, MtMoon_1F_Text_IrisIntro, MtMoon_1F_Text_IrisDefeat
	msgbox MtMoon_1F_Text_IrisPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Jovan::
	trainerbattle_single TRAINER_SUPER_NERD_JOVAN, MtMoon_1F_Text_JovanIntro, MtMoon_1F_Text_JovanDefeat
	msgbox MtMoon_1F_Text_JovanPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Kent::
	trainerbattle_single TRAINER_BUG_CATCHER_KENT, MtMoon_1F_Text_KentIntro, MtMoon_1F_Text_KentDefeat
	msgbox MtMoon_1F_Text_KentPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Robby::
	trainerbattle_single TRAINER_BUG_CATCHER_ROBBY, MtMoon_1F_Text_RobbyIntro, MtMoon_1F_Text_RobbyDefeat
	msgbox MtMoon_1F_Text_RobbyPostBattle, MSGBOX_AUTOCLOSE
	end

@ --- Interstellar: rift-displaced Rocket / Aqua / Magma grunts ---

MtMoon_1F_EventScript_RiftRocket1::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_5, MtMoon_1F_Text_RiftRocket1Intro, MtMoon_1F_Text_RiftRocket1Defeat
	msgbox MtMoon_1F_Text_RiftRocket1PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_RiftRocket2::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_6, MtMoon_1F_Text_RiftRocket2Intro, MtMoon_1F_Text_RiftRocket2Defeat
	msgbox MtMoon_1F_Text_RiftRocket2PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_RiftAqua1::
	trainerbattle_single TRAINER_INTERSTELLAR_AQUA_MTMOON_1, MtMoon_1F_Text_RiftAqua1Intro, MtMoon_1F_Text_RiftAqua1Defeat
	msgbox MtMoon_1F_Text_RiftAqua1PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_RiftAqua2::
	trainerbattle_single TRAINER_INTERSTELLAR_AQUA_MTMOON_2, MtMoon_1F_Text_RiftAqua2Intro, MtMoon_1F_Text_RiftAqua2Defeat
	msgbox MtMoon_1F_Text_RiftAqua2PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_RiftMagma1::
	trainerbattle_single TRAINER_INTERSTELLAR_MAGMA_MTMOON_1, MtMoon_1F_Text_RiftMagma1Intro, MtMoon_1F_Text_RiftMagma1Defeat
	msgbox MtMoon_1F_Text_RiftMagma1PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_RiftMagma2::
	trainerbattle_single TRAINER_INTERSTELLAR_MAGMA_MTMOON_2, MtMoon_1F_Text_RiftMagma2Intro, MtMoon_1F_Text_RiftMagma2Defeat
	msgbox MtMoon_1F_Text_RiftMagma2PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_Text_RiftRocket1Intro::
	.string "You there! Which way to the\n"
	.string "ROCKET HIDEOUT? I only stepped into\l"
	.string "the elevator!$"

MtMoon_1F_Text_RiftRocket1Defeat::
	.string "This is not my floor!$"

MtMoon_1F_Text_RiftRocket1PostBattle::
	.string "I pushed B4F. The doors opened on\n"
	.string "moonlight. I'm never taking the\l"
	.string "elevator again.$"

MtMoon_1F_Text_RiftRocket2Intro::
	.string "You're the kid who broke up\n"
	.string "TEAM ROCKET! …No? Not yet?\l"
	.string "Then I'll fix that right now!$"

MtMoon_1F_Text_RiftRocket2Defeat::
	.string "It IS you! It's always a kid!$"

MtMoon_1F_Text_RiftRocket2PostBattle::
	.string "Three years from now, some kid in\n"
	.string "a cap ends all this for us.\p"
	.string "I should warn the BOSS. I'd just\n"
	.string "have to find out which one.$"

MtMoon_1F_Text_RiftAqua1Intro::
	.string "We were promised more sea!\n"
	.string "This is a mountain! It's the\l"
	.string "OPPOSITE of more sea!$"

MtMoon_1F_Text_RiftAqua1Defeat::
	.string "Washed out. On dry land.$"

MtMoon_1F_Text_RiftAqua1PostBattle::
	.string "There's one lake in here, and it's\n"
	.string "got a moon stuck in it. Typical.$"

MtMoon_1F_Text_RiftAqua2Intro::
	.string "Shh. Hear the tide? The moon in\n"
	.string "that lake is pulling at something.$"

MtMoon_1F_Text_RiftAqua2Defeat::
	.string "It pulled at me, too!$"

MtMoon_1F_Text_RiftAqua2PostBattle::
	.string "Something old is walking around\n"
	.string "down below. It doesn't sound angry.\l"
	.string "It sounds late.$"

MtMoon_1F_Text_RiftMagma1Intro::
	.string "I was on a volcano one breath ago!\n"
	.string "Warm! You have no idea how warm!$"

MtMoon_1F_Text_RiftMagma1Defeat::
	.string "C-c-cold…$"

MtMoon_1F_Text_RiftMagma1PostBattle::
	.string "A MOON STONE isn't even lukewarm.\n"
	.string "What do you people see in them?$"

MtMoon_1F_Text_RiftMagma2Intro::
	.string "An AQUA offered me half his\n"
	.string "sandwich just now. AQUA! Me!\l"
	.string "I need a fight to feel normal!$"

MtMoon_1F_Text_RiftMagma2Defeat::
	.string "That did help. Thanks.$"

MtMoon_1F_Text_RiftMagma2PostBattle::
	.string "ROCKET, AQUA, us. Whatever tore\n"
	.string "these scars open doesn't care whose\l"
	.string "turf it is.\p"
	.string "It was a good sandwich, though.$"

MtMoon_1F_Text_MarcosIntro::
	.string "Stop! Listen. You hear that?\n"
	.string "There's a second heartbeat in the\l"
	.string "stone tonight.$"

MtMoon_1F_Text_MarcosIntro_Vanilla::
	.string "WHOA!\n"
	.string "You shocked me!\l"
	.string "…Oh, you're just a kid!$"

MtMoon_1F_Text_MarcosDefeat::
	.string "All I hear now is my own!$"

MtMoon_1F_Text_MarcosPostBattle::
	.string "Thirty years I've walked this\n"
	.string "mountain. It was brown.\p"
	.string "I'd swear on my boots it was brown.$"

MtMoon_1F_Text_MarcosPostBattle_Vanilla::
	.string "Kids like you shouldn't be\n"
	.string "wandering around here in the dark.$"

MtMoon_1F_Text_JoshIntro::
	.string "There's a moon in the lake!\n"
	.string "And there's a roof over the lake!$"

MtMoon_1F_Text_JoshIntro_Vanilla::
	.string "Did you come to explore the cave,\n"
	.string "too?$"

MtMoon_1F_Text_JoshDefeat::
	.string "I didn't even get a wish out of it!$"

MtMoon_1F_Text_JoshPostBattle::
	.string "I threw a stone in. The moon broke\n"
	.string "into pieces, then it put itself\l"
	.string "back together.$"

MtMoon_1F_Text_JoshPostBattle_Vanilla::
	.string "I came all the way down here to\n"
	.string "show off to girls.$"

MtMoon_1F_Text_MiriamIntro::
	.string "This tunnel was forty steps long\n"
	.string "when I came in. I'm at four\l"
	.string "hundred. Do you count, too?$"

MtMoon_1F_Text_MiriamIntro_Vanilla::
	.string "Wow! It's way bigger in here than\n"
	.string "I thought!$"

MtMoon_1F_Text_MiriamDefeat::
	.string "Four hundred and one…$"

MtMoon_1F_Text_MiriamPostBattle::
	.string "Take the big stone as a landmark.\n"
	.string "It's the only thing in here that\l"
	.string "stays where it is.$"

MtMoon_1F_Text_JovanIntro::
	.string "Don't touch the crystals! They were\n"
	.string "this high at breakfast. Look at\l"
	.string "them now!$"

MtMoon_1F_Text_JovanIntro_Vanilla::
	.string "What!\n"
	.string "Don't sneak up on me!$"

MtMoon_1F_Text_JovanDefeat::
	.string "My readings! All over the floor!$"

MtMoon_1F_Text_JovanPostBattle::
	.string "They only grow next to the scars.\n"
	.string "It's as if the mountain is trying\l"
	.string "to close a wound.$"

MtMoon_1F_Text_IrisIntro::
	.string "My CLEFAIRY ran ahead to dance.\n"
	.string "I'm waiting for her under the hole\l"
	.string "in the roof.$"

MtMoon_1F_Text_IrisDefeat::
	.string "She'd have dodged that!$"

MtMoon_1F_Text_IrisPostBattle::
	.string "There IS no hole in the roof.\n"
	.string "I looked. The light just comes.$"

MtMoon_1F_Text_IrisPostBattle_Vanilla::
	.string "I came because I heard there are\n"
	.string "some very rare fossils here.$"

MtMoon_1F_Text_KentIntro::
	.string "Men in uniform dropped out of the\n"
	.string "wall! All different uniforms! None\l"
	.string "of them knew each other!$"

MtMoon_1F_Text_KentIntro_Vanilla::
	.string "Suspicious men are in the cave.\n"
	.string "What about you?$"

MtMoon_1F_Text_KentDefeat::
	.string "And none of them say sorry, either!$"

MtMoon_1F_Text_KentPostBattle::
	.string "One asked me what year it is.\n"
	.string "I told him. He sat down for a bit.$"

MtMoon_1F_Text_RobbyIntro::
	.string "I'm walking to CERULEAN. I've been\n"
	.string "walking to CERULEAN since Monday.$"

MtMoon_1F_Text_RobbyIntro_Vanilla::
	.string "You need to go through this cave\n"
	.string "to get to CERULEAN CITY.$"

MtMoon_1F_Text_RobbyDefeat::
	.string "Is it still Monday?$"

MtMoon_1F_Text_RobbyPostBattle::
	.string "The way through is down. Take the\n"
	.string "ladder in the northwest and don't\l"
	.string "trust anything that looks like sky.$"

MtMoon_1F_Text_ZubatIsABloodsucker::
	.string "Beware! ZUBAT is a bloodsucker!\p"
	.string "…Someone has scratched below it:\n"
	.string "SO IS THE ONE WITH THE HEART NOSE.$"

MtMoon_1F_Text_BrockHelpsExcavateFossils::
	.string "I dig for fossils here. BROCK from\n"
	.string "the PEWTER GYM lends me a hand.\p"
	.string "Lent. I stopped last week, when one\n"
	.string "of them moved over to make room for\l"
	.string "my brush.$"
