#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1119_TV_MineralTownFriends_CharacterProfiles.h"

void EventScript_1119_TV_MineralTownFriends_CharacterProfiles(void)
{
    int var_0;
    SetTextVariableToString(TEXT_VARIABLE_2, gText_TV_MineralTownFriends_Shared_ProgramTitle);
    SetTextVariableToString(TEXT_VARIABLE_3, gText_TV_MineralTownFriends_Shared_IntroductionLeadIn);
    SetTextVariableToString(TEXT_VARIABLE_4, gText_TV_MineralTownFriends_Shared_LayoutPadding);
    OpenTalkWindow();
    switch (VarGet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX))
    {
        case 0:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            SetTalkNameplateCharacter(ENTITY_RICK);
            if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == SEASON_FALL && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == DAY_27)
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay23);
            }
            else
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay27);
            }
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Rick_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_POPURI_WEDDING);
            SetTalkNameplateCharacter(ENTITY_POPURI);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Rick_FamilySibling);
            SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_LILLIA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyMotherLillia);
            ClearTalkNameplate();
            ClearTalkPortrait();
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyFatherRod);
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Rick_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_POPURI);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Rick_NextEpisodePreview);
            break;
        case 1:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_POPURI);
            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay3);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Popuri_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_RICK_WEDDING);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Popuri_FamilySibling);
            SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_LILLIA);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyMotherLillia);
#elif defined(REGION_US)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyMotherLillia_2);
#endif
            ClearTalkNameplate();
            ClearTalkPortrait();
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyFatherRod);
#elif defined(REGION_US)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyFatherRod_2);
#endif
            SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_POPURI);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Popuri_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_LILLIA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Popuri_NextEpisodePreview);
            break;
        case 2:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_LILLIA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Lillia_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_POPURI_WEDDING);
            SetTalkNameplateCharacter(ENTITY_POPURI);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Lillia_FamilyDaughter);
            SetTalkPortrait(TALK_PORTRAIT_RICK_WEDDING);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Lillia_FamilySon);
            ClearTalkNameplate();
            ClearTalkPortrait();
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Lillia_FamilyHusband);
#elif defined(REGION_US)
            ShowTalkMessage(gText_TV_MineralTownFriends_Lillia_FamilyHusband);
#endif
            SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_LILLIA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Lillia_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Lillia_NextEpisodePreview);
            break;
        case 3:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == SEASON_SUMMER && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == DAY_06)
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay10);
            }
            else
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay6);
            }
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Cliff_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_WEDDING);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Cliff_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ZACK);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Cliff_NextEpisodePreview);
            break;
        case 4:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ZACK);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Zack_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            SetTalkNameplateCharacter(ENTITY_WON);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Zack_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ZACK);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Zack_BiographyPart02);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Zack_NextEpisodePreview);
            break;
        case 5:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == SEASON_FALL && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == DAY_19)
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay25);
            }
            else
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay19);
            }
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Doctor_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Doctor_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_WEDDING);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Doctor_BiographyPart02);
            SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_STAID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Doctor_NextEpisodePreview);
            break;
        case 6:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_STAID_SCARED);
            SetTalkNameplateCharacter(ENTITY_STAID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Staid_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_NAPPY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberNappy);
            SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BOLD);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberBold);
            SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CHEF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberChef);
            SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_AQUA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberAqua);
            SetTalkPortrait(TALK_PORTRAIT_HOGGY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_HOGGY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberHoggy);
            SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_TIMID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberTimid);
            SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_STAID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Staid_HarvestSpriteFamilyOverview);
            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_NAPPY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Staid_NextEpisodePreview);
            break;
        case 7:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
            SetTalkNameplateCharacter(ENTITY_NAPPY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Nappy_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_STAID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberStaid);
            SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BOLD);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberBold);
            SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CHEF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberChef);
            SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_AQUA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberAqua);
            SetTalkPortrait(TALK_PORTRAIT_HOGGY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_HOGGY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberHoggy);
            SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_TIMID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberTimid);
            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_NAPPY);
#if defined(BUGFIX) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Nappy_HarvestSpriteFamilyOverview);
#elif defined(REGION_US)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Staid_HarvestSpriteFamilyOverview);
#endif
            SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BOLD);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Nappy_NextEpisodePreview);
            break;
        case 8:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_BOLD_SCARED);
            SetTalkNameplateCharacter(ENTITY_BOLD);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Bold_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_STAID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberStaid);
            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_NAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberNappy);
