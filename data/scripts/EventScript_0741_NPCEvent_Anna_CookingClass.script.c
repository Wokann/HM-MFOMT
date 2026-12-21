#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0741_NPCEvent_Anna_CookingClass.h"

void EventScript_0741_NPCEvent_Anna_CookingClass(void)
{
    EnableScriptedNpcControl();
    ChangeMap(MAP_BASIL_HOUSE_1F, X(120), Y(208));
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_ANNA, X(112), Y(96), FACING_DOWN);
    SetEntityAnimation(ENTITY_ANNA, ANIMATION_ANNA_IDLE);
    SetEntityPosition(ENTITY_MANNA, X(88), Y(120), FACING_RIGHT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(120), Y(120), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaWelcomesStudents);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_MANNA, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_MannaGreetsPlayer);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(152), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(30);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaOpensClass);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_MANNA, FACING_UP);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_MannaAsksAnnaToBeginClass);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaBeginsLesson);
    CloseTalkWindow();
    switch (VarGet(VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT))
    {
        case 0:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaTeachesCookies);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_MannaThanksAnnaForLesson);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaClosesLessonUntilNextTime);
            CloseTalkWindow();
            break;
        case 1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaTeachesPudding);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_MannaThanksAnnaForLesson);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaClosesLessonUntilNextTime);
            CloseTalkWindow();
            break;
        case 2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaTeachesCheesecake);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_MannaThanksAnnaForLesson);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaClosesLessonUntilNextTime);
            CloseTalkWindow();
            break;
        case 3:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaTeachesApplePie);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_MannaThanksAnnaForLesson);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaAnnouncesFinalLessonNextTime);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_MannaAsksWhyClassWillEnd);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaExplainsBasilsNewBook);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_AFRAID);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_MannaAcceptsClassEnding);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaApologizesToPlayer);
            CloseTalkWindow();
            break;
        case 4:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaTeachesIceCream);
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaConcludesDessertClass);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_MannaThanksAnnaForLesson);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingClass_AnnaThanksStudentsAtFinalLesson);
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_ANNA, 20);
            AddNpcFriendship(ENTITY_MANNA, 20);
            break;
    }
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(30);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    MarkNpcSpokenTo(ENTITY_ANNA);
    MarkNpcSpokenTo(ENTITY_MANNA);
    DisableScriptedNpcControl();
    VarSet(VAR_ANNA_COOKING_LESSON_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    VarSet(VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT, VarGet(VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT) + 1);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_NORTH_SIDE_TOWN, X(200), Y(168));
    SetEntityPosition(ENTITY_PLAYER, X(200), Y(168), FACING_DOWN);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    SetGameTime(13, 0);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    DisableScriptedNpcControl();
    return;
}
