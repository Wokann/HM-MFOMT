#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1209_FestivalEvent_CookingFestival_Results.h"

void EventScript_1209_FestivalEvent_CookingFestival_Results(void)
{
    ChangeMap(MAP_ROSE_SQUARE, X(231), Y(142));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    SetEntityPosition(ENTITY_THOMAS, X(180), Y(102), FACING_DOWN);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_GOURMET, X(231), Y(130), FACING_DOWN);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityPosition(ENTITY_LILLIA, X(167), Y(198), FACING_UP);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(191), Y(198), FACING_UP);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    SetEntityPosition(ENTITY_ANN, X(215), Y(198), FACING_UP);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityPosition(ENTITY_KAREN, X(239), Y(198), FACING_UP);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_MANNA, X(263), Y(198), FACING_UP);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    if (VarGet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED) == TRUE)
    {
        SetEntityPosition(ENTITY_PLAYER, X(287), Y(198), FACING_UP);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Results_WeWillNowAnnounceTheWinner);
    CloseTalkWindow();
    StopBGM();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
    WaitFrames(60 * 4);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    if (VarGet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED) == TRUE && VarGet(VAR_COOKING_FESTIVAL_PLAYER_DISH_RATING) == FESTIVAL_COOKING_DISH_RATING_EXCELLENT)
    {
        ShowTalkMessage(gText_FestivalEvent_CookingFestival_Results_Player);
        CloseTalkWindow();
        WaitFrames(30);
        PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
        {
            AddMarriageCandidateLove(ENTITY_GOURMET, 3000);
        }
        AddNpcFriendship(ENTITY_THOMAS, 20);
        AddNpcFriendship(ENTITY_DOCTOR, 20);
        AddNpcFriendship(ENTITY_CARTER, 20);
        AddNpcFriendship(ENTITY_GOURMET, 20);
        AddNpcFriendship(ENTITY_ZACK, 20);
        AddNpcFriendship(ENTITY_ANN, 20);
        AddNpcFriendship(ENTITY_GOTZ, 20);
        AddNpcFriendship(ENTITY_KAREN, 20);
        AddNpcFriendship(ENTITY_DOUG, 20);
        AddNpcFriendship(ENTITY_SASHA, 20);
        AddNpcFriendship(ENTITY_MANNA, 20);
        AddNpcFriendship(ENTITY_RICK, 20);
        AddNpcFriendship(ENTITY_LILLIA, 20);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
        MoveEntityYTo(ENTITY_PLAYER, Y(170), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_PLAYER);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
        MoveEntityXTo(ENTITY_PLAYER, X(231), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_PLAYER);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        SetEntityFacing(ENTITY_PLAYER, FACING_UP);
        if (VarGet(VAR_COOKING_FESTIVAL_WINS) < 100)
        {
            VarSet(VAR_COOKING_FESTIVAL_WINS, VarGet(VAR_COOKING_FESTIVAL_WINS) + 1);
        }
    }
    else
    {
        if (VarGet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED) == TRUE && VarGet(VAR_COOKING_FESTIVAL_PLAYER_DISH_RATING) == FESTIVAL_COOKING_DISH_RATING_GREAT)
        {
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Results_Player);
            CloseTalkWindow();
            WaitFrames(30);
            PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
            if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
            {
                AddMarriageCandidateLove(ENTITY_GOURMET, 3000);
            }
            AddNpcFriendship(ENTITY_THOMAS, 20);
            AddNpcFriendship(ENTITY_DOCTOR, 20);
            AddNpcFriendship(ENTITY_CARTER, 20);
            AddNpcFriendship(ENTITY_GOURMET, 20);
            AddNpcFriendship(ENTITY_ZACK, 20);
            AddNpcFriendship(ENTITY_ANN, 20);
            AddNpcFriendship(ENTITY_GOTZ, 20);
            AddNpcFriendship(ENTITY_KAREN, 20);
            AddNpcFriendship(ENTITY_DOUG, 20);
            AddNpcFriendship(ENTITY_SASHA, 20);
            AddNpcFriendship(ENTITY_MANNA, 20);
            AddNpcFriendship(ENTITY_RICK, 20);
            AddNpcFriendship(ENTITY_LILLIA, 20);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
            MoveEntityYTo(ENTITY_PLAYER, Y(170), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
            MoveEntityXTo(ENTITY_PLAYER, X(231), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            if (VarGet(VAR_COOKING_FESTIVAL_WINS) < 100)
            {
                VarSet(VAR_COOKING_FESTIVAL_WINS, VarGet(VAR_COOKING_FESTIVAL_WINS) + 1);
            }
        }
        else
        {
            switch (RandomIntInclusive(0, 3))
            {
                case 0:
                    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Results_Doug);
                    CloseTalkWindow();
                    WaitFrames(30);
                    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
                    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_WALK);
                    MoveEntityYTo(ENTITY_DOUG, Y(170), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_DOUG);
                    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
                    SetEntityFacing(ENTITY_DOUG, FACING_RIGHT);
                    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_WALK);
                    MoveEntityXTo(ENTITY_DOUG, X(231), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_DOUG);
                    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
                    SetEntityFacing(ENTITY_DOUG, FACING_UP);
                    break;
                case 1:
                    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Results_Ann);
                    CloseTalkWindow();
                    WaitFrames(30);
                    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
                    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WALK);
                    MoveEntityYTo(ENTITY_ANN, Y(170), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_ANN);
                    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
                    SetEntityFacing(ENTITY_ANN, FACING_RIGHT);
                    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WALK);
                    MoveEntityXTo(ENTITY_ANN, X(231), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_ANN);
                    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
                    SetEntityFacing(ENTITY_ANN, FACING_UP);
                    break;
                case 2:
                    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Results_Lillia);
                    CloseTalkWindow();
                    WaitFrames(30);
                    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
                    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_WALK);
                    MoveEntityYTo(ENTITY_LILLIA, Y(170), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_LILLIA);
                    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
                    SetEntityFacing(ENTITY_LILLIA, FACING_RIGHT);
                    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_WALK);
                    MoveEntityXTo(ENTITY_LILLIA, X(231), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_LILLIA);
                    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
                    SetEntityFacing(ENTITY_LILLIA, FACING_UP);
                    break;
                case 3:
                    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Results_Manna);
                    CloseTalkWindow();
                    WaitFrames(30);
                    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
                    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_WALK);
                    MoveEntityYTo(ENTITY_MANNA, Y(170), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_MANNA);
                    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
                    SetEntityFacing(ENTITY_MANNA, FACING_LEFT);
                    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_WALK);
                    MoveEntityXTo(ENTITY_MANNA, X(231), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_MANNA);
                    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
                    SetEntityFacing(ENTITY_MANNA, FACING_UP);
                    break;
            }
        }
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Results_YourCookingWasTrulyDeliciousLet);
    CloseTalkWindow();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_VICTORY);
    WaitFrames(60 * 3);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Results_PlayerReturnsToWorkAfterFestival);
    CloseTalkWindow();
    DisableScriptedNpcControl();
    MarkNpcSpokenTo(ENTITY_THOMAS);
    MarkNpcSpokenTo(ENTITY_GOURMET);
    ClearEntityEventScript(ENTITY_THOMAS);
    ClearEntityEventScript(ENTITY_DOCTOR);
    ClearEntityEventScript(ENTITY_CARTER);
    ClearEntityEventScript(ENTITY_GOURMET);
    ClearEntityEventScript(ENTITY_ZACK);
    ClearEntityEventScript(ENTITY_ANN);
    ClearEntityEventScript(ENTITY_GOTZ);
    ClearEntityEventScript(ENTITY_KAREN);
    ClearEntityEventScript(ENTITY_DOUG);
    ClearEntityEventScript(ENTITY_SASHA);
    ClearEntityEventScript(ENTITY_MANNA);
    ClearEntityEventScript(ENTITY_RICK);
    ClearEntityEventScript(ENTITY_LILLIA);
    VarSet(VAR_COOKING_FESTIVAL_JUDGING_PHASE, FESTIVAL_PHASE_ADVANCED);
    VarSet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED, FALSE);
    PlacePlayerAtFarmhouseBed();
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    return;
}
