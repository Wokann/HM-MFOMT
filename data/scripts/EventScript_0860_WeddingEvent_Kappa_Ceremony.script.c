#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0860_WeddingEvent_Kappa_Ceremony.h"

void EventScript_0860_WeddingEvent_Kappa_Ceremony(void)
{
    VarSet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    ChangeMap(MAP_CHURCH, X(184), Y(160));
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_PLAYER, X(200), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_IDLE);
    SetEntityPosition(ENTITY_KAPPA, X(168), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(184), Y(120), FACING_DOWN);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_STAID, X(104), Y(155), FACING_RIGHT);
    SetEntityAnimation(ENTITY_STAID, ANIMATION_STAID_IDLE);
    SetEntityPosition(ENTITY_NAPPY, X(72), Y(195), FACING_RIGHT);
    SetEntityAnimation(ENTITY_NAPPY, ANIMATION_NAPPY_IDLE);
    SetEntityPosition(ENTITY_BOLD, X(104), Y(195), FACING_RIGHT);
    SetEntityAnimation(ENTITY_BOLD, ANIMATION_BOLD_IDLE);
    SetEntityPosition(ENTITY_CHEF, X(72), Y(155), FACING_RIGHT);
    SetEntityAnimation(ENTITY_CHEF, ANIMATION_CHEF_IDLE);
    SetEntityPosition(ENTITY_AQUA, X(264), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_AQUA, ANIMATION_AQUA_IDLE);
    SetEntityPosition(ENTITY_HOGGY, X(296), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_HOGGY, ANIMATION_HOGGY_IDLE);
    SetEntityPosition(ENTITY_TIMID, X(264), Y(195), FACING_LEFT);
    SetEntityAnimation(ENTITY_TIMID, ANIMATION_TIMID_IDLE);
    if (GetEntityMapId(ENTITY_CLIFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_CLIFF);
    }
    if (GetEntityMapId(ENTITY_JEFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_JEFF);
    }
    if (GetEntityMapId(ENTITY_DOCTOR) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_DOCTOR);
    }
    if (GetEntityMapId(ENTITY_DUKE) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_DUKE);
    }
    if (GetEntityMapId(ENTITY_MANNA) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_MANNA);
    }
    if (GetEntityMapId(ENTITY_POPURI) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_POPURI);
    }
    StopAllSoundSequences();
    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CEREMONIAL_CHIME);
    WaitFrames(60 * 3);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CEREMONIAL_CHIME);
    WaitFrames(60 * 3);
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_WEDDING);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_WeddingEvent_Kappa_Ceremony_CarterExpressesSurpriseAtKappaMarriage);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    SetEntityFacing(ENTITY_KAPPA, FACING_RIGHT);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_HEART, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    ShowTalkMessage(gText_WeddingEvent_Kappa_Ceremony_KappaSilentlyRespondsDuringCeremony);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityFacing(ENTITY_KAPPA, FACING_DOWN);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CHEF);
    ShowTalkMessage(gText_WeddingEvent_Kappa_Ceremony_ChefCongratulatesNewlyweds);
    CloseTalkWindow();
    MoveEntityYTo(ENTITY_PLAYER, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_KAPPA, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_WALK);
    WaitForEntityMovement(ENTITY_PLAYER);
    WaitForEntityMovement(ENTITY_KAPPA);
    SetEntityFacing(ENTITY_STAID, FACING_DOWN);
    SetEntityAnimation(ENTITY_STAID, ANIMATION_STAID_WEDDING_CEREMONY);
    ShowHarvestSpriteEffectAtOffset(ENTITY_STAID, X(0), Y(16));
    SetEntityFacing(ENTITY_CHEF, FACING_DOWN);
    SetEntityAnimation(ENTITY_CHEF, ANIMATION_CHEF_WEDDING_CEREMONY);
    ShowHarvestSpriteEffectAtOffset(ENTITY_CHEF, X(0), Y(16));
    SetEntityFacing(ENTITY_AQUA, FACING_DOWN);
    SetEntityAnimation(ENTITY_AQUA, ANIMATION_AQUA_WEDDING_CEREMONY);
    ShowHarvestSpriteEffectAtOffset(ENTITY_AQUA, X(0), Y(16));
    SetEntityFacing(ENTITY_HOGGY, FACING_DOWN);
    SetEntityAnimation(ENTITY_HOGGY, ANIMATION_HOGGY_WEDDING_CEREMONY);
    ShowHarvestSpriteEffectAtOffset(ENTITY_HOGGY, X(0), Y(16));
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
    MoveEntityYTo(ENTITY_PLAYER, Y(219), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_KAPPA, Y(219), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    WaitForEntityMovement(ENTITY_HARVEST_GODDESS);
    SetEntityFacing(ENTITY_NAPPY, FACING_DOWN);
    SetEntityAnimation(ENTITY_NAPPY, ANIMATION_NAPPY_WEDDING_CEREMONY);
    ShowHarvestSpriteEffectAtOffset(ENTITY_NAPPY, X(0), Y(16));
    SetEntityFacing(ENTITY_BOLD, FACING_DOWN);
    SetEntityAnimation(ENTITY_BOLD, ANIMATION_BOLD_WEDDING_CEREMONY);
    ShowHarvestSpriteEffectAtOffset(ENTITY_BOLD, X(0), Y(16));
    SetEntityFacing(ENTITY_TIMID, FACING_DOWN);
    SetEntityAnimation(ENTITY_TIMID, ANIMATION_TIMID_WEDDING_CEREMONY);
    ShowHarvestSpriteEffectAtOffset(ENTITY_TIMID, X(0), Y(16));
    MoveEntityYTo(ENTITY_PLAYER, Y(300), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_KAPPA, Y(300), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
    WaitFrames(60);
    ShowHarvestSpriteEffectAtOffset(ENTITY_STAID, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_CHEF, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_AQUA, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_HOGGY, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_NAPPY, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_BOLD, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_TIMID, X(0), Y(16));
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
    WaitFrames(60);
    ShowHarvestSpriteEffectAtOffset(ENTITY_STAID, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_CHEF, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_AQUA, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_HOGGY, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_NAPPY, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_BOLD, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_TIMID, X(0), Y(16));
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
    WaitFrames(60);
    ShowHarvestSpriteEffectAtOffset(ENTITY_STAID, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_CHEF, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_AQUA, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_HOGGY, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_NAPPY, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_BOLD, X(0), Y(16));
    ShowHarvestSpriteEffectAtOffset(ENTITY_TIMID, X(0), Y(16));
    AddNpcFriendship(ENTITY_CARTER, 20);
    AddNpcFriendship(ENTITY_STAID, 20);
    AddNpcFriendship(ENTITY_NAPPY, 20);
    AddNpcFriendship(ENTITY_BOLD, 20);
    AddNpcFriendship(ENTITY_CHEF, 20);
    AddNpcFriendship(ENTITY_AQUA, 20);
    AddNpcFriendship(ENTITY_HOGGY, 20);
    AddNpcFriendship(ENTITY_TIMID, 20);
    MarkNpcSpokenTo(ENTITY_KAPPA);
    MarkNpcSpokenTo(ENTITY_CARTER);
    MarkNpcSpokenTo(ENTITY_STAID);
    MarkNpcSpokenTo(ENTITY_NAPPY);
    MarkNpcSpokenTo(ENTITY_BOLD);
    MarkNpcSpokenTo(ENTITY_CHEF);
    MarkNpcSpokenTo(ENTITY_AQUA);
    MarkNpcSpokenTo(ENTITY_HOGGY);
    MarkNpcSpokenTo(ENTITY_TIMID);
    VarSet(VAR_WEDDING_RING_OBTAINED, TRUE);
    if (VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == TRUE && VarGet(VAR_TEN_MILLION_STEPS_RING_OBTAINED) == TRUE && VarGet(VAR_BIRTHDAY_RING_OBTAINED) == TRUE && VarGet(VAR_WEDDING_RING_OBTAINED) == TRUE && VarGet(VAR_MAILBOX_RING_OBTAINED) == TRUE && VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == TRUE && VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == TRUE && VarGet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE) != TRUE)
    {
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        ShowTalkMessage(gText_WeddingEvent_Kappa_Ceremony_AllSevenRingsCompletionAnnouncement);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        VarSet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, TRUE);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
    WaitFrames(60);
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    RunStaffCredits();
    ChangeMap(MAP_FARMHOUSE, X(303), Y(148));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(303), Y(148), FACING_RIGHT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_KAPPA, X(320), Y(148), FACING_LEFT);
    SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    ShowTalkMessage(gText_WeddingEvent_Kappa_Ceremony_KappaExplainsReturningToLakeAfterMarriage);
    CloseTalkWindow();
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_KAPPA);
    WaitFrames(30);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(30);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_WeddingEvent_Kappa_Ceremony_PlayerWondersWhyKappaMarriedHer);
    CloseTalkWindow();
    VarSet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
