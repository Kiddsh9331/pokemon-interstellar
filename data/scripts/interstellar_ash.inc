@ ---------------------------------------------------------------------------
@ Interstellar: ASH, the second rival. He is the boy at the end of Generation 2,
@ RED on top of MT. SILVER, in his own old pictures: from an older, smaller,
@ four-color world the Fracture peeled off. There he was the first one up on the
@ first day, took a normal starter, and left the last POKéMON on OAK's table for
@ whoever came late. Nobody did.
@ He hardly speaks. Silences, looks, a short plain sentence; the text around him
@ says what he does. No page of his own runs longer than two lines.
@
@ ROUTE 110 (state 9-11): he falls out of a rift in front of the player.
@ NEW MAUVILLE: see that map. ROUTE 112 (state 12): he goes home, with company.
@
@ VAR_INTERSTELLAR_ASH_SCENE   0 not met   1 met on ROUTE 110, battle not won
@
@ The tear is one object with a variable picture (VAR_OBJ_GFX_ID_A): a thread,
@ a crack, a hole. It grows and shrinks by being taken off and put back.
@ ---------------------------------------------------------------------------

.macro ash_tear rift:req, hideflag:req, gfx:req, wait:req
	removeobject \rift
	setvar VAR_OBJ_GFX_ID_A, \gfx
	clearflag \hideflag
	addobject \rift
	delay \wait
.endm

.macro ash_tear_opens rift:req, hideflag:req
	playse SE_M_CHARGE
	ash_tear \rift, \hideflag, OBJ_EVENT_GFX_INTERSTELLAR_RIFT_VEIL, 28
	playse SE_THUNDER2
	ash_tear \rift, \hideflag, OBJ_EVENT_GFX_INTERSTELLAR_RIFT_SCAR_MED, 28
	playse SE_THUNDER
	ash_tear \rift, \hideflag, OBJ_EVENT_GFX_INTERSTELLAR_RIFT_SCAR, 2
	call Interstellar_Ash_EventScript_Shake
.endm

.macro ash_tear_closes rift:req, hideflag:req
	playse SE_M_TELEPORT
	ash_tear \rift, \hideflag, OBJ_EVENT_GFX_INTERSTELLAR_RIFT_SCAR_MED, 14
	ash_tear \rift, \hideflag, OBJ_EVENT_GFX_INTERSTELLAR_RIFT_VEIL, 14
	removeobject \rift
.endm

Interstellar_Ash_EventScript_Shake::
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

Interstellar_Ash_EventScript_Heal::
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	return

@ ---------------------------------------------------------------------------
@ ROUTE 110. Runs on every way into the map. VAR_TEMP_1..4 switch the scene
@ triggers on, so a finished scene has no live trigger left.
@ ---------------------------------------------------------------------------
Interstellar_Route110_EventScript_SyncScenes::
	setflag FLAG_INTERSTELLAR_HIDE_ASH_ROUTE110
	setflag FLAG_TEMP_14	@ the tear
	setflag FLAG_TEMP_15	@ ANORITH
	setflag FLAG_TEMP_16	@ MAGNEMITE
	setflag FLAG_TEMP_17	@ the worker and his VOLTORB
	goto_if_lt VAR_INTERSTELLAR_STATE, 9, Interstellar_Route110_EventScript_SyncEnd
	call_if_unset FLAG_INTERSTELLAR_R110_SHORE_DONE, Interstellar_Route110_EventScript_ReadyShore
	@ The rest is about the grid failing, and that is over at badge three.
	goto_if_gt VAR_INTERSTELLAR_STATE, 11, Interstellar_Route110_EventScript_SyncEnd
	@ These two happen while the city is still lit, so not after the blackout.
	goto_if_set FLAG_INTERSTELLAR_MAUVILLE_BLACKOUT_SEEN, Interstellar_Route110_EventScript_SyncAsh
	call_if_unset FLAG_INTERSTELLAR_R110_CABLE_DONE, Interstellar_Route110_EventScript_ReadyCable
	call_if_unset FLAG_INTERSTELLAR_R110_VOLTORB_DONE, Interstellar_Route110_EventScript_ReadyVoltorb
Interstellar_Route110_EventScript_SyncAsh::
	goto_if_set FLAG_INTERSTELLAR_ASH_NM_DONE, Interstellar_Route110_EventScript_SyncEnd
	@ An older save can meet him in NEW MAUVILLE first. He is not up here, then.
	goto_if_set FLAG_INTERSTELLAR_NM_ASH_MET, Interstellar_Route110_EventScript_SyncEnd
	goto_if_set FLAG_INTERSTELLAR_ASH_ROUTE110_DONE, Interstellar_Route110_EventScript_SyncEnd
	setvar VAR_TEMP_1, 1
Interstellar_Route110_EventScript_SyncEnd::
	return

Interstellar_Route110_EventScript_ReadyShore::
	setvar VAR_TEMP_2, 1
	return

Interstellar_Route110_EventScript_ReadyCable::
	clearflag FLAG_TEMP_16
	setvar VAR_TEMP_3, 1
	return

Interstellar_Route110_EventScript_ReadyVoltorb::
	setvar VAR_TEMP_4, 1
	return

