ViridianCity_House_Frlg_MapScripts::
	.byte 0

ViridianCity_House_EventScript_BaldingMan::
	msgbox ViridianCity_House_Text_NicknamingIsFun, MSGBOX_NPC
	end

ViridianCity_House_EventScript_LittleGirl::
	msgbox ViridianCity_House_Text_MyDaddyLovesMonsToo, MSGBOX_NPC
	end

ViridianCity_House_EventScript_Speary::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SPEAROW, CRY_MODE_NORMAL
	msgbox ViridianCity_House_Text_Speary
	waitmoncry
	release
	end

ViridianCity_House_EventScript_NicknameSign::
	msgbox ViridianCity_House_Text_SpearowNameSpeary, MSGBOX_SIGN
	end

ViridianCity_House_Text_NicknamingIsFun::
	.string "The morning after the sky broke, there\n"
	.string "were two SPEAROW on the perch.\p"
	.string "Same scar. Same name. Both of\n"
	.string "them answered to it.\p"
	.string "One flew off through a tear. We think\n"
	.string "we kept the right one.$"

ViridianCity_House_Text_MyDaddyLovesMonsToo::
	.string "My daddy's book says there are 151\n"
	.string "kinds of POKéMON.\p"
	.string "Mine says 251. My cousin's says 386.\p"
	.string "It's the same book!$"

ViridianCity_House_Text_Speary::
	.string "SPEARY: Tetweet!$"

ViridianCity_House_Text_SpearowNameSpeary::
	.string "SPEAROW\n"
	.string "Name: SPEARY\p"
	.string "Underneath, in pencil: “We think.”$"

