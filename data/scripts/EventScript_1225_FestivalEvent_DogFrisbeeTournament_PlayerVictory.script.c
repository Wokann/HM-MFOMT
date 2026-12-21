#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1225_FestivalEvent_DogFrisbeeTournament_PlayerVictory.h"

void EventScript_1225_FestivalEvent_DogFrisbeeTournament_PlayerVictory(void)
{
    ChangeMap(MAP_MINERAL_BEACH, X(156), Y(154));
    StopBGM();
    SetEntityPosition(ENTITY_ZACK, X(156), Y(136), FACING_DOWN);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(156), Y(154), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(140), Y(154), FACING_UP);
    SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ENTITY_AUX_RENDER_SMALL_ANIMAL);
    SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_FARM_DOG_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    StopBGM();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
    WaitFrames(60 * 4);
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_FestivalEvent_DogFrisbeeTournament_PlayerVictory_WinnerAnnouncement);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE && VarGet(VAR_FRISBEE_TOURNAMENT_POWER_BERRY_OBTAINED) == FALSE)
    {
        ObtainPowerBerry();
        VarSet(VAR_FRISBEE_TOURNAMENT_POWER_BERRY_OBTAINED, TRUE);
    }
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_VICTORY);
    WaitFrames(60 * 4);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    AddNpcFriendship(ENTITY_THOMAS, 20);
    AddNpcFriendship(ENTITY_JEFF, 20);
    AddNpcFriendship(ENTITY_SASHA, 20);
    AddNpcFriendship(ENTITY_KAI, 20);
    AddNpcFriendship(ENTITY_POPURI, 20);
    AddNpcFriendship(ENTITY_ZACK, 20);
    MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
    if (VarGet(VAR_FRISBEE_TOURNAMENT_WINS) < 100)
    {
        VarSet(VAR_FRISBEE_TOURNAMENT_WINS, VarGet(VAR_FRISBEE_TOURNAMENT_WINS) + 1);
    }
    JumpToScript(EventScript_1218_FestivalEvent_BeachDay_Closing);
}
