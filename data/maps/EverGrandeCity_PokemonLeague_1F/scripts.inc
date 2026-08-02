EverGrandeCity_PokemonLeague_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_PokemonLeague_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

EverGrandeCity_PokemonLeague_1F_OnTransition:
	setrespawn HEAL_LOCATION_EVER_GRANDE_CITY_POKEMON_LEAGUE
	setflag FLAG_LANDMARK_POKEMON_LEAGUE
	call_if_unset FLAG_ENTERED_ELITE_FOUR, EverGrandeCity_PokemonLeague_1F_EventScript_GuardsBlockDoor
	end

EverGrandeCity_PokemonLeague_1F_EventScript_GuardsBlockDoor::
	setobjectxyperm LOCALID_LEAGUE_GUARD_1, 9, 2
	setobjectxyperm LOCALID_LEAGUE_GUARD_2, 10, 2
	return

EverGrandeCity_PokemonLeague_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_LEAGUE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart EverGrandeCity_PokemonLeague_1F_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
EverGrandeCity_PokemonLeague_1F_Pokemart:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REVIVE
	.2byte ITEM_RARE_CANDY
	.2byte ITEM_ABILITY_CAPSULE
	.2byte ITEM_ABILITY_PATCH
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_MAX_ETHER
	.2byte ITEM_MAX_ELIXIR
	pokemartlistend

@ The door guards only check for FLAG_BADGE06_GET because Winonas badge is the only one that can be skipped
@ Its assumed the player has the remaining badges
EverGrandeCity_PokemonLeague_1F_EventScript_DoorGuard::
	lockall
	goto_if_set FLAG_ENTERED_ELITE_FOUR, EverGrandeCity_PokemonLeague_1F_EventScript_GoForth
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_ge VAR_TEMP_0, 11, EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromRight
	call_if_le VAR_TEMP_0, 8, EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromLeft
	message EverGrandeCity_PokemonLeague_1F_Text_MustHaveAllGymBadges
	waitmessage
	delay 120
	goto_if_unset FLAG_BADGE06_GET, EverGrandeCity_PokemonLeague_1F_EventScript_NotAllBadges
	closemessage
	applymovement LOCALID_LEAGUE_GUARD_1, EverGrandeCity_PokemonLeague_1F_Movement_LeftGuardOutOfWay
	applymovement LOCALID_LEAGUE_GUARD_2, EverGrandeCity_PokemonLeague_1F_Movement_RightGuardOutOfWay
	waitmovement 0
	delay 10
	playfanfare MUS_OBTAIN_BADGE
	message EverGrandeCity_PokemonLeague_1F_Text_GoForth
	waitmessage
	waitfanfare
	closemessage
	copyobjectxytoperm LOCALID_LEAGUE_GUARD_1
	copyobjectxytoperm LOCALID_LEAGUE_GUARD_2
	setflag FLAG_ENTERED_ELITE_FOUR
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromRight::
	applymovement LOCALID_PLAYER, EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromRight
	waitmovement 0
	return

EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromLeft::
	applymovement LOCALID_PLAYER, EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromLeft
	waitmovement 0
	return

EverGrandeCity_PokemonLeague_1F_EventScript_NotAllBadges::
	playse SE_FAILURE
	msgbox EverGrandeCity_PokemonLeague_1F_Text_HaventObtainedAllBadges, MSGBOX_DEFAULT
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_EventScript_GoForth::
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox EverGrandeCity_PokemonLeague_1F_Text_GoForth, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromRight:
	walk_down
	walk_left
	walk_in_place_faster_up
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromLeft:
	walk_down
	walk_right
	walk_in_place_faster_up
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_LeftGuardOutOfWay:
	walk_left
	walk_in_place_faster_down
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_RightGuardOutOfWay:
	walk_right
	walk_in_place_faster_down
	step_end

EverGrandeCity_PokemonLeague_1F_Text_MustHaveAllGymBadges:
	.string "Beyond this point, only those TRAINERS\n"
	.string "who have collected all the GYM BADGES\l"
	.string "are permitted to enter.\p"
	.string "TRAINER, let us confirm that you have\n"
	.string "all the GYM BADGES.$"

