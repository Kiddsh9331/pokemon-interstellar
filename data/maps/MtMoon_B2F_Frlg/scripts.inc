MtMoon_B2F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtMoon_B2F_OnTransition
	.byte 0

MtMoon_B2F_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_MT_MOON_1F
	@ GARY is not standing in the cave waiting -- he arrives through the tear.
	@ A TEMP flag, so it is recomputed on every load and can never latch.
	setflag FLAG_TEMP_11
	@ Neither is the tear. A lost battle can also leave it standing open.
	call_if_unset FLAG_INTERSTELLAR_GARY_MT_MOON_DONE, MtMoon_B2F_EventScript_HideGaryTear
	end

MtMoon_B2F_EventScript_HideGaryTear::
	setflag FLAG_INTERSTELLAR_GARY_PORTAL_HIDDEN
	setflag FLAG_INTERSTELLAR_GARY_SCAR_HIDDEN
	return

MtMoon_B2F_EventScript_ShowFossils::
	clearflag FLAG_HIDE_DOME_FOSSIL
	clearflag FLAG_HIDE_HELIX_FOSSIL
	return

MtMoon_B2F_EventScript_GaryRiftTrigger::
	lockall
	goto_if_set FLAG_INTERSTELLAR_GARY_MT_MOON_DONE, MtMoon_B2F_EventScript_GaryRiftDone
	@ The air tears open at the top of the chamber...
	playse SE_M_TELEPORT
	clearflag FLAG_INTERSTELLAR_GARY_PORTAL_HIDDEN
	addobject LOCALID_INTERSTELLAR_GARY_PORTAL
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call MtMoon_B2F_EventScript_RiftLurch
	@ ...and blows whoever is in the way back to the foot of it (row 11).
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8009, 8, MtMoon_B2F_EventScript_BlownBackThree
	call_if_eq VAR_0x8009, 9, MtMoon_B2F_EventScript_BlownBackTwo
	call_if_eq VAR_0x8009, 10, MtMoon_B2F_EventScript_BlownBackOne
	call MtMoon_B2F_EventScript_LookUpAtTear
	delay 20
	@ GARY comes out of it the way anybody would: thrown.
	playse SE_FALL
	clearflag FLAG_TEMP_11
	addobject LOCALID_INTERSTELLAR_GARY_MT_MOON
	applymovement LOCALID_INTERSTELLAR_GARY_MT_MOON, MtMoon_B2F_Movement_GaryThrownOut
	waitmovement 0
	playse SE_M_STRENGTH
	delay 20
	playse SE_M_TELEPORT
	removeobject LOCALID_INTERSTELLAR_GARY_PORTAL
	setflag FLAG_INTERSTELLAR_GARY_PORTAL_HIDDEN
	clearflag FLAG_INTERSTELLAR_GARY_SCAR_HIDDEN
	addobject LOCALID_INTERSTELLAR_GARY_SCAR
	delay 30
	applymovement LOCALID_INTERSTELLAR_GARY_MT_MOON, MtMoon_B2F_Movement_GaryLooksAbout
	waitmovement 0
	msgbox MtMoon_B2F_Text_GaryFallFromRift, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_GARY_MT_MOON, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_GARY_MT_MOON, Common_Movement_Delay48
	waitmovement 0
	msgbox MtMoon_B2F_Text_GarySeesPlayer, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, MtMoon_B2F_Movement_CameraBack
	waitmovement 0
	special RemoveCameraObject
	switch VAR_STARTER_MON
	case 0, MtMoon_B2F_EventScript_GaryBattleCharmander
	case 1, MtMoon_B2F_EventScript_GaryBattleSquirtle
	goto MtMoon_B2F_EventScript_GaryBattleBulbasaur
	end

@ The player is on row 11 and the tear on row 6, just off the top of the screen.
MtMoon_B2F_EventScript_LookUpAtTear::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, MtMoon_B2F_Movement_CameraUp
	waitmovement 0
	return

MtMoon_B2F_EventScript_BlownBackThree::
	applymovement LOCALID_PLAYER, MtMoon_B2F_Movement_BlownBackThree
	waitmovement 0
	return

MtMoon_B2F_EventScript_BlownBackTwo::
	applymovement LOCALID_PLAYER, MtMoon_B2F_Movement_BlownBackTwo
	waitmovement 0
	return