@ Two lines of triggers: y 85, the four tiles of road every walker from
@ SLATEPORT crosses, and y 5, the six tiles before MAUVILLE, for anyone who
@ came round by the CYCLING ROAD or was already past. Everything is placed
@ from where the player stands, so one scene serves both.
Interstellar_Route110_EventScript_AshTrigger::
	lockall
	setvar VAR_TEMP_1, 0
	@ A follower walking behind a player who came south stands where ASH lands.
	hidefollower
	getplayerxy VAR_0x8009, VAR_0x800A
	@ The tear opens in the player's column, and beside the southern road that
	@ is under the trees: one step to the middle first.
	call_if_eq VAR_0x800A, 85, Interstellar_Route110_EventScript_PlayerToMiddle
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto_if_eq VAR_INTERSTELLAR_ASH_SCENE, 1, Interstellar_Route110_EventScript_AshAgain
	@ The camera looks up the road, or the text box would sit on the tear.
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Interstellar_Ash_Movement_CameraUp
	waitmovement 0
	copyvar VAR_0x800B, VAR_0x800A
	subvar VAR_0x800B, 4
	setobjectxyperm LOCALID_INTERSTELLAR_R110_TEAR, VAR_0x8009, VAR_0x800B
	setobjectxyperm LOCALID_INTERSTELLAR_R110_ASH, VAR_0x8009, VAR_0x800B
	ash_tear_opens LOCALID_INTERSTELLAR_R110_TEAR, FLAG_TEMP_14
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playse SE_FALL
	delay 20
	clearflag FLAG_INTERSTELLAR_HIDE_ASH_ROUTE110
	addobject LOCALID_INTERSTELLAR_R110_ASH
	applymovement LOCALID_INTERSTELLAR_R110_ASH, Interstellar_Route110_Movement_AshTumbles
	waitmovement 0
	playse SE_WALL_HIT
	applymovement LOCALID_INTERSTELLAR_R110_ASH, Interstellar_Ash_Movement_LieFlat
	waitmovement 0
	delay 50
	msgbox Interstellar_Route110_Text_AshDown, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_LEDGE
	applymovement LOCALID_INTERSTELLAR_R110_ASH, Interstellar_Route110_Movement_AshGetsUp
	waitmovement 0
	ash_tear_closes LOCALID_INTERSTELLAR_R110_TEAR, FLAG_TEMP_14
	delay 10
	msgbox Interstellar_Route110_Text_AshTuesday, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R110_ASH, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 16
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_R110_ASH, Common_Movement_ExclamationMark
	waitmovement 0
	@ He stays a tile off: any closer and the player's cap would hide him.
	applymovement LOCALID_CAMERA, Interstellar_Ash_Movement_CameraDown
	waitmovement 0
	special RemoveCameraObject
	playbgm MUS_RG_ENCOUNTER_RIVAL, FALSE
	checkplayergender
	call_if_eq VAR_RESULT, MALE, Interstellar_Route110_EventScript_AshNiceCap
	call_if_eq VAR_RESULT, FEMALE, Interstellar_Route110_EventScript_AshNiceHat
	msgbox Interstellar_Route110_Text_AshFromPallet, MSGBOX_DEFAULT
	msgbox Interstellar_Route110_Text_AshUpEarly, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Interstellar_Route110_EventScript_AshEarlyToo
	call_if_eq VAR_RESULT, NO, Interstellar_Route110_EventScript_AshOverslept
	msgbox Interstellar_Route110_Text_AshOneQuickOne, MSGBOX_DEFAULT
	closemessage
	goto Interstellar_Route110_EventScript_AshBattle

@ Lost to him the first time: he is not lying in the road again, he comes back
@ down it to look for the player.
Interstellar_Route110_EventScript_AshAgain::
	copyvar VAR_0x800B, VAR_0x800A
	subvar VAR_0x800B, 5
	setobjectxyperm LOCALID_INTERSTELLAR_R110_ASH, VAR_0x8009, VAR_0x800B
	clearflag FLAG_INTERSTELLAR_HIDE_ASH_ROUTE110
	addobject LOCALID_INTERSTELLAR_R110_ASH
	playbgm MUS_RG_ENCOUNTER_RIVAL, FALSE
	applymovement LOCALID_INTERSTELLAR_R110_ASH, Interstellar_Route110_Movement_AshRunsUp
	waitmovement 0
	msgbox Interstellar_Route110_Text_AshAgain, MSGBOX_DEFAULT
	closemessage
