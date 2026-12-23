#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0580_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices.h"

void EventScript_0580_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6, var_7;
    if (GetEntityMapId(ENTITY_PLAYER) == MAP_MOTHERS_HILL_MIDDLE)
    {
        var_7 = VarGet(VAR_GAMECUBE_LINK_LEVEL);
        var_4 = GetPresentedItemKind();
        var_5 = GetPresentedItemId();
        var_6 = IsPresentedItemGiftWrapped();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
        {
            SetEntityPosition(ENTITY_HARVEST_GODDESS, X(GetEntityX(ENTITY_PLAYER)), Y(GetEntityY(ENTITY_PLAYER) - 16), FACING_DOWN);
        }
        else
        {
            SetEntityPosition(ENTITY_HARVEST_GODDESS, X(GetEntityX(ENTITY_PLAYER) + 16), Y(GetEntityY(ENTITY_PLAYER)), FACING_DOWN);
        }
        SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_LEVITATE);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
        {
            MoveEntityYTo(ENTITY_HARVEST_GODDESS, Y(GetEntityY(ENTITY_PLAYER) - 32), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_HARVEST_GODDESS);
        }
        else
        {
            SetEntityFacing(ENTITY_HARVEST_GODDESS, FACING_LEFT);
            MoveEntityXTo(ENTITY_HARVEST_GODDESS, X(GetEntityX(ENTITY_PLAYER) + 32), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_HARVEST_GODDESS);
        }
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        if (var_4 == HELD_ITEM_KIND_FOOD)
        {
            if (var_5 == ITEM_FOOD_QUEEN_OF_THE_NIGHT_OR_MYSTERY_FLOWER)
            {
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_HelloPlayerHowAreYouThanks);
                VarSet(VAR_QUEEN_OF_THE_NIGHT_OFFERINGS_TOWARD_PRESSED_FLOWER, VarGet(VAR_QUEEN_OF_THE_NIGHT_OFFERINGS_TOWARD_PRESSED_FLOWER) + 1);
                VarSet(VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                if (VarGet(VAR_QUEEN_OF_THE_NIGHT_OFFERINGS_TOWARD_PRESSED_FLOWER) >= 10)
                {
                    ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_TadaaaaYouveGivenMe10Of);
                    CloseTalkWindow();
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                    SetPlayerHeldArticle(ITEM_ARTICLE_GIFT_FROM_HARVEST_GODDESS);
                    VarSet(VAR_QUEEN_OF_THE_NIGHT_OFFERINGS_TOWARD_PRESSED_FLOWER, 0);
                }
                else
                {
                    switch (VarGet(VAR_QUEEN_OF_THE_NIGHT_OFFERINGS_TOWARD_PRESSED_FLOWER))
                    {
                        case 1:
                            SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_SpecialOfferingRewardCountdown_9);
                            break;
                        case 2:
                            SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_SpecialOfferingRewardCountdown_8);
                            break;
                        case 3:
                            SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_SpecialOfferingRewardCountdown_7);
                            break;
                        case 4:
                            SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_SpecialOfferingRewardCountdown_6);
                            break;
                        case 5:
                            SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_SpecialOfferingRewardCountdown_5);
                            break;
                        case 6:
                            SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_SpecialOfferingRewardCountdown_4);
                            break;
                        case 7:
                            SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_SpecialOfferingRewardCountdown_3);
                            break;
                        case 8:
                            SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_SpecialOfferingRewardCountdown_2);
                            break;
                        case 9:
                            SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_SpecialOfferingRewardCountdown_1);
                            break;
                    }
                    ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_WowThisOfferingIsVeryUnusual);
                    CloseTalkWindow();
                }
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_Bye);
                CloseTalkWindow();
                MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
                MarkNpcGifted(ENTITY_HARVEST_GODDESS);
                AddNpcFriendship(ENTITY_HARVEST_GODDESS, 9);
                SetEntityFacing(ENTITY_HARVEST_GODDESS, FACING_DOWN);
                SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_LEVITATE);
                if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
                {
                    MoveEntityYTo(ENTITY_HARVEST_GODDESS, Y(GetEntityY(ENTITY_PLAYER) - 100), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                }
                else
                {
                    SetEntityFacing(ENTITY_HARVEST_GODDESS, FACING_LEFT);
                    MoveEntityXTo(ENTITY_HARVEST_GODDESS, X(GetEntityX(ENTITY_PLAYER) + 100), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                }
                SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_LEVITATE);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                WaitFrames(30);
                MoveEntityOffMap(ENTITY_HARVEST_GODDESS);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                return;
            }
        }
        if (VarGet(VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED)
        {
            if (IsCharacterBirthdayToday(ENTITY_HARVEST_GODDESS) == TRUE)
            {
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_FirstOfferingOnGoddessBirthdayGreeting);
            }
            else
            {
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_FirstRegularOfferingGreeting);
            }
            VarSet(VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        else
        {
            if (IsCharacterBirthdayToday(ENTITY_HARVEST_GODDESS) == TRUE)
            {
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_RepeatOfferingOnGoddessBirthdayGreeting);
            }
            else
            {
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_RepeatRegularOfferingGreeting);
            }
        }
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_DoYouWantToCommunicateWith);
        var_0 = Show2TalkChoices(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_Yes, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_No);
        switch (var_0)
        {
            case CHOICE_OPTION_1:
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                if (HasReachedHundredMillionG() == TRUE && VarGet(VAR_GAMECUBE_LINK_HUNDRED_MILLION_G_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_HUNDRED_MILLION_G);
                    VarSet(VAR_GAMECUBE_LINK_HUNDRED_MILLION_G_MILESTONE_RECORDED, TRUE);
                }
                if (HasRequiredVillagerFriendship() == TRUE && VarGet(VAR_GAMECUBE_LINK_VILLAGER_FRIENDSHIP_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_VILLAGER_FRIENDSHIP);
                    VarSet(VAR_GAMECUBE_LINK_VILLAGER_FRIENDSHIP_MILESTONE_RECORDED, TRUE);
                }
                if (HasShippedOneOfEachCrop() == TRUE && VarGet(VAR_GAMECUBE_LINK_ALL_CROPS_SHIPPED_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_ALL_CROPS_SHIPPED);
                    VarSet(VAR_GAMECUBE_LINK_ALL_CROPS_SHIPPED_MILESTONE_RECORDED, TRUE);
                }
                if (AllAnimalsHaveHighAffection() == TRUE && VarGet(VAR_GAMECUBE_LINK_FARM_ANIMAL_AFFECTION_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_FARM_ANIMAL_AFFECTION);
                    VarSet(VAR_GAMECUBE_LINK_FARM_ANIMAL_AFFECTION_MILESTONE_RECORDED, TRUE);
                }
                if (HasShippedOneOfEachMineral() == TRUE && VarGet(VAR_GAMECUBE_LINK_ALL_MINERALS_SHIPPED_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_ALL_MINERALS_SHIPPED);
                    VarSet(VAR_GAMECUBE_LINK_ALL_MINERALS_SHIPPED_MILESTONE_RECORDED, TRUE);
                }
                if (HasCaughtEveryFishSpecies() == TRUE && VarGet(VAR_GAMECUBE_LINK_ALL_FISH_SPECIES_CAUGHT_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_ALL_FISH_SPECIES_CAUGHT);
                    VarSet(VAR_GAMECUBE_LINK_ALL_FISH_SPECIES_CAUGHT_MILESTONE_RECORDED, TRUE);
                }
                if (VarGet(VAR_PLAYER_STEP_COUNT) >= 1000000 && VarGet(VAR_GAMECUBE_LINK_ONE_MILLION_STEPS_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_ONE_MILLION_STEPS);
                    VarSet(VAR_GAMECUBE_LINK_ONE_MILLION_STEPS_MILESTONE_RECORDED, TRUE);
                }
                if (VarGet(VAR_YEAR) >= 50 && VarGet(VAR_GAMECUBE_LINK_FIFTY_YEARS_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_FIFTY_YEARS_PLAYED);
                    VarSet(VAR_GAMECUBE_LINK_FIFTY_YEARS_MILESTONE_RECORDED, TRUE);
                }
                if (GetTotalFishCaught() >= 10000 && VarGet(VAR_GAMECUBE_LINK_TEN_THOUSAND_FISH_CAUGHT_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_TEN_THOUSAND_FISH_CAUGHT);
                    VarSet(VAR_GAMECUBE_LINK_TEN_THOUSAND_FISH_CAUGHT_MILESTONE_RECORDED, TRUE);
                }
                if (HasGoldenLumberOnFarm() == TRUE && VarGet(VAR_GAMECUBE_LINK_GOLDEN_LUMBER_ON_FARM_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_GOLDEN_LUMBER_ON_FARM);
                    VarSet(VAR_GAMECUBE_LINK_GOLDEN_LUMBER_ON_FARM_MILESTONE_RECORDED, TRUE);
                }
                if (VarGet(VAR_COTTAGE_MOUNTAIN_OWNED) == TRUE && VarGet(VAR_COTTAGE_MOUNTAIN_OWNED) == TRUE && VarGet(VAR_COTTAGE_SEASIDE_OWNED) == TRUE && VarGet(VAR_GAMECUBE_LINK_MOUNTAIN_AND_SEASIDE_COTTAGES_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_MOUNTAIN_AND_SEASIDE_COTTAGES_BUILT);
                    VarSet(VAR_GAMECUBE_LINK_MOUNTAIN_AND_SEASIDE_COTTAGES_MILESTONE_RECORDED, TRUE);
                }
                if (HasObtainedMythicTool() == TRUE && VarGet(VAR_GAMECUBE_LINK_MYTHIC_TOOL_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_MYTHIC_TOOL_OBTAINED);
                    VarSet(VAR_GAMECUBE_LINK_MYTHIC_TOOL_MILESTONE_RECORDED, TRUE);
                }
                if (VarGet(VAR_FRISBEE_TOURNAMENT_WINS) >= 10 && VarGet(VAR_GAMECUBE_LINK_TEN_FRISBEE_WINS_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_TEN_FRISBEE_TOURNAMENT_WINS);
                    VarSet(VAR_GAMECUBE_LINK_TEN_FRISBEE_WINS_MILESTONE_RECORDED, TRUE);
                }
                if (VarGet(VAR_FESTIVAL_HORSE_RACE_WINS) >= 10 && VarGet(VAR_GAMECUBE_LINK_TEN_FESTIVAL_HORSE_RACE_WINS_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_TEN_FESTIVAL_HORSE_RACE_WINS);
                    VarSet(VAR_GAMECUBE_LINK_TEN_FESTIVAL_HORSE_RACE_WINS_MILESTONE_RECORDED, TRUE);
                }
                if (VarGet(VAR_CHICKEN_FESTIVAL_WINS) >= 10 && VarGet(VAR_GAMECUBE_LINK_TEN_CHICKEN_FESTIVAL_WINS_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_TEN_CHICKEN_FESTIVAL_WINS);
                    VarSet(VAR_GAMECUBE_LINK_TEN_CHICKEN_FESTIVAL_WINS_MILESTONE_RECORDED, TRUE);
                }
                if (VarGet(VAR_COW_FESTIVAL_WINS) >= 10 && VarGet(VAR_GAMECUBE_LINK_TEN_COW_FESTIVAL_WINS_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_TEN_COW_FESTIVAL_WINS);
                    VarSet(VAR_GAMECUBE_LINK_TEN_COW_FESTIVAL_WINS_MILESTONE_RECORDED, TRUE);
                }
                if (VarGet(VAR_SHEEP_FESTIVAL_WINS) >= 10 && VarGet(VAR_GAMECUBE_LINK_TEN_SHEEP_FESTIVAL_WINS_MILESTONE_RECORDED) == FALSE)
                {
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_TEN_SHEEP_FESTIVAL_WINS);
                    VarSet(VAR_GAMECUBE_LINK_TEN_SHEEP_FESTIVAL_WINS_MILESTONE_RECORDED, TRUE);
                }
                switch (RunGameCubeLink())
                {
                    case GAMECUBE_LINK_RESULT_SUCCESS:
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_VAN_INTRODUCTION_AND_ALBUM_PROGRESS) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_VAN_INTRODUCTION_AVAILABLE, TRUE);
                            if (!AreAllVanAlbumsAvailable())
                            {
                                VarSet(VAR_GAMECUBE_LINK_VAN_ALBUM_UNLOCK_DIALOGUE_PENDING, TRUE);
                            }
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_LOU_OR_RUBY_INTRODUCTION_AND_RECIPE_PROGRESS) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_LOU_OR_RUBY_INTRODUCTION_AVAILABLE, TRUE);
                            VarSet(VAR_GAMECUBE_LINK_UPDATE_IN_PROGRESS, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPE_UNLOCKS_PENDING) < 10)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPE_UNLOCKS_PENDING, VarGet(VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPE_UNLOCKS_PENDING) + 1);
                            }
                            VarSet(VAR_GAMECUBE_LINK_UPDATE_IN_PROGRESS, FALSE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_PLAYER_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_TAKAKURA_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_ROMANA_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_LUMINA_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_SEBASTIAN_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_WALLY_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_CHRIS_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_HUGH_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_GRANT_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_SAMANTHA_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_KATE_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_GALEN_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_NINA_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_DARYL_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_GUSTAFA_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_CODY_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_KASSEY_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_PATRICK_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_MURREY_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_TIM_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_LOU_OR_RUBY_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_NAMI_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_ROCK_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_GRIFFIN_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_MUFFY_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_CARTER_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_FLORA_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_VESTA_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_MARLIN_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_CELIA_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_HARDY_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_VAN_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_MOOKY_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_NAK_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_NIC_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_AWL_FLAK_PROFILE_PROGRESS) == TRUE)
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL) <= AWL_PROFILE_LEVEL_2)
                            {
                                VarSet(VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL, VarGet(VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL) + 1);
                                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                                {
                                    VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                                }
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_VAN_DIALOGUE_UPDATE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_VAN_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_LOU_OR_RUBY_DIALOGUE_UPDATE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_LOU_OR_RUBY_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_ELLEN_DIALOGUE_UPDATE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_ELLEN_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_BARLEY_DIALOGUE_UPDATE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_BARLEY_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_RICK_DIALOGUE_UPDATE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_RICK_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_THOMAS_DIALOGUE_UPDATE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_JEFF_DIALOGUE_UPDATE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_JEFF_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_CARTER_DIALOGUE_UPDATE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_CARTER_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_GOTZ_DIALOGUE_UPDATE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_GOTZ_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_HARVEST_SPRITES_DIALOGUE_UPDATE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_THOMAS_COOKING_RECORD_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_HARRIS_MURREY_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_HARRIS_MURREY_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_CARTER_STRANGE_FOREST_CREATURE_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_CARTER_STRANGE_FOREST_CREATURE_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_STU_VALLEY_LIZARD_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_STU_VALLEY_LIZARD_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_BASIL_TARTAN_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_BASIL_TARTAN_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_SASHA_HUGH_TRACK_RECORD_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_SASHA_HUGH_TRACK_RECORD_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_ZACK_TAKAKURA_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_ZACK_TAKAKURA_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_JEFF_CODY_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_JEFF_CODY_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_BARLEY_LAND_TURTLE_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_BARLEY_LAND_TURTLE_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_LILLIA_CHIHUAHUA_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_LILLIA_CHIHUAHUA_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_DOUG_GRIFFIN_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_DOUG_GRIFFIN_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_MAY_MOVING_TEDDY_BEAR_DIALOGUE) == FALSE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_MAY_MOVING_TEDDY_BEAR_DIALOGUE_PENDING, FALSE);
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_VAN_DIALOGUE_UPDATE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_VAN_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_LOU_OR_RUBY_DIALOGUE_UPDATE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_LOU_OR_RUBY_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_ELLEN_DIALOGUE_UPDATE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_ELLEN_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_BARLEY_DIALOGUE_UPDATE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_BARLEY_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_RICK_DIALOGUE_UPDATE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_RICK_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_THOMAS_DIALOGUE_UPDATE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_JEFF_DIALOGUE_UPDATE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_JEFF_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_CARTER_DIALOGUE_UPDATE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_CARTER_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_GOTZ_DIALOGUE_UPDATE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_GOTZ_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_HARVEST_SPRITES_DIALOGUE_UPDATE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_THOMAS_COOKING_RECORD_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_HARRIS_MURREY_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_HARRIS_MURREY_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_CARTER_STRANGE_FOREST_CREATURE_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_CARTER_STRANGE_FOREST_CREATURE_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_STU_VALLEY_LIZARD_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_STU_VALLEY_LIZARD_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_BASIL_TARTAN_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_BASIL_TARTAN_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_SASHA_HUGH_TRACK_RECORD_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_SASHA_HUGH_TRACK_RECORD_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_ZACK_TAKAKURA_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_ZACK_TAKAKURA_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_JEFF_CODY_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_JEFF_CODY_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_BARLEY_LAND_TURTLE_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_BARLEY_LAND_TURTLE_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_LILLIA_CHIHUAHUA_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_LILLIA_CHIHUAHUA_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_DOUG_GRIFFIN_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_DOUG_GRIFFIN_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasReceivedLinkMilestone(RECEIVED_LINK_MILESTONE_MAY_MOVING_TEDDY_BEAR_DIALOGUE) == TRUE)
                        {
                            VarSet(VAR_GAMECUBE_LINK_MAY_MOVING_TEDDY_BEAR_DIALOGUE_PENDING, TRUE);
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) < 158)
                            {
                                VarSet(VAR_GAMECUBE_LINK_LEVEL, VarGet(VAR_GAMECUBE_LINK_LEVEL) + 1);
                            }
                        }
                        if (HasLocalLinkMilestone(LOCAL_LINK_MILESTONE_VAN_ALBUM_PROGRESS) == TRUE)
                        {
                            ClearLocalLinkMilestone(LOCAL_LINK_MILESTONE_VAN_ALBUM_PROGRESS);
                        }
                        if (HasLocalLinkMilestone(LOCAL_LINK_MILESTONE_LOU_OR_RUBY_RECIPE_PROGRESS) == TRUE)
                        {
                            ClearLocalLinkMilestone(LOCAL_LINK_MILESTONE_LOU_OR_RUBY_RECIPE_PROGRESS);
                        }
                        if (HasLocalLinkMilestone(LOCAL_LINK_MILESTONE_TEN_COOKING_FESTIVAL_WINS) == TRUE)
                        {
                            ClearLocalLinkMilestone(LOCAL_LINK_MILESTONE_TEN_COOKING_FESTIVAL_WINS);
                        }
                    case GAMECUBE_LINK_RESULT_CANCELED_OR_FAILED:
                    case GAMECUBE_LINK_RESULT_INCOMPATIBLE_SAVE_DATA:
                        break;
                }
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_CurrentLinkLevel);
                ClearTalkNameplate();
                ClearTalkPortrait();
                switch (VarGet(VAR_GAMECUBE_LINK_LEVEL))
                {
                    case 0:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_00FilledStars);
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_01FilledStars);
                        break;
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_02FilledStars);
                        break;
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_03FilledStars);
                        break;
                    case 16:
                    case 17:
                    case 18:
                    case 19:
                    case 20:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_04FilledStars);
                        break;
                    case 21:
                    case 22:
                    case 23:
                    case 24:
                    case 25:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_05FilledStars);
                        break;
                    case 26:
                    case 27:
                    case 28:
                    case 29:
                    case 30:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_06FilledStars);
                        break;
                    case 31:
                    case 32:
                    case 33:
                    case 34:
                    case 35:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_07FilledStars);
                        break;
                    case 36:
                    case 37:
                    case 38:
                    case 39:
                    case 40:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_08FilledStars);
                        break;
                    case 41:
                    case 42:
                    case 43:
                    case 44:
                    case 45:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_09FilledStars);
                        break;
                    case 46:
                    case 47:
                    case 48:
                    case 49:
                    case 50:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_10FilledStars);
                        break;
                    case 51:
                    case 52:
                    case 53:
                    case 54:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_11FilledStars);
                        break;
                    case 55:
                    case 56:
                    case 57:
                    case 58:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_12FilledStars);
                        break;
                    case 59:
                    case 60:
                    case 61:
                    case 62:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_13FilledStars);
                        break;
                    case 63:
                    case 64:
                    case 65:
                    case 66:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_14FilledStars);
                        break;
                    case 67:
                    case 68:
                    case 69:
                    case 70:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_15FilledStars);
                        break;
                    case 71:
                    case 72:
                    case 73:
                    case 74:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_16FilledStars);
                        break;
                    case 75:
                    case 76:
                    case 77:
                    case 78:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_17FilledStars);
                        break;
                    case 79:
                    case 80:
                    case 81:
                    case 82:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_18FilledStars);
                        break;
                    case 83:
                    case 84:
                    case 85:
                    case 86:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_19FilledStars);
                        break;
                    case 87:
                    case 88:
                    case 89:
                    case 90:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_20FilledStars);
                        break;
                    case 91:
                    case 92:
                    case 93:
                    case 94:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_21FilledStars);
                        break;
                    case 95:
                    case 96:
                    case 97:
                    case 98:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_22FilledStars);
                        break;
                    case 99:
                    case 100:
                    case 101:
                    case 102:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_23FilledStars);
                        break;
                    case 103:
                    case 104:
                    case 105:
                    case 106:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_24FilledStars);
                        break;
                    case 107:
                    case 108:
                    case 109:
                    case 110:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_25FilledStars);
                        break;
                    case 111:
                    case 112:
                    case 113:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_26FilledStars);
                        break;
                    case 114:
                    case 115:
                    case 116:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_27FilledStars);
                        break;
                    case 117:
                    case 118:
                    case 119:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_28FilledStars);
                        break;
                    case 120:
                    case 121:
                    case 122:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_29FilledStars);
                        break;
                    case 123:
                    case 124:
                    case 125:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_30FilledStars);
                        break;
                    case 126:
                    case 127:
                    case 128:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_31FilledStars);
                        break;
                    case 129:
                    case 130:
                    case 131:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_32FilledStars);
                        break;
                    case 132:
                    case 133:
                    case 134:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_33FilledStars);
                        break;
                    case 135:
                    case 136:
                    case 137:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_34FilledStars);
                        break;
                    case 138:
                    case 139:
                    case 140:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_35FilledStars);
                        break;
                    case 141:
                    case 142:
                    case 143:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_36FilledStars);
                        break;
                    case 144:
                    case 145:
                    case 146:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_37FilledStars);
                        break;
                    case 147:
                    case 148:
                    case 149:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_38FilledStars);
                        break;
                    case 150:
                    case 151:
                    case 152:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_39FilledStars);
                        break;
                    case 153:
                    case 154:
                    case 155:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_40FilledStars);
                        break;
                    case 156:
                    case 157:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_41FilledStars);
                        break;
                    case 158:
                        ShowInstantTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkStrengthMeter_42FilledStars);
                        break;
                }
                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ThatsAboutIt);
                if (VarGet(VAR_GAMECUBE_LINK_LEVEL) - var_7 <= 0)
                {
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ThereIsNothingNewRightNow);
                }
                else
                {
                    if (VarGet(VAR_GAMECUBE_LINK_LEVEL) - var_7 < 4)
                    {
                        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkUnlocksFewEvents);
                    }
                    else
                    {
                        if (VarGet(VAR_GAMECUBE_LINK_LEVEL) - var_7 < 11)
                        {
                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkUnlocksSomeEvents);
                        }
                        else
                        {
                            if (VarGet(VAR_GAMECUBE_LINK_LEVEL) - var_7 < 21)
                            {
                                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkUnlocksManyEvents);
                            }
                            else
                            {
                                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkUnlocksVeryManyEvents);
                            }
                        }
                    }
                }
                if (VarGet(VAR_COTTAGE_SEASIDE_OWNED) == FALSE)
                {
                    if (VarGet(VAR_GAMECUBE_LINK_LEVEL) == 158)
                    {
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkUnlocksSeasideCottage);
                        BuildSeasideCottage();
                    }
                }
                break;
            case CHOICE_OPTION_2:
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LinkDeclined);
                break;
        }
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        if (VarGet(VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE) == 10 && VarGet(VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY) != TRUE)
        {
            if (VarGet(VAR_HARVEST_GODDESS_TEN_OFFERINGS_POWER_BERRY_STATE) != EVENT_LIFECYCLE_COMPLETED)
            {
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_TenOfferingsPowerBerryReward);
                CloseTalkWindow();
                PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                ObtainPowerBerry();
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_IWontBeGivingYouAny);
                VarSet(VAR_HARVEST_GODDESS_TEN_OFFERINGS_POWER_BERRY_STATE, EVENT_LIFECYCLE_COMPLETED);
            }
            else
            {
                if (VarGet(VAR_HARVEST_GODDESS_TEN_OFFERINGS_MATCHMAKING_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED)
                {
                    ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_TenOfferingsMatchmakingWishOffer);
                    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_OhISeeYouAreAlready);
                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                        SetPlayerHeldFood(ITEM_FOOD_RELAX_TEA_LEAVES);
                        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ComeAgainAnyTime);
                        VarSet(VAR_HARVEST_GODDESS_TEN_OFFERINGS_MATCHMAKING_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                    }
                    else
                    {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        var_0 = Show2TalkChoices(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ChoiceHasRomanticInterest, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ChoiceHasNoRomanticInterest);
#elif defined(REGION_US)
                        var_0 = Show2TalkChoices(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_Yes, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_No);
#endif
                        switch (var_0)
                        {
                            case CHOICE_OPTION_1:
                                VarSet(VAR_HARVEST_GODDESS_TEN_OFFERINGS_MATCHMAKING_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ChooseRomanticInterest);
                                var_0 = Show6TalkChoices(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_Doctor, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_Gray, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_Kai, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_Cliff, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_Rick, gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_Kappa);
                                switch (var_0)
                                {
                                    case CHOICE_OPTION_1:
                                        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_OhDoctor);
                                        if (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                        {
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_DoctorIsMarriedToElliAlready);
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                                            SetPlayerHeldFood(ITEM_FOOD_RELAX_TEA_LEAVES);
                                            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ComeAgainAnyTime);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_OkayThenIWillRaiseDoctors);
                                            CloseTalkWindow();
                                            SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_IDLE);
                                            WaitFrames(10);
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_SLOW);
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_SLOW);
                                            SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_IDLE);
                                            AddMarriageCandidateLove(ENTITY_DOCTOR, 3000);
                                            OpenTalkWindow();
                                            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_MatchmakingComplete);
                                        }
                                        break;
                                    case CHOICE_OPTION_2:
                                        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_OhGray);
                                        if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                        {
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_GrayIsMarriedToMaryAlready);
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                                            SetPlayerHeldFood(ITEM_FOOD_RELAX_TEA_LEAVES);
                                            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ComeAgainAnyTime);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_OkayThenIWillRaiseGrays);
                                            CloseTalkWindow();
                                            SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_IDLE);
                                            WaitFrames(10);
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_SLOW);
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_SLOW);
                                            SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_IDLE);
                                            AddMarriageCandidateLove(ENTITY_GRAY, 3000);
                                            OpenTalkWindow();
                                            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_MatchmakingComplete);
                                        }
                                        break;
                                    case CHOICE_OPTION_3:
                                        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_OhKai);
                                        if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                        {
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_KaiIsMarriedToPopuriAlready);
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                                            SetPlayerHeldFood(ITEM_FOOD_RELAX_TEA_LEAVES);
                                            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ComeAgainAnyTime);
