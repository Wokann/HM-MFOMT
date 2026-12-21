#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1211_FestivalEvent_FrisbeeTournament_Opening(void)
{
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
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
    if (GetEntityMapId(ENTITY_BASKET) == MAP_MINERAL_BEACH)
    {
        SetEntityPosition(ENTITY_BASKET, X(119), Y(405), FACING_DOWN);
    }
    if (GetEntityMapId(ENTITY_BALL) == MAP_MINERAL_BEACH)
    {
        SetEntityPosition(ENTITY_BALL, X(119 + 16), Y(405), FACING_DOWN);
    }
    EnableScriptedNpcControl();
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    VarSet(VAR_FRISBEE_TOURNAMENT_SESSION_STATE, FESTIVAL_PHASE_INITIAL);
    SetEntityEventScript(ENTITY_THOMAS, EventScript_1215_FestivalEvent_FrisbeeTournament_PreTournamentDialogue_Thomas);
    SetEntityEventScript(ENTITY_JEFF, EventScript_1213_FestivalEvent_FrisbeeTournament_PreTournamentDialogue_Jeff);
    SetEntityEventScript(ENTITY_SASHA, EventScript_1214_FestivalEvent_FrisbeeTournament_PreTournamentDialogue_Sasha);
    SetEntityEventScript(ENTITY_KAI, EventScript_1216_FestivalEvent_FrisbeeTournament_PreTournamentDialogue_Kai);
    SetEntityEventScript(ENTITY_POPURI, EventScript_1212_FestivalEvent_FrisbeeTournament_PreTournamentDialogue_Popuri);
    SetEntityEventScript(ENTITY_ZACK, EventScript_1217_FestivalEvent_FrisbeeTournament_PreTournamentDialogue_Zack);
}