Interstellar_Route110_EventScript_AshBattle::
	setvar VAR_INTERSTELLAR_ASH_SCENE, 1
	trainerbattle_no_intro TRAINER_INTERSTELLAR_ASH_ROUTE110, Interstellar_Route110_Text_AshDefeat
	setflag FLAG_INTERSTELLAR_ASH_ROUTE110_DONE
	msgbox Interstellar_Route110_Text_AshLost, MSGBOX_DEFAULT
	msgbox Interstellar_Route110_Text_AshLastOne, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R110_ASH, Interstellar_Ash_Movement_LooksAway
	waitmovement 0
	msgbox Interstellar_Route110_Text_AshNobodyCame, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R110_ASH, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Interstellar_Route110_Text_AshHoldStill, MSGBOX_DEFAULT
	closemessage
	call Interstellar_Ash_EventScript_Heal
	applymovement LOCALID_INTERSTELLAR_R110_ASH, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 24
	msgbox Interstellar_Route110_Text_AshLights, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_RG_RIVAL_EXIT, FALSE
	call_if_eq VAR_0x8009, 7, Interstellar_Route110_EventScript_AshSidestep
	call_if_eq VAR_0x8009, 11, Interstellar_Route110_EventScript_AshSidestep
	applymovement LOCALID_INTERSTELLAR_R110_ASH, Interstellar_Route110_Movement_AshRunsOff
	waitmovement 0
	removeobject LOCALID_INTERSTELLAR_R110_ASH
	fadedefaultbgm
	releaseall
	end

Interstellar_Route110_EventScript_PlayerToMiddle::
	call_if_eq VAR_0x8009, 7, Interstellar_Route110_EventScript_PlayerStepsRight
	call_if_eq VAR_0x8009, 10, Interstellar_Route110_EventScript_PlayerStepsLeft
	getplayerxy VAR_0x8009, VAR_0x800A
	return

Interstellar_Route110_EventScript_PlayerStepsRight::
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	return

Interstellar_Route110_EventScript_PlayerStepsLeft::
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	return

@ On the left edge of either road the way north has a sign or a tree in it.
Interstellar_Route110_EventScript_AshSidestep::
	applymovement LOCALID_INTERSTELLAR_R110_ASH, Interstellar_Route110_Movement_AshSidestep
	waitmovement 0
	return

Interstellar_Route110_EventScript_AshNiceCap::
	msgbox Interstellar_Route110_Text_AshNiceCap, MSGBOX_DEFAULT
	return

Interstellar_Route110_EventScript_AshNiceHat::
	msgbox Interstellar_Route110_Text_AshNiceHat, MSGBOX_DEFAULT
	return

Interstellar_Route110_EventScript_AshEarlyToo::
	msgbox Interstellar_Route110_Text_AshEarlyToo, MSGBOX_DEFAULT
	return

Interstellar_Route110_EventScript_AshOverslept::
	msgbox Interstellar_Route110_Text_AshOverslept, MSGBOX_DEFAULT
	return

Interstellar_Ash_Movement_CameraUp:
	walk_up
	walk_up
	step_end

Interstellar_Ash_Movement_CameraDown:
	walk_down
	walk_down
	step_end

@ The same movement a nurse bows with: in ASH's own picture set that slot
@ holds him flat on his face.
Interstellar_Ash_Movement_LieFlat:
	nurse_joy_bow
	step_end

Interstellar_Ash_Movement_LooksAway:
	face_left
	delay_16
	delay_16
	step_end

@ Out of the tear backwards, one hop, then over and over along the road.
Interstellar_Route110_Movement_AshTumbles:
	face_up
	lock_facing_direction
	jump_down
	unlock_facing_direction
	face_left
	delay_2
	face_down
	delay_2
	face_right
	lock_facing_direction
	slide_down
	unlock_facing_direction
	face_up
	delay_2
	face_left
	delay_2
	step_end

Interstellar_Route110_Movement_AshGetsUp:
	jump_in_place_down
	delay_16
	face_left
	delay_16
	delay_16
	face_right
	delay_16
	delay_16
	face_up
	delay_16
	step_end

Interstellar_Route110_Movement_AshRunsUp:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Interstellar_Route110_Movement_AshSidestep:
	walk_fast_right
	step_end

Interstellar_Route110_Movement_AshRunsOff:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Interstellar_Route110_Text_AshDown:
	.string "???: …\p"
	.string "…Down is still down.$"

Interstellar_Route110_Text_AshTuesday:
	.string "He is small, and gray all over, like\n"
	.string "a picture from an old book.\p"
	.string "He looks at the sea. He looks at\n"
	.string "the grass.\p"
	.string "???: …So many colors.\p"
	.string "He looks down at himself.\n"
	.string "Black. White. Some gray.$"

Interstellar_Route110_Text_AshNiceCap:
	.string "He sees your cap. He reaches up and\n"
	.string "feels for his own.\p"
	.string "It's the same cap. Yours is red.\p"
	.string "???: …Huh.$"

Interstellar_Route110_Text_AshNiceHat:
	.string "He sees your hat.\p"
	.string "???: …OAK has that one. On a hook\n"
	.string "by the door.\p"
	.string "Nobody came back for it.$"

Interstellar_Route110_Text_AshFromPallet:
	.string "???: …ASH. From PALLET.\p"
	.string "You must have looked glad. He\n"
	.string "shakes his head.\p"
	.string "ASH: Not yours. I fell past yours.\n"
	.string "The fence is on the wrong side.$"

Interstellar_Route110_Text_AshUpEarly:
	.string "ASH: First day. OAK's lab.\n"
	.string "I was there before the sun.\p"
	.string "He looks at you for a while. It\n"
	.string "turns out to be a question.\p"
	.string "Were you up early,\n"
	.string "on your first day?$"