#elif defined(REGION_US)
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_KaiAlreadyMarriedAlternativeRewardFarewell);
#endif
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_OkayThenIWillRaiseKais);
                                            CloseTalkWindow();
                                            SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_IDLE);
                                            WaitFrames(10);
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_SLOW);
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_SLOW);
                                            SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_IDLE);
                                            AddMarriageCandidateLove(ENTITY_KAI, 3000);
                                            OpenTalkWindow();
                                            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_MatchmakingComplete);
                                        }
                                        break;
                                    case CHOICE_OPTION_4:
                                        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_OhCliff);
                                        if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                        {
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_CliffIsMarriedToAnnAlready);
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                                            SetPlayerHeldFood(ITEM_FOOD_RELAX_TEA_LEAVES);
                                            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ComeAgainAnyTime);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_OkayThenIWillRaiseCliffs);
                                            CloseTalkWindow();
                                            SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_IDLE);
                                            WaitFrames(10);
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_SLOW);
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_SLOW);
                                            SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_IDLE);
                                            AddMarriageCandidateLove(ENTITY_CLIFF, 3000);
                                            OpenTalkWindow();
                                            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_MatchmakingComplete);
                                        }
                                        break;
                                    case CHOICE_OPTION_5:
                                        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_OhRick);
                                        if (VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                        {
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_RickIsMarriedToKarenAlready);
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                                            SetPlayerHeldFood(ITEM_FOOD_RELAX_TEA_LEAVES);
                                            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ComeAgainAnyTime);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_OkayThenIWillRaiseRicks);
                                            CloseTalkWindow();
                                            SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_IDLE);
                                            WaitFrames(10);
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_SLOW);
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_SLOW);
                                            SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_IDLE);
                                            AddMarriageCandidateLove(ENTITY_RICK, 3000);
                                            OpenTalkWindow();
                                            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_MatchmakingComplete);
                                        }
                                        break;
                                    case CHOICE_OPTION_6:
                                        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_WowYouLikeTheKappaI);
                                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                                        SetPlayerHeldFood(ITEM_FOOD_RELAX_TEA_LEAVES);
                                        AddMarriageCandidateLove(ENTITY_KAPPA, 3000);
                                        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ComeAgainAnyTime);
                                        VarSet(VAR_HARVEST_GODDESS_CHOSEN_AS_FAVORITE_VALUE, HIDDEN_MARRIAGE_CANDIDATE_KAPPA);
                                        break;
                                }
                                break;
                            case CHOICE_OPTION_2:
                                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ReallyYouDontLikeAnyOf);
                                break;
                        }
                    }
                }
                else
                {
                    ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LaterTenOfferingWhiteGrassReward);
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                    SetPlayerHeldFood(ITEM_FOOD_WHITE_GRASS);
                    SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_WhiteGrassRewardFarewell);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ComeAgainAnyTime);
