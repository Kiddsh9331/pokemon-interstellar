MtMoon_B1F_Frlg_MapScripts::
	.byte 0

@ --- Interstellar: rift-displaced Rocket / Aqua / Magma grunts ---

MtMoon_B1F_EventScript_RiftRocket1::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_7, MtMoon_B1F_Text_RiftRocket1Intro, MtMoon_B1F_Text_RiftRocket1Defeat
	msgbox MtMoon_B1F_Text_RiftRocket1PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B1F_EventScript_RiftRocket2::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_8, MtMoon_B1F_Text_RiftRocket2Intro, MtMoon_B1F_Text_RiftRocket2Defeat
	msgbox MtMoon_B1F_Text_RiftRocket2PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B1F_EventScript_RiftRocket3::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_9, MtMoon_B1F_Text_RiftRocket3Intro, MtMoon_B1F_Text_RiftRocket3Defeat
	msgbox MtMoon_B1F_Text_RiftRocket3PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B1F_EventScript_RiftAqua1::
	trainerbattle_single TRAINER_INTERSTELLAR_AQUA_MTMOON_3, MtMoon_B1F_Text_RiftAqua1Intro, MtMoon_B1F_Text_RiftAqua1Defeat
	msgbox MtMoon_B1F_Text_RiftAqua1PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B1F_EventScript_RiftAqua2::
	trainerbattle_single TRAINER_INTERSTELLAR_AQUA_MTMOON_4, MtMoon_B1F_Text_RiftAqua2Intro, MtMoon_B1F_Text_RiftAqua2Defeat
	msgbox MtMoon_B1F_Text_RiftAqua2PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B1F_EventScript_RiftMagma1::
	trainerbattle_single TRAINER_INTERSTELLAR_MAGMA_MTMOON_3, MtMoon_B1F_Text_RiftMagma1Intro, MtMoon_B1F_Text_RiftMagma1Defeat
	msgbox MtMoon_B1F_Text_RiftMagma1PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B1F_EventScript_RiftMagma2::
	trainerbattle_single TRAINER_INTERSTELLAR_MAGMA_MTMOON_4, MtMoon_B1F_Text_RiftMagma2Intro, MtMoon_B1F_Text_RiftMagma2Defeat
	msgbox MtMoon_B1F_Text_RiftMagma2PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B1F_Text_RiftRocket1Intro::
	.string "I was stacking crates in a\n"
	.string "warehouse. I turned round: no\l"
	.string "crates, no warehouse!\p"
	.string "Hand over your POKéMON. I have to\n"
	.string "bring back SOMETHING!$"

MtMoon_B1F_Text_RiftRocket1Defeat::
	.string "Then I'll bring back a crystal!$"

MtMoon_B1F_Text_RiftRocket1PostBattle::
	.string "I snapped a crystal off. By the\n"
	.string "time I had it in the bag, there\l"
	.string "were two in the wall.$"

MtMoon_B1F_Text_RiftRocket2Intro::
	.string "Dragged into a hole by a crack in\n"
	.string "the air. On my day OFF.\l"
	.string "Let's get this over with!$"

MtMoon_B1F_Text_RiftRocket2Defeat::
	.string "Swallowed by a rift AND beaten.\n"
	.string "On my day off.$"

MtMoon_B1F_Text_RiftRocket2PostBattle::
	.string "The mushrooms down here smell like\n"
	.string "the ones my gran used to pick.\p"
	.string "She picked them in a wood that\n"
	.string "isn't there anymore.$"

MtMoon_B1F_Text_RiftRocket3Intro::
	.string "I was chasing a MEOWTH. It ran into\n"
	.string "a crack, so I ran into a crack.\l"
	.string "Have you seen a MEOWTH?$"

MtMoon_B1F_Text_RiftRocket3Defeat::
	.string "Lost the MEOWTH, lost the battle.$"

MtMoon_B1F_Text_RiftRocket3PostBattle::
	.string "I hear it now and then, behind the\n"
	.string "rock. It sounds older every time.$"

MtMoon_B1F_Text_RiftAqua1Intro::
	.string "TEAM AQUA doesn't do caves!\n"
	.string "But nobody here knows that yet!$"

