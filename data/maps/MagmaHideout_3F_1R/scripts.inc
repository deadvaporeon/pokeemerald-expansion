MagmaHideout_3F_1R_MapScripts::
	.byte 0

MagmaHideout_3F_1R_EventScript_Grunt9::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_9, MagmaHideout_3F_1R_Text_Grunt9Intro, MagmaHideout_3F_1R_Text_Grunt9Defeat
	msgbox MagmaHideout_3F_1R_Text_Grunt9PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_1R_EventScript_Grunt16::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_16, MagmaHideout_3F_1R_Text_Grunt16Intro, MagmaHideout_3F_1R_Text_Grunt16Defeat
	msgbox MagmaHideout_3F_1R_Text_Grunt16PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_1R_Text_Grunt9Intro:
	.string "What did I do to deserve this guard\n"
	.string "posting?\p"
	.string "My left ear is burning up!$"

MagmaHideout_3F_1R_Text_Grunt9Defeat:
	.string "I'm getting heat exhaustion…$"

MagmaHideout_3F_1R_Text_Grunt9PostBattle:
	.string "Do you think it's odd that we're wearing\n"
	.string "hoods in this magma-filled volcano?$"

MagmaHideout_3F_1R_Text_Grunt16Intro:
	.string "We joined so we can help our leader\n"
	.string "achieve his fantastic vision.\p"
	.string "I don't care if you're with TEAM AQUA\n"
	.string "or if you're just some kid passing by.\p"
	.string "No one interferes with us and gets\n"
	.string "away with it!$"

MagmaHideout_3F_1R_Text_Grunt16Defeat:
	.string "Oh, no!\n"
	.string "You're not to be trusted at all!$"

MagmaHideout_3F_1R_Text_Grunt16PostBattle:
	.string "Listen to me.\n"
	.string "TEAM MAGMA is right!\p"
	.string "Don't listen to TEAM AQUA.\n"
	.string "Don't believe their lies!$"
	
MagmaHideout_3F_1R_EventScript_Maxie::
	lock
	msgbox MagmaHideout_3F_1R_Text_MexiePreBattle, MSGBOX_DEFAULT
	faceplayer
	msgbox MagmaHideout_3F_1R_Text_MaxiePreBattle2, MSGBOX_DEFAULT
	goto_if_eq VAR_RESULT, YES, MagmaHideout_3F_1R_EventScript_StartMaxieBattle
	msgbox MagmaHideout_3F_1R_Text_MaxieRefuse, MSGBOX_DEFAULT
	release
	end
	
MagmaHideout_3F_1R_EventScript_StartMaxieBattle::
	trainerbattle_no_intro TRAINER_MAXIE_MAGMA_HIDEOUT2, MagmaHideout_3F_1R_Text_MaxieDefeated
	goto MagmaHideout_3F_1R_EventScript_AfterMaxieBattle
	end
	
MagmaHideout_3F_1R_EventScript_AfterMaxieBattle::
	lock
	faceplayer
	msgbox MagmaHideout_3F_1R_Text_MexiePreBattle, MSGBOX_DEFAULT
	playse SE_EXIT
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	removeobject LOCALID_MAGMA_HIDEOUT_4F_MAXIE
	setflag FLAG_MAXIE_BEATEN
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
	
MagmaHideout_3F_1R_Text_MexiePreBattle:
	.string "...\p"
	.string "...\p"
	.string "...\p"
	.string "I don't get it.\n"
	.string "Everything was going so well.\p"
	.string "I just don't get it.\n"
	.string "...$"
	
MagmaHideout_3F_1R_Text_MaxiePreBattle2:
	.string "I like to think you're here to\n"
	.string "laugh at or lecture me.\p"
	.string "But I know why you're really here.\n"
	.string "Are you up for it?.$"
	
MagmaHideout_3F_1R_Text_MaxieAccept:
	.string "Then don't hold back.\n"
	.string "En garde!$"
	
MagmaHideout_3F_1R_Text_MaxieRefuse:
	.string "Then get out of my face.$"
	
MagmaHideout_3F_1R_Text_MaxieDefeated:
	.string "...\n"
	.string "...\p"
	.string "...$"

MagmaHideout_3F_1R_Text_MaxieAfterBattle:
	.string "I see...\p"
	.string "I'll be taking my leave now.\n"
	.string "Goodbye.$"