Interstellar_Route110_Text_AshEarlyToo:
	.string "He nods.\p"
	.string "ASH: …It's quiet. That early.$"

Interstellar_Route110_Text_AshOverslept:
	.string "ASH: …Late?\p"
	.string "He thinks about that for some time.\p"
	.string "ASH: And it was all right?$"

Interstellar_Route110_Text_AshOneQuickOne:
	.string "ASH: …I never know where I am.\n"
	.string "Not till I've had a battle.\p"
	.string "He pulls his cap down. That is all\n"
	.string "the asking he does.$"

Interstellar_Route110_Text_AshAgain:
	.string "ASH: …You came back.\p"
	.string "People don't, mostly.\p"
	.string "He pulls his cap down.$"

Interstellar_Route110_Text_AshDefeat:
	.string "…Oh.$"

Interstellar_Route110_Text_AshLost:
	.string "ASH: …I lost.\p"
	.string "He says it again, without a sound,\n"
	.string "to see how it feels.\p"
	.string "ASH: I won every league.\n"
	.string "It was quiet.$"

Interstellar_Route110_Text_AshLastOne:
	.string "He looks down at his hands.\p"
	.string "ASH: There were more on OAK's\n"
	.string "table. I took a nice one.\p"
	.string "The angry one had shocked OAK.\n"
	.string "Twice.\p"
	.string "I left it for whoever came late.$"

Interstellar_Route110_Text_AshNobodyCame:
	.string "ASH: …Nobody came.$"

Interstellar_Route110_Text_AshHoldStill:
	.string "He holds out his POTIONS. He has\n"
	.string "two of everything.$"

Interstellar_Route110_Text_AshLights:
	.string "Far up the road, lights blink on\n"
	.string "and off. He watches them.\p"
	.string "ASH: …Somebody's calling.\p"
	.string "First one there--\p"
	.string "He breaks off. He looks almost\n"
	.string "sorry. Then he runs anyway.$"

@ ---------------------------------------------------------------------------
@ ROUTE 110: the gap in the sea wall. HOENN's oldest neighbours come ashore.
@ ---------------------------------------------------------------------------
Interstellar_Route110_EventScript_ShoreTrigger::
	lockall
	setvar VAR_TEMP_2, 0
	setflag FLAG_INTERSTELLAR_R110_SHORE_DONE
	playse SE_M_WHIRLPOOL
	applymovement LOCALID_PLAYER, Interstellar_Route110_Movement_LookToShore
	waitmovement 0
	clearflag FLAG_TEMP_15
	addobject LOCALID_INTERSTELLAR_R110_ANORITH_1
	playse SE_PUDDLE
	applymovement LOCALID_INTERSTELLAR_R110_ANORITH_1, Interstellar_Route110_Movement_AnorithFirst
	delay 40
	addobject LOCALID_INTERSTELLAR_R110_ANORITH_2
	playse SE_PUDDLE
	applymovement LOCALID_INTERSTELLAR_R110_ANORITH_2, Interstellar_Route110_Movement_AnorithSecond
	delay 40
	addobject LOCALID_INTERSTELLAR_R110_ANORITH_3
	playse SE_PUDDLE
	applymovement LOCALID_INTERSTELLAR_R110_ANORITH_3, Interstellar_Route110_Movement_AnorithThird
	waitmovement LOCALID_INTERSTELLAR_R110_ANORITH_1
	waitmovement LOCALID_INTERSTELLAR_R110_ANORITH_2
	waitmovement LOCALID_INTERSTELLAR_R110_ANORITH_3
	applymovement LOCALID_INTERSTELLAR_R110_ANORITH_1, Common_Movement_ExclamationMark
	waitmovement 0
	playmoncry SPECIES_ANORITH, CRY_MODE_NORMAL
	waitmoncry
	msgbox Interstellar_Route110_Text_AnorithLook, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R110_ANORITH_1, Interstellar_Route110_Movement_AnorithLeave1
	delay 8
	applymovement LOCALID_INTERSTELLAR_R110_ANORITH_2, Interstellar_Route110_Movement_AnorithLeave2
	delay 8
	applymovement LOCALID_INTERSTELLAR_R110_ANORITH_3, Interstellar_Route110_Movement_AnorithLeave3
	waitmovement LOCALID_INTERSTELLAR_R110_ANORITH_1
	waitmovement LOCALID_INTERSTELLAR_R110_ANORITH_2
	waitmovement LOCALID_INTERSTELLAR_R110_ANORITH_3
	removeobject LOCALID_INTERSTELLAR_R110_ANORITH_1
	removeobject LOCALID_INTERSTELLAR_R110_ANORITH_2
	removeobject LOCALID_INTERSTELLAR_R110_ANORITH_3
	msgbox Interstellar_Route110_Text_AnorithGone, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Interstellar_Route110_Movement_LookToShore:
	face_right
	emote_question_mark
	delay_16
	step_end

@ (26,66) in the water -> (26,70) on the road, and a look at the player.
Interstellar_Route110_Movement_AnorithFirst:
	walk_down
	walk_down
	walk_down
	walk_down
	face_left
	step_end