MtMoon_B2F_EventScript_BlownBackOne::
	applymovement LOCALID_PLAYER, MtMoon_B2F_Movement_BlownBackOne
	waitmovement 0
	return

@ One tug of the rift on the whole cave.
MtMoon_B2F_EventScript_RiftLurch::
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	return

MtMoon_B2F_EventScript_GaryBattleCharmander::
	trainerbattle_no_intro TRAINER_RIVAL_CERULEAN_CHARMANDER, MtMoon_B2F_Text_GaryDefeat
	goto MtMoon_B2F_EventScript_GaryAfterBattle

MtMoon_B2F_EventScript_GaryBattleSquirtle::
	trainerbattle_no_intro TRAINER_RIVAL_CERULEAN_SQUIRTLE, MtMoon_B2F_Text_GaryDefeat
	goto MtMoon_B2F_EventScript_GaryAfterBattle

MtMoon_B2F_EventScript_GaryBattleBulbasaur::
	trainerbattle_no_intro TRAINER_RIVAL_CERULEAN_BULBASAUR, MtMoon_B2F_Text_GaryDefeat
	goto MtMoon_B2F_EventScript_GaryAfterBattle

@ GARY stands on (13,8), two steps in front of the tear at (13,6). He sets off, and
@ the tear opens again behind his back.
MtMoon_B2F_EventScript_GaryAfterBattle::
	msgbox MtMoon_B2F_Text_GaryAfterBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_GARY_MT_MOON, MtMoon_B2F_Movement_GarySetsOff
	call MtMoon_B2F_EventScript_LookUpAtTear
	playse SE_M_TELEPORT
	removeobject LOCALID_INTERSTELLAR_GARY_SCAR
	setflag FLAG_INTERSTELLAR_GARY_SCAR_HIDDEN
	clearflag FLAG_INTERSTELLAR_GARY_PORTAL_HIDDEN
	addobject LOCALID_INTERSTELLAR_GARY_PORTAL
	call MtMoon_B2F_EventScript_RiftLurch
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_GARY_MT_MOON, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox MtMoon_B2F_Text_GaryFeelsPull, MSGBOX_DEFAULT
	closemessage
	@ His feet slide. His mouth keeps going.
	playse SE_M_GUST
	applymovement LOCALID_INTERSTELLAR_GARY_MT_MOON, MtMoon_B2F_Movement_GarySlidesBack
	waitmovement 0
	msgbox MtMoon_B2F_Text_GaryTalksBig, MSGBOX_DEFAULT
	closemessage
	playse SE_M_GUST
	applymovement LOCALID_INTERSTELLAR_GARY_MT_MOON, MtMoon_B2F_Movement_GaryRunsOnTheSpot
	waitmovement 0
	playse SE_M_GUST2
	applymovement LOCALID_INTERSTELLAR_GARY_MT_MOON, MtMoon_B2F_Movement_GaryGrabsAtRock
	waitmovement 0
	call MtMoon_B2F_EventScript_RiftLurch
	msgbox MtMoon_B2F_Text_GaryLastWords, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_INTERSTELLAR_GARY_MT_MOON
	setvar VAR_0x8005, LOCALID_INTERSTELLAR_GARY_PORTAL
	special Interstellar_PullIntoRift
	waitstate
	removeobject LOCALID_INTERSTELLAR_GARY_MT_MOON
	delay 40
	@ ...and it closes for good. The scar stays.
	playse SE_M_TELEPORT
	removeobject LOCALID_INTERSTELLAR_GARY_PORTAL
	setflag FLAG_INTERSTELLAR_GARY_PORTAL_HIDDEN
	clearflag FLAG_INTERSTELLAR_GARY_SCAR_HIDDEN
	addobject LOCALID_INTERSTELLAR_GARY_SCAR
	setflag FLAG_INTERSTELLAR_GARY_MT_MOON_DONE
	setvar VAR_INTERSTELLAR_MT_MOON_GARY_SCENE, 1
	setvar VAR_MAP_SCENE_MT_MOON_B2F, 1
	delay 50
	applymovement LOCALID_CAMERA, MtMoon_B2F_Movement_CameraBack
	waitmovement 0
	special RemoveCameraObject
	msgbox MtMoon_B2F_Text_GaryGone, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

