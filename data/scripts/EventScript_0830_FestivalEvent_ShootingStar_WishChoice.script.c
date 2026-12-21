#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0830_FestivalEvent_ShootingStar_WishChoice.h"

void EventScript_0830_FestivalEvent_ShootingStar_WishChoice(void)
{
    int var_0, unused_1, var_2;
    VarSet(VAR_SHOOTING_STAR_WISH_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    PanCameraTo(X(236), Y(140), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    MoveEntityYTo(ENTITY_PLAYER, Y(248), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitForCameraMovement();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_STAR_SPARKLE);
    PlayStarSparkleEffect();
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_ShootingStar_WishChoice_PlayerMakesWishUponShootingStars);
    var_0 = Show3TalkChoices(gText_FestivalEvent_ShootingStar_WishChoice_WishForHealthyAnimals, gText_FestivalEvent_ShootingStar_WishChoice_WishForFriendshipWithTownspeople, gText_FestivalEvent_ShootingStar_WishChoice_WishForProfitableShipping);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CureAllSickLivestock();
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_LILLIA, 10);
            AddNpcFriendship(ENTITY_RICK, 10);
            AddNpcFriendship(ENTITY_POPURI, 10);
            AddNpcFriendship(ENTITY_BARLEY, 10);
            AddNpcFriendship(ENTITY_MAY, 10);
            AddNpcFriendship(ENTITY_SAIBARA, 10);
            AddNpcFriendship(ENTITY_GRAY, 10);
            AddNpcFriendship(ENTITY_DUKE, 10);
            AddNpcFriendship(ENTITY_MANNA, 10);
            AddNpcFriendship(ENTITY_BASIL, 10);
            AddNpcFriendship(ENTITY_ANNA, 10);
            AddNpcFriendship(ENTITY_MARY, 10);
            AddNpcFriendship(ENTITY_THOMAS, 10);
            AddNpcFriendship(ENTITY_HARRIS, 10);
            AddNpcFriendship(ENTITY_ELLEN, 10);
            AddNpcFriendship(ENTITY_STU, 10);
            AddNpcFriendship(ENTITY_JEFF, 10);
            AddNpcFriendship(ENTITY_SASHA, 10);
            AddNpcFriendship(ENTITY_KAREN, 10);
            AddNpcFriendship(ENTITY_DOCTOR, 10);
            AddNpcFriendship(ENTITY_ELLI, 10);
            AddNpcFriendship(ENTITY_CARTER, 10);
            AddNpcFriendship(ENTITY_CLIFF, 10);
            AddNpcFriendship(ENTITY_DOUG, 10);
            AddNpcFriendship(ENTITY_ANN, 10);
            AddNpcFriendship(ENTITY_KAI, 10);
            AddNpcFriendship(ENTITY_GOTZ, 10);
            AddNpcFriendship(ENTITY_ZACK, 10);
            AddNpcFriendship(ENTITY_WON, 10);
            AddNpcFriendship(ENTITY_GOURMET, 10);
            AddNpcFriendship(ENTITY_HARVEST_GODDESS, 10);
            AddNpcFriendship(ENTITY_VAN, 10);
            AddNpcFriendship(ENTITY_LOU_OR_RUBY, 10);
            AddNpcFriendship(ENTITY_CHILD, 10);
            AddNpcFriendship(ENTITY_STAID, 10);
            AddNpcFriendship(ENTITY_NAPPY, 10);
            AddNpcFriendship(ENTITY_BOLD, 10);
            AddNpcFriendship(ENTITY_CHEF, 10);
            AddNpcFriendship(ENTITY_AQUA, 10);
            AddNpcFriendship(ENTITY_HOGGY, 10);
            AddNpcFriendship(ENTITY_TIMID, 10);
            break;
        case CHOICE_OPTION_3:
            EnableShootingStarShippingBonus();
            break;
    }
    CloseTalkWindow();
    var_2 = RandomIntInclusive(1, 4);
    do
    {
        PlayStarSparkleEffect();
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_STAR_SPARKLE);
        WaitFrames(3);
        var_2 = var_2 - 1;
    }
    while (var_2 >= 0);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_ShootingStar_WishChoice_PlayerHopesWishComesTrue);
    CloseTalkWindow();
    VarSet(VAR_SHOOTING_STAR_WISH_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
