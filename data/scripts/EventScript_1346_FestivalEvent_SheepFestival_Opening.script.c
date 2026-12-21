#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1346_FestivalEvent_SheepFestival_Opening(void)
{
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_ANIMAL_FESTIVAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_BARLEY, X(85), Y(91), FACING_DOWN);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    SetEntityPosition(ENTITY_RICK, X(130), Y(310), FACING_DOWN);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    SetEntityPosition(ENTITY_KAREN, X(90), Y(319), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_THOMAS, X(76), Y(345), FACING_RIGHT);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_MAY, X(256), Y(115), FACING_LEFT);
    SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_IDLE);
    SetEntityPosition(ENTITY_ANNA, X(220), Y(133), FACING_UP);
    SetEntityAnimation(ENTITY_ANNA, ANIMATION_ANNA_IDLE);
    SetEntityPosition(ENTITY_HARRIS, X(196), Y(92), FACING_DOWN);
    SetEntityAnimation(ENTITY_HARRIS, ANIMATION_HARRIS_IDLE);
    SetEntityPosition(ENTITY_JEFF, X(380), Y(316), FACING_LEFT);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    SetEntityPosition(ENTITY_GRAY, X(352), Y(334), FACING_UP);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    SetEntityPosition(ENTITY_GOTZ, X(354), Y(289), FACING_DOWN);
    SetEntityAnimation(ENTITY_GOTZ, ANIMATION_GOTZ_IDLE);
    SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1, X(99), Y(335), FACING_RIGHT);
    SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1, ENTITY_AUX_RENDER_LIVESTOCK);
    SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1, ANIMATION_SHEEP_IDLE);
    SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2, X(350), Y(306), FACING_RIGHT);
    SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2, ENTITY_AUX_RENDER_LIVESTOCK);
    SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2, ANIMATION_SHEEP_IDLE);
    SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3, X(222), Y(109), FACING_LEFT);
    SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3, ENTITY_AUX_RENDER_LIVESTOCK);
    SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3, ANIMATION_SHEEP_IDLE);
    if (GetEntityMapId(ENTITY_FARM_DOG) == MAP_ROSE_SQUARE)
    {
        SetEntityPosition(ENTITY_FARM_DOG, X(416), Y(133), FACING_DOWN);
    }
    if (GetEntityMapId(ENTITY_BASKET) == MAP_ROSE_SQUARE)
    {
        SetEntityPosition(ENTITY_BASKET, X(416 + 16), Y(133), FACING_DOWN);
    }
    if (GetEntityMapId(ENTITY_BALL) == MAP_ROSE_SQUARE)
    {
        SetEntityPosition(ENTITY_BALL, X(416 + 32), Y(133), FACING_DOWN);
    }
    EnableScriptedNpcControl();
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    VarSet(VAR_SHEEP_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INITIAL);
    SetEntityEventScript(ENTITY_RICK, EventScript_1347_FestivalEvent_SheepFestival_PreJudgingDialogue_Rick);
    SetEntityEventScript(ENTITY_KAREN, EventScript_1349_FestivalEvent_SheepFestival_PreJudgingDialogue_Karen);
    SetEntityEventScript(ENTITY_BARLEY, EventScript_1356_FestivalEvent_SheepFestival_StartJudgingChoice_Barley);
    SetEntityEventScript(ENTITY_MAY, EventScript_1355_FestivalEvent_SheepFestival_PreJudgingDialogue_May);
    SetEntityEventScript(ENTITY_HARRIS, EventScript_1352_FestivalEvent_SheepFestival_PreJudgingDialogue_Harris);
    SetEntityEventScript(ENTITY_ANNA, EventScript_1350_FestivalEvent_SheepFestival_PreJudgingDialogue_Anna);
    SetEntityEventScript(ENTITY_THOMAS, EventScript_1351_FestivalEvent_SheepFestival_PreJudgingDialogue_Thomas);
    SetEntityEventScript(ENTITY_GOTZ, EventScript_1354_FestivalEvent_SheepFestival_PreJudgingDialogue_Gotz);
    SetEntityEventScript(ENTITY_GRAY, EventScript_1353_FestivalEvent_SheepFestival_PreJudgingDialogue_Gray);
    SetEntityEventScript(ENTITY_JEFF, EventScript_1348_FestivalEvent_SheepFestival_PreJudgingDialogue_Jeff);
    SetEntityEventScript(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1, EventScript_1368_FestivalEvent_SheepFestival_JudgingFanfare);
    SetEntityEventScript(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2, EventScript_1368_FestivalEvent_SheepFestival_JudgingFanfare);
    SetEntityEventScript(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3, EventScript_1368_FestivalEvent_SheepFestival_JudgingFanfare);
}