Interstellar_Route110_Movement_AnorithSecond:
	walk_down
	walk_down
	walk_down
	face_left
	step_end

Interstellar_Route110_Movement_AnorithThird:
	walk_down
	walk_down
	face_left
	step_end

Interstellar_Route110_Movement_AnorithLeave1:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Interstellar_Route110_Movement_AnorithLeave2:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Interstellar_Route110_Movement_AnorithLeave3:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Interstellar_Route110_Text_AnorithLook:
	.string "Three ANORITH, dripping wet.\p"
	.string "The sea has not had one in a very\n"
	.string "long time. They look at you as if\l"
	.string "YOU were the odd one.$"

Interstellar_Route110_Text_AnorithGone:
	.string "They march off into the grass,\n"
	.string "single file.\p"
	.string "Nobody has told them the shore\n"
	.string "moved.$"

@ ---------------------------------------------------------------------------
@ ROUTE 110: the cable under the CYCLING ROAD, on its way to MAUVILLE.
@ ---------------------------------------------------------------------------
Interstellar_Route110_EventScript_CableTrigger::
	lockall
	setvar VAR_TEMP_3, 0
	setflag FLAG_INTERSTELLAR_R110_CABLE_DONE
	playse SE_M_CHARGE
	applymovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_1, Interstellar_Route110_Movement_MagnemiteHum
	applymovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_2, Interstellar_Route110_Movement_MagnemiteHum
	applymovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_3, Interstellar_Route110_Movement_MagnemiteHum
	waitmovement 0
	msgbox Interstellar_Route110_Text_CableHum, MSGBOX_DEFAULT
	closemessage
	playse SE_M_CHARGE
	delay 40
	playse SE_THUNDER2
	call Interstellar_Ash_EventScript_Shake
	playse SE_PC_OFF
	delay 40
	playmoncry SPECIES_MAGNEMITE, CRY_MODE_NORMAL
	applymovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_1, Common_Movement_ExclamationMark
	applymovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_2, Common_Movement_ExclamationMark
	applymovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_3, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	applymovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_2, Interstellar_Route110_Movement_MagnemiteLeave
	delay 10
	applymovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_1, Interstellar_Route110_Movement_MagnemiteLeave
	delay 10
	applymovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_3, Interstellar_Route110_Movement_MagnemiteLeave
	waitmovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_1
	waitmovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_2
	waitmovement LOCALID_INTERSTELLAR_R110_MAGNEMITE_3
	removeobject LOCALID_INTERSTELLAR_R110_MAGNEMITE_1
	removeobject LOCALID_INTERSTELLAR_R110_MAGNEMITE_2
	removeobject LOCALID_INTERSTELLAR_R110_MAGNEMITE_3
	msgbox Interstellar_Route110_Text_CableDead, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Interstellar_Route110_EventScript_Magnemite::
	lock
	faceplayer
	playmoncry SPECIES_MAGNEMITE, CRY_MODE_NORMAL
	msgbox Interstellar_Route110_Text_Magnemite, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Interstellar_Route110_Movement_MagnemiteHum:
	walk_in_place_fast_down
	walk_in_place_fast_down
	face_up
	step_end

Interstellar_Route110_Movement_MagnemiteLeave:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Interstellar_Route110_Text_Magnemite:
	.string "It's listening to the cable.$"

Interstellar_Route110_Text_CableHum:
	.string "A cable as thick as your arm runs\n"
	.string "under the CYCLING ROAD.\p"
	.string "It hums. The note is climbing.$"

Interstellar_Route110_Text_CableDead:
	.string "The hum is gone. Far up the road, a\n"
	.string "row of lights goes out.\p"
	.string "One by one, most of them come back.$"

@ ---------------------------------------------------------------------------
@ ROUTE 110: spare parts for WATTSON.
@ ---------------------------------------------------------------------------
Interstellar_Route110_EventScript_VoltorbTrigger::
	lockall
	setvar VAR_TEMP_4, 0
	setflag FLAG_INTERSTELLAR_R110_VOLTORB_DONE
	getplayerxy VAR_0x8009, VAR_0x800A
	@ Up the road with them, from behind the player: x 12 or x 14, whichever
	@ side is free.
	setvar VAR_0x8008, 14
	call_if_ge VAR_0x8009, 13, Interstellar_Route110_EventScript_VoltorbWest
	setobjectxyperm LOCALID_INTERSTELLAR_R110_WORKER, VAR_0x8008, 5
	setobjectxyperm LOCALID_INTERSTELLAR_R110_VOLTORB_1, VAR_0x8008, 4
	setobjectxyperm LOCALID_INTERSTELLAR_R110_VOLTORB_2, VAR_0x8008, 3
	playse SE_M_CHARGE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	clearflag FLAG_TEMP_17
	addobject LOCALID_INTERSTELLAR_R110_WORKER
	addobject LOCALID_INTERSTELLAR_R110_VOLTORB_1
	addobject LOCALID_INTERSTELLAR_R110_VOLTORB_2
	applymovement LOCALID_INTERSTELLAR_R110_WORKER, Interstellar_Route110_Movement_WorkerComes
	applymovement LOCALID_INTERSTELLAR_R110_VOLTORB_1, Interstellar_Route110_Movement_WorkerComes
	applymovement LOCALID_INTERSTELLAR_R110_VOLTORB_2, Interstellar_Route110_Movement_WorkerComes
	waitmovement 0
	msgbox Interstellar_Route110_Text_WorkerMindYourFeet, MSGBOX_DEFAULT
	closemessage
	playse SE_M_THUNDER_WAVE
	applymovement LOCALID_INTERSTELLAR_R110_VOLTORB_1, Interstellar_Route110_Movement_VoltorbSpits
	waitmovement 0
	applymovement LOCALID_INTERSTELLAR_R110_WORKER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Interstellar_Route110_Text_WorkerDontSneeze, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R110_WORKER, Interstellar_Route110_Movement_WorkerGoes
	applymovement LOCALID_INTERSTELLAR_R110_VOLTORB_1, Interstellar_Route110_Movement_WorkerGoes
	applymovement LOCALID_INTERSTELLAR_R110_VOLTORB_2, Interstellar_Route110_Movement_WorkerGoes
	waitmovement 0
	removeobject LOCALID_INTERSTELLAR_R110_WORKER
	removeobject LOCALID_INTERSTELLAR_R110_VOLTORB_1
	removeobject LOCALID_INTERSTELLAR_R110_VOLTORB_2
	releaseall
	end