MtMoon_B2F_EventScript_GaryRiftDone::
	setflag FLAG_INTERSTELLAR_GARY_PORTAL_HIDDEN
	clearflag FLAG_INTERSTELLAR_GARY_SCAR_HIDDEN
	setvar VAR_INTERSTELLAR_MT_MOON_GARY_SCENE, 1
	releaseall
	end

MtMoon_B2F_Movement_CameraUp:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

MtMoon_B2F_Movement_CameraBack:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtMoon_B2F_Movement_BlownBackThree:
	lock_facing_direction
	disable_anim
	slide_down
	walk_fast_down
	walk_down
	restore_anim
	unlock_facing_direction
	step_end

MtMoon_B2F_Movement_BlownBackTwo:
	lock_facing_direction
	disable_anim
	walk_fast_down
	walk_down
	restore_anim
	unlock_facing_direction
	step_end

MtMoon_B2F_Movement_BlownBackOne:
	lock_facing_direction
	disable_anim
	walk_down
	restore_anim
	unlock_facing_direction
	step_end

MtMoon_B2F_Movement_GaryThrownOut:
	jump_2_down
	step_end

MtMoon_B2F_Movement_GaryLooksAbout:
	delay_16
	face_left
	delay_16
	delay_8
	face_right
	delay_16
	delay_8
	face_up
	delay_16
	delay_16
	face_down
	delay_8
	step_end

MtMoon_B2F_Movement_GarySetsOff:
	walk_down
	delay_16
	step_end

MtMoon_B2F_Movement_GarySlidesBack:
	lock_facing_direction
	disable_anim
	walk_slow_up
	restore_anim
	unlock_facing_direction
	step_end

@ Running for the stairs as hard as he can, and losing ground.
MtMoon_B2F_Movement_GaryRunsOnTheSpot:
	walk_in_place_faster_down
	walk_in_place_faster_down
	walk_in_place_faster_down
	walk_in_place_faster_down
	walk_in_place_faster_down
	walk_in_place_faster_down
	lock_facing_direction
	walk_slow_up
	unlock_facing_direction
	step_end

MtMoon_B2F_Movement_GaryGrabsAtRock:
	walk_in_place_faster_left
	walk_in_place_faster_left
	walk_in_place_faster_right
	walk_in_place_faster_right
	walk_in_place_faster_left
	walk_in_place_faster_right
	face_down
	delay_16
	step_end

MtMoon_B2F_Text_GaryFallFromRift:
	.string "GARY: Ow. Okay. One second I'm\n"
	.string "outside GRAMPS's LAB, and the next\l"
	.string "I'm spat out in a cave.$"

MtMoon_B2F_Text_GarySeesPlayer:
	.string "…Do I know you?\p"
	.string "You've got the face of somebody I\n"
	.string "always beat. Hold still.\p"
	.string "I'm GARY OAK, and I need ONE thing\n"
	.string "to make sense today!$"

MtMoon_B2F_Text_GaryDefeat:
	.string "GARY: Nothing makes sense today!$"

MtMoon_B2F_Text_GaryAfterBattle:
	.string "GARY: Fine. You're not anyone I\n"
	.string "remember. I'd remember losing.\p"
	.string "This isn't my KANTO, either. The\n"
	.string "moon's in the wrong place.\p"
	.string "I'm going to find GRAMPS. If he\n"
	.string "knows why the sky broke, he knows\l"
	.string "how to send me home.$"

MtMoon_B2F_Text_GaryFeelsPull:
	.string "GARY: …Something's got hold of my\n"
	.string "jacket. Tell me that's you.$"

MtMoon_B2F_Text_GaryTalksBig:
	.string "GARY: Ha! It wants ME? Of course it\n"
	.string "wants me. Everybody does.\p"
	.string "I'll leave when I say so!$"

MtMoon_B2F_Text_GaryLastWords:
	.string "GARY: There's nothing to hold on to--\p"
	.string "Hey. HEY! You with the face!\p"
	.string "Tell GRAMPS I was HERE!$"

MtMoon_B2F_Text_GaryGone:
	.string "The cave is quiet again.\p"
	.string "Two long scratches run across the\n"
	.string "stone, from here to the scar.$"

