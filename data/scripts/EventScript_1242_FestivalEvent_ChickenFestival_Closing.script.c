#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1242_FestivalEvent_ChickenFestival_Closing.h"

void EventScript_1242_FestivalEvent_ChickenFestival_Closing(void)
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
    SetEntityPosition(ENTITY_RICK, X(170), Y(233), FACING_LEFT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    SetEntityPosition(ENTITY_BARLEY, X(140), Y(271), FACING_RIGHT);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    SetEntityPosition(ENTITY_SAIBARA, X(193), Y(155), FACING_DOWN);
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_IDLE);
    SetEntityPosition(ENTITY_DUKE, X(289), Y(224), FACING_LEFT);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    SetEntityPosition(ENTITY_THOMAS, X(88), Y(86), FACING_DOWN);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_POPURI, X(196), Y(296), FACING_UP);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(275), Y(162), FACING_LEFT);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_ChickenFestival_Closing);
    CloseTalkWindow();
    SetEntityEventScript(ENTITY_RICK, EventScript_1234_FestivalEvent_ChickenFestival_PostTournamentDialogue_Rick);
    SetEntityEventScript(ENTITY_BARLEY, EventScript_1240_FestivalEvent_ChickenFestival_PostTournamentDialogue_Barley);
    SetEntityEventScript(ENTITY_SAIBARA, EventScript_1239_FestivalEvent_ChickenFestival_PostTournamentDialogue_Saibara);
    SetEntityEventScript(ENTITY_DUKE, EventScript_1238_FestivalEvent_ChickenFestival_PostTournamentDialogue_Duke);
    SetEntityEventScript(ENTITY_THOMAS, EventScript_1237_FestivalEvent_ChickenFestival_PostTournamentDialogue_Thomas);
    SetEntityEventScript(ENTITY_POPURI, EventScript_1235_FestivalEvent_ChickenFestival_PostTournamentDialogue_Popuri);
    SetEntityEventScript(ENTITY_DOUG, EventScript_1236_FestivalEvent_ChickenFestival_PostTournamentDialogue_Doug);
}