Interstellar_Route110_EventScript_VoltorbWest::
	setvar VAR_0x8008, 12
	return

Interstellar_Route110_Movement_WorkerComes:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Interstellar_Route110_Movement_VoltorbSpits:
	jump_in_place_down
	jump_in_place_down
	step_end

Interstellar_Route110_Movement_WorkerGoes:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Interstellar_Route110_Text_WorkerMindYourFeet:
	.string "Coming through! Mind your feet!\p"
	.string "MAUVILLE's out of fuses, so WATTSON\n"
	.string "said, use VOLTORB.\p"
	.string "He laughed for a minute and a half.\n"
	.string "He wasn't joking.$"

Interstellar_Route110_Text_WorkerDontSneeze:
	.string "Easy! Easy, girl.\p"
	.string "There's a junction box down the road\n"
	.string "that needs her. Go on up, the city's\l"
	.string "still lit.\p"
	.string "Don't sneeze till I'm round the\n"
	.string "corner.$"

@ ---------------------------------------------------------------------------
@ ROUTE 112, state 12. ASH waits in the gap of the fence below the cable car,
@ PIKACHU next to him. Coming down from the station the pair would fill the
@ gap, so they are only there for a player who enters from below.
@ ---------------------------------------------------------------------------
Interstellar_Route112_EventScript_SyncAsh::
	setflag FLAG_INTERSTELLAR_HIDE_ASH_ROUTE112
	setflag FLAG_TEMP_14	@ the tear
	goto_if_ne VAR_INTERSTELLAR_STATE, 12, Interstellar_Route112_EventScript_SyncAshEnd
	goto_if_set FLAG_INTERSTELLAR_ASH_ROUTE112_DONE, Interstellar_Route112_EventScript_SyncAshEnd
	getplayerxy VAR_TEMP_6, VAR_TEMP_7
	goto_if_lt VAR_TEMP_7, 32, Interstellar_Route112_EventScript_SyncAshEnd
	clearflag FLAG_INTERSTELLAR_HIDE_ASH_ROUTE112
	setvar VAR_TEMP_5, 1
Interstellar_Route112_EventScript_SyncAshEnd::
	return