MtMoon_B2F_EventScript_Miguel::
	lock
	faceplayer
	goto_if_set FLAG_GOT_FOSSIL_FROM_MT_MOON, MtMoon_B2F_EventScript_MiguelFossilPicked
	goto_if_defeated TRAINER_SUPER_NERD_MIGUEL, MtMoon_B2F_EventScript_MiguelGoPickFossil
	call MtMoon_B2F_EventScript_BattleMiguel
	release
	end

MtMoon_B2F_EventScript_BattleMiguel::
	textcolor NPC_TEXT_COLOR_MALE
	message MtMoon_B2F_Text_MiguelIntro
	waitmessage
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setvar VAR_LAST_TALKED, LOCALID_INTERSTELLAR_GARY_MT_MOON
	trainerbattle_no_intro TRAINER_SUPER_NERD_MIGUEL, MtMoon_B2F_Text_MiguelDefeat
	setvar VAR_MAP_SCENE_MT_MOON_B2F, 1
	msgbox MtMoon_B2F_Text_WellEachTakeAFossil
	return

MtMoon_B2F_EventScript_MiguelFossilPicked::
	msgbox MtMoon_B2F_Text_LabOnCinnabarRegeneratesFossils
	release
	end

MtMoon_B2F_EventScript_MiguelGoPickFossil::
	msgbox MtMoon_B2F_Text_WellEachTakeAFossil
	release
	end

MtMoon_B2F_EventScript_DomeFossil::
	lock
	faceplayer
	msgbox MtMoon_B2F_Text_YouWantDomeFossil, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtMoon_B2F_EventScript_DontTakeFossil
	removeobject LOCALID_INTERSTELLAR_MT_MOON_RIFT
	giveitem_msg MtMoon_B2F_Text_ObtainedDomeFossil, ITEM_DOME_FOSSIL, 1, MUS_RG_OBTAIN_KEY_ITEM
	closemessage
	delay 10
	applymovement LOCALID_INTERSTELLAR_GARY_MT_MOON, MtMoon_B2F_Movement_MiguelToHelixFossil
	waitmovement 0
	copyobjectxytoperm LOCALID_INTERSTELLAR_GARY_MT_MOON
	textcolor NPC_TEXT_COLOR_MALE
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message MtMoon_B2F_Text_ThenThisFossilIsMine
	waitmessage
	waitfanfare
	removeobject LOCALID_INTERSTELLAR_MT_MOON_BLIGHT
	setflag FLAG_GOT_DOME_FOSSIL
	setflag FLAG_GOT_FOSSIL_FROM_MT_MOON
	release
	end

MtMoon_B2F_Movement_MiguelToHelixFossil::
	walk_right
	walk_up
	walk_up
	walk_up
	step_end

MtMoon_B2F_EventScript_HelixFossil::
	lock
	faceplayer
	msgbox MtMoon_B2F_Text_YouWantHelixFossil, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtMoon_B2F_EventScript_DontTakeFossil
	removeobject LOCALID_INTERSTELLAR_MT_MOON_BLIGHT
	giveitem_msg MtMoon_B2F_Text_ObtainedHelixFossil, ITEM_HELIX_FOSSIL, 1, MUS_RG_OBTAIN_KEY_ITEM
	closemessage
	delay 10
	applymovement LOCALID_INTERSTELLAR_GARY_MT_MOON, MtMoon_B2F_Movement_MiguelToDomeFossil
	waitmovement 0
	copyobjectxytoperm LOCALID_INTERSTELLAR_GARY_MT_MOON
	textcolor NPC_TEXT_COLOR_MALE
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message MtMoon_B2F_Text_ThenThisFossilIsMine
	waitmessage
	waitfanfare
	removeobject LOCALID_INTERSTELLAR_MT_MOON_RIFT
	setflag FLAG_GOT_HELIX_FOSSIL
	setflag FLAG_GOT_FOSSIL_FROM_MT_MOON
	release
	end

MtMoon_B2F_EventScript_DontTakeFossil::
	release
	end

MtMoon_B2F_Movement_MiguelToDomeFossil::
	walk_up
	walk_up
	walk_up
	step_end

