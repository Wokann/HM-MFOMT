#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1218_FestivalEvent_BeachDay_Closing.h"

void EventScript_1218_FestivalEvent_BeachDay_Closing(void)
{
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    SetGameTime(18, 1);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_THOMAS, X(245), Y(178), FACING_RIGHT);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_JEFF, X(128), Y(301), FACING_RIGHT);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    SetEntityPosition(ENTITY_SASHA, X(128), Y(260), FACING_RIGHT);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityPosition(ENTITY_KAI, X(211), Y(318), FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    SetEntityPosition(ENTITY_POPURI, X(231), Y(349), FACING_RIGHT);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    SetEntityPosition(ENTITY_ZACK, X(205), Y(131), FACING_DOWN);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_BeachDay_Closing);
    CloseTalkWindow();
    SetEntityEventScript(ENTITY_THOMAS, EventScript_1222_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Thomas);
    SetEntityEventScript(ENTITY_JEFF, EventScript_1220_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Jeff);
    SetEntityEventScript(ENTITY_SASHA, EventScript_1221_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Sasha);
    SetEntityEventScript(ENTITY_KAI, EventScript_1223_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Kai);
    SetEntityEventScript(ENTITY_POPURI, EventScript_1219_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Popuri);
    SetEntityEventScript(ENTITY_ZACK, EventScript_1224_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Zack);
}
