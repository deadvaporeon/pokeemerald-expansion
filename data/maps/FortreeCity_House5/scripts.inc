FortreeCity_House5_MapScripts::
	.byte 0

FortreeCity_House5_EventScript_PokefanF::
	msgbox FortreeCity_House5_Text_TreeHousesAreGreat, MSGBOX_NPC
	end

FortreeCity_House5_EventScript_Man::
	msgbox FortreeCity_House5_Text_AdaptedToNature, MSGBOX_NPC
	end

FortreeCity_House5_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox FortreeCity_House5_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end
	
FortreeCity_EventScript_BootsMan::
	lock
	faceplayer
	goto_if_set FLAG_HEAVY_DUTY_BOOTS, FortreeCity_EventScript_AfterBoots
	msgbox FortreeCity_House5_Text_TreeHousesAreGreat, MSGBOX_DEFAULT
	giveitem ITEM_HEAVY_DUTY_BOOTS
	setflag FLAG_HEAVY_DUTY_BOOTS
	release
	end
	
FortreeCity_EventScript_AfterBoots::
	msgbox FortreeCity_House5_Text_AfterBoots, MSGBOX_DEFAULT
	release
	end

FortreeCity_House5_Text_TreeHousesAreGreat:
	.string "Yo, check these kickers!$"
	
FortreeCity_House5_Text_AfterBoots:
	.string "Heavy-Duty Boots protect your POKéMON\n"
	.string "from hazards. And they look totally\p"
	.string "stylish while doing it!$"

FortreeCity_House5_Text_AdaptedToNature:
	.string "POKéMON and people have adapted to\n"
	.string "nature for survival.\p"
	.string "There's no need to make nature\n"
	.string "conform to the way we want to live.$"

FortreeCity_House5_Text_Zigzagoon:
	.string "ZIGZAGOON: Bufuu!$"