MtMoon_B2F_EventScript_Grunt1::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT, MtMoon_B2F_Text_Grunt1Intro, MtMoon_B2F_Text_Grunt1Defeat
	msgbox MtMoon_B2F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_2, MtMoon_B2F_Text_Grunt2Intro, MtMoon_B2F_Text_Grunt2Defeat
	msgbox MtMoon_B2F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_EventScript_Grunt3::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_3, MtMoon_B2F_Text_Grunt3Intro, MtMoon_B2F_Text_Grunt3Defeat
	msgbox MtMoon_B2F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_EventScript_Grunt4::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_4, MtMoon_B2F_Text_Grunt4Intro, MtMoon_B2F_Text_Grunt4Defeat
	msgbox MtMoon_B2F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_Text_MiguelIntro::
	.string "Hey, stop!\p"
	.string "I found these fossils!\n"
	.string "They're both mine!$"

MtMoon_B2F_Text_MiguelDefeat::
	.string "Okay!\n"
	.string "I'll share!$"

MtMoon_B2F_Text_WellEachTakeAFossil::
	.string "We'll each take a fossil!\n"
	.string "No being greedy!$"

MtMoon_B2F_Text_ThenThisFossilIsMine::
	.string "All right.\n"
	.string "Then this fossil is mine!$"

MtMoon_B2F_Text_LabOnCinnabarRegeneratesFossils::
	.string "Far away, on CINNABAR ISLAND,\n"
	.string "there's a POKéMON LAB.\p"
	.string "They do research on regenerating\n"
	.string "fossils.$"

MtMoon_B2F_Text_Grunt1Intro::
	.string "TEAM ROCKET came here for fossils!\n"
	.string "We dug out a fine one!\p"
	.string "Then it opened its eyes and swam\n"
	.string "off through the floor!$"

MtMoon_B2F_Text_Grunt1Defeat::
	.string "Don't you swim off, too!$"

MtMoon_B2F_Text_Grunt1PostBattle::
	.string "Go up those steps if you like. The\n"
	.string "air's been pulling that way all day.\p"
	.string "I lost my cap to it. Then my lunch.$"

MtMoon_B2F_Text_Grunt2Intro::
	.string "We are TEAM ROCKET! We strike fear\n"
	.string "into… is that floor TWINKLING?$"

MtMoon_B2F_Text_Grunt2Defeat::
	.string "I blew it! I looked down!$"

MtMoon_B2F_Text_Grunt2PostBattle::
	.string "It holds your weight. I tried it\n"
	.string "with a pebble, then with a new guy.\p"
	.string "He's fine. He says it's like\n"
	.string "standing on a held breath.$"

MtMoon_B2F_Text_Grunt3Intro::
	.string "We're pulling a big job here!\n"
	.string "Only, I've met two of me so far,\l"
	.string "and we can't agree on the plan!$"

MtMoon_B2F_Text_Grunt3Defeat::
	.string "The other me would've won…$"

MtMoon_B2F_Text_Grunt3PostBattle::
	.string "He's from next year. He won't tell\n"
	.string "me how it goes. He just gave me a\l"
	.string "hug.$"

MtMoon_B2F_Text_Grunt4Intro::
	.string "Grown-ups at work! Go home, kid!\n"
	.string "…Do you still have one? A home?$"

MtMoon_B2F_Text_Grunt4Defeat::
	.string "I'm steamed! Mostly at myself.$"

MtMoon_B2F_Text_Grunt4PostBattle::
	.string "POKéMON lived here long before\n"
	.string "people came. Now they're all here\l"
	.string "at once, long before and long after.$"

MtMoon_B2F_Text_YouWantDomeFossil::
	.string "Do you want the DOME FOSSIL?$"

MtMoon_B2F_Text_YouWantHelixFossil::
	.string "Do you want the HELIX FOSSIL?$"

MtMoon_B2F_Text_ObtainedHelixFossil::
	.string "Obtained the HELIX FOSSIL!$"

MtMoon_B2F_Text_ObtainedDomeFossil::
	.string "Obtained the DOME FOSSIL!$"