#elif defined(REGION_US)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberNappy_2);
#endif
            SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CHEF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberChef);
            SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_AQUA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberAqua);
            SetTalkPortrait(TALK_PORTRAIT_HOGGY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_HOGGY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberHoggy);
            SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_TIMID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberTimid);
            SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BOLD);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Bold_HarvestSpriteFamilyOverview);
            SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CHEF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Bold_NextEpisodePreview);
            break;
        case 9:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CHEF_SCARED);
            SetTalkNameplateCharacter(ENTITY_CHEF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Chef_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_STAID);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberStaid);
#elif defined(REGION_US)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberStaid_2);
#endif
            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_NAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberNappy);
#elif defined(REGION_US)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberNappy_2);
#endif
            SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BOLD);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberBold);
            SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_AQUA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberAqua);
            SetTalkPortrait(TALK_PORTRAIT_HOGGY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_HOGGY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberHoggy);
            SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_TIMID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberTimid);
            SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CHEF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Chef_HarvestSpriteFamilyOverview);
            SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_AQUA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Chef_NextEpisodePreview);
            break;
        case 10:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_AQUA_SCARED);
            SetTalkNameplateCharacter(ENTITY_AQUA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Aqua_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_STAID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberStaid);
            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_NAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberNappy);
#elif defined(REGION_US)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberNappy_3);
#endif
            SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BOLD);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberBold);
            SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CHEF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberChef);
            SetTalkPortrait(TALK_PORTRAIT_HOGGY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_HOGGY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberHoggy);
            SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_TIMID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberTimid);
            SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_AQUA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Aqua_HarvestSpriteFamilyOverview);
            SetTalkPortrait(TALK_PORTRAIT_HOGGY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_HOGGY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Aqua_NextEpisodePreview);
            break;
        case 11:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_HOGGY_SCARED);
            SetTalkNameplateCharacter(ENTITY_HOGGY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Hoggy_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_STAID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberStaid);
            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_NAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberNappy);
#elif defined(REGION_US)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberNappy_3);
#endif
            SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BOLD);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberBold);
            SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CHEF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberChef);
            SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_AQUA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberAqua);
            SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_TIMID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberTimid);
            SetTalkPortrait(TALK_PORTRAIT_HOGGY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_HOGGY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Hoggy_HarvestSpriteFamilyOverview);
            SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_TIMID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Hoggy_NextEpisodePreview);
            break;
        case 12:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_TIMID_SCARED);
            SetTalkNameplateCharacter(ENTITY_TIMID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Timid_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_STAID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberStaid);
            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_NAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberNappy);
#elif defined(REGION_US)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberNappy_3);
#endif
            SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BOLD);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberBold);
            SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CHEF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberChef);
            SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_AQUA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberAqua);
            SetTalkPortrait(TALK_PORTRAIT_HOGGY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_HOGGY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Shared_HarvestSpriteFamilyMemberHoggy);
            SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
            SetTalkNameplateCharacter(ENTITY_TIMID);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Timid_HarvestSpriteFamilyOverview);
            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Timid_NextEpisodePreview);
            break;
        case 13:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay8);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_HarvestGoddess_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_HarvestGoddess_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_HarvestGoddess_NextEpisodePreview);
            break;
        case 14:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_AFRAID);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Gourmet_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Gourmet_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLEN);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Gourmet_NextEpisodePreview);
            break;
        case 15:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ELLEN);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Ellen_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_ELLI_WEDDING);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Ellen_FamilyGranddaughter);
            SetTalkPortrait(TALK_PORTRAIT_STU_AFRAID);
            SetTalkNameplateCharacter(ENTITY_STU);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Ellen_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLEN);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Ellen_BiographyPart02);
            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Ellen_NextEpisodePreview);
            break;
        case 16:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay16);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Elli_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLEN);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Elli_FamilyGrandmother);
            SetTalkPortrait(TALK_PORTRAIT_STU_AFRAID);
            SetTalkNameplateCharacter(ENTITY_STU);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Elli_FamilyYoungerBrother);
            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Elli_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_STU_CRYING);
            SetTalkNameplateCharacter(ENTITY_STU);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Elli_NextEpisodePreview);
            break;
        case 17:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
            SetTalkNameplateCharacter(ENTITY_STU);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Stu_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_ELLI_WEDDING);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Stu_FamilySibling);
            SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLEN);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Stu_FamilyGrandmother);