@ The six tiles of y 33: every way from the steps to the gap crosses them.
Interstellar_Route112_EventScript_AshTrigger::
	lockall
	setvar VAR_TEMP_5, 0
	hidefollower
	getplayerxy VAR_0x8009, VAR_0x800A
	playse SE_PIN
	applymovement LOCALID_INTERSTELLAR_R112_ASH, Interstellar_Route112_Movement_AshNotices
	waitmovement 0
	call_if_eq VAR_0x8009, 22, Interstellar_Route112_EventScript_PlayerRight4
	call_if_eq VAR_0x8009, 23, Interstellar_Route112_EventScript_PlayerRight3
	call_if_eq VAR_0x8009, 24, Interstellar_Route112_EventScript_PlayerRight2
	call_if_eq VAR_0x8009, 25, Interstellar_Route112_EventScript_PlayerRight1
	call_if_eq VAR_0x8009, 27, Interstellar_Route112_EventScript_PlayerLeft1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	@ One tile of air between them, or the player's cap would hide him; the
	@ camera makes up for it, so the whole tear is on the screen.
	call Interstellar_Route112_EventScript_CameraUp
	call_if_set FLAG_INTERSTELLAR_ASH_ROUTE110_DONE, Interstellar_Route112_EventScript_AshHello
	call_if_unset FLAG_INTERSTELLAR_ASH_ROUTE110_DONE, Interstellar_Route112_EventScript_AshNewHere
	closemessage
	applymovement LOCALID_INTERSTELLAR_R112_ASH, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_INTERSTELLAR_R112_PIKACHU, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	applymovement LOCALID_INTERSTELLAR_R112_PIKACHU, Interstellar_Route112_Movement_PikachuHop
	waitmovement 0
	waitmoncry
	msgbox Interstellar_Route112_Text_AshPikachu, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R112_ASH, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Interstellar_Route112_Text_AshNeverNo, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	ash_tear_opens LOCALID_INTERSTELLAR_R112_TEAR, FLAG_TEMP_14
	applymovement LOCALID_INTERSTELLAR_R112_ASH, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_INTERSTELLAR_R112_PIKACHU, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 30
	playse SE_WARP_IN
	fadescreenswapbuffers FADE_TO_WHITE
	ash_tear LOCALID_INTERSTELLAR_R112_TEAR, FLAG_TEMP_14, OBJ_EVENT_GFX_INTERSTELLAR_RIFT_GATE_GRAY, 2
	fadescreenswapbuffers FADE_FROM_WHITE
	delay 60
	msgbox Interstellar_Route112_Text_AshFence, MSGBOX_DEFAULT
	msgbox Interstellar_Route112_Text_AshLightOn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R112_ASH, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_RIVAL, FALSE
	msgbox Interstellar_Route112_Text_AshForTheRoad, MSGBOX_DEFAULT
	closemessage
	call Interstellar_Route112_EventScript_CameraDown
	applymovement LOCALID_INTERSTELLAR_R112_PIKACHU, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	@ Losing is allowed: a goodbye does not wait for a rematch. The party is
	@ healed either way, by the battle after a loss and by ASH below.
	trainerbattle_earlyrival TRAINER_INTERSTELLAR_ASH_ROUTE112, RIVAL_BATTLE_HEAL_AFTER, Interstellar_Route112_Text_AshDefeat, Interstellar_Route112_Text_AshVictory
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_WON, Interstellar_Route112_EventScript_AshBeaten
	call_if_ne VAR_RESULT, B_OUTCOME_WON, Interstellar_Route112_EventScript_AshWon
	msgbox Interstellar_Route112_Text_AshHoldStill, MSGBOX_DEFAULT
	closemessage
	call Interstellar_Ash_EventScript_Heal
	msgbox Interstellar_Route112_Text_AshEverythingRight, MSGBOX_DEFAULT
	closemessage
	delay 20
	playmoncry SPECIES_PIKACHU, CRY_MODE_ENCOUNTER
	applymovement LOCALID_INTERSTELLAR_R112_PIKACHU, Interstellar_Route112_Movement_PikachuDecides
	waitmovement 0
	waitmoncry
	applymovement LOCALID_INTERSTELLAR_R112_ASH, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox Interstellar_Route112_Text_AshYouComing, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_INTERSTELLAR_R112_PIKACHU, Interstellar_Route112_Movement_PikachuHop
	waitmovement 0
	delay 20
	applymovement LOCALID_INTERSTELLAR_R112_ASH, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Interstellar_Route112_Text_AshLate, MSGBOX_DEFAULT
	closemessage
	call Interstellar_Route112_EventScript_CameraUp
	delay 20
	applymovement LOCALID_INTERSTELLAR_R112_ASH, Interstellar_Route112_Movement_IntoTheTear
	applymovement LOCALID_INTERSTELLAR_R112_PIKACHU, Interstellar_Route112_Movement_IntoTheTear
	waitmovement LOCALID_INTERSTELLAR_R112_ASH
	waitmovement LOCALID_INTERSTELLAR_R112_PIKACHU
	playse SE_WARP_OUT
	removeobject LOCALID_INTERSTELLAR_R112_ASH
	removeobject LOCALID_INTERSTELLAR_R112_PIKACHU
	delay 40
	ash_tear_closes LOCALID_INTERSTELLAR_R112_TEAR, FLAG_TEMP_14
	setflag FLAG_INTERSTELLAR_ASH_ROUTE112_DONE
	delay 30
	call Interstellar_Route112_EventScript_CameraDown
	msgbox Interstellar_Route112_Text_TearGone, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	releaseall
	end

Interstellar_Route112_EventScript_CameraUp::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Interstellar_Route112_Movement_CameraUp
	waitmovement 0
	return

Interstellar_Route112_EventScript_CameraDown::
	applymovement LOCALID_CAMERA, Interstellar_Route112_Movement_CameraDown
	waitmovement 0
	special RemoveCameraObject
	return

Interstellar_Route112_EventScript_AshHello::
	msgbox Interstellar_Route112_Text_AshHello, MSGBOX_DEFAULT
	return

@ A save from before he existed can get here without having met him.
Interstellar_Route112_EventScript_AshNewHere::
	goto_if_set FLAG_INTERSTELLAR_ASH_NM_DONE, Interstellar_Route112_EventScript_AshHello
	msgbox Interstellar_Route112_Text_AshNewHere, MSGBOX_DEFAULT
	return

Interstellar_Route112_EventScript_AshBeaten::
	msgbox Interstellar_Route112_Text_AshBeaten, MSGBOX_DEFAULT
	return

Interstellar_Route112_EventScript_AshWon::
	msgbox Interstellar_Route112_Text_AshWon, MSGBOX_DEFAULT
	return