MtMoon_B1F_Text_RiftAqua1Defeat::
	.string "Now they know.$"

MtMoon_B1F_Text_RiftAqua1PostBattle::
	.string "The scar I fell through is still\n"
	.string "open. Stand near it and your\l"
	.string "shoelaces point at it.$"

MtMoon_B1F_Text_RiftAqua2Intro::
	.string "One minute I'm on a boat. The next,\n"
	.string "the boat is a CARBINK.\l"
	.string "I'm taking it out on you!$"

MtMoon_B1F_Text_RiftAqua2Defeat::
	.string "Beaten, lost, and nowhere near\n"
	.string "water.$"

MtMoon_B1F_Text_RiftAqua2PostBattle::
	.string "That CARBINK won't leave my side.\n"
	.string "I don't have the heart to tell it\l"
	.string "I'm not a rock.$"

MtMoon_B1F_Text_RiftMagma1Intro::
	.string "We wanted more land! I'm standing\n"
	.string "under more land than I ever saw,\l"
	.string "and I want OUT!$"

MtMoon_B1F_Text_RiftMagma1Defeat::
	.string "Be careful what you wish for…$"

MtMoon_B1F_Text_RiftMagma1PostBattle::
	.string "Those crystals give light, but no\n"
	.string "heat. That's what gets me. Light\l"
	.string "like that ought to be warm.$"

MtMoon_B1F_Text_RiftMagma2Intro::
	.string "Sssh. The walls are ticking.\n"
	.string "Like a cooling engine. Or a clock.\l"
	.string "Battle me so I can't hear it!$"

MtMoon_B1F_Text_RiftMagma2Defeat::
	.string "Tick. Tick. Tick.$"

MtMoon_B1F_Text_RiftMagma2PostBattle::
	.string "It ticks backward. I timed it.$"

MtMoon_B1F_EventScript_RiftGalactic1::
	trainerbattle_single TRAINER_INTERSTELLAR_GALACTIC_MTMOON_1, MtMoon_B1F_Text_RiftGalactic1Intro, MtMoon_B1F_Text_RiftGalactic1Defeat
	msgbox MtMoon_B1F_Text_RiftGalactic1PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B1F_EventScript_RiftGalactic2::
	trainerbattle_single TRAINER_INTERSTELLAR_GALACTIC_MTMOON_2, MtMoon_B1F_Text_RiftGalactic2Intro, MtMoon_B1F_Text_RiftGalactic2Defeat
	msgbox MtMoon_B1F_Text_RiftGalactic2PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B1F_Text_RiftGalactic1Intro::
	.string "We were promised a new universe.\n"
	.string "Clean. Quiet. Empty.\l"
	.string "THIS one is full of people!$"

MtMoon_B1F_Text_RiftGalactic1Defeat::
	.string "And they're good at this!$"

MtMoon_B1F_Text_RiftGalactic1PostBattle::
	.string "Nobody told us there would be\n"
	.string "someone living in the new world.\p"
	.string "Come to think of it, nobody told us\n"
	.string "about the old one, either.$"

MtMoon_B1F_Text_RiftGalactic2Intro::
	.string "I was guarding a lab in VEILSTONE.\n"
	.string "Then the wall folded up like paper.\l"
	.string "You're my first witness. Battle!$"

MtMoon_B1F_Text_RiftGalactic2Defeat::
	.string "Beaten in a cave that isn't on the\n"
	.string "map yet…$"

MtMoon_B1F_Text_RiftGalactic2PostBattle::
	.string "In my year, this cave has a gift\n"
	.string "shop. It sells crystals.\p"
	.string "I always thought they were plastic.$"

@ --- Interstellar: it took the AQUA grunt for a rock like itself ---
MtMoon_B1F_EventScript_Carbink::
	lock
	faceplayer
	playmoncry SPECIES_CARBINK, CRY_MODE_NORMAL
	msgbox MtMoon_B1F_Text_Carbink, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MtMoon_B1F_Text_Carbink:
	.string "CARBINK is wearing a blue bandanna.\p"
	.string "It looks proud of it.$"
