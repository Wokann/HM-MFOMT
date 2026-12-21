#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1344_FestivalEvent_FallHorseRace_PlayerVictory.h"

void EventScript_1344_FestivalEvent_FallHorseRace_PlayerVictory(void)
{
    ChangeMap(MAP_ROSE_SQUARE, X(220), Y(94));
    StopBGM();
    SetEntityPosition(ENTITY_THOMAS, X(220), Y(76), FACING_DOWN);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(220), Y(94), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(200), Y(98), FACING_UP);
    SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ENTITY_AUX_RENDER_LIVESTOCK);
    SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_FARM_HORSE_IDLE);
    if (GetEntityMapId(ENTITY_FARM_DOG) == MAP_ROSE_SQUARE)
    {
        SetEntityPosition(ENTITY_FARM_DOG, X(416), Y(133), FACING_DOWN);
    }
    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
    WaitFrames(60 * 4);
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FestivalEvent_FallHorseRace_PlayerVictory);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE && VarGet(VAR_FESTIVAL_HORSE_RACE_POWER_BERRY_OBTAINED) == FALSE)
    {
        ObtainPowerBerry();
        VarSet(VAR_FESTIVAL_HORSE_RACE_POWER_BERRY_OBTAINED, TRUE);
    }
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_VICTORY);
    WaitFrames(60 * 4);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    AddNpcFriendship(ENTITY_THOMAS, 20);
    AddNpcFriendship(ENTITY_BARLEY, 20);
    AddNpcFriendship(ENTITY_SAIBARA, 20);
    AddNpcFriendship(ENTITY_ZACK, 20);
    AddNpcFriendship(ENTITY_GOTZ, 20);
    AddNpcFriendship(ENTITY_GRAY, 20);
    AddNpcFriendship(ENTITY_MARY, 20);
    AddNpcFriendship(ENTITY_DOUG, 20);
    AddNpcFriendship(ENTITY_ELLI, 20);
    AddNpcFriendship(ENTITY_DOCTOR, 20);
    AddNpcFriendship(ENTITY_CARTER, 20);
    AddNpcFriendship(ENTITY_LILLIA, 20);
    AddNpcFriendship(ENTITY_RICK, 20);
    AddNpcFriendship(ENTITY_HARRIS, 20);
    AddNpcFriendship(ENTITY_DUKE, 20);
    MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
    if (VarGet(VAR_FESTIVAL_HORSE_RACE_WINS) < 100)
    {
        VarSet(VAR_FESTIVAL_HORSE_RACE_WINS, VarGet(VAR_FESTIVAL_HORSE_RACE_WINS) + 1);
    }
    JumpToScript(EventScript_1327_FestivalEvent_FallHorseRace_Competition);
}