#endif
                }
            }
        }
        switch (var_4)
        {
            case HELD_ITEM_KIND_FOOD:
                switch (var_5)
                {
                    case ITEM_FOOD_QUEEN_OF_THE_NIGHT_OR_MYSTERY_FLOWER:
                        var_1 = 6;
                        break;
                    case ITEM_FOOD_STRAWBERRY:
                    case ITEM_FOOD_PINEAPPLE:
                        var_1 = 1;
                        break;
                    case ITEM_FOOD_TURNIP:
                    case ITEM_FOOD_POTATO:
                    case ITEM_FOOD_CUCUMBER:
                    case ITEM_FOOD_CABBAGE:
                    case ITEM_FOOD_TOMATO:
                    case ITEM_FOOD_CORN:
                    case ITEM_FOOD_ONION:
                    case ITEM_FOOD_PUMPKIN:
                    case ITEM_FOOD_EGGPLANT:
                    case ITEM_FOOD_CARROT:
                    case ITEM_FOOD_SWEET_POTATO:
                    case ITEM_FOOD_SPINACH:
                    case ITEM_FOOD_GREEN_PEPPER:
                    case ITEM_FOOD_REGULAR_QUALITY_EGG:
                    case ITEM_FOOD_GOOD_QUALITY_EGG:
                    case ITEM_FOOD_HIGH_QUALITY_EGG:
                    case ITEM_FOOD_GOLDEN_EGG:
                    case ITEM_FOOD_P_EGG:
                    case ITEM_FOOD_X_EGG:
                    case ITEM_FOOD_MILK_S:
                    case ITEM_FOOD_MILK_M:
                    case ITEM_FOOD_MILK_L:
                    case ITEM_FOOD_MILK_G:
                    case ITEM_FOOD_MILK_P:
                    case ITEM_FOOD_MILK_X:
                    case ITEM_FOOD_RELAX_TEA_LEAVES:
                        var_1 = 2;
                        break;
                    case ITEM_FOOD_SPA_BOILED_EGG:
                    case ITEM_FOOD_MAYONNAISE_S:
                    case ITEM_FOOD_MAYONNAISE_M:
                    case ITEM_FOOD_MAYONNAISE_L:
                    case ITEM_FOOD_MAYONNAISE_G:
                    case ITEM_FOOD_MAYONNAISE_P:
                    case ITEM_FOOD_MAYONNAISE_X:
                    case ITEM_FOOD_CHEESE_S:
                    case ITEM_FOOD_CHEESE_M:
                    case ITEM_FOOD_CHEESE_L:
                    case ITEM_FOOD_CHEESE_G:
                    case ITEM_FOOD_CHEESE_P:
                    case ITEM_FOOD_CHEESE_X:
                    case ITEM_FOOD_APPLE:
                    case ITEM_FOOD_HONEY:
                    case ITEM_FOOD_BAMBOO_SHOOT:
                    case ITEM_FOOD_WILD_GRAPES:
                    case ITEM_FOOD_MUSHROOM:
                    case ITEM_FOOD_TRUFFLE:
                    case ITEM_FOOD_BLUE_GRASS:
                    case ITEM_FOOD_GREEN_GRASS:
                    case ITEM_FOOD_RED_GRASS:
                    case ITEM_FOOD_YELLOW_GRASS:
                    case ITEM_FOOD_ORANGE_GRASS:
                    case ITEM_FOOD_PURPLE_GRASS:
                    case ITEM_FOOD_INDIGO_GRASS:
                    case ITEM_FOOD_BLACK_GRASS:
                    case ITEM_FOOD_WHITE_GRASS:
                    case ITEM_FOOD_SUGDW_APPLE:
                    case ITEM_FOOD_HMSGB_APPLE:
                    case ITEM_FOOD_AEPFE_APPLE:
                    case ITEM_FOOD_SMALL_FISH:
                    case ITEM_FOOD_MEDIUM_FISH:
                    case ITEM_FOOD_LARGE_FISH:
                        var_1 = 3;
                        break;
                    case ITEM_FOOD_POISONOUS_MUSHROOM:
                    case ITEM_FOOD_BODIGIZER:
                    case ITEM_FOOD_BODIGIZER_XL:
                    case ITEM_FOOD_TURBOJOLT:
                    case ITEM_FOOD_TURBOJOLT_XL:
                    case ITEM_FOOD_WINE:
                    case ITEM_FOOD_GRAPE_JUICE:
                    case ITEM_FOOD_RICE_BALL:
                    case ITEM_FOOD_BREAD:
                    case ITEM_FOOD_OIL:
                    case ITEM_FOOD_FLOUR:
                    case ITEM_FOOD_CURRY_POWDER:
                    case ITEM_FOOD_MUFFIN_MIX_OR_RICE_FLOUR:
                    case ITEM_FOOD_CHOCOLATE:
                    case ITEM_FOOD_BUCKWHEAT_FLOUR:
                    case ITEM_FOOD_WILD_GRAPE_JUICE:
                    case ITEM_FOOD_SALAD:
                    case ITEM_FOOD_CURRY_RICE:
                    case ITEM_FOOD_STEW:
                    case ITEM_FOOD_MISO_SOUP:
                    case ITEM_FOOD_STIR_FRY:
                    case ITEM_FOOD_FRIED_RICE:
                    case ITEM_FOOD_SAVORY_PANCAKE:
                    case ITEM_FOOD_SANDWICH:
                    case ITEM_FOOD_FRUIT_JUICE:
                    case ITEM_FOOD_VEGETABLE_JUICE:
                    case ITEM_FOOD_MIXED_JUICE:
                    case ITEM_FOOD_FRUIT_LATTE:
                    case ITEM_FOOD_VEGETABLE_LATTE:
                    case ITEM_FOOD_MIXED_LATTE:
                    case ITEM_FOOD_STRAWBERRY_MILK:
                    case ITEM_FOOD_STRAWBERRY_JAM:
                    case ITEM_FOOD_TOMATO_JUICE:
                    case ITEM_FOOD_PICKLED_TURNIP:
                    case ITEM_FOOD_FRENCH_FRIES:
                    case ITEM_FOOD_PICKLES:
                    case ITEM_FOOD_KETCHUP:
                    case ITEM_FOOD_POPCORN:
                    case ITEM_FOOD_CORN_FLAKES:
                    case ITEM_FOOD_BAKED_CORN:
                    case ITEM_FOOD_PINEAPPLE_JUICE:
                    case ITEM_FOOD_PUMPKIN_PUDDING:
                    case ITEM_FOOD_PUMPKIN_STEW:
                    case ITEM_FOOD_HAPPY_EGGPLANT:
                    case ITEM_FOOD_SWEET_POTATOES:
                    case ITEM_FOOD_BAKED_SWEET_POTATO:
                    case ITEM_FOOD_GREENS:
                    case ITEM_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET:
                    case ITEM_FOOD_OMELET:
                    case ITEM_FOOD_OMELET_RICE:
                    case ITEM_FOOD_BOILED_EGG:
                    case ITEM_FOOD_HOT_MILK:
                    case ITEM_FOOD_BUTTER:
                    case ITEM_FOOD_CHEESE_CAKE:
                    case ITEM_FOOD_CHEESE_FONDUE:
                    case ITEM_FOOD_APPLE_PIE:
                    case ITEM_FOOD_APPLE_JAM:
                    case ITEM_FOOD_BAKED_APPLE:
                    case ITEM_FOOD_MUSHROOM_RICE:
                    case ITEM_FOOD_BAMBOO_RICE:
                    case ITEM_FOOD_TRUFFLE_RICE:
                    case ITEM_FOOD_SUSHI:
                    case ITEM_FOOD_JAM_BUN:
                    case ITEM_FOOD_DINNER_ROLL:
                    case ITEM_FOOD_RAISIN_BREAD:
                    case ITEM_FOOD_GRAPE_JAM:
                    case ITEM_FOOD_CURRY_BREAD:
                    case ITEM_FOOD_SASHIMI:
                    case ITEM_FOOD_GRILLED_FISH:
                    case ITEM_FOOD_CHIRASHI_SUSHI:
                    case ITEM_FOOD_PIZZA:
                    case ITEM_FOOD_NOODLES:
                    case ITEM_FOOD_CURRY_NOODLES:
                    case ITEM_FOOD_TEMPURA_NOODLES:
                    case ITEM_FOOD_FRIED_NOODLES:
                    case ITEM_FOOD_BUCKWHEAT_NOODLES:
                    case ITEM_FOOD_NOODLES_W_TEMPURA:
                    case ITEM_FOOD_FRIED_BUCKWHEAT_NOODLES:
                    case ITEM_FOOD_BUCKWHEAT_CHIPS:
                    case ITEM_FOOD_COOKIES:
                    case ITEM_FOOD_CHOCOLATE_COOKIES:
                    case ITEM_FOOD_TEMPURA:
                    case ITEM_FOOD_ICE_CREAM:
                    case ITEM_FOOD_CAKE:
                    case ITEM_FOOD_CHOCOLATE_CAKE:
                    case ITEM_FOOD_RELAXATION_TEA:
                    case ITEM_FOOD_TOAST:
                    case ITEM_FOOD_FRENCH_TOAST:
                    case ITEM_FOOD_PUDDING:
                    case ITEM_FOOD_MOUNTAIN_STEW:
                    case ITEM_FOOD_MOON_DUMPLINGS:
                    case ITEM_FOOD_RICE_CAKE:
                    case ITEM_FOOD_ROASTED_RICE_CAKE:
                    case ITEM_FOOD_ELLI_LEAVES:
                    case ITEM_FOOD_FAILED_DISH:
                    case ITEM_FOOD_FAILED_DRINK:
                    case ITEM_FOOD_FAILED_POT_DISH:
                    case ITEM_FOOD_FAILED_DESSERT:
                    case ITEM_FOOD_FAILED_BREAD:
                    case ITEM_FOOD_FAILED_NOODLES:
                    case ITEM_FOOD_TOASTED_RICE_BALL:
                    case ITEM_FOOD_TEMPURA_RICE:
                    case ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL:
                    case ITEM_FOOD_RICE_GRUEL:
                    case ITEM_FOOD_PANCAKES:
                    case ITEM_FOOD_FISH_STICKS:
                    case ITEM_FOOD_CANDIED_POTATO:
                    case ITEM_FOOD_POTATO_PANCAKES_OR_CROQUETTE:
                        var_1 = 4;
                        break;
                }
                break;
            case HELD_ITEM_KIND_ARTICLE:
                switch (var_5)
                {
                    case ITEM_ARTICLE_FLOWER_MOON_DROP:
                    case ITEM_ARTICLE_FLOWER_PINK_CAT:
                    case ITEM_ARTICLE_FLOWER_MAGIC_BLUE:
                    case ITEM_ARTICLE_FLOWER_MAGIC_RED:
                    case ITEM_ARTICLE_FLOWER_TOY:
                        var_1 = 2;
                        break;
                    case ITEM_ARTICLE_WOOL_S:
                    case ITEM_ARTICLE_WOOL_M:
                    case ITEM_ARTICLE_WOOL_L:
                    case ITEM_ARTICLE_WOOL_G:
                    case ITEM_ARTICLE_WOOL_P:
                    case ITEM_ARTICLE_WOOL_X:
                    case ITEM_ARTICLE_YARN_S:
                    case ITEM_ARTICLE_YARN_M:
                    case ITEM_ARTICLE_YARN_L:
                    case ITEM_ARTICLE_YARN_G:
                    case ITEM_ARTICLE_YARN_P:
                    case ITEM_ARTICLE_YARN_X:
                    case ITEM_ARTICLE_SPRING_SUN:
                    case ITEM_ARTICLE_SUMMER_SUN:
                    case ITEM_ARTICLE_AUTUMN_SUN:
                    case ITEM_ARTICLE_WINTER_SUN:
                        var_1 = 3;
                        break;
                    case ITEM_ARTICLE_JUNK_ORE:
                    case ITEM_ARTICLE_COPPER:
                    case ITEM_ARTICLE_SILVER:
                    case ITEM_ARTICLE_GOLD:
                    case ITEM_ARTICLE_MYSTRILE:
                    case ITEM_ARTICLE_ORICHALC:
                    case ITEM_ARTICLE_ADAMANTITE:
                    case ITEM_ARTICLE_MOON_STONE:
                    case ITEM_ARTICLE_SAND_ROSE:
                    case ITEM_ARTICLE_PINK_DIAMOND:
                    case ITEM_ARTICLE_ALEXANDRITE:
                    case ITEM_ARTICLE_MYTHIC_STONE:
                    case ITEM_ARTICLE_DIAMOND:
                    case ITEM_ARTICLE_EMERALD:
                    case ITEM_ARTICLE_RUBY:
                    case ITEM_ARTICLE_TOPAZ:
                    case ITEM_ARTICLE_PERIDOT:
                    case ITEM_ARTICLE_FLUORITE:
                    case ITEM_ARTICLE_AGATE:
                    case ITEM_ARTICLE_AMETHYST:
                    case ITEM_ARTICLE_WEEDS:
                    case ITEM_ARTICLE_STONES:
                    case ITEM_ARTICLE_BRANCHES:
                    case ITEM_ARTICLE_LITHOGRAPH:
                    case ITEM_ARTICLE_MESSAGE_IN_A_BOTTLE:
                    case ITEM_ARTICLE_BALL:
                    case ITEM_ARTICLE_LUMBER:
                    case ITEM_ARTICLE_ANIMAL_FODDER:
                    case ITEM_ARTICLE_CHICKEN_FEED:
                        var_1 = 4;
                        break;
                    case ITEM_ARTICLE_PIRATE_TREASURE:
                    case ITEM_ARTICLE_FOSSIL_OF_FISH:
                    case ITEM_ARTICLE_EMPTY_CAN:
                    case ITEM_ARTICLE_BOOTS:
                    case ITEM_ARTICLE_FISH_BONES:
                    case ITEM_ARTICLE_GOLDEN_LUMBER:
                        var_1 = 5;
                        break;
                    case ITEM_ARTICLE_HARVEST_GODDESS_JEWEL:
                    case ITEM_ARTICLE_KAPPA_JEWEL:
                    case ITEM_ARTICLE_JEWEL_OF_TRUTH:
                    case ITEM_ARTICLE_VANS_FAVORITE:
                    case ITEM_ARTICLE_TV_CHANGER:
                    case ITEM_ARTICLE_SHOPPING_MASTER:
                    case ITEM_ARTICLE_RIDDLE_BOOK:
                    case ITEM_ARTICLE_GIFT_FROM_HARVEST_GODDESS:
                    case ITEM_ARTICLE_ALBUM_1:
                    case ITEM_ARTICLE_ALBUM_2:
                    case ITEM_ARTICLE_ALBUM_3:
                    case ITEM_ARTICLE_ALBUM_4:
                    case ITEM_ARTICLE_ALBUM_5:
                    case ITEM_ARTICLE_ALBUM_6:
                    case ITEM_ARTICLE_ALBUM_7:
                    case ITEM_ARTICLE_ALBUM_8:
                    case ITEM_ARTICLE_ALBUM_9:
                    case ITEM_ARTICLE_ALBUM_10:
                    case ITEM_ARTICLE_UNUSED_4A:
                    case ITEM_ARTICLE_UNUSED_4B:
                    case ITEM_ARTICLE_UNUSED_4C:
                    case ITEM_ARTICLE_UNUSED_4D:
                    case ITEM_ARTICLE_ALL_ABOUT_BGM:
                    case ITEM_ARTICLE_NEXT_NUMBER:
                    case ITEM_ARTICLE_ALL_ABOUT_LETTERS:
                    case ITEM_ARTICLE_PHOTO:
                    case ITEM_ARTICLE_ALL_ABOUT_BOOKS:
                    case ITEM_ARTICLE_INVITATION:
                    case ITEM_ARTICLE_RPS_MASTER_QUALIFICATION:
                    case ITEM_ARTICLE_RICKS_WATCH:
                    case ITEM_ARTICLE_KAIS_LUCKY_CHARM:
                    case ITEM_ARTICLE_CLIFFS_NECKLACE:
                    case ITEM_ARTICLE_GRAYS_BROOCH:
                    case ITEM_ARTICLE_DOCTORS_GOODIES:
                        var_1 = 6;
                        break;
                    case ITEM_ARTICLE_BRACELET:
                    case ITEM_ARTICLE_NECKLACE:
                    case ITEM_ARTICLE_EARRINGS:
                    case ITEM_ARTICLE_BROOCH:
                        var_1 = 9;
                        break;
                    case ITEM_ARTICLE_DRESS:
                    case ITEM_ARTICLE_FACIAL_PACK:
                    case ITEM_ARTICLE_SKIN_LOTION:
                    case ITEM_ARTICLE_SUNBLOCK:
                        var_1 = 10;
                        break;
                    case ITEM_ARTICLE_PERFUME:
                        var_1 = 11;
                        break;
                }
                break;
        }
        OpenTalkWindow();
        switch (var_1)
        {
            case 1:
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_LovedLastOffering);
                break;
            case 2:
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ByTheWayIReallyLiked);
                break;
            case 3:
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ByTheWayIDidntReally);
                break;
            case 4:
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
#if defined(BUGFIX) || defined(REGION_JP)
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_DislikedLastOffering);
#elif defined(REGION_US)
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_ByTheWayIDidntReally);
#endif
                break;
            case 5:
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_HatedLastOffering);
                break;
            case 7:
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_HarvestGoddessWillNotAppearHere);
                break;
            case 8:
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_HarvestGoddessWillNotAppearHere);
                break;
            case 9:
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_DislikedLastOffering);
                break;
            case 10:
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_DislikedLastOffering);
                break;
            case 11:
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_DislikedLastOffering);
                break;
            case 6:
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                ShowTalkMessage(gText_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices_HarvestGoddessWasNeutralAboutLastOffering);
                break;
        }
        CloseTalkWindow();
        if (WasNpcGiftedToday(ENTITY_HARVEST_GODDESS) == FALSE)
        {
            switch (var_1)
            {
                case 1:
                    var_2 = 9;
                    break;
                case 2:
                    var_2 = 3;
                    break;
                case 3:
                    var_2 = 1;
                    break;
                case 4:
                    var_2 = NEG(3);
                    break;
                case 5:
                    var_2 = NEG(9);
                    break;
                case 7:
                    var_2 = 3;
                    break;
                case 8:
                    var_2 = NEG(3);
                    break;
                case 9:
                    var_2 = NEG(3);
                    break;
                case 10:
                    var_2 = NEG(3);
                    break;
                case 11:
                    var_2 = NEG(3);
                    break;
            }
        }
        else
        {
            switch (var_1)
            {
                case 1:
                    var_2 = 3;
                    break;
                case 2:
                    var_2 = 1;
                    break;
                case 3:
                    var_2 = 0;
                    break;
                case 4:
                    var_2 = NEG(3);
                    break;
                case 5:
                    var_2 = NEG(9);
                    break;
                case 7:
                    var_2 = 0;
                    break;
                case 8:
                    var_2 = NEG(3);
                    break;
                case 9:
                    var_2 = NEG(3);
                    break;
                case 10:
                    var_2 = NEG(3);
                    break;
                case 11:
                    var_2 = NEG(3);
                    break;
            }
        }
        if (IsCharacterBirthdayToday(ENTITY_HARVEST_GODDESS) == TRUE)
        {
            var_2 *= 5;
        }
        if (var_6)
        {
            var_2 = var_2 + var_2 / 4;
        }
        AddNpcFriendship(ENTITY_HARVEST_GODDESS, var_2);
        AddMarriageCandidateLove(ENTITY_HARVEST_GODDESS, var_3);
        MarkNpcGifted(ENTITY_HARVEST_GODDESS);
        if (VarGet(VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY) != TRUE)
        {
            if (VarGet(VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE) == 10)
            {
                VarSet(VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE, 0);
            }
            else
            {
                VarSet(VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE, VarGet(VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE) + 1);
            }
            VarSet(VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY, TRUE);
        }
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        SetEntityFacing(ENTITY_HARVEST_GODDESS, FACING_DOWN);
        SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_LEVITATE);
        if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
        {
            MoveEntityYTo(ENTITY_HARVEST_GODDESS, Y(GetEntityY(ENTITY_PLAYER) - 100), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        }
        else
        {
            SetEntityFacing(ENTITY_HARVEST_GODDESS, FACING_LEFT);
            MoveEntityXTo(ENTITY_HARVEST_GODDESS, X(GetEntityX(ENTITY_PLAYER) + 100), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        }
        SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_LEVITATE);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        WaitFrames(30);
        MoveEntityOffMap(ENTITY_HARVEST_GODDESS);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
}