EverGrandeCity_PokemonLeague_1F_Text_HaventObtainedAllBadges:
	.string "You haven't obtained all the BADGES.\p"
	.string "If you're bound for the POKéMON\n"
	.string "LEAGUE, you must return with them.$"

EverGrandeCity_PokemonLeague_1F_Text_GoForth:
	.string "TRAINER! Believe in yourself and your\n"
	.string "POKéMON, and go forth!$"

EverGrandeCity_PokemonLeague_1F_EventScript_Clerk2::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart EverGrandeCity_PokemonLeague_1F_Battlemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
EverGrandeCity_PokemonLeague_1F_Battlemart:
	.2byte ITEM_ABSORB_BULB
	.2byte ITEM_CELL_BATTERY
	.2byte ITEM_LUMINOUS_MOSS
	.2byte ITEM_SNOWBALL
	.2byte ITEM_ADRENALINE_ORB
	.2byte ITEM_AIR_BALLOON
	.2byte ITEM_EJECT_BUTTON
	.2byte ITEM_EJECT_PACK
	.2byte ITEM_FOCUS_SASH
	.2byte ITEM_RED_CARD
	.2byte ITEM_ROOM_SERVICE
	.2byte ITEM_THROAT_SPRAY
	.2byte ITEM_MENTAL_HERB
	.2byte ITEM_POWER_HERB
	.2byte ITEM_WHITE_HERB
	.2byte ITEM_MIRROR_HERB
	.2byte ITEM_ELECTRIC_SEED
	.2byte ITEM_GRASSY_SEED
	.2byte ITEM_MISTY_SEED
	.2byte ITEM_PSYCHIC_SEED
	.2byte ITEM_BLUNDER_POLICY
	.2byte ITEM_WEAKNESS_POLICY
	.2byte ITEM_NORMAL_GEM
	pokemartlistend
	
PokemonLeague_EventScript_Rival::
	lockall
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, PokemonLeague_EventScript_RivalMay
	goto_if_eq VAR_RESULT, FEMALE, PokemonLeague_EventScript_RivalBrendan
	end

PokemonLeague_EventScript_RivalMay::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	applymovement LOCALID_LEAGUE_RIVAL, Common_Movement_FacePlayer
	msgbox PokemonLeague_Text_MayPokemonLeaguePokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PokemonLeague_EventScript_BattleMay
	msgbox PokemonLeague_Text_MayAnotherTime, MSGBOX_DEFAULT
	closemessage
	end
	
PokemonLeague_EventScript_BattleMay::
	msgbox PokemonLeague_Text_MayAcceptedBattle, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, PokemonLeague_EventScript_StartMayBattleTreecko
	case 1, PokemonLeague_EventScript_StartMayBattleTorchic
	case 2, PokemonLeague_EventScript_StartMayBattleMudkip
	end

PokemonLeague_EventScript_RivalBrendan::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	applymovement LOCALID_LEAGUE_RIVAL, Common_Movement_FacePlayer
	msgbox PokemonLeague_Text_BrendanPokemonLeaguePokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PokemonLeague_EventScript_BattleMay
	msgbox PokemonLeague_Text_BrendanAnotherTime, MSGBOX_DEFAULT
	closemessage
	end
	
PokemonLeague_EventScript_BattleBrendan::
	msgbox PokemonLeague_Text_BrendanAcceptedBattle, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, PokemonLeague_EventScript_StartMayBattleTreecko
	case 1, PokemonLeague_EventScript_StartMayBattleTorchic
	case 2, PokemonLeague_EventScript_StartMayBattleMudkip
	end

PokemonLeague_EventScript_StartMayBattleTreecko::
	trainerbattle_no_intro TRAINER_MAY_POKEMON_LEAGUE_TREECKO, PokemonLeague_Text_MayDefeated
	goto PokemonLeague_EventScript_AfterMayBattle
	end

