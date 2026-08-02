LilycoveCity_House1_MapScripts::
	.byte 0

LilycoveCity_House1_EventScript_ExpertM::
	msgbox LilycoveCity_House1_Text_PokemonPartnersNotTools, MSGBOX_NPC
	end

LilycoveCity_House1_EventScript_Kecleon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KECLEON, CRY_MODE_NORMAL
	msgbox LilycoveCity_House1_Text_Kecleon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

LilycoveCity_House1_Text_PokemonPartnersNotTools:
	.string "POKéMON are partners to people.\n"
	.string "They aren't our tools.\p"
	.string "Unfortunately, there are some people\n"
	.string "who fail to understand that…$"

LilycoveCity_House1_Text_Kecleon:
	.string "KECLEON: Ruroro?$"

LilycoveCity_House1_EventScript_EggWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_LILYCOVE_EGG, LilycoveCity_House1_EventScript_ReceivedEgg
	msgbox LilycoveCity_House1_Text_HaveEggWillYouTakeIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LilycoveCity_House1_EventScript_DeclineEgg
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LilycoveCity_House1_EventScript_NoRoomForEgg
	msgbox LilycoveCity_House1_Text_HopeYoullWalkPlentyWithEgg, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_LILYCOVE_EGG
	playfanfare MUS_OBTAIN_ITEM
	message LilycoveCity_House1_Text_ReceivedTheEgg
	waitfanfare
	giveegg SPECIES_VULPIX_ALOLA
	release
	end

LilycoveCity_House1_EventScript_ReceivedEgg::
	msgbox LilycoveCity_House1_Text_EverySoOftenEggFoundAtDayCare, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House1_EventScript_NoRoomForEgg::
	msgbox LilycoveCity_House1_Text_NoRoomForThisEgg, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House1_EventScript_DeclineEgg::
	msgbox LilycoveCity_House1_Text_AsYouWishThen, MSGBOX_DEFAULT
	release
	end
	
LilycoveCity_House1_Text_HaveEggWillYouTakeIt:
	.string "I have a friend from Alola who\n"
	.string "gave me this EGG, but I'm no\p"
	.string "trainer, but you are!\n"
	.string "Will you take the EGG?$"

LilycoveCity_House1_Text_HopeYoullWalkPlentyWithEgg:
	.string "Good! I hope you'll walk plenty with\n"
	.string "it!$"

LilycoveCity_House1_Text_ReceivedTheEgg:
	.string "{PLAYER} received the EGG.$"

LilycoveCity_House1_Text_NoRoomForThisEgg:
	.string "You have too many POKéMON.\n"
	.string "There's no room for this EGG.$"

LilycoveCity_House1_Text_AsYouWishThen:
	.string "As you wish, then…\p"
	.string "If you have a change of heart about\n"
	.string "hatching this EGG, I will be here.$"

LilycoveCity_House1_Text_EverySoOftenEggFoundAtDayCare:
	.string "Take care of the EGG. They are\n"
	.string "very delicate.$"
