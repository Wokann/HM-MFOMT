#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1326_FestivalEvent_FallHorseRace_Opening(void)
{
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    SetEntityPosition(ENTITY_THOMAS, X(85), Y(91), FACING_DOWN);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_BARLEY, X(104), Y(166), FACING_RIGHT);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    SetEntityPosition(ENTITY_SAIBARA, X(88), Y(171), FACING_RIGHT);
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_IDLE);
    SetEntityPosition(ENTITY_ZACK, X(159), Y(84), FACING_DOWN);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    SetEntityPosition(ENTITY_GOTZ, X(113), Y(73), FACING_DOWN);
    SetEntityAnimation(ENTITY_GOTZ, ANIMATION_GOTZ_IDLE);
    SetEntityPosition(ENTITY_GRAY, X(78), Y(372), FACING_DOWN);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    SetEntityPosition(ENTITY_MARY, X(97), Y(386), FACING_DOWN);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(329), Y(172), FACING_LEFT);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    SetEntityPosition(ENTITY_ELLI, X(296), Y(372), FACING_UP);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityPosition(ENTITY_DOCTOR, X(353), Y(350), FACING_LEFT);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(382), Y(87), FACING_DOWN);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_LILLIA, X(332), Y(329), FACING_LEFT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityPosition(ENTITY_RICK, X(366), Y(372), FACING_LEFT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    SetEntityPosition(ENTITY_HARRIS, X(327), Y(74), FACING_DOWN);
    SetEntityAnimation(ENTITY_HARRIS, ANIMATION_HARRIS_IDLE);
    SetEntityPosition(ENTITY_DUKE, X(319), Y(138), FACING_LEFT);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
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
    VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INITIAL);
    SetEntityEventScript(ENTITY_THOMAS, EventScript_1335_FestivalEvent_FallHorseRace_SpectatorDialogue_Thomas);
    SetEntityEventScript(ENTITY_BARLEY, EventScript_1343_FestivalEvent_FallHorseRace_SpectatorDialogue_Barley);
    SetEntityEventScript(ENTITY_SAIBARA, EventScript_1341_FestivalEvent_FallHorseRace_SpectatorDialogue_Saibara);
    SetEntityEventScript(ENTITY_ZACK, EventScript_1331_FestivalEvent_FallHorseRace_SpectatorDialogue_Zack);
    SetEntityEventScript(ENTITY_GOTZ, EventScript_1342_FestivalEvent_FallHorseRace_SpectatorDialogue_Gotz);
    SetEntityEventScript(ENTITY_GRAY, EventScript_1340_FestivalEvent_FallHorseRace_SpectatorDialogue_Gray);
    SetEntityEventScript(ENTITY_MARY, EventScript_1334_FestivalEvent_FallHorseRace_SpectatorDialogue_Mary);
    SetEntityEventScript(ENTITY_DOUG, EventScript_1333_FestivalEvent_FallHorseRace_SpectatorDialogue_Doug);
    SetEntityEventScript(ENTITY_ELLI, EventScript_1336_FestivalEvent_FallHorseRace_SpectatorDialogue_Elli);
    SetEntityEventScript(ENTITY_DOCTOR, EventScript_1332_FestivalEvent_FallHorseRace_SpectatorDialogue_Doctor);
    SetEntityEventScript(ENTITY_CARTER, EventScript_1339_FestivalEvent_FallHorseRace_SpectatorDialogue_Carter);
    SetEntityEventScript(ENTITY_LILLIA, EventScript_1330_FestivalEvent_HorseRacePreRaceDialogue_Lillia);
    SetEntityEventScript(ENTITY_RICK, EventScript_1329_FestivalEvent_FallHorseRace_SpectatorDialogue_Rick);
    SetEntityEventScript(ENTITY_HARRIS, EventScript_1338_FestivalEvent_FallHorseRace_SpectatorDialogue_Harris);
    SetEntityEventScript(ENTITY_DUKE, EventScript_1337_FestivalEvent_FallHorseRace_SpectatorDialogue_Duke);
}