#elif defined(REGION_US)
            ShowTalkMessage(gText_TV_MineralTownFriends_Stu_FamilyGrandmother);
#endif
            SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
            SetTalkNameplateCharacter(ENTITY_STU);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Stu_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_JEFF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Stu_NextEpisodePreview);
            break;
        case 18:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_JEFF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Jeff_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_SASHA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Jeff_FamilyWife);
            SetTalkPortrait(TALK_PORTRAIT_KAREN_WEDDING);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyDaughterKaren);
            SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_JEFF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Jeff_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Jeff_NextEpisodePreview);
            break;
        case 19:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay15);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Karen_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_JEFF_HURT);
            SetTalkNameplateCharacter(ENTITY_JEFF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Karen_FamilyFather);
            SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_SASHA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Karen_FamilyMother);
            SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Karen_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_SASHA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Karen_NextEpisodePreview);
            break;
        case 20:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_SASHA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Sasha_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_JEFF_HURT);
            SetTalkNameplateCharacter(ENTITY_JEFF);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Sasha_FamilyHusband);
            SetTalkPortrait(TALK_PORTRAIT_KAREN_WEDDING);
            SetTalkNameplateCharacter(ENTITY_KAREN);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyDaughterKaren);
#elif defined(REGION_US)
            ShowTalkMessage(gText_TV_MineralTownFriends_FamilyDaughterKaren_2);
#endif
            SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_SASHA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Sasha_FamilyAndBiography);
            SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOUG);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Sasha_NextEpisodePreview);
            break;
        case 21:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DOUG);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Doug_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_ANN_WEDDING);
            SetTalkNameplateCharacter(ENTITY_ANN);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Doug_FamilyDaughter);
            SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOUG);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Doug_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANN);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Doug_NextEpisodePreview);
            break;
        case 22:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANN);
            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay17);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Ann_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOUG);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Ann_FamilyFather);
            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANN);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Ann_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Ann_NextEpisodePreview);
            break;
        case 23:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Kappa_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
            SetTalkNameplateCharacter(ENTITY_BASIL);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Kappa_NextEpisodePreview);
            break;
        case 24:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BASIL);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Basil_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Basil_FamilyWife);
            SetTalkPortrait(TALK_PORTRAIT_MARY_WEDDING);
            SetTalkNameplateCharacter(ENTITY_MARY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyDaughterMary);
            SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
            SetTalkNameplateCharacter(ENTITY_BASIL);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Basil_BiographyPart02);
            SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MARY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Basil_NextEpisodePreview);
            break;
        case 25:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_MARY);
            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay20);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Mary_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
            SetTalkNameplateCharacter(ENTITY_BASIL);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Mary_FamilyFather);
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Mary_FamilyMother);
            SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MARY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Mary_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Mary_NextEpisodePreview);
            break;
        case 26:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Anna_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
            SetTalkNameplateCharacter(ENTITY_BASIL);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Anna_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_MARY_WEDDING);
            SetTalkNameplateCharacter(ENTITY_MARY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyDaughterMary);
