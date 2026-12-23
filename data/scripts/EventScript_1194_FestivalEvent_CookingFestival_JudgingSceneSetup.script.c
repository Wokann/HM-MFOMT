#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1194_FestivalEvent_CookingFestival_JudgingSceneSetup(void)
{
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    SetEntityPosition(ENTITY_THOMAS, X(180), Y(102), FACING_DOWN);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_GOURMET, X(220), Y(118), FACING_DOWN);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityPosition(ENTITY_SASHA, X(316), Y(294), FACING_UP);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityPosition(ENTITY_KAREN, X(284), Y(326), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_MANNA, X(316), Y(350), FACING_LEFT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    SetEntityPosition(ENTITY_GOTZ, X(116), Y(196), FACING_UP);
    SetEntityAnimation(ENTITY_GOTZ, ANIMATION_GOTZ_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(308), Y(98), FACING_DOWN);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_ZACK, X(68), Y(172), FACING_RIGHT);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    SetEntityPosition(ENTITY_LILLIA, X(100), Y(244), FACING_LEFT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(348), Y(174), FACING_LEFT);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    SetEntityPosition(ENTITY_ANN, X(320), Y(198), FACING_LEFT);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityPosition(ENTITY_RICK, X(68), Y(244), FACING_RIGHT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    SetEntityPosition(ENTITY_DOCTOR, X(148), Y(350), FACING_UP);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    if (GetEntityMapId(ENTITY_BASKET) == MAP_ROSE_SQUARE)
    {
        SetEntityPosition(ENTITY_BASKET, X(416 + 16), Y(133), FACING_DOWN);
    }
    if (GetEntityMapId(ENTITY_BALL) == MAP_ROSE_SQUARE)
    {
        SetEntityPosition(ENTITY_BALL, X(416 + 32), Y(133), FACING_DOWN);
    }
    if (GetEntityMapId(ENTITY_FARM_DOG) == MAP_ROSE_SQUARE)
    {
        SetEntityPosition(ENTITY_FARM_DOG, X(416), Y(133), FACING_DOWN);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    EnableScriptedNpcControl();
    SetEntityEventScript(ENTITY_THOMAS, EventScript_1204_FestivalEvent_CookingFestival_DishEntryAndStartJudgingChoice);
    SetEntityEventScript(ENTITY_DOCTOR, EventScript_1198_FestivalEvent_CookingFestival_PostJudgingDialogue_Doctor);
    SetEntityEventScript(ENTITY_CARTER, EventScript_1206_FestivalEvent_CookingFestival_PostJudgingDialogue_Carter);
    SetEntityEventScript(ENTITY_GOURMET, EventScript_1199_FestivalEvent_CookingFestival_PostJudgingDialogue_Gourmet);
    SetEntityEventScript(ENTITY_ZACK, EventScript_1197_FestivalEvent_CookingFestival_PostJudgingDialogue_Zack);
    SetEntityEventScript(ENTITY_ANN, EventScript_1203_FestivalEvent_CookingFestival_PostJudgingDialogue_Ann);
    SetEntityEventScript(ENTITY_GOTZ, EventScript_1207_FestivalEvent_CookingFestival_PostJudgingDialogue_Gotz);
    SetEntityEventScript(ENTITY_KAREN, EventScript_1200_FestivalEvent_CookingFestival_PostJudgingDialogue_Karen);
    SetEntityEventScript(ENTITY_DOUG, EventScript_1202_FestivalEvent_CookingFestival_PostJudgingDialogue_Doug);
    SetEntityEventScript(ENTITY_SASHA, EventScript_1201_FestivalEvent_CookingFestival_PostJudgingDialogue_Sasha);
    SetEntityEventScript(ENTITY_MANNA, EventScript_1205_FestivalEvent_CookingFestival_PostJudgingDialogue_Manna);
    SetEntityEventScript(ENTITY_RICK, EventScript_1195_FestivalEvent_CookingFestival_PostJudgingDialogue_Rick);
    SetEntityEventScript(ENTITY_LILLIA, EventScript_1196_FestivalEvent_CookingFestival_PostJudgingDialogue_Lillia);
    VarSet(VAR_COOKING_FESTIVAL_JUDGING_PHASE, FESTIVAL_PHASE_INITIAL);
}