@ The player lines up below ASH, on (26,33).
Interstellar_Route112_EventScript_PlayerRight4::
	applymovement LOCALID_PLAYER, Interstellar_Route112_Movement_PlayerRight4
	waitmovement 0
	return

Interstellar_Route112_EventScript_PlayerRight3::
	applymovement LOCALID_PLAYER, Interstellar_Route112_Movement_PlayerRight3
	waitmovement 0
	return

Interstellar_Route112_EventScript_PlayerRight2::
	applymovement LOCALID_PLAYER, Interstellar_Route112_Movement_PlayerRight2
	waitmovement 0
	return

Interstellar_Route112_EventScript_PlayerRight1::
	applymovement LOCALID_PLAYER, Interstellar_Route112_Movement_PlayerRight1
	waitmovement 0
	return

Interstellar_Route112_EventScript_PlayerLeft1::
	applymovement LOCALID_PLAYER, Interstellar_Route112_Movement_PlayerLeft1
	waitmovement 0
	return

Interstellar_Route112_Movement_PlayerRight4:
	walk_right
Interstellar_Route112_Movement_PlayerRight3:
	walk_right
Interstellar_Route112_Movement_PlayerRight2:
	walk_right
Interstellar_Route112_Movement_PlayerRight1:
	walk_right
	step_end

Interstellar_Route112_Movement_PlayerLeft1:
	walk_left
	step_end

Interstellar_Route112_Movement_CameraUp:
	walk_up
	step_end

Interstellar_Route112_Movement_CameraDown:
	walk_down
	step_end

Interstellar_Route112_Movement_AshNotices:
	walk_in_place_faster_down
	emote_exclamation_mark
	delay_16
	step_end

Interstellar_Route112_Movement_PikachuHop:
	jump_in_place_left
	jump_in_place_left
	step_end

@ A look at the tear, a look at ASH, and one hop closer to the light.
Interstellar_Route112_Movement_PikachuDecides:
	face_up
	delay_16
	delay_16
	face_left
	delay_16
	jump_in_place_left
	step_end

Interstellar_Route112_Movement_IntoTheTear:
	walk_slow_up
	set_invisible
	step_end

Interstellar_Route112_Text_AshHello:
	.string "ASH: …{PLAYER}. You're late.\p"
	.string "It takes you a moment to see that\n"
	.string "this was a joke.$"

Interstellar_Route112_Text_AshNewHere:
	.string "???: …ASH. From PALLET.\p"
	.string "ASH: Not yours. The fence is\n"
	.string "on the other side there.$"

Interstellar_Route112_Text_AshPikachu:
	.string "ASH: …It walks behind me.\p"
	.string "It won't go in the ball. He asked\n"
	.string "twice. It shocked him twice.\p"
	.string "He turns round to see if it is\n"
	.string "still there. It is.$"

Interstellar_Route112_Text_AshNeverNo:
	.string "ASH: I've had a hundred. Good ones.\p"
	.string "Not one of them ever told me no.$"

Interstellar_Route112_Text_AshFence:
	.string "There isn't a color in it anywhere.\p"
	.string "ASH: …\p"
	.string "The fence. It's on the right side.\p"
	.string "He doesn't say whose town it is.\n"
	.string "He doesn't have to.$"

Interstellar_Route112_Text_AshLightOn:
	.string "ASH: OAK's light is on.\p"
	.string "It's on all night.\n"
	.string "…I never asked who for.$"

Interstellar_Route112_Text_AshForTheRoad:
	.string "He looks at the tear.\n"
	.string "He looks at you.\p"
	.string "ASH: …It won't stay open long.\p"
	.string "He pulls his cap down.\p"
	.string "ASH: One more. For the road.$"

Interstellar_Route112_Text_AshDefeat:
	.string "…Good. I hoped it'd be you.$"

Interstellar_Route112_Text_AshVictory:
	.string "…That was close. It was.$"

Interstellar_Route112_Text_AshBeaten:
	.string "ASH: …I lost.\p"
	.string "It's better with somebody there.$"

Interstellar_Route112_Text_AshWon:
	.string "ASH: …You scared me.\p"
	.string "He is almost smiling.\p"
	.string "ASH: So that's what it's like.$"

Interstellar_Route112_Text_AshHoldStill:
	.string "ASH: Hold still.\n"
	.string "There's snow up there.\p"
	.string "He looks up. There isn't any.\p"
	.string "ASH: …No. That's the other one.$"

Interstellar_Route112_Text_AshEverythingRight:
	.string "ASH: First up. First pick.\n"
	.string "First home.\p"
	.string "I never had a bad day.\p"
	.string "…So nobody ever sat one out\n"
	.string "with me.$"

Interstellar_Route112_Text_AshYouComing:
	.string "ASH: …You're coming?\p"
	.string "You don't know where it goes.$"

Interstellar_Route112_Text_AshLate:
	.string "ASH: …All right.\p"
	.string "OAK will say I'm late.\p"
	.string "I've never been late.\p"
	.string "…I think I'll try it.$"

Interstellar_Route112_Text_TearGone:
	.string "The tear folds shut behind them.\p"
	.string "For a moment the path smells of cut\n"
	.string "grass, and a little of burnt sleeve.$"