#elif defined(REGION_US)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyDaughterMary_2);
#endif
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Anna_BiographyPart02);
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            SetTalkNameplateCharacter(ENTITY_WON);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Anna_NextEpisodePreview);
            break;
        case 27:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
            SetTalkNameplateCharacter(ENTITY_WON);
            if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == SEASON_WINTER && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == DAY_19)
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay21);
            }
            else
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay19);
            }
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Won_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_ZACK_ANGRY);
            SetTalkNameplateCharacter(ENTITY_ZACK);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Won_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            SetTalkNameplateCharacter(ENTITY_WON);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Won_BiographyPart02);
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Won_NextEpisodePreview);
            break;
        case 28:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Thomas_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_HARRIS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_HARRIS);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Thomas_FamilySon);
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Thomas_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_HARRIS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_HARRIS);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Thomas_NextEpisodePreview);
            break;
        case 29:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_HARRIS_NORMAL);
            SetTalkNameplateCharacter(ENTITY_HARRIS);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Harris_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Harris_FamilyFather);
            SetTalkPortrait(TALK_PORTRAIT_HARRIS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_HARRIS);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Harris_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Harris_NextEpisodePreview);
            break;
        case 30:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Duke_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Duke_FamilyWife);
            ClearTalkNameplate();
            ClearTalkPortrait();
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyDaughterAja);
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Duke_BiographyPart02);
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Duke_NextEpisodePreview);
            break;
        case 31:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Manna_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Manna_BiographyPart01);
            ClearTalkNameplate();
            ClearTalkPortrait();
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyDaughterAja);
#elif defined(REGION_US)
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_FamilyDaughterAja_2);
#endif
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Manna_BiographyPart03);
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Manna_NextEpisodePreview);
            break;
        case 32:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Carter_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Carter_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_KAI_WEDDING);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Carter_NextEpisodePreview);
            break;
        case 33:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAI);
            if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == SEASON_SUMMER && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == DAY_22)
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay17);
            }
            else
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay22);
            }
            if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowSlowTalkMessage(gText_TV_MineralTownFriends_Kai_ProfileHeaderMarried);
#elif defined(REGION_US)
                ShowSlowTalkMessage(gText_TV_MineralTownFriends_Kai_ProfileHeaderDefault);
#endif
            }
            else
            {
                ShowSlowTalkMessage(gText_TV_MineralTownFriends_Kai_ProfileHeaderDefault);
            }
            SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Kai_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Kai_NextEpisodePreview);
            break;
        case 34:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == SEASON_WINTER && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == DAY_06)
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay23);
            }
            else
            {
                SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MineralTownFriends_Shared_BirthdayDay6);
            }
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Gray_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_SAIBARA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_SAIBARA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Gray_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Gray_BiographyPart02);
            SetTalkPortrait(TALK_PORTRAIT_SAIBARA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_SAIBARA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Gray_NextEpisodePreview);
            break;
        case 35:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_SAIBARA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Saibara_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_WEDDING);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Saibara_FamilyGrandson);
            SetTalkPortrait(TALK_PORTRAIT_SAIBARA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_SAIBARA);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Saibara_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_GOTZ_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GOTZ);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Saibara_NextEpisodePreview);
            break;
        case 36:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GOTZ);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Gotz_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_GOTZ_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GOTZ);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Gotz_BiographyPart01);
            SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MAY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Gotz_NextEpisodePreview);
            break;
        case 37:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MAY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_MAY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_May_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_BARLEY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_BARLEY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_May_BiographyPart01);
            ClearTalkNameplate();
            ClearTalkPortrait();
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_May_BiographyPart02);
            SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MAY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_May_BiographyPart03);
            SetTalkPortrait(TALK_PORTRAIT_BARLEY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_BARLEY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_May_NextEpisodePreview);
            break;
        case 38:
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BARLEY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Barley_ProfileHeader);
            SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MAY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Barley_FamilyGranddaughter);
            ClearTalkNameplate();
            ClearTalkPortrait();
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Barley_FamilyDaughter);
            SetTalkPortrait(TALK_PORTRAIT_BARLEY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_BARLEY);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Barley_BiographyPart01);
            ClearTalkNameplate();
            ClearTalkPortrait();
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_Barley_NextEpisodePreview);
            break;
        case 39:
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_SeriesLoop_Opening);
#elif defined(REGION_US)
            var_0 = ShowTelevisionMessage(gText_TV_MineralTownFriends_Shared_Opening);
#endif
            CloseTalkWindow();
            switch (var_0)
            {
                case TELEVISION_INPUT_UP_WEATHER:
                case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
                case TELEVISION_INPUT_RIGHT_NEWS:
                case TELEVISION_INPUT_LEFT_VARIETY:
                    VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
                    JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                    break;
                case TELEVISION_INPUT_ADVANCE_TEXT:
                case TELEVISION_INPUT_TURN_OFF:
                    break;
                script_dead_jump:
            }
            OpenTalkWindow();
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_SeriesLoop_NextCycleTeaser);
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowSlowTalkMessage(gText_TV_MineralTownFriends_SeriesLoop_NextEpisodePreview);
            break;
    }
    EndTelevisionProgram();
    CloseTalkWindow();
}
