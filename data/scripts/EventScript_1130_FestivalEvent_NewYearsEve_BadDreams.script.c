#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1130_FestivalEvent_NewYearsEve_BadDreams.h"

void EventScript_1130_FestivalEvent_NewYearsEve_BadDreams(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    var_0 = RandomIntInclusive(0, 20);
    switch (var_0)
    {
        case 0:
            StopAllSoundSequences();
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            PlayBGM(AUDIO_START_WEAK, AUDIO_AMBIENCE_BEACH);
            if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 22)
            {
                SetGameTime(22, 0);
            }
            ChangeMap(MAP_MINERAL_BEACH, X(168), Y(200));
            PlayBGM(AUDIO_START_WEAK, AUDIO_AMBIENCE_BEACH);
            SetEntityPosition(ENTITY_PLAYER, X(88), Y(208), FACING_UP);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityPosition(ENTITY_KAREN, X(248), Y(208), FACING_LEFT);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
            SetEntityPosition(ENTITY_MARY, X(240), Y(164), FACING_DOWN);
            SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_BAD_DREAM_IDLE);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            WaitFrames(60);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
            FadeOutBGM();
            ChangeMap(MAP_MOTHERS_HILL_SUMMIT, X(236), Y(400));
            StopAllSoundSequences();
            SetEntityPosition(ENTITY_PLAYER, X(220), Y(400), FACING_RIGHT);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityPosition(ENTITY_DUKE, X(252), Y(400), FACING_LEFT);
            SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_COLLAPSED);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            WaitFrames(60);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
            OpenTalkWindow();
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_DukeCalledPops);
            CloseTalkWindow();
            ChangeMap(MAP_ROSE_SQUARE, X(224), Y(224));
            StopAllSoundSequences();
            SetEntityPosition(ENTITY_PLAYER, X(132), Y(224), FACING_RIGHT);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RUN_EMPTY_HANDED);
            SetEntityPosition(ENTITY_CLIFF, X(320), Y(224), FACING_DOWN);
            SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_COLLAPSE_FORWARD);
            WaitFrames(75);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            MoveEntityXTo(ENTITY_PLAYER, X(300), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
            WaitFrames(75);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
            OpenTalkWindow();
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_CliffCalledBro);
            CloseTalkWindow();
            if (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL) == FARMHOUSE_UPGRADE_ORIGINAL)
            {
                ChangeMap(MAP_FARMHOUSE, X(175), Y(76));
                SetEntityPosition(ENTITY_PLAYER, X(175), Y(76), FACING_LEFT);
                SetEntityPosition(ENTITY_POPURI, X(256 - 50), Y(48 - 96), FACING_DOWN);
            }
            else
            {
                if (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL) == FARMHOUSE_UPGRADE_FIRST_EXTENSION)
                {
                    ChangeMap(MAP_FARMHOUSE, X(175 + 120), Y(76));
                    SetEntityPosition(ENTITY_PLAYER, X(175 + 120), Y(76), FACING_LEFT);
                    SetEntityPosition(ENTITY_POPURI, X(256 - 50 + 120), Y(48 - 96), FACING_DOWN);
                }
                else
                {
                    ChangeMap(MAP_FARMHOUSE, X(175 + 120 + 60), Y(76));
                    SetEntityPosition(ENTITY_PLAYER, X(175 + 120 + 60), Y(76), FACING_LEFT);
                    SetEntityPosition(ENTITY_POPURI, X(256 - 50 + 120 + 60), Y(48 - 96), FACING_DOWN);
                }
            }
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_BIG_BED_INITIAL_POSE);
            StopAllSoundSequences();
            if (GetEntityMapId(ENTITY_RICK) == MAP_FARMHOUSE)
            {
                MoveEntityOffMap(ENTITY_RICK);
            }
            if (GetEntityMapId(ENTITY_GRAY) == MAP_FARMHOUSE)
            {
                MoveEntityOffMap(ENTITY_GRAY);
            }
            if (GetEntityMapId(ENTITY_DOCTOR) == MAP_FARMHOUSE)
            {
                MoveEntityOffMap(ENTITY_DOCTOR);
            }
            if (GetEntityMapId(ENTITY_CLIFF) == MAP_FARMHOUSE)
            {
                MoveEntityOffMap(ENTITY_CLIFF);
            }
            if (GetEntityMapId(ENTITY_KAI) == MAP_FARMHOUSE)
            {
                MoveEntityOffMap(ENTITY_KAI);
            }
            if (GetEntityMapId(ENTITY_WON) == MAP_FARMHOUSE)
            {
                MoveEntityOffMap(ENTITY_WON);
            }
            if (GetEntityMapId(ENTITY_GOURMET) == MAP_FARMHOUSE)
            {
                MoveEntityOffMap(ENTITY_GOURMET);
            }
            if (GetEntityMapId(ENTITY_CHILD) == MAP_FARMHOUSE)
            {
                MoveEntityOffMap(ENTITY_CHILD);
            }
            FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            WaitFrames(60);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
            OpenTalkWindow();
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_PopuriSilent);
            CloseTalkWindow();
            ChangeMap(MAP_MINERAL_BEACH, X(168), Y(200));
            PlayBGM(AUDIO_START_WEAK, AUDIO_AMBIENCE_BEACH);
            SetEntityPosition(ENTITY_PLAYER, X(88), Y(208), FACING_UP);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityPosition(ENTITY_KAREN, X(248), Y(208), FACING_LEFT);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
            SetEntityPosition(ENTITY_MARY, X(240), Y(164), FACING_DOWN);
            SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_BAD_DREAM_IDLE);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_PlayerVowsToDefeatEnemy);
            CloseTalkWindow();
            WaitFrames(30);
            SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
            OpenTalkWindow();
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_PlayerChallengesKaren);
            CloseTalkWindow();
            MoveEntityYTo(ENTITY_MARY, Y(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_BAD_DREAM_WALK);
            WaitForEntityMovement(ENTITY_MARY);
            SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_BAD_DREAM_IDLE);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MARY_AFRAID);
            SetTalkNameplateCharacter(ENTITY_MARY);
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_MaryQuestionsFight);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_KAREN, FACING_UP);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_ANGRY);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_KarenOrdersMaryAway);
            CloseTalkWindow();
            MoveEntityYTo(ENTITY_MARY, Y(172), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_BAD_DREAM_WALK);
            WaitForEntityMovement(ENTITY_MARY);
            SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_BAD_DREAM_IDLE);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MARY_AFRAID);
            SetTalkNameplateCharacter(ENTITY_MARY);
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_MaryTriesToExplainRelationship);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_ANGRY);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_KarenSilencesMary);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_MARY, ENTITY_EMOTE_EXCLAMATION, FALSE);
            MoveEntityYTo(ENTITY_MARY, Y(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitFrames(30);
            SetEntityFacing(ENTITY_KAREN, FACING_LEFT);
            WaitFrames(30);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_ANGRY);
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_KarenAsksForLastWords);
            CloseTalkWindow();
            OpenTalkWindow();
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_PlayerThreatensKaren);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SICKLE_PREPARE);
            WaitFrames(2);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_1);
            WaitFrames(2);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_2);
            WaitFrames(2);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_3);
            WaitFrames(2);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_4);
            WaitFrames(2);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_5);
            WaitFrames(2);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_6);
            OpenTalkWindow();
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_PlayerUsesPureGirlyGirlAttack);
            CloseTalkWindow();
            WaitFrames(30);
            PlayBGM(AUDIO_START_WEAK, AUDIO_AMBIENCE_STORM);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SICKLE_CHARGED_SWING);
            MoveEntityXTo(ENTITY_PLAYER, X(156), ENTITY_MOVE_SPEED_5_PIXELS_PER_FRAME);
            MoveEntityXTo(ENTITY_KAREN, X(180), ENTITY_MOVE_SPEED_5_PIXELS_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_MENU_CANCEL_DUPLICATE);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_MUSIC_FESTIVAL_PERFORMANCE);
            FlashScreenColor(16, 16, 16);
            FadeOutBGM();
            MoveEntityXTo(ENTITY_PLAYER, X(248), ENTITY_MOVE_SPEED_5_PIXELS_PER_FRAME);
            MoveEntityXTo(ENTITY_KAREN, X(88), ENTITY_MOVE_SPEED_5_PIXELS_PER_FRAME);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
            SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
            WaitForEntityMovement(ENTITY_PLAYER);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SICKLE_SWING);
            WaitFrames(30);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_GESTURE);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_COLLAPSE);
            WaitFrames(90);
            FadeOutScreen(SCREEN_FADE_STYLE_MOSAIC, SCREEN_FADE_SPEED_FAST);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MARY_AFRAID);
            SetTalkNameplateCharacter(ENTITY_MARY);
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_MaryCallsPlayer);
            CloseTalkWindow();
            WaitFrames(30);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_ANGRY);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_BlondeMenace_KarenDefeatsPlayer);
            CloseTalkWindow();
            break;
        case 1:
        case 2:
            ChangeMap(MAP_CHURCH, X(184), Y(160));
            StopAllSoundSequences();
            SetEntityPosition(ENTITY_PLAYER, X(200), Y(152), FACING_DOWN);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_IDLE);
            PreparePlayerForScriptedAnimation();
            SetEntityPosition(ENTITY_THOMAS, X(168), Y(152), FACING_DOWN);
            SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
            SetEntityPosition(ENTITY_CARTER, X(184), Y(120), FACING_DOWN);
            SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
            SetEntityPosition(ENTITY_MAY, X(264), Y(195), FACING_LEFT);
            SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_IDLE);
            SetEntityPosition(ENTITY_STU, X(104), Y(195), FACING_RIGHT);
            SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
            if (GetEntityMapId(ENTITY_CLIFF) == MAP_CHURCH)
            {
                MoveEntityOffMap(ENTITY_CLIFF);
            }
            if (GetEntityMapId(ENTITY_DOCTOR) == MAP_CHURCH)
            {
                MoveEntityOffMap(ENTITY_DOCTOR);
            }
            if (GetEntityMapId(ENTITY_DUKE) == MAP_CHURCH)
            {
                MoveEntityOffMap(ENTITY_DUKE);
            }
            if (GetEntityMapId(ENTITY_MANNA) == MAP_CHURCH)
            {
                MoveEntityOffMap(ENTITY_MANNA);
            }
            if (GetEntityMapId(ENTITY_POPURI) == MAP_CHURCH)
            {
                MoveEntityOffMap(ENTITY_POPURI);
            }
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_CEREMONIAL_CHIME);
            WaitFrames(60 * 3);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_CEREMONIAL_CHIME);
            WaitFrames(60 * 3);
            PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_WEDDING);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_MarryMayor_CarterWeddingVow);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
            SetEntityFacing(ENTITY_THOMAS, FACING_RIGHT);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_MarryMayor_ThomasPromisesHappiness);
            CloseTalkWindow();
            MoveEntityXTo(ENTITY_THOMAS, X(184), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_WALK);
            WaitForEntityMovement(ENTITY_THOMAS);
            SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
            FadeOutScreen(SCREEN_FADE_STYLE_MOSAIC, SCREEN_FADE_SPEED_FAST);
            break;
        case 3:
        case 4:
        case 5:
            ChangeMap(MAP_HARVEST_SPRITES_HUT, X(120), Y(208));
            StopAllSoundSequences();
            SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            PreparePlayerForScriptedAnimation();
            var_1 = 0;
            do
            {
                switch (var_1)
                {
                    case 0:
                        var_2 = ENTITY_STAID;
                        var_3 = ANIMATION_STAID_IDLE;
                        break;
                    case 1:
                        var_2 = ENTITY_NAPPY;
                        var_3 = ANIMATION_NAPPY_IDLE;
                        break;
                    case 2:
                        var_2 = ENTITY_BOLD;
                        var_3 = ANIMATION_BOLD_IDLE;
                        break;
                    case 3:
                        var_2 = ENTITY_CHEF;
                        var_3 = ANIMATION_CHEF_IDLE;
                        break;
                    case 4:
                        var_2 = ENTITY_AQUA;
                        var_3 = ANIMATION_AQUA_IDLE;
                        break;
                    case 5:
                        var_2 = ENTITY_HOGGY;
                        var_3 = ANIMATION_HOGGY_IDLE;
                        break;
                    case 6:
                        var_2 = ENTITY_TIMID;
                        var_3 = ANIMATION_TIMID_IDLE;
                        break;
                }
                SetEntityPosition(var_2, X(90 + var_1 * 10), Y(140), FACING_DOWN);
                SetEntityAnimation(var_2, var_3);
                var_1 = var_1 + 1;
            }
            while (var_1 < 7);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            WaitFrames(30);
            var_1 = 0;
            do
            {
                switch (var_1)
                {
                    case 0:
                        var_2 = ENTITY_STAID;
                        var_4 = TALK_PORTRAIT_STAID_NORMAL;
                        break;
                    case 1:
                        var_2 = ENTITY_NAPPY;
                        var_4 = TALK_PORTRAIT_NAPPY_NORMAL;
                        break;
                    case 2:
                        var_2 = ENTITY_BOLD;
                        var_4 = TALK_PORTRAIT_BOLD_NORMAL;
                        break;
                    case 3:
                        var_2 = ENTITY_CHEF;
                        var_4 = TALK_PORTRAIT_CHEF_NORMAL;
                        break;
                    case 4:
                        var_2 = ENTITY_AQUA;
                        var_4 = TALK_PORTRAIT_AQUA_NORMAL;
                        break;
                    case 5:
                        var_2 = ENTITY_HOGGY;
                        var_4 = TALK_PORTRAIT_HOGGY_NORMAL;
                        break;
                    case 6:
                        var_2 = ENTITY_TIMID;
                        var_4 = TALK_PORTRAIT_TIMID_NORMAL;
                        break;
                }
                OpenTalkWindow();
                SetTalkPortrait(var_4);
                SetTalkNameplateCharacter(var_2);
                if (var_1 == 0)
                {
                    ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_SpritesFusion_StaidCallsTogether);
                }
                else
                {
                    ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_SpritesFusion_OtherSpritesCallTogether);
                }
                CloseTalkWindow();
                var_1 = var_1 + 1;
            }
            while (var_1 < 7);
            MoveEntityXTo(ENTITY_STAID, X(120), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
            MoveEntityXTo(ENTITY_TIMID, X(120), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
            MoveEntityYTo(ENTITY_NAPPY, Y(145), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
            MoveEntityYTo(ENTITY_HOGGY, Y(145), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
            MoveEntityYTo(ENTITY_BOLD, Y(150), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
            MoveEntityYTo(ENTITY_AQUA, Y(150), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
            WaitFrames(20);
            MoveEntityYTo(ENTITY_CHEF, Y(148), ENTITY_MOVE_SPEED_3_PIXELS_PER_FRAME);
            MoveEntityYTo(ENTITY_TIMID, Y(155), ENTITY_MOVE_SPEED_3_PIXELS_PER_FRAME);
            MoveEntityXTo(ENTITY_NAPPY, X(130), ENTITY_MOVE_SPEED_3_PIXELS_PER_FRAME);
            MoveEntityXTo(ENTITY_HOGGY, X(110), ENTITY_MOVE_SPEED_3_PIXELS_PER_FRAME);
            MoveEntityXTo(ENTITY_BOLD, X(130), ENTITY_MOVE_SPEED_3_PIXELS_PER_FRAME);
            MoveEntityXTo(ENTITY_AQUA, X(110), ENTITY_MOVE_SPEED_3_PIXELS_PER_FRAME);
            WaitFrames(10);
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_FAST);
            SetEntityFacing(ENTITY_STAID, FACING_DOWN);
            SetEntityFacing(ENTITY_CHEF, FACING_DOWN);
            SetEntityFacing(ENTITY_TIMID, FACING_DOWN);
            SetEntityFacing(ENTITY_NAPPY, FACING_DOWN);
            SetEntityFacing(ENTITY_HOGGY, FACING_DOWN);
            SetEntityFacing(ENTITY_BOLD, FACING_DOWN);
            SetEntityFacing(ENTITY_AQUA, FACING_DOWN);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_FAST);
            WaitFrames(10);
            SetEntityPosition(ENTITY_STAID, X(120), Y(144), FACING_DOWN);
            SetEntityAnimation(ENTITY_STAID, ANIMATION_STAID_IDLE);
            WaitFrames(3);
            SetEntityPosition(ENTITY_STAID, X(120), Y(149), FACING_DOWN);
            SetEntityAnimation(ENTITY_STAID, ANIMATION_STAID_IDLE);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_SPRITE_FUSION_PULSE);
            FlashScreenColor(0, 0, 25);
            MoveEntityOffMap(ENTITY_STAID);
            SetEntityPosition(ENTITY_HOGGY, X(115), Y(147), FACING_DOWN);
            SetEntityAnimation(ENTITY_HOGGY, ANIMATION_HOGGY_IDLE);
            WaitFrames(3);
            SetEntityPosition(ENTITY_HOGGY, X(120), Y(149), FACING_DOWN);
            SetEntityAnimation(ENTITY_HOGGY, ANIMATION_HOGGY_IDLE);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_SPRITE_FUSION_PULSE);
            FlashScreenColor(25, 25, 0);
            MoveEntityOffMap(ENTITY_HOGGY);
            SetEntityPosition(ENTITY_AQUA, X(115), Y(149), FACING_DOWN);
            SetEntityAnimation(ENTITY_AQUA, ANIMATION_AQUA_IDLE);
            WaitFrames(3);
            SetEntityPosition(ENTITY_AQUA, X(120), Y(149), FACING_DOWN);
            SetEntityAnimation(ENTITY_AQUA, ANIMATION_AQUA_IDLE);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_SPRITE_FUSION_PULSE);
            FlashScreenColor(0, 10, 25);
            MoveEntityOffMap(ENTITY_AQUA);
            SetEntityPosition(ENTITY_TIMID, X(120), Y(152), FACING_DOWN);
            SetEntityAnimation(ENTITY_TIMID, ANIMATION_TIMID_IDLE);
            WaitFrames(3);
            SetEntityPosition(ENTITY_TIMID, X(120), Y(149), FACING_DOWN);
            SetEntityAnimation(ENTITY_TIMID, ANIMATION_TIMID_IDLE);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_SPRITE_FUSION_PULSE);
            FlashScreenColor(0, 25, 0);
            MoveEntityOffMap(ENTITY_TIMID);
            SetEntityPosition(ENTITY_BOLD, X(125), Y(149), FACING_DOWN);
            SetEntityAnimation(ENTITY_BOLD, ANIMATION_BOLD_IDLE);
            WaitFrames(3);
            SetEntityPosition(ENTITY_BOLD, X(120), Y(149), FACING_DOWN);
            SetEntityAnimation(ENTITY_BOLD, ANIMATION_BOLD_IDLE);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_SPRITE_FUSION_PULSE);
            FlashScreenColor(20, 0, 20);
            MoveEntityOffMap(ENTITY_BOLD);
            SetEntityPosition(ENTITY_NAPPY, X(125), Y(147), FACING_DOWN);
            SetEntityAnimation(ENTITY_NAPPY, ANIMATION_NAPPY_IDLE);
            WaitFrames(3);
            SetEntityPosition(ENTITY_NAPPY, X(120), Y(149), FACING_DOWN);
            SetEntityAnimation(ENTITY_NAPPY, ANIMATION_NAPPY_IDLE);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_SPRITE_FUSION_PULSE);
            FlashScreenColor(25, 5, 0);
            MoveEntityOffMap(ENTITY_NAPPY);
            SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(120), Y(156), FACING_DOWN);
            SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1, X(120), Y(154), FACING_DOWN);
            SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2, X(119), Y(157), FACING_DOWN);
            SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3, X(121), Y(157), FACING_DOWN);
            SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ENTITY_AUX_RENDER_DISABLED);
            SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1, ENTITY_AUX_RENDER_DISABLED);
            SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2, ENTITY_AUX_RENDER_DISABLED);
            SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3, ENTITY_AUX_RENDER_DISABLED);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_TRANSFORMATION_EFFECT_PART_1);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1, ANIMATION_TRANSFORMATION_EFFECT_PART_2);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2, ANIMATION_TRANSFORMATION_EFFECT_PART_3);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3, ANIMATION_TRANSFORMATION_EFFECT_PART_4);
            WaitFrames(10);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_SPRITE_FUSION_PULSE);
            FlashScreenColor(25, 0, 0);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_SPRITE_FUSION_FINISH);
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1);
            MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2);
            MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3);
            MoveEntityOffMap(ENTITY_CHEF);
            SetEntityPosition(ENTITY_GOURMET, X(120), Y(148), FACING_DOWN);
            SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_GOOD, FALSE);
            WaitFrames(60 * 4);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_SpritesFusion_GourmetCombinationComplete);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            break;
    }
    if (var_0 <= 5)
    {
        switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
        {
            case FARMHOUSE_UPGRADE_ORIGINAL:
                ChangeMap(MAP_FARMHOUSE, X(200), Y(76));
                SetEntityPosition(ENTITY_PLAYER, X(200), Y(NEG(46)), FACING_DOWN);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SLEEPING_IN_BED);
                break;
            case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
                ChangeMap(MAP_FARMHOUSE, X(320), Y(76));
                SetEntityPosition(ENTITY_PLAYER, X(320), Y(NEG(46)), FACING_DOWN);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SLEEPING_IN_BED);
                break;
            case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
                ChangeMap(MAP_FARMHOUSE, X(384), Y(76));
                SetEntityPosition(ENTITY_PLAYER, X(384), Y(NEG(46)), FACING_DOWN);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SLEEPING_IN_BED);
                break;
        }
        StopAllSoundSequences();
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_PlayerWakesFromDream);
        CloseTalkWindow();
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_NewYearsEve_BadDreams_PlayerReturnsToSleep);
        CloseTalkWindow();
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