MtMoon_B2F_EventScript_RiftGalactic1::
	trainerbattle_single TRAINER_INTERSTELLAR_GALACTIC_MTMOON_3, MtMoon_B2F_Text_RiftGalactic1Intro, MtMoon_B2F_Text_RiftGalactic1Defeat
	msgbox MtMoon_B2F_Text_RiftGalactic1PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_EventScript_RiftGalactic2::
	trainerbattle_single TRAINER_INTERSTELLAR_GALACTIC_MTMOON_4, MtMoon_B2F_Text_RiftGalactic2Intro, MtMoon_B2F_Text_RiftGalactic2Defeat
	msgbox MtMoon_B2F_Text_RiftGalactic2PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_Text_RiftGalactic1Intro::
	.string "My BRONZOR's compass spins in\n"
	.string "circles here. North is a when, not\l"
	.string "a where. Battle!$"

MtMoon_B2F_Text_RiftGalactic1Defeat::
	.string "Even BRONZOR is lost.\n"
	.string "That never happens.$"

MtMoon_B2F_Text_RiftGalactic1PostBattle::
	.string "Our boss says he'll tear the world\n"
	.string "open and build a better one.\p"
	.string "I've seen it torn open now.\n"
	.string "Nobody's building anything.$"

MtMoon_B2F_Text_RiftGalactic2Intro::
	.string "Stars on the floor, rock on the\n"
	.string "ceiling. Our uniforms finally match\l"
	.string "the wallpaper. En garde!$"

MtMoon_B2F_Text_RiftGalactic2Defeat::
	.string "Fine! It's not even our sky.$"

MtMoon_B2F_Text_RiftGalactic2PostBattle::
	.string "I know every star over SINNOH.\n"
	.string "I don't know a single one of these.\p"
	.string "Whose night is that?$"

@ --- Interstellar: two people who dug, or flew, a little too far ---

MtMoon_B2F_EventScript_Selwyn::
	trainerbattle_single TRAINER_INTERSTELLAR_MOON_A, MtMoon_B2F_Text_SelwynIntro, MtMoon_B2F_Text_SelwynDefeat
	msgbox MtMoon_B2F_Text_SelwynPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_EventScript_Dugan::
	trainerbattle_single TRAINER_INTERSTELLAR_MOON_B, MtMoon_B2F_Text_DuganIntro, MtMoon_B2F_Text_DuganDefeat
	msgbox MtMoon_B2F_Text_DuganPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_Text_SelwynIntro:
	.string "SPACE CENTER, this is SELWYN!\n"
	.string "I'm on the surface! I'm standing on\l"
	.string "the MOON!\p"
	.string "There's a native. It has a backpack.\n"
	.string "I will now make contact!$"

MtMoon_B2F_Text_SelwynDefeat:
	.string "The natives train POKéMON!\n"
	.string "Write that down!$"

MtMoon_B2F_Text_SelwynPostBattle:
	.string "A cave. In KANTO. Under a mountain\n"
	.string "that is only CALLED the MOON.\p"
	.string "…I crossed the sky and I'm standing\n"
	.string "on stars. I'm counting it.$"

MtMoon_B2F_Text_DuganIntro:
	.string "I dug straight down for six days.\n"
	.string "On the seventh, my pick hit SKY!\l"
	.string "Stay back, it's my hole!$"

MtMoon_B2F_Text_DuganDefeat:
	.string "Should've stopped at day five!$"

MtMoon_B2F_Text_DuganPostBattle:
	.string "I dropped an old fossil in, to hear\n"
	.string "how deep it goes.\p"
	.string "It never hit the bottom. Something\n"
	.string "swam past instead, and waved.$"

MtMoon_B2F_EventScript_Lunatone::
	lock
	faceplayer
	playmoncry SPECIES_LUNATONE, CRY_MODE_NORMAL
	msgbox MtMoon_B2F_Text_SunAndMoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MtMoon_B2F_EventScript_Solrock::
	lock
	faceplayer
	playmoncry SPECIES_SOLROCK, CRY_MODE_NORMAL
	msgbox MtMoon_B2F_Text_SunAndMoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MtMoon_B2F_Text_SunAndMoon:
	.string "SOLROCK and LUNATONE circle a piece\n"
	.string "of night sky, day after night after\l"
	.string "day.\p"
	.string "They have found something small\n"
	.string "enough to be a sun and a moon for.$"
