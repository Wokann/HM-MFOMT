#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0131_NPCEvent_PoultryFarmFamily_BlocksUpstairsAccess.h"

void EventScript_0131_NPCEvent_PoultryFarmFamily_BlocksUpstairsAccess(void)
{
    int var_0, var_1;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_DAY_OF_WEEK);
        if (VarGet(VAR_POPURI_KAI_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_PURPLE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_BLUE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            var_0 = FALSE;
        }
        else
        {
            if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
                var_0 = TRUE;
            }
            else
            {
                if (GetNpcFriendship(ENTITY_LILLIA) <= 200)
                {
                    var_0 = FALSE;
                }
                else
                {
                    var_0 = TRUE;
                }
            }
        }
        if (var_0 == TRUE)
        {
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_POULTRY_FARM_HOUSE_2F, X(24), Y(96));
            SetEntityPosition(ENTITY_PLAYER, X(24), Y(96), FACING_UP);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            if (VarGet(VAR_POPURI_KAI_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
            {
                if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                {
                    ShowTalkHeartIndicator(ENTITY_RICK);
                }
                SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
                SetTalkNameplateCharacter(ENTITY_RICK);
                ShowTalkMessage(gText_NPCEvent_PoultryFarmFamily_BlocksUpstairsAccess_RickAsksWhereYouAreGoing);
            }
            else
            {
                if (VarGet(VAR_RICK_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_PURPLE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_BLUE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                {
                    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_LILLIA);
                    ShowTalkMessage(gText_NPCEvent_PoultryFarmFamily_BlocksUpstairsAccess_LilliaSaysUpstairsIsNotCleaned);
                }
                else
                {
                    if (VarGet(VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                    {
                        if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            ShowTalkHeartIndicator(ENTITY_RICK);
                        }
                        SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                        SetTalkNameplateCharacter(ENTITY_RICK);
                        ShowTalkMessage(gText_NPCEvent_PoultryFarmFamily_BlocksUpstairsAccess_RickSaysUpstairsIsNotTidied);
                    }
                    else
                    {
                        if (var_1 == DAY_OF_WEEK_SUNDAY)
                        {
                            if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                            {
                                ShowTalkHeartIndicator(ENTITY_RICK);
                            }
                            SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
                            SetTalkNameplateCharacter(ENTITY_RICK);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                            ShowTalkMessage(gText_NPCEvent_PoultryFarmFamily_BlocksUpstairsAccess_RickSaysDoNotGoUpstairs);
#elif defined(REGION_US)
                            ShowTalkMessage(gText_NPCEvent_PoultryFarmFamily_BlocksUpstairsAccess_Shared_RickLilliaAndPopuriSayDoNotGoUpstairs);
#endif
                        }
                        else
                        {
                            if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
                                SetTalkNameplateCharacter(ENTITY_LILLIA);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                ShowTalkMessage(gText_NPCEvent_PoultryFarmFamily_BlocksUpstairsAccess_LilliaSaysDoNotGoUpstairs);
#elif defined(REGION_US)
                                ShowTalkMessage(gText_NPCEvent_PoultryFarmFamily_BlocksUpstairsAccess_Shared_RickLilliaAndPopuriSayDoNotGoUpstairs);
#endif
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
                                SetTalkNameplateCharacter(ENTITY_POPURI);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                ShowTalkMessage(gText_NPCEvent_PoultryFarmFamily_BlocksUpstairsAccess_PopuriSaysDoNotGoUpstairs);
#elif defined(REGION_US)
                                ShowTalkMessage(gText_NPCEvent_PoultryFarmFamily_BlocksUpstairsAccess_Shared_RickLilliaAndPopuriSayDoNotGoUpstairs);
#endif
                            }
                        }
                    }
                }
            }
            CloseTalkWindow();
            MoveEntityYTo(ENTITY_PLAYER, Y(GetEntityY(ENTITY_PLAYER) + 2), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            PanCameraTo(X(GetEntityX(ENTITY_PLAYER)), Y(GetEntityY(ENTITY_PLAYER) + 2), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
            WaitForEntityMovement(ENTITY_PLAYER);
        }
    }
}
