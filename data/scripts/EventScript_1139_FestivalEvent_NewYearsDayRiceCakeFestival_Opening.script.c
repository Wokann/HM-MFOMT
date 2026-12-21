#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1139_FestivalEvent_NewYearsDayRiceCakeFestival_Opening(void)
{
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    if (GetEntityMapId(ENTITY_BASKET) == MAP_ROSE_SQUARE)
    {
        SetEntityPosition(ENTITY_BASKET, X(416 + 16), Y(133), FACING_DOWN);
    }
    if (GetEntityMapId(ENTITY_BALL) == MAP_ROSE_SQUARE)
    {
        SetEntityPosition(ENTITY_BALL, X(416 + 32), Y(133), FACING_DOWN);
    }
    SetEntityPosition(ENTITY_THOMAS, X(220), Y(128), FACING_DOWN);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_ANN, X(156), Y(360), FACING_RIGHT);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityPosition(ENTITY_SAIBARA, X(252), Y(88), FACING_DOWN);
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_IDLE);
    SetEntityPosition(ENTITY_ELLI, X(80), Y(392), FACING_UP);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityPosition(ENTITY_MAY, X(320), Y(368), FACING_DOWN);
    SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_IDLE);
    SetEntityPosition(ENTITY_STU, X(304), Y(384), FACING_RIGHT);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(164), Y(328), FACING_DOWN);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    SetEntityPosition(ENTITY_DUKE, X(80), Y(184), FACING_DOWN);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    SetEntityPosition(ENTITY_MANNA, X(112), Y(192), FACING_LEFT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    SetEntityPosition(ENTITY_GOTZ, X(376), Y(248), FACING_LEFT);
    SetEntityAnimation(ENTITY_GOTZ, ANIMATION_GOTZ_IDLE);
    SetEntityPosition(ENTITY_ZACK, X(376), Y(360), FACING_LEFT);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(372), Y(104), FACING_DOWN);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    EnableScriptedNpcControl();
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    VarSet(VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_THOMAS, EventScript_1144_FestivalEvent_NewYearsDayFestivalDialogue_Thomas);
    SetEntityEventScript(ENTITY_ANN, EventScript_1143_FestivalEvent_NewYearsDayFestivalDialogue_Ann);
    SetEntityEventScript(ENTITY_SAIBARA, EventScript_1150_FestivalEvent_NewYearsDayFestivalDialogue_Saibara);
    SetEntityEventScript(ENTITY_ELLI, EventScript_1145_FestivalEvent_NewYearsDayFestivalDialogue_Elli);
    SetEntityEventScript(ENTITY_MAY, EventScript_1152_FestivalEvent_NewYearsDayFestivalDialogue_May);
    SetEntityEventScript(ENTITY_STU, EventScript_1146_FestivalEvent_NewYearsDayFestivalDialogue_Stu);
    SetEntityEventScript(ENTITY_DOUG, EventScript_1142_FestivalEvent_NewYearsDayFestivalDialogue_Doug);
    SetEntityEventScript(ENTITY_DUKE, EventScript_1147_FestivalEvent_NewYearsDayFestivalDialogue_Duke);
    SetEntityEventScript(ENTITY_MANNA, EventScript_1148_FestivalEvent_NewYearsDayFestivalDialogue_Manna);
    SetEntityEventScript(ENTITY_GOTZ, EventScript_1151_FestivalEvent_NewYearsDayFestivalDialogue_Gotz);
    SetEntityEventScript(ENTITY_ZACK, EventScript_1141_FestivalEvent_NewYearsDayFestivalDialogue_Zack);
    SetEntityEventScript(ENTITY_CARTER, EventScript_1149_FestivalEvent_NewYearsDayFestivalDialogue_Carter);
}
