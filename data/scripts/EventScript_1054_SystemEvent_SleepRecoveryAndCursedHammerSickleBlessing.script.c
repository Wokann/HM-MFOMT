#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1054_SystemEvent_SleepRecoveryAndCursedHammerSickleBlessing.h"

void EventScript_1054_SystemEvent_SleepRecoveryAndCursedHammerSickleBlessing(void)
{
    int var_0, var_1;
    if (GetPreservedPlayerMapId() != MAP_NONE)
    {
        var_1 = VarGet(VAR_PLAYER_FATIGUE);
        if (var_1 < 50)
        {
            var_0 = FALSE;
        }
        else
        {
            var_0 = TRUE;
            if (var_1 < 70)
            {
                SetGameTime(8, 0);
                ChangePlayerStaminaAndFatigue(14, NEG(4));
            }
            else
            {
                if (var_1 < 80)
                {
                    SetGameTime(10, 0);
                    ChangePlayerStaminaAndFatigue(28, NEG(6));
                }
                else
                {
                    SetGameTime(12, 0);
                    ChangePlayerStaminaAndFatigue(42, NEG(12));
                }
            }
        }
    }
    switch (GetPreservedPlayerMapId())
    {
        case MAP_TOWN_COTTAGE:
            ChangeMap(MAP_TOWN_COTTAGE, X(103), Y(83));
            SetEntityPosition(ENTITY_PLAYER, X(103), Y(83), FACING_DOWN);
            break;
        case MAP_MOUNTAIN_COTTAGE:
            ChangeMap(MAP_MOUNTAIN_COTTAGE, X(143), Y(112));
            SetEntityPosition(ENTITY_PLAYER, X(143), Y(112), FACING_LEFT);
            break;
        case MAP_BEACH_HOUSE:
            ChangeMap(MAP_BEACH_HOUSE, X(143), Y(112));
            SetEntityPosition(ENTITY_PLAYER, X(143), Y(112), FACING_LEFT);
            break;
        default:
            PlacePlayerAtFarmhouseBed();
            break;
    }
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_TIME_PASSES);
    PreparePlayerForScriptedAnimation();
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (var_0)
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_SystemEvent_SleepRecoveryAndCursedHammerSickleBlessing_Overslept);
        CloseTalkWindow();
    }
    if (IsToolCursed(ITEM_TOOL_HAMMER_CURSED) && GetPlayerHeldToolId() == ITEM_TOOL_HAMMER_CURSED)
    {
        if (TRUE == AdvanceCursedToolEquippedDays(ITEM_TOOL_HAMMER_CURSED))
        {
            ClearPlayerHeldTool();
            SetPlayerHeldTool(ITEM_TOOL_HAMMER_BLESSED, 1);
            ShowPlayerHoldingTool(ITEM_TOOL_HAMMER_BLESSED);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
            WaitFrames(50);
            OpenTalkWindow();
            ShowTalkMessage(gText_SystemEvent_SleepRecoveryAndCursedHammerSickleBlessing_HammerCurseLifted);
            CloseTalkWindow();
        }
    }
    if (IsToolCursed(ITEM_TOOL_SICKLE_CURSED) && GetPlayerHeldToolId() == ITEM_TOOL_SICKLE_CURSED)
    {
        if (TRUE == AdvanceCursedToolEquippedDays(ITEM_TOOL_SICKLE_CURSED))
        {
            ClearPlayerHeldTool();
            SetPlayerHeldTool(ITEM_TOOL_SICKLE_BLESSED, 1);
            ShowPlayerHoldingTool(ITEM_TOOL_SICKLE_BLESSED);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
            WaitFrames(50);
            OpenTalkWindow();
            ShowTalkMessage(gText_SystemEvent_SleepRecoveryAndCursedHammerSickleBlessing_SickleCurseLifted);
            CloseTalkWindow();
        }
    }
    EatRandomMeal();
    RestorePlayerAfterScriptedAnimation();
}
