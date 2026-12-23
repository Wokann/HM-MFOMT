#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0360_LocationInteraction_RecordPlayer.h"

void EventScript_0360_LocationInteraction_RecordPlayer(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5;
    if (VarGet(VAR_FARMHOUSE_HAS_RECORD_PLAYER) == TRUE)
    {
        var_3 = FALSE;
        var_5 = FALSE;
        if (!IsPlayerHoldingNothing() && GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
        {
            var_4 = GetPlayerHeldArticleId();
            switch (var_4)
            {
                case ITEM_ARTICLE_ALBUM_1:
                case ITEM_ARTICLE_ALBUM_2:
                case ITEM_ARTICLE_ALBUM_3:
                case ITEM_ARTICLE_ALBUM_4:
                case ITEM_ARTICLE_ALBUM_5:
                case ITEM_ARTICLE_ALBUM_6:
                case ITEM_ARTICLE_ALBUM_7:
                case ITEM_ARTICLE_ALBUM_8:
                case ITEM_ARTICLE_ALBUM_9:
                case ITEM_ARTICLE_ALBUM_10:
                case ITEM_ARTICLE_RPS_PRIZE_90_WINS:
                case ITEM_ARTICLE_RPS_PRIZE_80_WINS:
                case ITEM_ARTICLE_RPS_PRIZE_70_WINS:
                case ITEM_ARTICLE_RPS_PRIZE_60_WINS:
                case ITEM_ARTICLE_NEW_RECORD_1:
                case ITEM_ARTICLE_NEW_RECORD_2:
                case ITEM_ARTICLE_NEW_RECORD_3:
                case ITEM_ARTICLE_NEW_RECORD_4:
                case ITEM_ARTICLE_NEW_RECORD_5:
                    var_3 = TRUE;
                    break;
                case ITEM_ARTICLE_ALL_ABOUT_BGM:
                    var_5 = TRUE;
                    var_3 = TRUE;
                    break;
            }
        }
        if (var_3)
        {
            if (IsPlayerHeldItemWrapped() == TRUE)
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_RecordPlayer_RecordPlayer);
                CloseTalkWindow();
                return;
            }
            else
            {
                if (IsAlbumInRecordPlayer())
                {
                    UsePlayerHeldItem();
                    var_4 = SwapRecordPlayerAlbum(var_4);
                    SetPlayerHeldArticle(var_4);
                }
                else
                {
                    UsePlayerHeldItem();
                    SwapRecordPlayerAlbum(var_4);
                }
                if (var_5 == TRUE)
                {
                    var_0 = 0;
                    var_1 = FALSE;
                    do
                    {
                        OpenTalkWindow();
                        if (var_0 == 0)
                        {
                            SetTalkNameplateText(gText_LocationInteraction_RecordPlayer_PageIndicator01Of10);
                            var_2 = Show6TalkChoices(gText_LocationInteraction_RecordPlayer_PreviousPage, gText_LocationInteraction_RecordPlayer_Opening, gText_LocationInteraction_RecordPlayer_TitleScreen, gText_LocationInteraction_RecordPlayer_NextPage, gText_LocationInteraction_RecordPlayer_SoundOff, gText_LocationInteraction_RecordPlayer_Quit);
                            switch (var_2)
                            {
                                case CHOICE_OPTION_1:
                                    var_0 = 9;
                                    break;
                                case CHOICE_OPTION_2:
                                    PlayBGM(AUDIO_START, AUDIO_BGM_CHILDHOOD);
                                    break;
                                case CHOICE_OPTION_3:
                                    FadeOutBGM();
                                    PlayBGM(AUDIO_START, AUDIO_BGM_TITLE_SCREEN);
                                    break;
                                case CHOICE_OPTION_4:
                                    var_0 = 1;
                                    break;
                                case CHOICE_OPTION_5:
                                    FadeOutBGM();
                                    break;
                                case CHOICE_OPTION_6:
                                    CloseTalkWindow();
                                    FadeOutBGM();
                                    var_1 = TRUE;
                                    break;
                            }
                        }
                        else
                        {
                            if (var_0 == 1)
                            {
                                SetTalkNameplateText(gText_LocationInteraction_RecordPlayer_PageIndicator02Of10);
                                var_2 = Show6TalkChoices(gText_LocationInteraction_RecordPlayer_PreviousPage, gText_LocationInteraction_RecordPlayer_Spring, gText_LocationInteraction_RecordPlayer_Summer, gText_LocationInteraction_RecordPlayer_NextPage, gText_LocationInteraction_RecordPlayer_Fall, gText_LocationInteraction_RecordPlayer_Winter);
                                switch (var_2)
                                {
                                    case CHOICE_OPTION_1:
                                        var_0 = 0;
                                        break;
                                    case CHOICE_OPTION_2:
                                        FadeOutBGM();
                                        PlayBGM(AUDIO_START, AUDIO_BGM_SPRING);
                                        break;
                                    case CHOICE_OPTION_3:
                                        FadeOutBGM();
                                        PlayBGM(AUDIO_START, AUDIO_BGM_SUMMER);
                                        break;
                                    case CHOICE_OPTION_4:
                                        var_0 = 2;
                                        break;
                                    case CHOICE_OPTION_5:
                                        FadeOutBGM();
                                        PlayBGM(AUDIO_START, AUDIO_BGM_AUTUMN);
                                        break;
                                    case CHOICE_OPTION_6:
                                        FadeOutBGM();
                                        PlayBGM(AUDIO_START, AUDIO_BGM_WINTER);
                                        break;
                                }
                            }
                            else
                            {
                                if (var_0 == 2)
                                {
                                    SetTalkNameplateText(gText_LocationInteraction_RecordPlayer_PageIndicator03Of10);
                                    var_2 = Show6TalkChoices(gText_LocationInteraction_RecordPlayer_PreviousPage, gText_LocationInteraction_RecordPlayer_Rain, gText_LocationInteraction_RecordPlayer_Typhoon, gText_LocationInteraction_RecordPlayer_NextPage, gText_LocationInteraction_RecordPlayer_Town, gText_LocationInteraction_RecordPlayer_Beach);
                                    switch (var_2)
                                    {
                                        case CHOICE_OPTION_1:
                                            var_0 = 1;
                                            break;
                                        case CHOICE_OPTION_2:
                                            FadeOutBGM();
                                            PlayBGM(AUDIO_START, AUDIO_AMBIENCE_RAIN);
                                            break;
                                        case CHOICE_OPTION_3:
                                            FadeOutBGM();
                                            PlayBGM(AUDIO_START, AUDIO_AMBIENCE_STORM);
                                            break;
                                        case CHOICE_OPTION_4:
                                            var_0 = 3;
                                            break;
                                        case CHOICE_OPTION_5:
                                            FadeOutBGM();
                                            PlayBGM(AUDIO_START, AUDIO_BGM_MINERAL_TOWN);
                                            break;
                                        case CHOICE_OPTION_6:
                                            FadeOutBGM();
                                            PlayBGM(AUDIO_START, AUDIO_AMBIENCE_BEACH);
                                            break;
                                    }
                                }
                                else
                                {
                                    if (var_0 == 3)
                                    {
                                        SetTalkNameplateText(gText_LocationInteraction_RecordPlayer_PageIndicator04Of10);
                                        var_2 = Show6TalkChoices(gText_LocationInteraction_RecordPlayer_PreviousPage, gText_LocationInteraction_RecordPlayer_Night, gText_LocationInteraction_RecordPlayer_AnimalDead, gText_LocationInteraction_RecordPlayer_NextPage, gText_LocationInteraction_RecordPlayer_Rival, gText_LocationInteraction_RecordPlayer_Love);
                                        switch (var_2)
                                        {
                                            case CHOICE_OPTION_1:
                                                var_0 = 2;
                                                break;
                                            case CHOICE_OPTION_2:
                                                FadeOutBGM();
                                                PlayBGM(AUDIO_START, AUDIO_AMBIENCE_NIGHT);
                                                break;
                                            case CHOICE_OPTION_3:
                                                FadeOutBGM();
                                                PlayBGM(AUDIO_START, AUDIO_BGM_SADNESS);
                                                break;
                                            case CHOICE_OPTION_4:
                                                var_0 = 4;
                                                break;
                                            case CHOICE_OPTION_5:
                                                FadeOutBGM();
                                                PlayBGM(AUDIO_START, AUDIO_BGM_RIVAL_EVENT);
                                                break;
                                            case CHOICE_OPTION_6:
                                                FadeOutBGM();
                                                PlayBGM(AUDIO_START, AUDIO_BGM_LOVE_EVENT);
                                                break;
                                        }
                                    }
                                    else
                                    {
                                        if (var_0 == 4)
                                        {
                                            SetTalkNameplateText(gText_LocationInteraction_RecordPlayer_PageIndicator05Of10);
                                            var_2 = Show6TalkChoices(gText_LocationInteraction_RecordPlayer_PreviousPage, gText_LocationInteraction_RecordPlayer_Event1, gText_LocationInteraction_RecordPlayer_Event2, gText_LocationInteraction_RecordPlayer_NextPage, gText_LocationInteraction_RecordPlayer_Event3, gText_LocationInteraction_RecordPlayer_MusicFiesta);
                                            switch (var_2)
                                            {
                                                case CHOICE_OPTION_1:
                                                    var_0 = 3;
                                                    break;
                                                case CHOICE_OPTION_2:
                                                    FadeOutBGM();
                                                    PlayBGM(AUDIO_START, AUDIO_BGM_FESTIVAL);
                                                    break;
                                                case CHOICE_OPTION_3:
                                                    FadeOutBGM();
                                                    PlayBGM(AUDIO_START, AUDIO_BGM_MUSIC_FESTIVAL);
                                                    break;
                                                case CHOICE_OPTION_4:
                                                    var_0 = 5;
                                                    break;
                                                case CHOICE_OPTION_5:
                                                    FadeOutBGM();
                                                    PlayBGM(AUDIO_START, AUDIO_BGM_ANIMAL_FESTIVAL);
                                                    break;
                                                case CHOICE_OPTION_6:
                                                    FadeOutBGM();
                                                    PlayBGM(AUDIO_START, AUDIO_BGM_MUSIC_FESTIVAL_PERFORMANCE);
                                                    break;
                                            }
                                        }
                                        else
                                        {
                                            if (var_0 == 5)
                                            {
                                                SetTalkNameplateText(gText_LocationInteraction_RecordPlayer_PageIndicator06Of10);
                                                var_2 = Show6TalkChoices(gText_LocationInteraction_RecordPlayer_PreviousPage, gText_LocationInteraction_RecordPlayer_Wedding, gText_LocationInteraction_RecordPlayer_MiniGame, gText_LocationInteraction_RecordPlayer_NextPage, gText_LocationInteraction_RecordPlayer_HS, gText_LocationInteraction_RecordPlayer_Record1);
                                                switch (var_2)
                                                {
                                                    case CHOICE_OPTION_1:
                                                        var_0 = 4;
                                                        break;
                                                    case CHOICE_OPTION_2:
                                                        FadeOutBGM();
                                                        PlayBGM(AUDIO_START, AUDIO_BGM_WEDDING);
                                                        break;
                                                    case CHOICE_OPTION_3:
                                                        FadeOutBGM();
                                                        PlayBGM(AUDIO_START, AUDIO_BGM_FESTIVAL_HORSE_RACE_MINIGAME);
                                                        break;
                                                    case CHOICE_OPTION_4:
                                                        var_0 = 6;
                                                        break;
                                                    case CHOICE_OPTION_5:
                                                        FadeOutBGM();
                                                        PlayBGM(AUDIO_START, AUDIO_BGM_HARVEST_SPRITE_MINIGAME);
                                                        break;
                                                    case CHOICE_OPTION_6:
                                                        FadeOutBGM();
                                                        PlayBGM(AUDIO_START, AUDIO_RECORD_SPRING_SONG);
                                                        break;
                                                }
                                            }
                                            else
                                            {
                                                if (var_0 == 6)
                                                {
                                                    SetTalkNameplateText(gText_LocationInteraction_RecordPlayer_PageIndicator07Of10);
                                                    var_2 = Show6TalkChoices(gText_LocationInteraction_RecordPlayer_PreviousPage, gText_LocationInteraction_RecordPlayer_Record2, gText_LocationInteraction_RecordPlayer_Record3, gText_LocationInteraction_RecordPlayer_NextPage, gText_LocationInteraction_RecordPlayer_Record4, gText_LocationInteraction_RecordPlayer_Record5);
                                                    switch (var_2)
                                                    {
                                                        case CHOICE_OPTION_1:
                                                            var_0 = 5;
                                                            break;
                                                        case CHOICE_OPTION_2:
                                                            FadeOutBGM();
                                                            PlayBGM(AUDIO_START, AUDIO_RECORD_TOWN_SPIRIT);
                                                            break;
                                                        case CHOICE_OPTION_3:
                                                            FadeOutBGM();
                                                            PlayBGM(AUDIO_START, AUDIO_RECORD_FLOWER_BUD_FALL);
                                                            break;
                                                        case CHOICE_OPTION_4:
                                                            var_0 = 7;
                                                            break;
                                                        case CHOICE_OPTION_5:
                                                            FadeOutBGM();
                                                            PlayBGM(AUDIO_START, AUDIO_RECORD_64_MEMORIES);
                                                            break;
                                                        case CHOICE_OPTION_6:
                                                            FadeOutBGM();
                                                            PlayBGM(AUDIO_START, AUDIO_RECORD_MARINE_JAZZ);
                                                            break;
                                                    }
                                                }
                                                else
                                                {
                                                    if (var_0 == 7)
                                                    {
                                                        SetTalkNameplateText(gText_LocationInteraction_RecordPlayer_PageIndicator08Of10);
                                                        var_2 = Show6TalkChoices(gText_LocationInteraction_RecordPlayer_PreviousPage, gText_LocationInteraction_RecordPlayer_Record6, gText_LocationInteraction_RecordPlayer_Record7, gText_LocationInteraction_RecordPlayer_NextPage, gText_LocationInteraction_RecordPlayer_Record8, gText_LocationInteraction_RecordPlayer_Record9);
                                                        switch (var_2)
                                                        {
                                                            case CHOICE_OPTION_1:
                                                                var_0 = 6;
                                                                break;
                                                            case CHOICE_OPTION_2:
                                                                FadeOutBGM();
                                                                PlayBGM(AUDIO_START, AUDIO_RECORD_BUTTERFLY);
                                                                break;
                                                            case CHOICE_OPTION_3:
                                                                FadeOutBGM();
                                                                PlayBGM(AUDIO_START, AUDIO_RECORD_SUMMER_MEMORIES);
                                                                break;
                                                            case CHOICE_OPTION_4:
                                                                var_0 = 8;
                                                                break;
                                                            case CHOICE_OPTION_5:
                                                                FadeOutBGM();
                                                                PlayBGM(AUDIO_START, AUDIO_RECORD_AUTUMN_JOY);
                                                                break;
                                                            case CHOICE_OPTION_6:
                                                                FadeOutBGM();
                                                                PlayBGM(AUDIO_START, AUDIO_RECORD_QUIET_WINTER);
                                                                break;
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (var_0 == 8)
                                                        {
                                                            SetTalkNameplateText(gText_LocationInteraction_RecordPlayer_PageIndicator09Of10);
                                                            var_2 = Show6TalkChoices(gText_LocationInteraction_RecordPlayer_PreviousPage, gText_LocationInteraction_RecordPlayer_Record10, gText_LocationInteraction_RecordPlayer_NewRecord1, gText_LocationInteraction_RecordPlayer_NextPage, gText_LocationInteraction_RecordPlayer_NewRecord2, gText_LocationInteraction_RecordPlayer_NewRecord3);
                                                            switch (var_2)
                                                            {
                                                                case CHOICE_OPTION_1:
                                                                    var_0 = 7;
                                                                    break;
                                                                case CHOICE_OPTION_2:
                                                                    FadeOutBGM();
                                                                    PlayBGM(AUDIO_START, AUDIO_RECORD_GRIFFIN_BLUE);
                                                                    break;
                                                                case CHOICE_OPTION_3:
                                                                    FadeOutBGM();
                                                                    PlayBGM(AUDIO_START, AUDIO_RECORD_NEW_RECORD_1);
                                                                    break;
                                                                case CHOICE_OPTION_4:
                                                                    var_0 = 9;
                                                                    break;
                                                                case CHOICE_OPTION_5:
                                                                    FadeOutBGM();
                                                                    PlayBGM(AUDIO_START, AUDIO_RECORD_NEW_RECORD_2);
                                                                    break;
                                                                case CHOICE_OPTION_6:
                                                                    FadeOutBGM();
                                                                    PlayBGM(AUDIO_START, AUDIO_RECORD_NEW_RECORD_3);
                                                                    break;
                                                            }
                                                        }
                                                        else
                                                        {
                                                            SetTalkNameplateText(gText_LocationInteraction_RecordPlayer_PageIndicator10Of10);
                                                            var_2 = Show5TalkChoices(gText_LocationInteraction_RecordPlayer_PreviousPage, gText_LocationInteraction_RecordPlayer_NewRecord4, gText_LocationInteraction_RecordPlayer_NewRecord5, gText_LocationInteraction_RecordPlayer_NextPage, gText_LocationInteraction_RecordPlayer_Ending);
                                                            switch (var_2)
                                                            {
                                                                case CHOICE_OPTION_1:
                                                                    var_0 = 8;
                                                                    break;
                                                                case CHOICE_OPTION_2:
                                                                    FadeOutBGM();
                                                                    PlayBGM(AUDIO_START, AUDIO_RECORD_NEW_RECORD_4);
                                                                    break;
                                                                case CHOICE_OPTION_3:
                                                                    FadeOutBGM();
                                                                    PlayBGM(AUDIO_START, AUDIO_RECORD_NEW_RECORD_5);
                                                                    break;
                                                                case CHOICE_OPTION_4:
                                                                    var_0 = 0;
                                                                    break;
                                                                case CHOICE_OPTION_5:
                                                                    FadeOutBGM();
                                                                    PlayBGM(AUDIO_START, AUDIO_BGM_CREDITS);
                                                                    break;
                                                                case CHOICE_OPTION_6:
                                                                    FadeOutBGM();
                                                                    PlayBGM(AUDIO_START, AUDIO_BGM_CREDITS);
                                                                    break;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    while (var_1 == FALSE);
                }
            }
        }
        else
        {
            if (IsPlayerHoldingNothing() && IsAlbumInRecordPlayer())
            {
                var_4 = RemoveRecordPlayerAlbum();
                SetPlayerHeldArticle(var_4);
            }
            else
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_RecordPlayer_RecordPlayer);
                CloseTalkWindow();
            }
        }
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_LocationInteraction_RecordPlayer_Table);
        CloseTalkWindow();
    }
}