PokemonLeague_EventScript_StartMayBattleTorchic::
	trainerbattle_no_intro TRAINER_MAY_POKEMON_LEAGUE_TORCHIC, PokemonLeague_Text_MayDefeated
	goto PokemonLeague_EventScript_AfterMayBattle
	end

PokemonLeague_EventScript_StartMayBattleMudkip::
	trainerbattle_no_intro TRAINER_MAY_POKEMON_LEAGUE_MUDKIP, PokemonLeague_Text_MayDefeated
	goto PokemonLeague_EventScript_AfterMayBattle
	end

PokemonLeague_EventScript_StartBrendanBattleTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_POKEMON_LEAGUE_TREECKO, PokemonLeague_Text_BrendanDefeated
	goto PokemonLeague_EventScript_AfterBrendanBattle
	end

PokemonLeague_EventScript_StartBrendanBattleTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_POKEMON_LEAGUE_TORCHIC, PokemonLeague_Text_BrendanDefeated
	goto PokemonLeague_EventScript_AfterBrendanBattle
	end

PokemonLeague_EventScript_StartBrendanBattleMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_POKEMON_LEAGUE_MUDKIP, PokemonLeague_Text_BrendanDefeated
	goto PokemonLeague_EventScript_AfterBrendanBattle
	end

PokemonLeague_EventScript_AfterMayBattle::
	msgbox PokemonLeague_Text_MaySeeYa, MSGBOX_DEFAULT
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_PICHU_DOLL
	goto PokemonLeague_EventScript_RivalExit
	end

PokemonLeague_EventScript_AfterBrendanBattle::
	msgbox PokemonLeague_Text_BrendanSeeYa, MSGBOX_DEFAULT
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_SWABLU_DOLL
	goto PokemonLeague_EventScript_RivalExit
	end

PokemonLeague_EventScript_RivalExit::
	closemessage
	playse SE_EXIT
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setflag FLAG_HIDE_POKEMON_LEAGUE_RIVAL
	setvar VAR_RESULT, FALSE
	removeobject LOCALID_LEAGUE_RIVAL
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

PokemonLeague_Text_MayPokemonLeaguePokemon:
	.string "MAY: Oh, hey, {PLAYER}{KUN}!\p"
	.string "I'm not surprised at all to see\n"
	.string "you here.\p"
	.string "I'm not taking on the POKéMON\n"
	.string "LEAGUE, but if you want, let's have\p"
	.string "a battle, for old time's sake!$"

PokemonLeague_Text_MayDefeated:
	.string "MAY: Wow, {PLAYER}{KUN}, you're\n"
	.string "still the top of the top.\p"
	.string "Well, I have to leave. I told\n"
	.string "Dad I would meet up with him\p"
	.string "in SOOTOPOLIS. Something to do\n"
	.string "with his research.\n"
	.string "See you later!.$"

PokemonLeague_Text_BrendanPokemonLeaguePokemon:
	.string "BRENDAN: Yo, it's {PLAYER}{KUN}!\n"
	.string "Finally tackling the LEAGUE, huh?$"
	.string "How about a battle? For old time's\n"
	.string "sake?$"

PokemonLeague_Text_BrendanDefeated:
	.string "Still top crust, huh?\n"
	.string "Well, gotta head out. Dad wants\p"
	.string "to see me later. See ya!$"
	
PokemonLeague_Text_MayAnotherTime:
	.string "Oh, okay. I'll be here if you\n"
	.string "want to, though!$"
	
PokemonLeague_Text_BrendanAnotherTime:
	.string "No worries. I'll still be hanging\n"
	.string "around a while.$"
	
PokemonLeague_Text_MayAcceptedBattle:
	.string "Alright. Here goes nothing!$"
	
PokemonLeague_Text_BrendanAcceptedBattle:
	.string "Alright. Here I come!$"
	
PokemonLeague_Text_MaySeeYa:
	.string "MAY: Bye!$"
	
PokemonLeague_Text_BrendanSeeYa:
	.string "BRENDAN: See ya!$"
