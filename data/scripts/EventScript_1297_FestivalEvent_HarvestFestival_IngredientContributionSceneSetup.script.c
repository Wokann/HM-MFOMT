#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1297_FestivalEvent_HarvestFestival_IngredientContributionSceneSetup(void)
{
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    SetEntityPosition(ENTITY_MANNA, X(60), Y(392), FACING_RIGHT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    SetEntityPosition(ENTITY_ANNA, X(78), Y(368), FACING_DOWN);
    SetEntityAnimation(ENTITY_ANNA, ANIMATION_ANNA_IDLE);
    SetEntityPosition(ENTITY_MARY, X(262), Y(280), FACING_UP);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_IDLE);
    SetEntityPosition(ENTITY_THOMAS, X(222), Y(232), FACING_DOWN);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_SASHA, X(100), Y(392), FACING_LEFT);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityPosition(ENTITY_KAREN, X(150), Y(200), FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_ELLI, X(158), Y(160), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(362), Y(84), FACING_DOWN);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(286), Y(248), FACING_LEFT);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    SetEntityPosition(ENTITY_ANN, X(286), Y(200), FACING_DOWN);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityPosition(ENTITY_GOTZ, X(354), Y(160), FACING_LEFT);
    SetEntityAnimation(ENTITY_GOTZ, ANIMATION_GOTZ_IDLE);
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
    VarSet(VAR_HARVEST_FESTIVAL_SESSION_PHASE, HARVEST_FESTIVAL_SESSION_BEFORE_JUDGING);
    EnableScriptedNpcControl();
    SetEntityEventScript(ENTITY_THOMAS, EventScript_1316_FestivalEvent_HarvestFestival_IngredientContributionChoice_Thomas);
    SetEntityEventScript(ENTITY_ELLI, EventScript_1317_FestivalEvent_HarvestFestival_PreCookingDialogue_Elli);
    SetEntityEventScript(ENTITY_CARTER, EventScript_1319_FestivalEvent_HarvestFestival_PreCookingDialogue_Carter);
    SetEntityEventScript(ENTITY_ANN, EventScript_1313_FestivalEvent_HarvestFestival_PreCookingDialogue_Ann);
    SetEntityEventScript(ENTITY_GOTZ, EventScript_1320_FestivalEvent_HarvestFestival_PreCookingDialogue_Gotz);
    SetEntityEventScript(ENTITY_KAREN, EventScript_1310_FestivalEvent_HarvestFestival_PreCookingDialogue_Karen);
    SetEntityEventScript(ENTITY_DOUG, EventScript_1312_FestivalEvent_HarvestFestival_PreCookingDialogue_Doug);
    SetEntityEventScript(ENTITY_MARY, EventScript_1314_FestivalEvent_HarvestFestival_PreCookingDialogue_Mary);
    SetEntityEventScript(ENTITY_SASHA, EventScript_1311_FestivalEvent_HarvestFestival_PreCookingDialogue_Sasha);
    SetEntityEventScript(ENTITY_ANNA, EventScript_1315_FestivalEvent_HarvestFestival_PreCookingDialogue_Anna);
    SetEntityEventScript(ENTITY_MANNA, EventScript_1318_FestivalEvent_HarvestFestival_PreCookingDialogue_Manna);
    VarSet(VAR_HARVEST_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INITIAL);
}
