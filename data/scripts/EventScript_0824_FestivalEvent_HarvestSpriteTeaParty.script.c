#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0824_FestivalEvent_HarvestSpriteTeaParty.h"

void EventScript_0824_FestivalEvent_HarvestSpriteTeaParty(void)
{
    ChangeMap(MAP_HARVEST_SPRITES_HUT, X(172), Y(123));
    SetEntityPosition(ENTITY_PLAYER, X(172), Y(123), FACING_DOWN);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_STAID, X(147), Y(NEG(8)), FACING_LEFT);
    SetEntityAnimation(ENTITY_STAID, ANIMATION_STAID_TEA_PARTY);
    SetEntityPosition(ENTITY_NAPPY, X(107), Y(NEG(25)), FACING_DOWN);
    SetEntityAnimation(ENTITY_NAPPY, ANIMATION_NAPPY_TEA_PARTY);
    SetEntityPosition(ENTITY_BOLD, X(128), Y(6), FACING_UP);
    SetEntityAnimation(ENTITY_BOLD, ANIMATION_BOLD_TEA_PARTY);
    SetEntityPosition(ENTITY_CHEF, X(93), Y(NEG(8)), FACING_RIGHT);
    SetEntityAnimation(ENTITY_CHEF, ANIMATION_CHEF_TEA_PARTY);
    SetEntityPosition(ENTITY_AQUA, X(112), Y(6), FACING_UP);
    SetEntityAnimation(ENTITY_AQUA, ANIMATION_AQUA_TEA_PARTY);
    SetEntityPosition(ENTITY_HOGGY, X(119), Y(NEG(25)), FACING_DOWN);
    SetEntityAnimation(ENTITY_HOGGY, ANIMATION_HOGGY_TEA_PARTY);
    SetEntityPosition(ENTITY_TIMID, X(131), Y(NEG(25)), FACING_DOWN);
    SetEntityAnimation(ENTITY_TIMID, ANIMATION_TIMID_TEA_PARTY);
    SetEntitySpritePriority(ENTITY_HOGGY, ENTITY_SPRITE_PRIORITY_HIGH);
    SetEntitySpritePriority(ENTITY_TIMID, ENTITY_SPRITE_PRIORITY_HIGH);
    SetEntitySpritePriority(ENTITY_NAPPY, ENTITY_SPRITE_PRIORITY_HIGH);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CHEF);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_ChefAsksIfEveryoneIsReady);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
    SetTalkNameplateCharacter(ENTITY_STAID);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_SpritesConfirmTheyAreReady);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_NAPPY);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_SpritesConfirmTheyAreReady);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BOLD);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_SpritesConfirmTheyAreReady);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_AQUA);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_SpritesConfirmTheyAreReady);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_HOGGY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_HOGGY);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_SpritesConfirmTheyAreReady);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
    SetTalkNameplateCharacter(ENTITY_TIMID);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_SpritesConfirmTheyAreReady);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CHEF);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_ChefStartsTeaParty);
    CloseTalkWindow();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_DRINK);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_DRINK);
    ClearPlayerHeldItem();
    WaitFrames(72);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    WaitFrames(60);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    SetEntitySpritePriority(ENTITY_HOGGY, ENTITY_SPRITE_PRIORITY_LOW);
    SetEntitySpritePriority(ENTITY_TIMID, ENTITY_SPRITE_PRIORITY_LOW);
    SetEntitySpritePriority(ENTITY_NAPPY, ENTITY_SPRITE_PRIORITY_LOW);
    ChangeMap(MAP_HARVEST_SPRITES_HUT, X(121), Y(165));
    SetEntityPosition(ENTITY_PLAYER, X(121), Y(165), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_STAID, X(91), Y(140), FACING_DOWN);
    SetEntityAnimation(ENTITY_STAID, ANIMATION_STAID_IDLE);
    SetEntityPosition(ENTITY_NAPPY, X(101), Y(140), FACING_DOWN);
    SetEntityAnimation(ENTITY_NAPPY, ANIMATION_NAPPY_IDLE);
    SetEntityPosition(ENTITY_BOLD, X(111), Y(140), FACING_DOWN);
    SetEntityAnimation(ENTITY_BOLD, ANIMATION_BOLD_IDLE);
    SetEntityPosition(ENTITY_CHEF, X(121), Y(140), FACING_DOWN);
    SetEntityAnimation(ENTITY_CHEF, ANIMATION_CHEF_IDLE);
    SetEntityPosition(ENTITY_AQUA, X(131), Y(140), FACING_DOWN);
    SetEntityAnimation(ENTITY_AQUA, ANIMATION_AQUA_IDLE);
    SetEntityPosition(ENTITY_HOGGY, X(141), Y(140), FACING_DOWN);
    SetEntityAnimation(ENTITY_HOGGY, ANIMATION_HOGGY_IDLE);
    SetEntityPosition(ENTITY_TIMID, X(151), Y(140), FACING_DOWN);
    SetEntityAnimation(ENTITY_TIMID, ANIMATION_TIMID_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
    SetTalkNameplateCharacter(ENTITY_STAID);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_StaidAnnouncesTeaPartyEnded);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BOLD);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_BoldCallsPlayerTheirGuest);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_AQUA);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_AquaPresentsRelaxTeaLeaves);
    CloseTalkWindow();
    WaitFrames(60);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
    SetPlayerHeldFood(ITEM_FOOD_RELAX_TEA_LEAVES);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
    SetTalkNameplateCharacter(ENTITY_TIMID);
    ShowTalkMessage(gText_FestivalEvent_HarvestSpriteTeaParty_TimidInvitesPlayerNextYear);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    AddNpcFriendship(ENTITY_STAID, 10);
    AddNpcFriendship(ENTITY_NAPPY, 10);
    AddNpcFriendship(ENTITY_BOLD, 10);
    AddNpcFriendship(ENTITY_CHEF, 10);
    AddNpcFriendship(ENTITY_AQUA, 10);
    AddNpcFriendship(ENTITY_HOGGY, 10);
    AddNpcFriendship(ENTITY_TIMID, 10);
    MarkNpcSpokenTo(ENTITY_STAID);
    MarkNpcSpokenTo(ENTITY_NAPPY);
    MarkNpcSpokenTo(ENTITY_BOLD);
    MarkNpcSpokenTo(ENTITY_CHEF);
    MarkNpcSpokenTo(ENTITY_AQUA);
    MarkNpcSpokenTo(ENTITY_HOGGY);
    MarkNpcSpokenTo(ENTITY_TIMID);
    ChangeMap(MAP_BEHIND_CHURCH, X(372), Y(312));
    SetEntityPosition(ENTITY_PLAYER, X(372), Y(312), FACING_DOWN);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetGameTime(18, 1);
    VarSet(VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
}
