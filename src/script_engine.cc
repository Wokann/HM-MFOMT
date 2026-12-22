#include "constants/animals.h"
#include "constants/entities.h"
#include "constants/vars.h"
#include "script_engine.hh"
#include "utility/algorithm.hh"
#include "child.hh"
#include "game_scene_controller.hh"
#include "game_scene.hh"
#include "game_state_types.hh"
#include "wedding_date.hh"

extern "C" bool HasScriptTool(ScriptEngine * engine, u32 item_id);
extern "C" bool CanStoreScriptTool(ScriptEngine * engine, u32 tool_id);
extern "C" bool HasScriptFood(ScriptEngine * engine, u32 item_id);
extern "C" bool CanStoreScriptFood(ScriptEngine * engine, u32 item_id);
extern "C" bool HasScriptArticle(ScriptEngine * engine, u32 item_id);
extern "C" bool CanStoreScriptArticle(ScriptEngine * engine, u32 item_id);
extern "C" Animal * GetScriptAnimal(ScriptEngine * engine, i32 kind, i32 index);

ScriptEngine::ScriptEngine(GameStateSaveImage * image)
{
    save = image;
    scene = nullptr;
    event_context = 0;
}

ScriptEngine::ScriptEngine(GameStateSaveImage * image, GameScene * current_scene)
{
    save = image;
    scene = current_scene;
    event_context = 0;
}

void ScriptEngine::LoadById(int id, int context_value)
{
    Load(gEventScriptTable[id]);
    event_context = context_value;
}

void ScriptEngine::SetScene(GameScene * current_scene)
{
    scene = current_scene;
}

void ScriptEngine::ClearScene()
{
    scene = nullptr;
}

void ScriptEngine::Push(i32 value)
{
    stack.Push(value);
}

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global OnCall__12ScriptEnginei\n"
    "    .type OnCall__12ScriptEnginei, %function\n"
    "    .thumb_func\n"
    "OnCall__12ScriptEnginei:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x5c\n"
    "    adds r5, r0, #0\n"
    "    movs r0, #0xa9\n"
    "    lsls r0, r0, #1\n"
    "    cmp r1, r0\n"
    "    bls .LCallBranch640\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch640:\n"
    "    lsls r0, r1, #2\n"
    "    ldr r1, .LCallWord455\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord455:\n"
    "    .word .LScriptCallTable\n"
    ".LScriptCallTable:\n"
    "    .word .LCallDiscardArgument0\n"
    "    .word .LCallDiscardArgument1\n"
    "    .word .LCallSetEntityPosition\n"
    "    .word .LCallGetEntityX\n"
    "    .word .LCallGetEntityY\n"
    "    .word .LCallSetEntityFacing\n"
    "    .word .LCallGetEntityFacing\n"
    "    .word .LCallSetEntitySpritePriority\n"
    "    .word .LCallMoveEntityXTo\n"
    "    .word .LCallMoveEntityXToQ16\n"
    "    .word .LCallMoveEntityYTo\n"
    "    .word .LCallMoveEntityYToQ16\n"
    "    .word .LCallWaitForEntityMovement\n"
    "    .word .LCallSetEntityAnimation\n"
    "    .word .LCallIgnoreScriptArgument\n"
    "    .word .LCallMoveEntityOffMap\n"
    "    .word .LCallSetEntityAuxRenderProfile\n"
    "    .word .LCallShowEntityEmote\n"
    "    .word .LCallHideEntityEmote\n"
    "    .word .LCallGetOppositeFacing\n"
    "    .word .LCallGetEntityMapId\n"
    "    .word .LCallShowHarvestSpriteEffectAtOffset\n"
    "    .word .LCallChangeMap\n"
    "    .word .LCallPanCameraTo\n"
    "    .word .LCallWaitForCameraMovement\n"
    "    .word .LCallPlayBGM\n"
    "    .word .LCallStopBGM\n"
    "    .word .LCallPlaySoundSequence\n"
    "    .word .LCallStopAllSoundSequences\n"
    "    .word .LCallFadeOutBGM\n"
    "    .word .LCallClearTalkWindowAndHud\n"
    "    .word .LCallOpenTalkWindow\n"
    "    .word .LCallOpenTalkWindowWithoutPortrait\n"
    "    .word .LCallCloseTalkWindow\n"
    "    .word .LCallShowTalkMessage\n"
    "    .word .LCallShowSlowTalkMessage\n"
    "    .word .LCallShowInstantTalkMessage\n"
    "    .word .LCallShowTalkPromptWith2Choices\n"
    "    .word .LCallShowTalkPromptWith3Choices\n"
    "    .word .LCallShowTalkPromptWith4Choices\n"
    "    .word .LCallShow2TalkChoices\n"
    "    .word .LCallShow3TalkChoices\n"
    "    .word .LCallShow4TalkChoices\n"
    "    .word .LCallShow5TalkChoices\n"
    "    .word .LCallShow6TalkChoices\n"
    "    .word .LCallSetTalkNameplateCharacter\n"
    "    .word .LCallSetTalkNameplateText\n"
    "    .word .LCallClearTalkNameplate\n"
    "    .word .LCallSetTalkPortrait\n"
    "    .word .LCallClearTalkPortrait\n"
    "    .word .LCallShowTalkHeartIndicator\n"
    "    .word .LCallHideTalkHeartIndicator\n"
    "    .word .LCallFadeOutScreen\n"
    "    .word .LCallFadeInScreen\n"
    "    .word .LCallFadeInScreenWithoutSceneHook\n"
    "    .word .LCallWaitFrames\n"
    "    .word .LCallJumpToScript\n"
    "    .word .LCallSetTextVariableToNumber\n"
    "    .word .LCallSetTextVariableToFixedWidthNumber\n"
    "    .word .LCallSetTextVariableToString\n"
    "    .word .LCallRandomU15\n"
    "    .word .LCallRandomIntInclusive\n"
    "    .word .LCallVarGet\n"
    "    .word .LCallVarSet\n"
    "    .word .LCallIsPlayerHoldingNothing\n"
    "    .word .LCallGetPlayerHeldItemKind\n"
    "    .word .LCallIsPlayerHeldItemWrapped\n"
    "    .word .LCallGetPlayerHeldFoodId\n"
    "    .word .LCallGetPlayerHeldArticleId\n"
    "    .word .LCallGetPlayerHeldChickenSlot\n"
    "    .word .LCallUsePlayerHeldItem\n"
    "    .word .LCallClearPlayerHeldItem\n"
    "    .word .LCallSetPlayerHeldFood\n"
    "    .word .LCallSetPlayerHeldArticle\n"
    "    .word .LCallSetPlayerHeldWrappedFood\n"
    "    .word .LCallSetPlayerHeldWrappedArticle\n"
    "    .word .LCallCanDiscardPlayerHeldArticle\n"
    "    .word .LCallTryShipPlayerHeldItem\n"
    "    .word .LCallThrowPlayerHeldItem\n"
    "    .word .LCallGetPlayerHeldToolId\n"
    "    .word .LCallGetPlayerHeldToolStackCount\n"
    "    .word .LCallSetPlayerHeldTool\n"
    "    .word .LCallClearPlayerHeldTool\n"
    "    .word .LCallFindFoodInRucksack\n"
    "    .word .LCallFindArticleInRucksack\n"
    "    .word .LCallClearRucksackItemSlot\n"
    "    .word .LCallGetFirstFreeRucksackToolSlot\n"
    "    .word .LCallGetFirstFreeRucksackItemSlot\n"
    "    .word .LCallAddArticleToRucksack\n"
    "    .word .LCallAddFoodToRucksack\n"
    "    .word .LCallAddToolToRucksack\n"
    "    .word .LCallShowPlayerHoldingTool\n"
    "    .word .LCallChangePlayerStaminaAndFatigue\n"
    "    .word .LCallIsPlayerHoldingTool\n"
    "    .word .LCallPlayerOwnsTool\n"
    "    .word .LCallPlayerOwnsFood\n"
    "    .word .LCallPlayerOwnsArticle\n"
    "    .word .LCallRemoveAllOwnedArticles\n"
    "    .word .LCallObtainPowerBerry\n"
    "    .word .LCallObtainMysticBerry\n"
    "    .word .LCallIsPlayerRidingHorse\n"
    "    .word .LCallEnterHotSpringBathingState\n"
    "    .word .LCallExitHotSpringBathingState\n"
    "    .word .LCallPreservePlayerLocationForNextDay\n"
    "    .word .LCallClearPreservedPlayerLocation\n"
    "    .word .LCallGetPreservedPlayerMapId\n"
    "    .word .LCallEatRandomMeal\n"
    "    .word .LCallPreparePlayerForScriptedAnimation\n"
    "    .word .LCallRestorePlayerAfterScriptedAnimation\n"
    "    .word .LCallGetPresentedItemKind\n"
    "    .word .LCallGetPresentedItemId\n"
    "    .word .LCallIsPresentedItemGiftWrapped\n"
    "    .word .LCallCanStoreTool\n"
    "    .word .LCallCanStoreFood\n"
    "    .word .LCallCanStoreArticle\n"
    "    .word .LCallGivePlayerBasket\n"
    "    .word .LCallPlayerOwnsBasket\n"
    "    .word .LCallUpgradeRucksack\n"
    "    .word .LCallGetRucksackUpgradeLevel\n"
    "    .word .LCallSetPlayerActorUpdateSuspended\n"
    "    .word .LCallGetPlayerOutfitColor\n"
    "    .word .LCallSetPlayerOutfitColor\n"
    "    .word .LCallHasLocalLinkMilestone\n"
    "    .word .LCallHasReceivedLinkMilestone\n"
    "    .word .LCallSetLocalLinkMilestone\n"
    "    .word .LCallClearLocalLinkMilestone\n"
    "    .word .LCallIsCharacterBirthdayToday\n"
    "    .word .LCallGetNpcFriendship\n"
    "    .word .LCallAddNpcFriendship\n"
    "    .word .LCallSetNpcFriendship\n"
    "    .word .LCallGetDaysSinceLastSpokenToNpc\n"
    "    .word .LCallMarkNpcSpokenTo\n"
    "    .word .LCallWasNpcSpokenToToday\n"
    "    .word .LCallWasNpcSpokenToJustNow\n"
    "    .word .LCallHasMetNpc\n"
    "    .word .LCallMarkNpcGifted\n"
    "    .word .LCallWasNpcGiftedToday\n"
    "    .word .LCallGetMarriageCandidateLove\n"
    "    .word .LCallAddMarriageCandidateLove\n"
    "    .word .LCallSetMarriageCandidateLove\n"
    "    .word .LCallSetEntityEventScript\n"
    "    .word .LCallClearEntityEventScript\n"
    "    .word .LCallOpenSupermarketShop\n"
    "    .word .LCallOpenSupermarketPurchase\n"
    "    .word .LCallOpenWonShop\n"
    "    .word .LCallOpenCarpenterShop\n"
    "    .word .LCallOpenBlacksmithShop\n"
    "    .word .LCallOpenClinicShop\n"
    "    .word .LCallOpenBeachCafeShop\n"
    "    .word .LCallOpenYodelRanchShop\n"
    "    .word .LCallOpenWineryShop\n"
    "    .word .LCallOpenInnShop\n"
    "    .word .LCallOpenPoultryFarmShop\n"
    "    .word .LCallOpenVanShop\n"
    "    .word .LCallOpenGiftWrappingMenu\n"
    "    .word .LCallShowReferencePage\n"
    "    .word .LCallOpenBookList\n"
    "    .word .LCallOpenLetterList\n"
    "    .word .LCallOpenCalendar\n"
    "    .word .LCallOpenToolChest\n"
    "    .word .LCallOpenRefrigerator\n"
    "    .word .LCallOpenShelf\n"
    "    .word .LCallOpenClock\n"
    "    .word .LCallOpenCookingMenu\n"
    "    .word .LCallOpenRecipeList\n"
    "    .word .LCallRunGameCubeLink\n"
    "    .word .LCallOpenNameEntry\n"
    "    .word .LCallStartFarmInheritanceFlashback\n"
    "    .word .LCallOpenRucksackMenu\n"
    "    .word .LCallOpenTownMap\n"
    "    .word .LCallSelectFestivalAnimal\n"
    "    .word .LCallRunStaffCredits\n"
    "    .word .LCallOpenFarmingTutorial\n"
    "    .word .LCallPrepareClockMenuTransition\n"
    "    .word .LCallRestoreAfterClockMenu\n"
    "    .word .LCallPrepareCookingMenuTransition\n"
    "    .word .LCallRestoreAfterCookingMenu\n"
    "    .word .LCallPrepareRecipeMenuTransition\n"
    "    .word .LCallRestoreAfterRecipeMenu\n"
    "    .word .LCallIsAlbumInRecordPlayer\n"
    "    .word .LCallSwapRecordPlayerAlbum\n"
    "    .word .LCallRemoveRecordPlayerAlbum\n"
    "    .word .LCallLightFireplaceOnMap\n"
    "    .word .LCallIsFireplaceLitOnMap\n"
    "    .word .LCallSetVaseArticleId\n"
    "    .word .LCallGetVaseArticleId\n"
    "    .word .LCallIsChickenFeedTroughFilled\n"
    "    .word .LCallFillChickenFeedTrough\n"
    "    .word .LCallBeginEggIncubation\n"
    "    .word .LCallIsIncubatorOccupied\n"
    "    .word .LCallGetIncubatorCapacity\n"
    "    .word .LCallIsEggReadyToHatch\n"
    "    .word .LCallTryHatchEgg\n"
    "    .word .LCallIsBarnFeedTroughFilled\n"
    "    .word .LCallFillBarnFeedTrough\n"
    "    .word .LCallStartShipmentBoxDepositAnimation\n"
    "    .word .LCallGetPregnancyStallCapacity\n"
    "    .word .LCallIsBarnAnimalReadyToGiveBirth\n"
    "    .word .LCallTryDeliverBarnAnimal\n"
    "    .word .LCallBuildMountainCottage\n"
    "    .word .LCallBuildSeasideCottage\n"
    "    .word .LCallHasGoldenLumberOnFarm\n"
    "    .word .LCallOpenDoor\n"
    "    .word .LCallCloseDoor\n"
    "    .word .LCallRedrawRucksackShelfAfterPurchase\n"
    "    .word .LCallRedrawBlueFeatherShelfAfterPurchase\n"
    "    .word .LCallGetHarvestSpriteCurrentTask\n"
    "    .word .LCallGetHarvestSpriteWorkDaysLeft\n"
    "    .word .LCallGetHarvestSpriteTaskExperience\n"
    "    .word .LCallHasHarvestSpritePlayedMinigameToday\n"
    "    .word .LCallHasHarvestSpriteMinigameExperience\n"
    "    .word .LCallStartHarvestSpriteTask\n"
    "    .word .LCallEndHarvestSpriteTaskAfterToday\n"
    "    .word .LCallIsHarvestSpriteDailyWorkComplete\n"
    "    .word .LCallRunHarvestSpriteAnimalCareMinigame\n"
    "    .word .LCallRunHarvestSpriteHarvestingMinigame\n"
    "    .word .LCallRunHarvestSpriteWateringMinigame\n"
    "    .word .LCallRunChickenFestivalContest\n"
    "    .word .LCallRunHorseRace\n"
    "    .word .LCallPrepareHorseRaceEntries\n"
    "    .word .LCallOpenHorseRaceMedalExchange\n"
    "    .word .LCallRunFrisbeeGame\n"
    "    .word .LCallShowFrisbeeScoreboard\n"
    "    .word .LCallPrepareAnimalFestivalOpponents\n"
    "    .word .LCallGetTVShoppingSelection\n"
    "    .word .LCallGetPendingTVShoppingItem\n"
    "    .word .LCallIsTVShoppingDeliveryReady\n"
    "    .word .LCallSetTVShoppingSelection\n"
    "    .word .LCallConfirmTVShoppingOrder\n"
    "    .word .LCallCompleteTVShoppingDelivery\n"
    "    .word .LCallHasReachedHundredMillionG\n"
    "    .word .LCallHasRequiredVillagerFriendship\n"
    "    .word .LCallHasShippedOneOfEachCrop\n"
    "    .word .LCallAllAnimalsHaveHighAffection\n"
    "    .word .LCallHasShippedOneOfEachMineral\n"
    "    .word .LCallHasCaughtEveryFishSpecies\n"
    "    .word .LCallGetTotalFishCaught\n"
    "    .word .LCallHasObtainedMythicTool\n"
    "    .word .LCallHasShippedOneOfEachProduct\n"
    "    .word .LCallGetMoney\n"
    "    .word .LCallAddMoney\n"
    "    .word .LCallSubtractMoney\n"
    "    .word .LCallEnableScriptedNpcControl\n"
    "    .word .LCallDisableScriptedNpcControl\n"
    "    .word .LCallGetBlacksmithOrderId\n"
    "    .word .LCallIsBlacksmithOrderReady\n"
    "    .word .LCallCollectBlacksmithOrder\n"
    "    .word .LCallSetGameTime\n"
    "    .word .LCallIsLetterWaiting\n"
    "    .word .LCallIsLetterRead\n"
    "    .word .LCallDeliverLetter\n"
    "    .word .LCallMarkLetterRead\n"
    "    .word .LCallGetWaitingLetterCount\n"
    "    .word .LCallGetReadLetterCount\n"
    "    .word .LCallShowTelevisionMessage\n"
    "    .word .LCallSetTelevisionProgram\n"
    "    .word .LCallEndTelevisionProgram\n"
    "    .word .LCallRefreshAllNpcSchedules\n"
    "    .word .LCallDoesAnimalExist\n"
    "    .word .LCallCreateFarmHorse\n"
    "    .word .LCallRemoveFarmHorse\n"
    "    .word .LCallSetTextVariableToAnimalName\n"
    "    .word .LCallGetInteractingAnimalIndex\n"
    "    .word .LCallWasAnimalSpokenToToday\n"
    "    .word .LCallMarkAnimalSpokenTo\n"
    "    .word .LCallAddAnimalAffection\n"
    "    .word .LCallIsAnimalUnhappy\n"
    "    .word .LCallIsAnimalSick\n"
    "    .word .LCallIsAnimalPregnant\n"
    "    .word .LCallGetAnimalHealthyPregnancyDays\n"
    "    .word .LCallGetAnimalAge\n"
    "    .word .LCallGetAnimalAffection\n"
    "    .word .LCallGetAnimalGrowthStage\n"
    "    .word .LCallIsSheepSheared\n"
    "    .word .LCallCountLivestockByLifeState\n"
    "    .word .LCallShowLivestockNeglectDeathSummary\n"
    "    .word .LCallRemoveLivestockDeadFromNeglect\n"
    "    .word .LCallShowNaturalLivestockDeathSummary\n"
    "    .word .LCallRemoveNaturallyDeadLivestock\n"
    "    .word .LCallIsCowAtBarnSlot\n"
    "    .word .LCallGetCowCount\n"
    "    .word .LCallGetSheepCount\n"
    "    .word .LCallGetChickenCount\n"
    "    .word .LCallSetContestAnimal\n"
    "    .word .LCallClearContestAnimal\n"
    "    .word .LCallGetContestAnimalIndex\n"
    "    .word .LCallSetTextVariableToCaughtFishName\n"
    "    .word .LCallGetCaughtFishSizeInCentimeters\n"
    "    .word .LCallIsCaughtFishAtMaximumSize\n"
    "    .word .LCallIsKingFishCatch\n"
    "    .word .LCallSelectMoonViewingPartner\n"
    "    .word .LCallSelectMoonViewingPartner @ SelectMoonViewingPartnerAlias\n"
    "    .word .LCallGetCookingFestivalDishRating\n"
    "    .word .LCallSelectThomasStockingGift\n"
    "    .word .LCallGetRandomSpouseGiftArticleId\n"
    "    .word .LCallUnlockNextVanAlbum\n"
    "    .word .LCallAreAllVanAlbumsAvailable\n"
    "    .word .LCallSetPlayerNicknameForSpouse\n"
    "    .word .LCallPlacePlayerAtFarmhouseBed\n"
    "    .word .LCallFlashScreenColor\n"
    "    .word .LCallRebuildMapEntitiesForNewDay\n"
    "    .word .LCallCureAllSickLivestock\n"
    "    .word .LCallAddAffectionToAllFarmAnimals\n"
    "    .word .LCallEnableShootingStarShippingBonus\n"
    "    .word .LCallGetProductShipmentCount\n"
    "    .word .LCallCreatePlayerChildEntity\n"
    "    .word .LCallRelocateEntityToMap\n"
    "    .word .LCallCreateNewYearSunriseEffect\n"
    "    .word .LCallPlayNewYearSunriseEffect\n"
    "    .word .LCallDestroyNewYearSunriseEffect\n"
    "    .word .LCallPlayStarSparkleEffect\n"
    "    .word .LCallGetKnownRecipeCount\n"
    "    .word .LCallGenerateMineFloorLayout\n"
    "    .word .LCallDescendMineFloor\n"
    "    .word .LCallIsToolCursed\n"
    "    .word .LCallAdvanceCursedToolEquippedDays\n"
    "    .word .LCallTryRemoveCursedToolAtChurch\n"
    "    .word .LCallCreateEventIcon\n"
    "    .word .LCallRemoveEventIcon\n"
    "    .word .LCallGetFoodIconId\n"
    "    .word .LCallGetArticleIconId\n"
    "    .word .LCallGetToolIconId\n"
    "    .word .LCallSetTutorialFieldPlot\n"
    "    .word .LCallSetTutorialFieldPlot @ SpawnTutorialFieldEffect\n"
    "    .word .LCallSetTutorialFieldPlot @ PlaceTutorialEgg\n"
    "    .word .LCallSetTutorialFieldPlot @ HideTutorialEgg\n"
    "    .word .LCallBeginHoldingActorGraphic\n"
    "    .word .LCallSetTutorialFieldPlot @ SetTutorialActorRenderProfile\n"
    "    .word .LCallSetTextVariableToProductName\n"
    "    .word .LCallGetEventContextValue\n"
    "    .word .LCallCycleBackwardToNonCursedTool\n"
    "    .word .LCallIsMayonnaiseMakerInstalled\n"
    "    .word .LCallIsCheeseMakerInstalled\n"
    "    .word .LCallIsYarnMakerInstalled\n"
    "    .word .LCallGetFishCatchCount\n"
    "    .word .LCallGetLargestCaughtFishSize\n"
    "    .word .LCallIsRecipeRegistered\n"
    "    .word .LCallGetToolExperience\n"
    "    .word .LCallCountFestivalWinningAnimals\n"
    ".LCallDiscardArgument0:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    b .LCallBranch641\n"
    ".LCallDiscardArgument1:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r5, r2\n"
    ".LCallBranch641:\n"
    "    ldr r0, [r1]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch642\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch642:\n"
    "    subs r0, #1\n"
    "    str r0, [r1]\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetEntityPosition:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r6, r5, r3\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch643\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch643:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch644\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch644:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch645\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch645:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch646\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch646:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch647\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch647:\n"
    "    mov r6, r8\n"
    "    str r6, [sp]\n"
    "    bl SetEntityPosition__9GameSceneUiiiUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetEntityX:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch648\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch648:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LCallBranch649\n"
    "    bl .LCallBranch650\n"
    ".LCallBranch649:\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    bl GetEntityX__9GameSceneUi\n"
    "    bl .LCallBranch651\n"
    ".LCallGetEntityY:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch652\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch652:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LCallBranch653\n"
    "    bl .LCallBranch650\n"
    ".LCallBranch653:\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    bl GetEntityY__9GameSceneUi\n"
    "    bl .LCallBranch651\n"
    ".LCallSetEntityFacing:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch654\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch654:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch655\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch655:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch656\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch656:\n"
    "    bl SetEntityFacing__9GameSceneUiUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallShowHarvestSpriteEffectAtOffset:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r6, r5, r4\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch657\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch657:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch658\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch658:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch659\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch659:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch660\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch660:\n"
    "    bl ShowHarvestSpriteEffectAtOffset__9GameSceneUiii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetEntitySpritePriority:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch661\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch661:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch662\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch662:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch663\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch663:\n"
    "    bl SetEntitySpritePriority__9GameSceneUiUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetEntityFacing:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch664\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch664:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LCallBranch665\n"
    "    bl .LCallBranch650\n"
    ".LCallBranch665:\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    bl GetEntityFacing__9GameSceneUi\n"
    "    bl .LCallBranch651\n"
    ".LCallMoveEntityXTo:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r6, r5, r2\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch666\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch666:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch667\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch667:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch668\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch668:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch669\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch669:\n"
    "    lsls r3, r3, #0x10\n"
    "    bl MoveEntityXTo__9GameSceneUiUii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallMoveEntityXToQ16:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch670\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch670:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch671\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch671:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch672\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch672:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch673\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch673:\n"
    "    bl MoveEntityXTo__9GameSceneUiUii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallMoveEntityYTo:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch674\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch674:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch675\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch675:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch676\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch676:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch677\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch677:\n"
    "    lsls r3, r3, #0x10\n"
    "    bl MoveEntityYTo__9GameSceneUiUii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallMoveEntityYToQ16:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch678\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch678:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch679\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch679:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch680\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch680:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch681\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch681:\n"
    "    bl MoveEntityYTo__9GameSceneUiUii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWaitForEntityMovement:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch682\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch682:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch683\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch683:\n"
    "    bl WaitForEntityMovement__9GameSceneUi\n"
    "    bl .LCallBranch684\n"
    ".LCallSetEntityAnimation:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch685\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch685:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch686\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch686:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch687\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch687:\n"
    "    bl SetEntityAnimation__9GameSceneUiUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallIgnoreScriptArgument:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch688\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch688:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch689\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch689:\n"
    "    bl IgnoreScriptArgument__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallMoveEntityOffMap:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch690\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch690:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch691\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch691:\n"
    "    bl MoveEntityOffMap__9GameSceneUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallShowEntityEmote:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch692\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch692:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch693\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch693:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch694\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch694:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch695\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch695:\n"
    "    bl ShowEntityEmote__9GameSceneUiUiUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallHideEntityEmote:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch696\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch696:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch697\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch697:\n"
    "    bl HideEntityEmote__9GameSceneUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetEntityAuxRenderProfile:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch698\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch698:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch699\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch699:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch700\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch700:\n"
    "    bl SetEntityAuxRenderProfile__9GameSceneUiUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallChangeMap:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch701\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch701:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch702\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch702:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch703\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch703:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch704\n"
    "    bl ChangeMap__9GameSceneUiii\n"
    ".LCallBranch704:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord456\n"
    "    adds r0, r0, r1\n"
    "    bl ClearAll__13MapPatchFlags\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord456:\n"
    "    .word 0x3514\n"
    ".LCallPanCameraTo:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r6, r5, r2\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch705\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch705:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch706\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch706:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch707\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch707:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch708\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch708:\n"
    "    bl PanCameraTo__9GameSceneiiUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWaitForCameraMovement:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch709\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch709:\n"
    "    bl WaitForCameraMovement__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallPlayBGM:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch710\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch710:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch711\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch711:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r4, [r0]\n"
    "    cmp r4, #0\n"
    "    bne .LCallBranch712\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch712:\n"
    "    add r0, sp, #0xc\n"
    "    movs r2, #0\n"
    "    movs r3, #0\n"
    "    movs r1, #0x80\n"
    "    lsls r1, r1, #1\n"
    "    strh r1, [r0]\n"
    "    strh r1, [r0, #2]\n"
    "    strh r3, [r0, #4]\n"
    "    strb r2, [r0, #6]\n"
    "    strb r2, [r0, #7]\n"
    "    strb r2, [r0, #8]\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r6, #0\n"
    "    adds r2, r7, #0\n"
    "    add r3, sp, #0xc\n"
    "    bl PlayBGM__9GameSceneiUiRC20GameSceneBgmSettings\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallStopBGM:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch713\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch713:\n"
    "    bl StopBGM__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallPlaySoundSequence:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch714\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch714:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch715\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch715:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch716\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch716:\n"
    "    bl PlaySoundSequence__9GameSceneiUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallStopAllSoundSequences:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch717\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch717:\n"
    "    bl StopAllSoundSequences__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallClearTalkWindowAndHud:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch718\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch718:\n"
    "    bl ClearTalkWindowAndHud__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallOpenTalkWindow:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch719\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch719:\n"
    "    bl OpenTalkWindow__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenTalkWindowWithoutPortrait:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch720\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch720:\n"
    "    bl OpenTalkWindowWithoutPortrait__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallCloseTalkWindow:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch721\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch721:\n"
    "    bl CloseTalkWindow__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallShowSlowTalkMessage:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch722\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch722:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch723\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch723:\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r3, r0\n"
    "    bhi .LCallBranch724\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LCallBranch725\n"
    ".LCallBranch724:\n"
    "    ldr r1, .LCallWord457\n"
    ".LCallBranch725:\n"
    "    adds r0, r2, #0\n"
    "    movs r2, #0x40\n"
    "    bl ShowTalkMessage__9GameScenePCcUi\n"
    "    bl .LCallBranch684\n"
    ".LCallWord457:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallShowInstantTalkMessage:\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r5, r3\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch726\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch726:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch727\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch727:\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r3, r0\n"
    "    bhi .LCallBranch728\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LCallBranch729\n"
    ".LCallBranch728:\n"
    "    ldr r1, .LCallWord458\n"
    ".LCallBranch729:\n"
    "    adds r0, r2, #0\n"
    "    movs r2, #0\n"
    "    bl ShowTalkMessage__9GameScenePCcUi\n"
    "    bl .LCallBranch684\n"
    "    movs r0, r0\n"
    ".LCallWord458:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallShowTalkMessage:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch730\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch730:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch731\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch731:\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r3, r0\n"
    "    bhi .LCallBranch732\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LCallBranch733\n"
    ".LCallBranch732:\n"
    "    ldr r1, .LCallWord459\n"
    ".LCallBranch733:\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r4, #0\n"
    "    bl ShowTalkMessage__9GameScenePCcUi\n"
    "    bl .LCallBranch684\n"
    ".LCallWord459:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallSetTalkNameplateCharacter:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r5, r2\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch734\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch734:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch735\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch735:\n"
    "    bl TalkSetNameplateCharacter__9GameSceneUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetTalkNameplateText:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch736\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch736:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch737\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch737:\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r3, r0\n"
    "    bhi .LCallBranch738\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LCallBranch739\n"
    ".LCallBranch738:\n"
    "    ldr r1, .LCallWord460\n"
    ".LCallBranch739:\n"
    "    adds r0, r2, #0\n"
    "    bl TalkSetNameplateText__9GameScenePCc\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord460:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallClearTalkNameplate:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch740\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch740:\n"
    "    bl TalkClearNameplate__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallShowTalkPromptWith2Choices:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch741\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch741:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch742\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch742:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch743\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch743:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch744\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch744:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LCallBranch745\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r6, r1, r0\n"
    "    b .LCallBranch746\n"
    ".LCallBranch745:\n"
    "    ldr r6, .LCallWord461\n"
    ".LCallBranch746:\n"
    "    cmp r7, r4\n"
    "    bhi .LCallBranch747\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r7, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LCallBranch748\n"
    "    movs r0, r0\n"
    ".LCallWord461:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch747:\n"
    "    ldr r2, .LCallWord462\n"
    ".LCallBranch748:\n"
    "    cmp r8, r4\n"
    "    bhi .LCallBranch749\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LCallBranch750\n"
    "    movs r0, r0\n"
    ".LCallWord462:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch749:\n"
    "    ldr r3, .LCallWord463\n"
    ".LCallBranch750:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0\n"
    "    str r1, [sp]\n"
    "    str r1, [sp, #4]\n"
    "    adds r1, r6, #0\n"
    "    bl ShowTalkPromptChoices__9GameScenePCcN41\n"
    "    bl .LCallBranch684\n"
    "    movs r0, r0\n"
    ".LCallWord463:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallShowTalkPromptWith3Choices:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch751\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch751:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch752\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch752:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch753\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch753:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch754\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch754:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch755\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch755:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LCallBranch756\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r7, r1, r0\n"
    "    b .LCallBranch757\n"
    ".LCallBranch756:\n"
    "    ldr r7, .LCallWord464\n"
    ".LCallBranch757:\n"
    "    cmp r6, r4\n"
    "    bhi .LCallBranch758\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LCallBranch759\n"
    "    movs r0, r0\n"
    ".LCallWord464:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch758:\n"
    "    ldr r2, .LCallWord465\n"
    ".LCallBranch759:\n"
    "    cmp r8, r4\n"
    "    bhi .LCallBranch760\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LCallBranch761\n"
    "    movs r0, r0\n"
    ".LCallWord465:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch760:\n"
    "    ldr r3, .LCallWord466\n"
    ".LCallBranch761:\n"
    "    cmp sb, r4\n"
    "    bhi .LCallBranch762\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r4, sb\n"
    "    lsls r0, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LCallBranch763\n"
    "    movs r0, r0\n"
    ".LCallWord466:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch762:\n"
    "    ldr r1, .LCallWord467\n"
    ".LCallBranch763:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    str r1, [sp]\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #4]\n"
    "    adds r1, r7, #0\n"
    "    bl ShowTalkPromptChoices__9GameScenePCcN41\n"
    "    bl .LCallBranch684\n"
    "    movs r0, r0\n"
    ".LCallWord467:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallShowTalkPromptWith4Choices:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r5, r0\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sl, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch764\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch764:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch765\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch765:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch766\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch766:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch767\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch767:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch768\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch768:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch769\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch769:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LCallBranch770\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r7, r1, r0\n"
    "    b .LCallBranch771\n"
    ".LCallBranch770:\n"
    "    ldr r7, .LCallWord468\n"
    ".LCallBranch771:\n"
    "    cmp r6, r4\n"
    "    bhi .LCallBranch772\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LCallBranch773\n"
    "    movs r0, r0\n"
    ".LCallWord468:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch772:\n"
    "    ldr r2, .LCallWord469\n"
    ".LCallBranch773:\n"
    "    cmp r8, r4\n"
    "    bhi .LCallBranch774\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LCallBranch775\n"
    "    movs r0, r0\n"
    ".LCallWord469:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch774:\n"
    "    ldr r3, .LCallWord470\n"
    ".LCallBranch775:\n"
    "    cmp sb, r4\n"
    "    bhi .LCallBranch776\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r6, sb\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r6, r1, r0\n"
    "    b .LCallBranch777\n"
    "    movs r0, r0\n"
    ".LCallWord470:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch776:\n"
    "    ldr r6, .LCallWord471\n"
    ".LCallBranch777:\n"
    "    cmp sl, r4\n"
    "    bhi .LCallBranch778\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r4, sl\n"
    "    lsls r0, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LCallBranch779\n"
    "    movs r0, r0\n"
    ".LCallWord471:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch778:\n"
    "    ldr r1, .LCallWord472\n"
    ".LCallBranch779:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    str r6, [sp]\n"
    "    str r1, [sp, #4]\n"
    "    adds r1, r7, #0\n"
    "    bl ShowTalkPromptChoices__9GameScenePCcN41\n"
    "    bl .LCallBranch684\n"
    ".LCallWord472:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallShow2TalkChoices:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch780\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch780:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch781\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch781:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch782\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch782:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LCallBranch783\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LCallBranch784\n"
    ".LCallBranch783:\n"
    "    ldr r3, .LCallWord473\n"
    ".LCallBranch784:\n"
    "    cmp r6, r4\n"
    "    bhi .LCallBranch785\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LCallBranch786\n"
    "    movs r0, r0\n"
    ".LCallWord473:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch785:\n"
    "    ldr r2, .LCallWord474\n"
    ".LCallBranch786:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0\n"
    "    str r1, [sp]\n"
    "    str r1, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    adds r1, r3, #0\n"
    "    movs r3, #0\n"
    "    bl ShowTalkChoices__9GameScenePCcN51\n"
    "    bl .LCallBranch684\n"
    "    movs r0, r0\n"
    ".LCallWord474:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallShow3TalkChoices:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch787\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch787:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch788\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch788:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch789\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch789:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch790\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch790:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LCallBranch791\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r6, r1, r0\n"
    "    b .LCallBranch792\n"
    ".LCallBranch791:\n"
    "    ldr r6, .LCallWord475\n"
    ".LCallBranch792:\n"
    "    cmp r7, r4\n"
    "    bhi .LCallBranch793\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r7, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LCallBranch794\n"
    "    movs r0, r0\n"
    ".LCallWord475:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch793:\n"
    "    ldr r2, .LCallWord476\n"
    ".LCallBranch794:\n"
    "    cmp r8, r4\n"
    "    bhi .LCallBranch795\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LCallBranch796\n"
    "    movs r0, r0\n"
    ".LCallWord476:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch795:\n"
    "    ldr r3, .LCallWord477\n"
    ".LCallBranch796:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0\n"
    "    str r1, [sp]\n"
    "    str r1, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    adds r1, r6, #0\n"
    "    bl ShowTalkChoices__9GameScenePCcN51\n"
    "    bl .LCallBranch684\n"
    ".LCallWord477:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallShow4TalkChoices:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch797\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch797:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch798\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch798:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch799\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch799:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch800\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch800:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch801\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch801:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LCallBranch802\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r7, r1, r0\n"
    "    b .LCallBranch803\n"
    ".LCallBranch802:\n"
    "    ldr r7, .LCallWord478\n"
    ".LCallBranch803:\n"
    "    cmp r6, r4\n"
    "    bhi .LCallBranch804\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LCallBranch805\n"
    "    movs r0, r0\n"
    ".LCallWord478:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch804:\n"
    "    ldr r2, .LCallWord479\n"
    ".LCallBranch805:\n"
    "    cmp r8, r4\n"
    "    bhi .LCallBranch806\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LCallBranch807\n"
    "    movs r0, r0\n"
    ".LCallWord479:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch806:\n"
    "    ldr r3, .LCallWord480\n"
    ".LCallBranch807:\n"
    "    cmp sb, r4\n"
    "    bhi .LCallBranch808\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r4, sb\n"
    "    lsls r0, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LCallBranch809\n"
    "    movs r0, r0\n"
    ".LCallWord480:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch808:\n"
    "    ldr r1, .LCallWord481\n"
    ".LCallBranch809:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    str r1, [sp]\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    adds r1, r7, #0\n"
    "    bl ShowTalkChoices__9GameScenePCcN51\n"
    "    bl .LCallBranch684\n"
    ".LCallWord481:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallShow5TalkChoices:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r5, r0\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sl, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch810\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch810:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch811\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch811:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch812\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch812:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch813\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch813:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch814\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch814:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch815\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch815:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LCallBranch816\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r7, r1, r0\n"
    "    b .LCallBranch817\n"
    ".LCallBranch816:\n"
    "    ldr r7, .LCallWord482\n"
    ".LCallBranch817:\n"
    "    cmp r6, r4\n"
    "    bhi .LCallBranch818\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LCallBranch819\n"
    "    movs r0, r0\n"
    ".LCallWord482:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch818:\n"
    "    ldr r2, .LCallWord483\n"
    ".LCallBranch819:\n"
    "    cmp r8, r4\n"
    "    bhi .LCallBranch820\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r3, r8\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LCallBranch821\n"
    "    movs r0, r0\n"
    ".LCallWord483:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch820:\n"
    "    ldr r3, .LCallWord484\n"
    ".LCallBranch821:\n"
    "    cmp sb, r4\n"
    "    bhi .LCallBranch822\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r6, sb\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r6, r1, r0\n"
    "    b .LCallBranch823\n"
    "    movs r0, r0\n"
    ".LCallWord484:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch822:\n"
    "    ldr r6, .LCallWord485\n"
    ".LCallBranch823:\n"
    "    cmp sl, r4\n"
    "    bhi .LCallBranch824\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r4, sl\n"
    "    lsls r0, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LCallBranch825\n"
    "    movs r0, r0\n"
    ".LCallWord485:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch824:\n"
    "    ldr r1, .LCallWord486\n"
    ".LCallBranch825:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    str r6, [sp]\n"
    "    str r1, [sp, #4]\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #8]\n"
    "    adds r1, r7, #0\n"
    "    bl ShowTalkChoices__9GameScenePCcN51\n"
    "    bl .LCallBranch684\n"
    ".LCallWord486:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallShow6TalkChoices:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov ip, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch826\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch826:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sl, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch827\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch827:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch828\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch828:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch829\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch829:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch830\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch830:\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch831\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch831:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch832\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch832:\n"
    "    ldr r4, [r5, #0x10]\n"
    "    cmp r3, r4\n"
    "    bhi .LCallBranch833\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    mov r8, r1\n"
    "    b .LCallBranch834\n"
    ".LCallBranch833:\n"
    "    ldr r2, .LCallWord487\n"
    "    mov r8, r2\n"
    ".LCallBranch834:\n"
    "    cmp r6, r4\n"
    "    bhi .LCallBranch835\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LCallBranch836\n"
    ".LCallWord487:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch835:\n"
    "    ldr r2, .LCallWord488\n"
    ".LCallBranch836:\n"
    "    cmp r7, r4\n"
    "    bhi .LCallBranch837\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r7, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r3, r1, r0\n"
    "    b .LCallBranch838\n"
    ".LCallWord488:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch837:\n"
    "    ldr r3, .LCallWord489\n"
    ".LCallBranch838:\n"
    "    cmp sb, r4\n"
    "    bhi .LCallBranch839\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r6, sb\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r7, r1, r0\n"
    "    b .LCallBranch840\n"
    "    movs r0, r0\n"
    ".LCallWord489:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch839:\n"
    "    ldr r7, .LCallWord490\n"
    ".LCallBranch840:\n"
    "    cmp sl, r4\n"
    "    bhi .LCallBranch841\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r6, sl\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r6, r1, r0\n"
    "    b .LCallBranch842\n"
    "    movs r0, r0\n"
    ".LCallWord490:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch841:\n"
    "    ldr r6, .LCallWord491\n"
    ".LCallBranch842:\n"
    "    cmp ip, r4\n"
    "    bhi .LCallBranch843\n"
    "    ldr r1, [r5, #0x14]\n"
    "    mov r4, ip\n"
    "    lsls r0, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LCallBranch844\n"
    "    movs r0, r0\n"
    ".LCallWord491:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBranch843:\n"
    "    ldr r1, .LCallWord492\n"
    ".LCallBranch844:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    str r7, [sp]\n"
    "    str r6, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    mov r1, r8\n"
    "    bl ShowTalkChoices__9GameScenePCcN51\n"
    "    bl .LCallBranch684\n"
    "    movs r0, r0\n"
    ".LCallWord492:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallSetTalkPortrait:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch845\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch845:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch846\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch846:\n"
    "    bl TalkSetPortrait__9GameSceneUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallClearTalkPortrait:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch847\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch847:\n"
    "    bl TalkClearPortrait__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallShowTalkHeartIndicator:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch848\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch848:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch849\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch849:\n"
    "    bl TalkShowHeartIndicator__9GameSceneUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallHideTalkHeartIndicator:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch850\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch850:\n"
    "    bl TalkHideHeartIndicator__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallFadeOutScreen:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch851\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch851:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch852\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch852:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LCallBranch853\n"
    "    b .LCallBranch684\n"
    ".LCallBranch853:\n"
    "    mov r3, sp\n"
    "    movs r0, #1\n"
    "    strb r0, [r3]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r3, #1\n"
    "    bl FadeScreen__9GameSceneUiibT3\n"
    "    b .LCallBranch684\n"
    ".LCallFadeInScreen:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch854\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch854:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch855\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch855:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LCallBranch856\n"
    "    b .LCallBranch684\n"
    ".LCallBranch856:\n"
    "    mov r3, sp\n"
    "    movs r0, #1\n"
    "    strb r0, [r3]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r3, #0\n"
    "    bl FadeScreen__9GameSceneUiibT3\n"
    "    b .LCallBranch684\n"
    ".LCallFadeInScreenWithoutSceneHook:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch857\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch857:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch858\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch858:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LCallBranch859\n"
    "    b .LCallBranch684\n"
    ".LCallBranch859:\n"
    "    mov r3, sp\n"
    "    movs r0, #0\n"
    "    strb r0, [r3]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r3, #0\n"
    "    bl FadeScreen__9GameSceneUiibT3\n"
    "    b .LCallBranch684\n"
    ".LCallWaitFrames:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch860\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch860:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch861\n"
    "    b .LCallBranch684\n"
    ".LCallBranch861:\n"
    "    bl WaitFrames__9GameScenei\n"
    "    b .LCallBranch684\n"
    ".LCallJumpToScript:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch862\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch862:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch863\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch863:\n"
    "    movs r2, #0\n"
    "    bl JumpToScript__9GameSceneii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetTextVariableToNumber:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch864\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch864:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch865\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch865:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch866\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch866:\n"
    "    bl TextVariableSetNumber__9GameSceneUii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetTextVariableToFixedWidthNumber:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch867\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch867:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch868\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch868:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch869\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch869:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch870\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch870:\n"
    "    bl TextVariableSetNumberFieldWidth__9GameSceneUiiUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetTextVariableToString:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch871\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch871:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r4, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch872\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch872:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch873\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch873:\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r6, r0\n"
    "    bhi .LCallBranch874\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r6, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r1, r0\n"
    "    b .LCallBranch875\n"
    ".LCallBranch874:\n"
    "    ldr r2, .LCallWord493\n"
    ".LCallBranch875:\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r4, #0\n"
    "    bl TextVariableSetString__9GameSceneUiPCc\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord493:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallRandomU15:\n"
    "    bl rand\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LCallWord494\n"
    "    ands r4, r0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallWord494:\n"
    "    .word 0x7fff\n"
    ".LCallRandomIntInclusive:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch877\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch877:\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r5, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch878\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch878:\n"
    "    cmp r5, r7\n"
    "    bgt .LCallBranch879\n"
    "    bl rand\n"
    "    subs r1, r7, r5\n"
    "    adds r1, #1\n"
    "    bl __modsi3\n"
    "    adds r2, r0, r5\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch879:\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bls .LCallBranch881\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch881:\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    movs r1, #0\n"
    "    bl .LCallBranch882\n"
    ".LCallVarGet:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch883\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch883:\n"
    "    adds r0, r5, #0\n"
    "    bl VarGet__12ScriptEngineUi\n"
    "    bl .LCallBranch651\n"
    ".LCallVarSet:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch884\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch884:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch885\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch885:\n"
    "    adds r0, r5, #0\n"
    "    bl VarSet__12ScriptEngineUii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetOppositeFacing:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r4, [r1]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r2, r0\n"
    "    ldr r3, [r0]\n"
    "    adds r7, r1, #0\n"
    "    mov r8, r2\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch886\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r7]\n"
    ".LCallBranch886:\n"
    "    cmp r3, #1\n"
    "    beq .LCallBranch887\n"
    "    cmp r3, #1\n"
    "    bgt .LCallBranch888\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch889\n"
    "    b .LCallBranch890\n"
    ".LCallBranch888:\n"
    "    cmp r3, #2\n"
    "    beq .LCallBranch891\n"
    "    cmp r3, #3\n"
    "    beq .LCallBranch892\n"
    "    b .LCallBranch890\n"
    ".LCallBranch889:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch893\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch893:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #1\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallBranch887:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch895\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch895:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #0\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallBranch891:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch896\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch896:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #3\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallBranch892:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch897\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch897:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #2\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallBranch890:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch898\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch898:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #1\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallGetEntityMapId:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch899\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch899:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LCallBranch900\n"
    "    bl .LCallBranch650\n"
    ".LCallBranch900:\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    bl GetEntityMapId__9GameSceneUi\n"
    "    bl .LCallBranch651\n"
    ".LCallIsPlayerHoldingNothing:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord495\n"
    "    adds r0, r0, r3\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    bl .LCallBranch876\n"
    ".LCallWord495:\n"
    "    .word 0x1c3c\n"
    ".LCallCanDiscardPlayerHeldArticle:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord496\n"
    "    adds r4, r0, r2\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch901\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    adds r6, r0, #0\n"
    "    cmp r6, #1\n"
    "    bne .LCallBranch901\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C8HeldItem\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x2c\n"
    "    strb r1, [r0]\n"
    "    bl CanBeDiscarded__C7Article\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch901\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch902\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch902:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r6, [r0]\n"
    "    bl .LCallBranch903\n"
    ".LCallWord496:\n"
    "    .word 0x1c3c\n"
    ".LCallBranch901:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch904\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch904:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #0\n"
    "    bl .LCallBranch905\n"
    ".LCallGetPlayerHeldItemKind:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord497\n"
    "    adds r4, r0, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch906\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallWord497:\n"
    "    .word 0x1c3c\n"
    ".LCallBranch906:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch907\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch907:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    bl .LCallBranch905\n"
    ".LCallIsPlayerHeldItemWrapped:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord498\n"
    "    adds r4, r0, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch908\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemWrapped\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallWord498:\n"
    "    .word 0x1c3c\n"
    ".LCallBranch908:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch909\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch909:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #0\n"
    "    bl .LCallBranch905\n"
    ".LCallGetPlayerHeldFoodId:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord499\n"
    "    adds r4, r0, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch910\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch910\n"
    "    add r0, sp, #0xc\n"
    "    adds r1, r4, #0\n"
    "    bl GetHeldFood\n"
    "    add r0, sp, #0xc\n"
    "    bl GetId__C4Food\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    "    movs r0, r0\n"
    ".LCallWord499:\n"
    "    .word 0x1c3c\n"
    ".LCallBranch910:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch911\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch911:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    bl .LCallBranch905\n"
    ".LCallGetPlayerHeldArticleId:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord500\n"
    "    adds r4, r0, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch912\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #1\n"
    "    bne .LCallBranch912\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C8HeldItem\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x2d\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C7Article\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallWord500:\n"
    "    .word 0x1c3c\n"
    ".LCallBranch912:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch913\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch913:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    bl .LCallBranch905\n"
    ".LCallGetPlayerHeldChickenSlot:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord501\n"
    "    adds r4, r0, r1\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch914\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #3\n"
    "    bne .LCallBranch914\n"
    "    adds r0, r4, #0\n"
    "    bl GetHeldChickenSlot\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallWord501:\n"
    "    .word 0x1c3c\n"
    ".LCallBranch914:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch915\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch915:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    bl .LCallBranch905\n"
    ".LCallUsePlayerHeldItem:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch916\n"
    "    b .LCallBranch684\n"
    ".LCallBranch916:\n"
    "    bl UsePlayerHeldItem__9GameScene\n"
    "    b .LCallBranch684\n"
    ".LCallClearPlayerHeldItem:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch917\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch917:\n"
    "    bl ClearPlayerHeldItem__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetPlayerHeldFood:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r5, r2\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch918\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch918:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    bne .LCallBranch919\n"
    "    b .LCallBranch684\n"
    ".LCallBranch919:\n"
    "    add r4, sp, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl __4FoodUi\n"
    "    ldrb r1, [r4]\n"
    "    mov r0, sp\n"
    "    adds r0, #0x11\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #8\n"
    "    orrs r0, r1\n"
    "    mov r1, sp\n"
    "    adds r1, #0x12\n"
    "    ldrb r1, [r1]\n"
    "    lsls r1, r1, #0x10\n"
    "    orrs r1, r0\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItemG4Food\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #0\n"
    "    bl SetPlayerHeldItem__9GameSceneRC12RucksackItemb\n"
    "    b .LCallBranch684\n"
    ".LCallSetPlayerHeldArticle:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch920\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch920:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    beq .LCallBranch684\n"
    "    mov r4, sp\n"
    "    adds r4, #0x2e\n"
    "    adds r0, r4, #0\n"
    "    bl __7ArticleUi\n"
    "    ldrb r1, [r4]\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItemG7Article\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #0\n"
    "    bl SetPlayerHeldItem__9GameSceneRC12RucksackItemb\n"
    "    b .LCallBranch684\n"
    ".LCallSetPlayerHeldWrappedFood:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch921\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch921:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    beq .LCallBranch684\n"
    "    add r4, sp, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl __4FoodUi\n"
    "    ldrb r1, [r4]\n"
    "    mov r0, sp\n"
    "    adds r0, #0x11\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #8\n"
    "    orrs r0, r1\n"
    "    mov r1, sp\n"
    "    adds r1, #0x12\n"
    "    ldrb r1, [r1]\n"
    "    lsls r1, r1, #0x10\n"
    "    orrs r1, r0\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItemG4Food\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #1\n"
    "    bl SetPlayerHeldItem__9GameSceneRC12RucksackItemb\n"
    "    b .LCallBranch684\n"
    ".LCallSetPlayerHeldWrappedArticle:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch922\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch922:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    beq .LCallBranch684\n"
    "    mov r4, sp\n"
    "    adds r4, #0x2f\n"
    "    adds r0, r4, #0\n"
    "    bl __7ArticleUi\n"
    "    ldrb r1, [r4]\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItemG7Article\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #1\n"
    "    bl SetPlayerHeldItem__9GameSceneRC12RucksackItemb\n"
    "    b .LCallBranch684\n"
    ".LCallTryShipPlayerHeldItem:\n"
    "    movs r4, #0\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch923\n"
    "    bl TryShipPlayerHeldItem__9GameScene\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    ".LCallBranch923:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bhi .LCallBranch924\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r4, [r0]\n"
    "    adds r0, r3, #1\n"
    "    str r0, [r1]\n"
    ".LCallBranch924:\n"
    "    cmp r4, #0\n"
    "    bne .LCallBranch684\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch684:\n"
    "    movs r0, #1\n"
    "    bl .LCallBranch925\n"
    ".LCallThrowPlayerHeldItem:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch684\n"
    "    bl ThrowPlayerHeldItem__9GameScene\n"
    "    b .LCallBranch684\n"
    ".LCallGetPlayerHeldToolId:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord502\n"
    "    adds r4, r0, r1\n"
    "    movs r6, #1\n"
    "    rsbs r6, r6, #0\n"
    "    adds r0, r4, #0\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch926\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x30\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    adds r6, r0, #0\n"
    ".LCallBranch926:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch927\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch927:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r6, [r0]\n"
    "    bl .LCallBranch903\n"
    "    movs r0, r0\n"
    ".LCallWord502:\n"
    "    .word 0x1c44\n"
    ".LCallGetPlayerHeldToolStackCount:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord503\n"
    "    adds r4, r0, r6\n"
    "    movs r6, #1\n"
    "    rsbs r6, r6, #0\n"
    "    adds r0, r4, #0\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch928\n"
    "    adds r0, r4, #0\n"
    "    bl GetAmount__C9ToolStack\n"
    "    adds r6, r0, #0\n"
    ".LCallBranch928:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch929\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch929:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r6, [r0]\n"
    "    bl .LCallBranch903\n"
    "    movs r0, r0\n"
    ".LCallWord503:\n"
    "    .word 0x1c44\n"
    ".LCallSetPlayerHeldTool:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r3, r5, r1\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch930\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch930:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch931\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch931:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r5, [r0]\n"
    "    ldr r3, .LCallWord504\n"
    "    adds r5, r5, r3\n"
    "    mov r4, sp\n"
    "    adds r4, #0x31\n"
    "    adds r0, r4, #0\n"
    "    bl __4ToolUi\n"
    "    ldrb r1, [r4]\n"
    "    add r0, sp, #0xc\n"
    "    adds r2, r6, #0\n"
    "    bl __9ToolStackG4ToolUi\n"
    "    adds r0, r5, #0\n"
    "    b .LCallBranch932\n"
    "    movs r0, r0\n"
    ".LCallWord504:\n"
    "    .word 0x1c44\n"
    ".LCallCycleBackwardToNonCursedTool:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord505\n"
    "    adds r7, r0, r6\n"
    "    movs r6, #0\n"
    "    b .LCallBranch933\n"
    ".LCallWord505:\n"
    "    .word 0x1be8\n"
    ".LCallBranch936:\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x32\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #5\n"
    "    beq .LCallBranch934\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x33\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0xd\n"
    "    beq .LCallBranch934\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x34\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x15\n"
    "    beq .LCallBranch934\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x35\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x1d\n"
    "    beq .LCallBranch934\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x36\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x25\n"
    "    beq .LCallBranch934\n"
    "    adds r0, r4, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x37\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x2d\n"
    "    beq .LCallBranch934\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch934:\n"
    "    adds r6, #1\n"
    ".LCallBranch933:\n"
    "    cmp r6, #9\n"
    "    bls .LCallBranch935\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch935:\n"
    "    adds r0, r7, #0\n"
    "    bl CycleFarmerToolBackward\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord506\n"
    "    adds r4, r0, r2\n"
    "    adds r0, r4, #0\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch936\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord506:\n"
    "    .word 0x1c44\n"
    ".LCallClearPlayerHeldTool:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r4, [r0]\n"
    "    ldr r6, .LCallWord507\n"
    "    adds r4, r4, r6\n"
    "    add r0, sp, #0xc\n"
    "    bl __9ToolStack\n"
    "    adds r0, r4, #0\n"
    ".LCallBranch932:\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #2\n"
    "    bl memcpy\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord507:\n"
    "    .word 0x1c44\n"
    ".LCallFindFoodInRucksack:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch937\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch937:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord508\n"
    "    adds r0, r0, r3\n"
    "    bl GetFirstSlotWithFood__C8RucksackUi\n"
    "    bl .LCallBranch651\n"
    ".LCallWord508:\n"
    "    .word 0x1c48\n"
    ".LCallFindArticleInRucksack:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch938\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch938:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord509\n"
    "    adds r0, r0, r3\n"
    "    bl GetFirstSlotWithArticle__C8RucksackUi\n"
    "    bl .LCallBranch651\n"
    ".LCallWord509:\n"
    "    .word 0x1c48\n"
    ".LCallClearRucksackItemSlot:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch939\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch939:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord510\n"
    "    adds r0, r0, r2\n"
    "    bl GetItemAt__8RucksackUi\n"
    "    adds r4, r0, #0\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItem\n"
    "    ldr r0, [sp, #0xc]\n"
    "    str r0, [r4]\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord510:\n"
    "    .word 0x1c48\n"
    ".LCallGetFirstFreeRucksackToolSlot:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LCallWord511\n"
    "    adds r0, r0, r4\n"
    "    bl GetFirstFreeToolSlot__C8Rucksack\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    bl .LCallBranch876\n"
    ".LCallWord511:\n"
    "    .word 0x1c48\n"
    ".LCallGetFirstFreeRucksackItemSlot:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord512\n"
    "    adds r0, r0, r2\n"
    "    bl GetFirstFreeItemSlot__C8Rucksack\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallWord512:\n"
    "    .word 0x1c48\n"
    ".LCallAddArticleToRucksack:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch940\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch940:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch941\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch941:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord513\n"
    "    adds r0, r0, r3\n"
    "    bl AddAmountOfArticle__8RucksackUiUi\n"
    "    bl .LCallBranch651\n"
    "    movs r0, r0\n"
    ".LCallWord513:\n"
    "    .word 0x1c48\n"
    ".LCallAddFoodToRucksack:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch942\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch942:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch943\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch943:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord514\n"
    "    adds r0, r0, r3\n"
    "    bl AddAmountOfFood__8RucksackUiUi\n"
    "    bl .LCallBranch651\n"
    "    movs r0, r0\n"
    ".LCallWord514:\n"
    "    .word 0x1c48\n"
    ".LCallAddToolToRucksack:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch944\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch944:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch945\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch945:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord515\n"
    "    adds r0, r0, r3\n"
    "    bl AddAmountOfTool__8RucksackUiUi\n"
    "    bl .LCallBranch651\n"
    "    movs r0, r0\n"
    ".LCallWord515:\n"
    "    .word 0x1c48\n"
    ".LCallHasLocalLinkMilestone:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch946\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch946:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r3, #0\n"
    "    cmp r3, #0\n"
    "    bge .LCallBranch947\n"
    "    adds r2, r3, #7\n"
    ".LCallBranch947:\n"
    "    asrs r2, r2, #3\n"
    "    lsls r1, r2, #3\n"
    "    subs r1, r3, r1\n"
    "    ldr r3, .LCallWord516\n"
    "    adds r0, r0, r3\n"
    "    adds r0, r0, r2\n"
    "    ldrb r2, [r0]\n"
    "    asrs r2, r1\n"
    "    movs r0, #1\n"
    "    ands r2, r0\n"
    "    bl .LCallBranch880\n"
    ".LCallWord516:\n"
    "    .word 0x2215\n"
    ".LCallHasReceivedLinkMilestone:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch948\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch948:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    adds r2, r3, #0\n"
    "    cmp r3, #0\n"
    "    bge .LCallBranch949\n"
    "    adds r2, r3, #7\n"
    ".LCallBranch949:\n"
    "    asrs r2, r2, #3\n"
    "    lsls r1, r2, #3\n"
    "    subs r1, r3, r1\n"
    "    ldr r3, .LCallWord517\n"
    "    adds r0, r0, r3\n"
    "    adds r0, r0, r2\n"
    "    ldrb r2, [r0]\n"
    "    asrs r2, r1\n"
    "    movs r0, #1\n"
    "    ands r2, r0\n"
    "    bl .LCallBranch880\n"
    ".LCallWord517:\n"
    "    .word 0x220c\n"
    ".LCallSetLocalLinkMilestone:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r5, r4\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch950\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LCallBranch950:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r2, [r0]\n"
    "    adds r0, r3, #0\n"
    "    cmp r3, #0\n"
    "    bge .LCallBranch951\n"
    "    adds r0, r3, #7\n"
    ".LCallBranch951:\n"
    "    asrs r0, r0, #3\n"
    "    lsls r1, r0, #3\n"
    "    subs r1, r3, r1\n"
    "    ldr r3, .LCallWord518\n"
    "    adds r2, r2, r3\n"
    "    adds r2, r2, r0\n"
    "    movs r0, #1\n"
    "    lsls r0, r1\n"
    "    ldrb r1, [r2]\n"
    "    orrs r0, r1\n"
    "    strb r0, [r2]\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord518:\n"
    "    .word 0x2215\n"
    ".LCallClearLocalLinkMilestone:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch952\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch952:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r2, [r0]\n"
    "    adds r1, r3, #0\n"
    "    cmp r3, #0\n"
    "    bge .LCallBranch953\n"
    "    adds r1, r3, #7\n"
    ".LCallBranch953:\n"
    "    asrs r1, r1, #3\n"
    "    lsls r0, r1, #3\n"
    "    subs r0, r3, r0\n"
    "    ldr r3, .LCallWord519\n"
    "    adds r2, r2, r3\n"
    "    adds r2, r2, r1\n"
    "    movs r1, #1\n"
    "    lsls r1, r0\n"
    "    ldrb r0, [r2]\n"
    "    bics r0, r1\n"
    "    strb r0, [r2]\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord519:\n"
    "    .word 0x2215\n"
    ".LCallIsCharacterBirthdayToday:\n"
    "    movs r4, #0x24\n"
    "    adds r4, r4, r5\n"
    "    mov r8, r4\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r5, r0\n"
    "    ldr r2, [r6]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    add r0, r8\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch954\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch954:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldrb r5, [r0, #0x11]\n"
    "    ldr r2, .LCallWord520\n"
    "    adds r4, r0, r2\n"
    "    ldr r3, .LCallWord521\n"
    "    adds r0, r0, r3\n"
    "    bl GetBirthday__C6Farmer\n"
    "    add r2, sp, #0x38\n"
    "    strb r0, [r2]\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r7, #0\n"
    "    bl GetCharacterBirthday__C13NpcCollectionUiRC8GameDate\n"
    "    movs r3, #0\n"
    "    movs r1, #0x7f\n"
    "    adds r2, r1, #0\n"
    "    ands r2, r5\n"
    "    ands r1, r0\n"
    "    cmp r2, r1\n"
    "    bne .LCallBranch955\n"
    "    movs r3, #1\n"
    ".LCallBranch955:\n"
    "    adds r2, r3, #0\n"
    "    ldr r1, [r6]\n"
    "    cmp r1, #0x63\n"
    "    bls .LCallBranch956\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch956:\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    str r2, [r0]\n"
    "    adds r0, r1, #1\n"
    "    str r0, [r6]\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord520:\n"
    "    .word 0x1ce4\n"
    ".LCallWord521:\n"
    "    .word 0x1be8\n"
    ".LCallGetNpcFriendship:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch957\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch957:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord522\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch958\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch958:\n"
    "    bl GetFriendship__C3Npc\n"
    "    bl .LCallBranch651\n"
    "    movs r0, r0\n"
    ".LCallWord522:\n"
    "    .word 0x1ce4\n"
    ".LCallAddNpcFriendship:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r4, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch959\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch959:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch960\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch960:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord523\n"
    "    adds r0, r0, r2\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch961\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch961:\n"
    "    adds r1, r4, #0\n"
    "    bl AddFriendship__3Npci\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord523:\n"
    "    .word 0x1ce4\n"
    ".LCallSetNpcFriendship:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r4, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch962\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch962:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch963\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch963:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord524\n"
    "    adds r0, r0, r2\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch964\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch964:\n"
    "    adds r1, r4, #0\n"
    "    bl SetFriendship__3Npci\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord524:\n"
    "    .word 0x1ce4\n"
    ".LCallGetDaysSinceLastSpokenToNpc:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch965\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch965:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord525\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch966\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch966:\n"
    "    bl GetDaysSinceLastSpoken__C3Npc\n"
    "    bl .LCallBranch651\n"
    "    movs r0, r0\n"
    ".LCallWord525:\n"
    "    .word 0x1ce4\n"
    ".LCallMarkNpcSpokenTo:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch967\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch967:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord526\n"
    "    adds r0, r0, r2\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch968\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch968:\n"
    "    bl SetSpokenTo__3Npc\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord526:\n"
    "    .word 0x1ce4\n"
    ".LCallWasNpcSpokenToToday:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch969\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch969:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord527\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch970\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch970:\n"
    "    bl HasBeenSpokenToToday__C3Npc\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    "    movs r0, r0\n"
    ".LCallWord527:\n"
    "    .word 0x1ce4\n"
    ".LCallWasNpcSpokenToJustNow:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch971\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch971:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord528\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch972\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch972:\n"
    "    bl HasBeenSpokenToJustNow__C3Npc\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    "    movs r0, r0\n"
    ".LCallWord528:\n"
    "    .word 0x1ce4\n"
    ".LCallHasMetNpc:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch973\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch973:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord529\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch974\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch974:\n"
    "    bl HasBeenMet__C3Npc\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    "    movs r0, r0\n"
    ".LCallWord529:\n"
    "    .word 0x1ce4\n"
    ".LCallMarkNpcGifted:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch975\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch975:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord530\n"
    "    adds r0, r0, r2\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch976\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch976:\n"
    "    bl SetGifted__3Npc\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord530:\n"
    "    .word 0x1ce4\n"
    ".LCallWasNpcGiftedToday:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch977\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch977:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord531\n"
    "    adds r0, r0, r3\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch978\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch978:\n"
    "    bl HasBeenGiftedToday__C3Npc\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    "    movs r0, r0\n"
    ".LCallWord531:\n"
    "    .word 0x1ce4\n"
    ".LCallGetMarriageCandidateLove:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch979\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch979:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord532\n"
    "    adds r0, r0, r3\n"
    "    bl GetBachelor__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch980\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch980:\n"
    "    bl GetLove__C8Bachelor\n"
    "    bl .LCallBranch651\n"
    "    movs r0, r0\n"
    ".LCallWord532:\n"
    "    .word 0x1ce4\n"
    ".LCallAddMarriageCandidateLove:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r4, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch981\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch981:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch982\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch982:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord533\n"
    "    adds r0, r0, r2\n"
    "    bl GetBachelor__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch983\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch983:\n"
    "    adds r1, r4, #0\n"
    "    bl AddLove__8Bachelori\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord533:\n"
    "    .word 0x1ce4\n"
    ".LCallSetMarriageCandidateLove:\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r4, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch984\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch984:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r1, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch985\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch985:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord534\n"
    "    adds r0, r0, r2\n"
    "    bl GetBachelor__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch986\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch986:\n"
    "    adds r1, r4, #0\n"
    "    bl SetLove__8Bachelori\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord534:\n"
    "    .word 0x1ce4\n"
    ".LCallSetEntityEventScript:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch987\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch987:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch988\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch988:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch989\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch989:\n"
    "    bl SetEntityEventScript__9GameSceneUii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallClearEntityEventScript:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch990\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch990:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch991\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch991:\n"
    "    bl ClearEntityEventScript__9GameSceneUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallOpenSupermarketShop:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch992\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch992:\n"
    "    bl OpenSupermarketShop__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenSupermarketPurchase:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch993\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch993:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch994\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch994:\n"
    "    bl OpenSupermarketPurchase__9GameScenei\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenVanShop:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch995\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch995:\n"
    "    bl OpenVanShop__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenGiftWrappingMenu:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch996\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch996:\n"
    "    bl OpenGiftWrappingMenu__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenWonShop:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch997\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch997:\n"
    "    bl OpenWonShop__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenCarpenterShop:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch998\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch998:\n"
    "    bl OpenCarpenterShop__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenBlacksmithShop:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch999\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch999:\n"
    "    bl OpenBlacksmithShop__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenClinicShop:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1000\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1000:\n"
    "    bl OpenClinicShop__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenBeachCafeShop:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1001\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1001:\n"
    "    bl OpenBeachCafeShop__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenYodelRanchShop:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1002\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1002:\n"
    "    bl OpenYodelRanchShop__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenWineryShop:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1003\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1003:\n"
    "    bl OpenWineryShop__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenInnShop:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1004\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1004:\n"
    "    bl OpenInnShop__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenPoultryFarmShop:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1005\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1005:\n"
    "    bl OpenPoultryFarmShop__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallShowReferencePage:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r5, r2\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1006\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1006:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1007\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1007:\n"
    "    bl ShowReferencePage__9GameScenei\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenBookList:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1008\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1008:\n"
    "    bl OpenBookList__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenLetterList:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1009\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1009:\n"
    "    bl OpenLetterList__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenCalendar:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1010\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1010:\n"
    "    bl OpenCalendar__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenToolChest:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1011\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1011:\n"
    "    bl OpenToolChest__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenRefrigerator:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1012\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1012:\n"
    "    bl OpenRefrigerator__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenShelf:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1013\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1013:\n"
    "    bl OpenShelf__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenClock:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1014\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1014:\n"
    "    bl OpenClock__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallPrepareClockMenuTransition:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1015\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1015:\n"
    "    bl PrepareClockMenuTransition__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallRestoreAfterClockMenu:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1016\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1016:\n"
    "    bl RestoreAfterClockMenu__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallPrepareCookingMenuTransition:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1017\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1017:\n"
    "    bl PrepareCookingMenuTransition__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallRestoreAfterCookingMenu:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1018\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1018:\n"
    "    bl RestoreAfterCookingMenu__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallPrepareRecipeMenuTransition:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1019\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1019:\n"
    "    bl PrepareRecipeMenuTransition__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallRestoreAfterRecipeMenu:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1020\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1020:\n"
    "    bl RestoreAfterRecipeMenu__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallIsChickenFeedTroughFilled:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1021\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1021:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl HasBushelForEnt__C4CoopUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallFillChickenFeedTrough:\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r4, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1022\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LCallBranch1022:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0x84\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl SetEntBushel__4CoopUi\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1023\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1023:\n"
    "    adds r1, r4, #0\n"
    "    bl RefreshChickenFeedTrough__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallIsBarnFeedTroughFilled:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1024\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1024:\n"
    "    cmp r1, #0xf\n"
    "    ble .LCallBranch1025\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xc0\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    subs r1, #0x10\n"
    "    bl HasBushelForPregnancyStall__C4BarnUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1025:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xc0\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl HasBushelForStall__C4BarnUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallFillBarnFeedTrough:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r5, r4\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r4, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1026\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LCallBranch1026:\n"
    "    cmp r4, #0xf\n"
    "    ble .LCallBranch1027\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xc0\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    subs r1, #0x10\n"
    "    bl SetBushelForPregnancyStall__4BarnUi\n"
    "    b .LCallBranch1028\n"
    ".LCallBranch1027:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xc0\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    adds r1, r4, #0\n"
    "    bl SetBushelForStall__4BarnUi\n"
    ".LCallBranch1028:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1029\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1029:\n"
    "    adds r1, r4, #0\n"
    "    bl RefreshBarnFeedTrough__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallStartShipmentBoxDepositAnimation:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1030\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1030:\n"
    "    bl StartShipmentBoxDepositAnimation__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetTelevisionProgram:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r5, r2\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1031\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1031:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1032\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1032:\n"
    "    bl SetTelevisionProgram__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallEndTelevisionProgram:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1033\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1033:\n"
    "    bl EndTelevisionProgram__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallIsAlbumInRecordPlayer:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl GetRecordPlayer__9FarmHouse\n"
    "    bl HasAlbum__C12RecordPlayer\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallSwapRecordPlayerAlbum:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1034\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1034:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1035\n"
    "    bl SwapRecordPlayerAlbum__9GameScenei\n"
    "    adds r1, r0, #0\n"
    ".LCallBranch1035:\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bls .LCallBranch1036\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1036:\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    bl .LCallBranch882\n"
    ".LCallRedrawRucksackShelfAfterPurchase:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1037\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1037:\n"
    "    bl RedrawRucksackShelfAfterPurchase__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallRedrawBlueFeatherShelfAfterPurchase:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1038\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1038:\n"
    "    bl RedrawBlueFeatherShelfAfterPurchase__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallRemoveRecordPlayerAlbum:\n"
    "    movs r4, #0\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1039\n"
    "    bl .LCallBranch1040\n"
    ".LCallBranch1039:\n"
    "    bl RemoveRecordPlayerAlbum__9GameScene\n"
    "    adds r4, r0, #0\n"
    "    bl .LCallBranch1040\n"
    ".LCallOpenCookingMenu:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1041\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1041:\n"
    "    bl OpenCookingMenu__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenRecipeList:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1042\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1042:\n"
    "    bl OpenRecipeList__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallRunGameCubeLink:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1043\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1043:\n"
    "    bl RunGameCubeLink__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallStartFarmInheritanceFlashback:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1044\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1044:\n"
    "    bl StartFarmInheritanceFlashback__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenRucksackMenu:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1045\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1045:\n"
    "    bl OpenRucksackMenu__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenTownMap:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1046\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LCallBranch1046:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1047\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1047:\n"
    "    rsbs r1, r3, #0\n"
    "    orrs r1, r3\n"
    "    lsrs r1, r1, #0x1f\n"
    "    bl OpenTownMap__9GameSceneUc\n"
    "    bl .LCallBranch684\n"
    ".LCallSelectFestivalAnimal:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r5, r2\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1048\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1048:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1049\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1049:\n"
    "    bl SelectFestivalAnimal__9GameScenei\n"
    "    bl .LCallBranch684\n"
    ".LCallRunStaffCredits:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1050\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1050:\n"
    "    bl RunStaffCredits__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallOpenFarmingTutorial:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1051\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1051:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1052\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1052:\n"
    "    bl OpenFarmingTutorial__9GameScenei\n"
    "    bl .LCallBranch684\n"
    ".LCallGetHarvestSpriteCurrentTask:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1053\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1053:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord535\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    movs r2, #3\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1054\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1054:\n"
    "    bl GetCurrentTask__C13HarvestSprite\n"
    "    bl .LCallBranch651\n"
    ".LCallWord535:\n"
    "    .word 0x1ce4\n"
    ".LCallGetHarvestSpriteWorkDaysLeft:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1055\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1055:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord536\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1056\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1056:\n"
    "    bl GetWorkDaysLeft__C13HarvestSprite\n"
    "    bl .LCallBranch651\n"
    "    movs r0, r0\n"
    ".LCallWord536:\n"
    "    .word 0x1ce4\n"
    ".LCallGetHarvestSpriteTaskExperience:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1057\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1057:\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1058\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1058:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord537\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1059\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1059:\n"
    "    adds r1, r7, #0\n"
    "    bl GetTaskExp__C13HarvestSpriteQ213HarvestSprite4Task\n"
    "    bl .LCallBranch651\n"
    "    movs r0, r0\n"
    ".LCallWord537:\n"
    "    .word 0x1ce4\n"
    ".LCallHasHarvestSpritePlayedMinigameToday:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1060\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1060:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord538\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1061\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1061:\n"
    "    bl HasPlayedMinigameToday__C13HarvestSprite\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    "    movs r0, r0\n"
    ".LCallWord538:\n"
    "    .word 0x1ce4\n"
    ".LCallHasHarvestSpriteMinigameExperience:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1062\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1062:\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1063\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1063:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord539\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    movs r1, #0\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1064\n"
    "    adds r1, r7, #0\n"
    "    bl GetMinigameExp__C13HarvestSpriteQ213HarvestSprite4Task\n"
    "    rsbs r1, r0, #0\n"
    "    orrs r1, r0\n"
    "    lsrs r1, r1, #0x1f\n"
    ".LCallBranch1064:\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bls .LCallBranch1065\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1065:\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    bl .LCallBranch882\n"
    "    movs r0, r0\n"
    ".LCallWord539:\n"
    "    .word 0x1ce4\n"
    ".LCallStartHarvestSpriteTask:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1066\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1066:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1067\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1067:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1068\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1068:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord540\n"
    "    adds r0, r0, r3\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1069\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1069:\n"
    "    adds r1, r6, #0\n"
    "    adds r2, r7, #0\n"
    "    bl StartTask__13HarvestSpriteQ213HarvestSprite4Taski\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord540:\n"
    "    .word 0x1ce4\n"
    ".LCallEndHarvestSpriteTaskAfterToday:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1070\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1070:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord541\n"
    "    adds r0, r0, r2\n"
    "    bl GetHarvestSpriteByCharacterId__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1071\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1071:\n"
    "    bl EndTaskAfterToday__13HarvestSprite\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord541:\n"
    "    .word 0x1ce4\n"
    ".LCallIsHarvestSpriteDailyWorkComplete:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1072\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1072:\n"
    "    movs r2, #0\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1073\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1073:\n"
    "    bl IsHarvestSpriteDailyWorkComplete__9GameScenei\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallRunHarvestSpriteAnimalCareMinigame:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1074\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1074:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1075\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1075:\n"
    "    bl RunHarvestSpriteAnimalCareMinigame__9GameScenei\n"
    "    bl .LCallBranch684\n"
    ".LCallRunHarvestSpriteWateringMinigame:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1076\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1076:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1077\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1077:\n"
    "    bl RunHarvestSpriteWateringMinigame__9GameScenei\n"
    "    bl .LCallBranch684\n"
    ".LCallRunHarvestSpriteHarvestingMinigame:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1078\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1078:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1079\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1079:\n"
    "    bl RunHarvestSpriteHarvestingMinigame__9GameScenei\n"
    "    bl .LCallBranch684\n"
    ".LCallRunChickenFestivalContest:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1080\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1080:\n"
    "    bl RunChickenFestivalContest__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallRunHorseRace:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r3, r5, r2\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1081\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1081:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1082\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1082:\n"
    "    bl RunHorseRace__9GameScenei\n"
    "    bl .LCallBranch684\n"
    ".LCallPrepareHorseRaceEntries:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1083\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch1083:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r1, [r0]\n"
    "    ldr r0, .LCallWord542\n"
    "    adds r5, r1, r0\n"
    "    rsbs r0, r3, #0\n"
    "    orrs r0, r3\n"
    "    lsrs r4, r0, #0x1f\n"
    "    movs r3, #0xc8\n"
    "    str r3, [sp, #0x3c]\n"
    "    ldrb r0, [r1, #0x10]\n"
    "    lsrs r2, r0, #3\n"
    "    lsls r1, r2, #3\n"
    "    subs r1, r1, r2\n"
    "    lsls r0, r0, #0x1d\n"
    "    lsrs r0, r0, #0x1d\n"
    "    adds r1, r1, r0\n"
    "    str r1, [sp, #0x40]\n"
    "    add r0, sp, #0x40\n"
    "    add r2, sp, #0x3c\n"
    "    cmp r3, r1\n"
    "    bls .LCallBranch1084\n"
    "    adds r2, r0, #0\n"
    ".LCallBranch1084:\n"
    "    ldr r2, [r2]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl PrepareHorseRaceEntries\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord542:\n"
    "    .word 0x2c58\n"
    ".LCallOpenHorseRaceMedalExchange:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1085\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1085:\n"
    "    bl OpenHorseRaceMedalExchange__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallRunFrisbeeGame:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r5, r2\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1086\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LCallBranch1086:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1087\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1087:\n"
    "    rsbs r1, r3, #0\n"
    "    orrs r1, r3\n"
    "    lsrs r1, r1, #0x1f\n"
    "    bl RunFrisbeeGame__9GameSceneb\n"
    "    bl .LCallBranch684\n"
    ".LCallShowFrisbeeScoreboard:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1088\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1088:\n"
    "    bl ShowFrisbeeScoreboard__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallPrepareAnimalFestivalOpponents:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, .LCallWord543\n"
    "    adds r0, r1, r2\n"
    "    ldr r3, .LCallWord544\n"
    "    adds r1, r1, r3\n"
    "    ldr r1, [r1]\n"
    "    lsls r1, r1, #0xb\n"
    "    lsrs r1, r1, #0x18\n"
    "    bl Generate__23AnimalFestivalOpponentsUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord543:\n"
    "    .word 0x2c88\n"
    ".LCallWord544:\n"
    "    .word 0x1cac\n"
    ".LCallGetTVShoppingSelection:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord545\n"
    "    adds r0, r0, r6\n"
    "    bl GetTVShoppingSelection\n"
    "    adds r4, r0, #0\n"
    "    bl .LCallBranch1040\n"
    "    movs r0, r0\n"
    ".LCallWord545:\n"
    "    .word 0x2cb0\n"
    ".LCallGetPendingTVShoppingItem:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord546\n"
    "    adds r0, r0, r2\n"
    "    bl GetTVShoppingPendingItem\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallWord546:\n"
    "    .word 0x2cb0\n"
    ".LCallIsTVShoppingDeliveryReady:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord547\n"
    "    adds r0, r0, r6\n"
    "    bl IsTVShoppingDeliveryReady\n"
    "    bl .LCallBranch1089\n"
    ".LCallWord547:\n"
    "    .word 0x2cb0\n"
    ".LCallSetTVShoppingSelection:\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r3, r5, r1\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1090\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1090:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord548\n"
    "    adds r0, r0, r3\n"
    "    bl SetTVShoppingSelection\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord548:\n"
    "    .word 0x2cb0\n"
    ".LCallConfirmTVShoppingOrder:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord549\n"
    "    adds r0, r0, r6\n"
    "    bl ConfirmTVShoppingOrder\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord549:\n"
    "    .word 0x2cb0\n"
    ".LCallCompleteTVShoppingDelivery:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord550\n"
    "    adds r0, r0, r2\n"
    "    bl GetTVShoppingPendingItem\n"
    "    cmp r0, #0xf\n"
    "    bls .LCallBranch1091\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallBranch1091:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord551\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord550:\n"
    "    .word 0x2cb0\n"
    ".LCallWord551:\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1\n"
    ".LCallCompleteTVShoppingDeliveryTable1:\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case0\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case1\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case2\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case3\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case4\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case5\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case6\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case7\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case8\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case9\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case10\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case11\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case12\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case13\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case14\n"
    "    .word .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case0:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #0xfa\n"
    "    lsls r4, r4, #1\n"
    "    adds r0, r0, r4\n"
    "    bl AddClock__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case1:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl AddMirror__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case2:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xfa\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r0, r3\n"
    "    bl AddFridge__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case3:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0xfa\n"
    "    lsls r6, r6, #1\n"
    "    adds r0, r0, r6\n"
    "    bl AddShelf__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case4:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    bl AddKitchen__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case5:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #0xfa\n"
    "    lsls r4, r4, #1\n"
    "    adds r0, r0, r4\n"
    "    bl AddCarpet__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case6:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl AddLargeBed__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case7:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xfa\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r0, r3\n"
    "    bl AddKitchenKnife__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case8:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0xfa\n"
    "    lsls r6, r6, #1\n"
    "    adds r0, r0, r6\n"
    "    bl AddKitchenFryingPan__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case9:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    bl AddKitchenPot__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case10:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #0xfa\n"
    "    lsls r4, r4, #1\n"
    "    adds r0, r0, r4\n"
    "    bl AddKitchenMixer__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case11:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl AddKitchenWhisk__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case12:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xfa\n"
    "    lsls r3, r3, #1\n"
    "    adds r0, r0, r3\n"
    "    bl KitchenRollingPin__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case13:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0xfa\n"
    "    lsls r6, r6, #1\n"
    "    adds r0, r0, r6\n"
    "    bl AddKitchenOven__9FarmHouse\n"
    "    b .LCallCompleteTVShoppingDeliveryTable1Case15\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case14:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    bl AddKitchenSeasoningSet__9FarmHouse\n"
    ".LCallCompleteTVShoppingDeliveryTable1Case15:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LCallWord552\n"
    "    adds r0, r0, r4\n"
    "    bl CompleteTVShoppingDelivery\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord552:\n"
    "    .word 0x2cb0\n"
    ".LCallHasReachedHundredMillionG:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord553\n"
    "    adds r0, r0, r1\n"
    "    ldrb r0, [r0, #4]\n"
    "    lsls r0, r0, #0x1e\n"
    "    lsrs r4, r0, #0x1f\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallWord553:\n"
    "    .word 0x1ab8\n"
    ".LCallHasRequiredVillagerFriendship:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord554\n"
    "    adds r0, r0, r6\n"
    "    bl HasRequiredVillagerFriendship__C13NpcCollection\n"
    "    bl .LCallBranch1089\n"
    ".LCallWord554:\n"
    "    .word 0x1ce4\n"
    ".LCallHasShippedOneOfEachCrop:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x54\n"
    "    bl HasShippedOneOfEachCrop__C11ShippingBin\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallHasShippedOneOfEachProduct:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x54\n"
    "    bl HasShippedOneOfEachProduct__C11ShippingBin\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    bl .LCallBranch876\n"
    ".LCallAllAnimalsHaveHighAffection:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    bl AllAnimalsHaveHighAffection__C18GameStateSaveImage\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallHasShippedOneOfEachMineral:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x54\n"
    "    bl HasShippedOneOfEachMineral__C11ShippingBin\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    bl .LCallBranch876\n"
    ".LCallHasCaughtEveryFishSpecies:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord555\n"
    "    adds r0, r0, r2\n"
    "    bl HasCaughtEveryFishSpecies__C14FishingRecords\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallWord555:\n"
    "    .word 0x2cbc\n"
    ".LCallGetTotalFishCaught:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord556\n"
    "    adds r0, r0, r6\n"
    "    bl GetTotalFishCaught__C14FishingRecords\n"
    "    adds r4, r0, #0\n"
    "    bl .LCallBranch1040\n"
    "    movs r0, r0\n"
    ".LCallWord556:\n"
    "    .word 0x2cbc\n"
    ".LCallHasObtainedMythicTool:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    bl HasObtainedMythicTool__C18GameStateSaveImage\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallGetMoney:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord557\n"
    "    adds r0, r0, r6\n"
    "    ldr r4, [r0]\n"
    "    bl .LCallBranch1040\n"
    ".LCallWord557:\n"
    "    .word 0x1ab8\n"
    ".LCallAddMoney:\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r3, r5, r1\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1092\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1092:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord558\n"
    "    adds r0, r0, r3\n"
    "    bl AddMoneyToAccount\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord558:\n"
    "    .word 0x1ab8\n"
    ".LCallSubtractMoney:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1093\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1093:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord559\n"
    "    adds r0, r0, r2\n"
    "    bl SubtractMoneyFromAccount\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord559:\n"
    "    .word 0x1ab8\n"
    ".LCallSelectMoonViewingPartner:\n"
    "    movs r3, #0x64\n"
    "    mov sb, r3\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r4, r5, r6\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LCallWord560\n"
    "    adds r0, r0, r1\n"
    "    bl GetSpouseCharacterId__C13NpcCollection\n"
    "    adds r6, r0, #0\n"
    "    cmp r6, #0\n"
    "    beq .LCallBranch1094\n"
    "    b .LCallBranch1095\n"
    ".LCallBranch1094:\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, .LCallWord561\n"
    "    adds r0, r0, r2\n"
    "    bl GetRivalEventCount__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LCallBranch1096\n"
    "    ldr r0, [r4]\n"
    "    ldr r3, .LCallWord561\n"
    "    adds r0, r0, r3\n"
    "    bl GetLove__C8Bachelor\n"
    "    add r1, sp, #0xc\n"
    "    strh r0, [r1]\n"
    "    b .LCallBranch1097\n"
    "    movs r0, r0\n"
    ".LCallWord560:\n"
    "    .word 0x1ce4\n"
    ".LCallWord561:\n"
    "    .word 0x1f5c\n"
    ".LCallBranch1096:\n"
    "    add r0, sp, #0xc\n"
    "    strh r6, [r0]\n"
    ".LCallBranch1097:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r4, r5, r6\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LCallWord562\n"
    "    adds r0, r0, r1\n"
    "    bl GetRivalEventCount__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LCallBranch1098\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, .LCallWord562\n"
    "    adds r0, r0, r2\n"
    "    bl GetLove__C8Bachelor\n"
    "    add r1, sp, #0xc\n"
    "    b .LCallBranch1099\n"
    "    movs r0, r0\n"
    ".LCallWord562:\n"
    "    .word 0x1dd4\n"
    ".LCallBranch1098:\n"
    "    add r1, sp, #0xc\n"
    "    movs r0, #0\n"
    ".LCallBranch1099:\n"
    "    strh r0, [r1, #2]\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r5, r3\n"
    "    ldr r0, [r4]\n"
    "    ldr r6, .LCallWord563\n"
    "    adds r0, r0, r6\n"
    "    bl GetRivalEventCount__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LCallBranch1100\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r6\n"
    "    bl GetLove__C8Bachelor\n"
    "    add r1, sp, #0xc\n"
    "    b .LCallBranch1101\n"
    "    movs r0, r0\n"
    ".LCallWord563:\n"
    "    .word 0x1d68\n"
    ".LCallBranch1100:\n"
    "    add r1, sp, #0xc\n"
    "    movs r0, #0\n"
    ".LCallBranch1101:\n"
    "    strh r0, [r1, #4]\n"
    "    movs r0, #0xd4\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r5, r0\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LCallWord564\n"
    "    adds r0, r0, r1\n"
    "    bl GetRivalEventCount__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LCallBranch1102\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, .LCallWord564\n"
    "    adds r0, r0, r2\n"
    "    bl GetLove__C8Bachelor\n"
    "    add r1, sp, #0xc\n"
    "    b .LCallBranch1103\n"
    ".LCallWord564:\n"
    "    .word 0x1edc\n"
    ".LCallBranch1102:\n"
    "    add r1, sp, #0xc\n"
    "    movs r0, #0\n"
    ".LCallBranch1103:\n"
    "    strh r0, [r1, #6]\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r5, r3\n"
    "    ldr r0, [r4]\n"
    "    ldr r6, .LCallWord565\n"
    "    adds r0, r0, r6\n"
    "    bl GetRivalEventCount__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LCallBranch1104\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r6\n"
    "    bl GetLove__C8Bachelor\n"
    "    add r1, sp, #0xc\n"
    "    b .LCallBranch1105\n"
    "    movs r0, r0\n"
    ".LCallWord565:\n"
    "    .word 0x1f1c\n"
    ".LCallBranch1104:\n"
    "    add r1, sp, #0xc\n"
    "    movs r0, #0\n"
    ".LCallBranch1105:\n"
    "    strh r0, [r1, #8]\n"
    "    movs r6, #1\n"
    "    rsbs r6, r6, #0\n"
    "    ldr r2, .LCallWord566\n"
    "    movs r4, #0\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r7, r5, r0\n"
    "    adds r5, #0x24\n"
    "    mov r8, r5\n"
    "    add r5, sp, #0xc\n"
    ".LCallBranch1109:\n"
    "    ldrh r0, [r5]\n"
    "    cmp r0, r2\n"
    "    bls .LCallBranch1106\n"
    "    adds r6, r4, #0\n"
    "    adds r2, r0, #0\n"
    "    b .LCallBranch1107\n"
    "    movs r0, r0\n"
    ".LCallWord566:\n"
    "    .word 0x7530\n"
    ".LCallBranch1106:\n"
    "    cmp r0, r2\n"
    "    bne .LCallBranch1107\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    cmp r6, r0\n"
    "    beq .LCallBranch1108\n"
    "    str r2, [sp, #0x54]\n"
    "    bl rand\n"
    "    asrs r0, r0, #8\n"
    "    movs r1, #1\n"
    "    ands r0, r1\n"
    "    ldr r2, [sp, #0x54]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1107\n"
    ".LCallBranch1108:\n"
    "    adds r6, r4, #0\n"
    ".LCallBranch1107:\n"
    "    adds r5, #2\n"
    "    adds r4, #1\n"
    "    cmp r4, #4\n"
    "    ble .LCallBranch1109\n"
    "    cmp r6, #4\n"
    "    bls .LCallBranch1110\n"
    "    b .LCallSelectMoonViewingPartnerTable2Case1\n"
    ".LCallBranch1110:\n"
    "    lsls r0, r6, #2\n"
    "    ldr r1, .LCallWord567\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord567:\n"
    "    .word .LCallSelectMoonViewingPartnerTable1\n"
    ".LCallSelectMoonViewingPartnerTable1:\n"
    "    .word .LCallSelectMoonViewingPartnerTable1Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable1Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable1Case2\n"
    "    .word .LCallSelectMoonViewingPartnerTable1Case3\n"
    "    .word .LCallSelectMoonViewingPartnerTable1Case4\n"
    ".LCallSelectMoonViewingPartnerTable1Case0:\n"
    "    movs r1, #0x1a\n"
    "    mov sb, r1\n"
    "    b .LCallSelectMoonViewingPartnerTable2Case1\n"
    ".LCallSelectMoonViewingPartnerTable1Case1:\n"
    "    movs r2, #7\n"
    "    mov sb, r2\n"
    "    b .LCallSelectMoonViewingPartnerTable2Case1\n"
    ".LCallSelectMoonViewingPartnerTable1Case2:\n"
    "    movs r3, #2\n"
    "    mov sb, r3\n"
    "    b .LCallSelectMoonViewingPartnerTable2Case1\n"
    ".LCallSelectMoonViewingPartnerTable1Case3:\n"
    "    movs r4, #0x14\n"
    "    mov sb, r4\n"
    "    b .LCallSelectMoonViewingPartnerTable2Case1\n"
    ".LCallSelectMoonViewingPartnerTable1Case4:\n"
    "    movs r6, #0x17\n"
    "    mov sb, r6\n"
    "    b .LCallSelectMoonViewingPartnerTable2Case1\n"
    ".LCallBranch1095:\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LCallWord568\n"
    "    adds r0, r0, r1\n"
    "    bl GetSpouseCharacterId__C13NpcCollection\n"
    "    subs r0, #2\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r7, r5, r2\n"
    "    movs r3, #0x24\n"
    "    adds r3, r3, r5\n"
    "    mov r8, r3\n"
    "    cmp r0, #0x18\n"
    "    bhi .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord569\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord568:\n"
    "    .word 0x1ce4\n"
    ".LCallWord569:\n"
    "    .word .LCallSelectMoonViewingPartnerTable2\n"
    ".LCallSelectMoonViewingPartnerTable2:\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case5\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case18\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case21\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case1\n"
    "    .word .LCallSelectMoonViewingPartnerTable2Case24\n"
    ".LCallSelectMoonViewingPartnerTable2Case24:\n"
    "    movs r4, #0x1a\n"
    "    mov sb, r4\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r7, r5, r6\n"
    "    b .LCallBranch1111\n"
    ".LCallSelectMoonViewingPartnerTable2Case5:\n"
    "    movs r0, #7\n"
    "    b .LCallBranch1112\n"
    ".LCallSelectMoonViewingPartnerTable2Case0:\n"
    "    movs r2, #2\n"
    "    mov sb, r2\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r7, r5, r3\n"
    "    b .LCallBranch1111\n"
    ".LCallSelectMoonViewingPartnerTable2Case18:\n"
    "    movs r4, #0x14\n"
    "    mov sb, r4\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r7, r5, r6\n"
    "    b .LCallBranch1111\n"
    ".LCallSelectMoonViewingPartnerTable2Case21:\n"
    "    movs r0, #0x17\n"
    ".LCallBranch1112:\n"
    "    mov sb, r0\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r7, r5, r1\n"
    ".LCallBranch1111:\n"
    "    adds r5, #0x24\n"
    "    mov r8, r5\n"
    ".LCallSelectMoonViewingPartnerTable2Case1:\n"
    "    mov r2, sb\n"
    "    cmp r2, #0x64\n"
    "    bne .LCallBranch1113\n"
    "    movs r3, #2\n"
    "    mov sb, r3\n"
    ".LCallBranch1113:\n"
    "    mov r0, sb\n"
    "    subs r0, #2\n"
    "    cmp r0, #0x18\n"
    "    bhi .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord570\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    movs r0, r0\n"
    ".LCallWord570:\n"
    "    .word .LCallSelectMoonViewingPartnerTable3\n"
    ".LCallSelectMoonViewingPartnerTable3:\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case5\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case18\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case21\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case0\n"
    "    .word .LCallSelectMoonViewingPartnerTable3Case24\n"
    ".LCallSelectMoonViewingPartnerTable3Case0:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1114\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1114:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #0\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallSelectMoonViewingPartnerTable3Case21:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1115\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1115:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #1\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallSelectMoonViewingPartnerTable3Case24:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1116\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1116:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #2\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallSelectMoonViewingPartnerTable3Case5:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1117\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1117:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #3\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallSelectMoonViewingPartnerTable3Case18:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1118\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1118:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #4\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallGetCookingFestivalDishRating:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r7, [r0]\n"
    "    ldr r6, .LCallWord571\n"
    "    adds r4, r7, r6\n"
    "    movs r6, #5\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1119\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1120\n"
    ".LCallBranch1119:\n"
    "    ldr r0, .LCallWord572\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r0, r1\n"
    "    movs r1, #0xab\n"
    "    str r1, [r0]\n"
    "    b .LCallBranch1121\n"
    ".LCallWord571:\n"
    "    .word 0x1c3c\n"
    ".LCallWord572:\n"
    "    .word gCurrentGameSceneScriptController\n"
    ".LCallBranch1120:\n"
    "    add r0, sp, #0xc\n"
    "    adds r1, r4, #0\n"
    "    bl GetHeldFood\n"
    "    add r6, sp, #0xc\n"
    "    ldr r0, .LCallWord573\n"
    "    ldr r4, [r0]\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #2\n"
    "    adds r4, r4, r2\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    str r0, [r4]\n"
    "    ldr r3, .LCallWord574\n"
    "    adds r0, r7, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1c\n"
    "    lsrs r7, r0, #0x1d\n"
    "    movs r4, #0\n"
    "    cmp r7, #4\n"
    "    bls .LCallBranch1122\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1122:\n"
    "    lsls r0, r7, #2\n"
    "    ldr r1, .LCallWord575\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord573:\n"
    "    .word gCurrentGameSceneScriptController\n"
    ".LCallWord574:\n"
    "    .word 0x21bc\n"
    ".LCallWord575:\n"
    "    .word .LCallGetCookingFestivalDishRatingTable1\n"
    ".LCallGetCookingFestivalDishRatingTable1:\n"
    "    .word .LCallGetCookingFestivalDishRatingTable1Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable1Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable1Case2\n"
    "    .word .LCallGetCookingFestivalDishRatingTable1Case3\n"
    "    .word .LCallGetCookingFestivalDishRatingTable1Case4\n"
    ".LCallGetCookingFestivalDishRatingTable1Case0:\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #0x5c\n"
    "    bne .LCallBranch1123\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case0\n"
    ".LCallBranch1123:\n"
    "    cmp r0, #0x5c\n"
    "    bgt .LCallBranch1124\n"
    "    cmp r0, #0x3e\n"
    "    bne .LCallBranch1125\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case0\n"
    ".LCallBranch1125:\n"
    "    cmp r0, #0x3e\n"
    "    bge .LCallBranch1126\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1126:\n"
    "    cmp r0, #0x5a\n"
    "    ble .LCallBranch1127\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1127:\n"
    "    cmp r0, #0x54\n"
    "    bge .LCallBranch1128\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1128:\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case0\n"
    ".LCallBranch1124:\n"
    "    cmp r0, #0x6f\n"
    "    bne .LCallBranch1129\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case0\n"
    ".LCallBranch1129:\n"
    "    cmp r0, #0x6f\n"
    "    bgt .LCallBranch1130\n"
    "    cmp r0, #0x64\n"
    "    bne .LCallBranch1131\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case0\n"
    ".LCallBranch1131:\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1130:\n"
    "    cmp r0, #0x91\n"
    "    bne .LCallBranch1132\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case0\n"
    ".LCallBranch1132:\n"
    "    cmp r0, #0x9b\n"
    "    beq .LCallBranch1133\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1133:\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case0\n"
    ".LCallGetCookingFestivalDishRatingTable1Case1:\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    subs r0, #0x65\n"
    "    cmp r0, #0x44\n"
    "    bls .LCallBranch1134\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1134:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord576\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    movs r0, r0\n"
    ".LCallWord576:\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2\n"
    ".LCallGetCookingFestivalDishRatingTable2:\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    .word .LCallGetCookingFestivalDishRatingTable2Case0\n"
    ".LCallGetCookingFestivalDishRatingTable1Case2:\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #0x7c\n"
    "    bgt .LCallBranch1135\n"
    "    cmp r0, #0x7a\n"
    "    bge .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    cmp r0, #0x40\n"
    "    beq .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    cmp r0, #0x53\n"
    "    beq .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1135:\n"
    "    cmp r0, #0x93\n"
    "    bgt .LCallBranch1136\n"
    "    cmp r0, #0x92\n"
    "    bge .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    cmp r0, #0x7e\n"
    "    beq .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1136:\n"
    "    cmp r0, #0x9e\n"
    "    bne .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case0\n"
    ".LCallGetCookingFestivalDishRatingTable1Case3:\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #0x83\n"
    "    blt .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    cmp r0, #0x86\n"
    "    ble .LCallGetCookingFestivalDishRatingTable2Case0\n"
    "    cmp r0, #0x9f\n"
    "    bne .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case0\n"
    ".LCallGetCookingFestivalDishRatingTable1Case4:\n"
    "    adds r0, r6, #0\n"
    "    bl GetId__C4Food\n"
    "    cmp r0, #0x79\n"
    "    bgt .LCallBranch1137\n"
    "    cmp r0, #0x76\n"
    "    bge .LCallBranch1138\n"
    "    cmp r0, #0x4d\n"
    "    beq .LCallBranch1138\n"
    "    cmp r0, #0x4d\n"
    "    bgt .LCallBranch1139\n"
    "    cmp r0, #0x3f\n"
    "    beq .LCallBranch1138\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1139:\n"
    "    cmp r0, #0x51\n"
    "    beq .LCallBranch1138\n"
    "    cmp r0, #0x6d\n"
    "    beq .LCallBranch1138\n"
    "    b .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1137:\n"
    "    cmp r0, #0x81\n"
    "    beq .LCallBranch1138\n"
    "    cmp r0, #0x81\n"
    "    blt .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    cmp r0, #0xa6\n"
    "    bgt .LCallGetCookingFestivalDishRatingTable2Case1\n"
    "    cmp r0, #0xa3\n"
    "    blt .LCallGetCookingFestivalDishRatingTable2Case1\n"
    ".LCallBranch1138:\n"
    "    movs r4, #1\n"
    ".LCallGetCookingFestivalDishRatingTable2Case1:\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch1140\n"
    ".LCallGetCookingFestivalDishRatingTable2Case0:\n"
    "    adds r0, r6, #0\n"
    "    bl GetStaminaGain__C4Food\n"
    "    adds r4, r0, #0\n"
    "    adds r0, r6, #0\n"
    "    bl GetFatigueGain__C4Food\n"
    "    subs r4, r4, r0\n"
    "    ldr r2, .LCallWord577\n"
    "    lsls r1, r7, #2\n"
    "    adds r0, r1, r2\n"
    "    ldrb r0, [r0]\n"
    "    cmp r4, r0\n"
    "    ble .LCallBranch1141\n"
    "    movs r6, #0\n"
    "    b .LCallBranch1121\n"
    ".LCallWord577:\n"
    "    .word gCookingFestivalDishCategoryRatingThresholds\n"
    ".LCallBranch1141:\n"
    "    adds r0, r2, #1\n"
    "    adds r0, r1, r0\n"
    "    ldrb r0, [r0]\n"
    "    cmp r4, r0\n"
    "    ble .LCallBranch1142\n"
    "    movs r6, #1\n"
    "    b .LCallBranch1121\n"
    ".LCallBranch1142:\n"
    "    adds r0, r2, #2\n"
    "    adds r0, r1, r0\n"
    "    ldrb r0, [r0]\n"
    "    cmp r4, r0\n"
    "    ble .LCallBranch1143\n"
    "    movs r6, #2\n"
    "    b .LCallBranch1121\n"
    ".LCallBranch1143:\n"
    "    adds r0, r2, #3\n"
    "    adds r0, r1, r0\n"
    "    movs r6, #4\n"
    "    ldrb r0, [r0]\n"
    "    cmp r4, r0\n"
    "    ble .LCallBranch1121\n"
    "    movs r6, #3\n"
    "    b .LCallBranch1121\n"
    ".LCallBranch1140:\n"
    "    movs r6, #5\n"
    ".LCallBranch1121:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r5, r4\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1144\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1144:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r6, [r0]\n"
    "    bl .LCallBranch903\n"
    ".LCallSelectThomasStockingGift:\n"
    "    bl rand\n"
    "    asrs r1, r0, #4\n"
    "    movs r0, #0xff\n"
    "    ands r1, r0\n"
    "    movs r2, #0\n"
    "    ldr r3, .LCallWord578\n"
    ".LCallBranch1146:\n"
    "    adds r0, r2, r3\n"
    "    ldrb r0, [r0]\n"
    "    cmp r1, r0\n"
    "    bhi .LCallBranch1145\n"
    "    adds r4, r2, #1\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    bl .LCallBranch876\n"
    "    movs r0, r0\n"
    ".LCallWord578:\n"
    "    .word gThomasStockingGiftSelectionWeights\n"
    ".LCallBranch1145:\n"
    "    subs r1, r1, r0\n"
    "    adds r2, #1\n"
    "    cmp r2, #4\n"
    "    bls .LCallBranch1146\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetRandomSpouseGiftArticleId:\n"
    "    bl rand\n"
    "    asrs r1, r0, #4\n"
    "    movs r0, #0xff\n"
    "    ands r1, r0\n"
    "    movs r3, #0\n"
    "    ldr r2, .LCallWord579\n"
    ".LCallBranch1148:\n"
    "    ldrb r0, [r2]\n"
    "    cmp r1, r0\n"
    "    bhi .LCallBranch1147\n"
    "    ldrh r4, [r2, #2]\n"
    "    bl .LCallBranch1040\n"
    "    movs r0, r0\n"
    ".LCallWord579:\n"
    "    .word gSpouseGiftArticleSelectionEntries\n"
    ".LCallBranch1147:\n"
    "    subs r1, r1, r0\n"
    "    adds r2, #4\n"
    "    adds r3, #1\n"
    "    cmp r3, #4\n"
    "    bls .LCallBranch1148\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallUnlockNextVanAlbum:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord580\n"
    "    adds r0, r0, r2\n"
    "    bl UnlockNextAlbum__3Van\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallWord580:\n"
    "    .word 0x1ffc\n"
    ".LCallAreAllVanAlbumsAvailable:\n"
    "    movs r4, #1\n"
    "    mov sb, r4\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord581\n"
    "    adds r6, r0, r1\n"
    "    movs r4, #0\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r7, r5, r2\n"
    "    adds r5, #0x24\n"
    "    mov r8, r5\n"
    "    b .LCallBranch1149\n"
    "    movs r0, r0\n"
    ".LCallWord581:\n"
    "    .word 0x1ffc\n"
    ".LCallBranch1151:\n"
    "    adds r4, #1\n"
    ".LCallBranch1149:\n"
    "    cmp r4, #9\n"
    "    bhi .LCallBranch1150\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r4, #0\n"
    "    bl IsAlbumAvailable__C3VanUi\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1151\n"
    "    movs r3, #0\n"
    "    mov sb, r3\n"
    ".LCallBranch1150:\n"
    "    ldr r1, [r7]\n"
    "    cmp r1, #0x63\n"
    "    bls .LCallBranch1152\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1152:\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    mov r4, sb\n"
    "    str r4, [r0]\n"
    "    bl .LCallBranch1153\n"
    ".LCallOpenNameEntry:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1154\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1154:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1155\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1155:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1156\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1156:\n"
    "    bl OpenNameEntry__9GameSceneii\n"
    "    bl .LCallBranch684\n"
    ".LCallHasGoldenLumberOnFarm:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x14\n"
    "    bl HasGoldenLumber__C4Farm\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    bl .LCallBranch876\n"
    ".LCallSetPlayerNicknameForSpouse:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r2, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1157\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1157:\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r2, r0\n"
    "    bhi .LCallBranch1158\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r4, r1, r0\n"
    "    b .LCallBranch1159\n"
    ".LCallBranch1158:\n"
    "    ldr r4, .LCallWord582\n"
    ".LCallBranch1159:\n"
    "    adds r0, r4, #0\n"
    "    bl strlen\n"
    "    cmp r0, #1\n"
    "    bls .LCallBranch1160\n"
    "    ldrb r0, [r4]\n"
    "    lsls r0, r0, #8\n"
    "    ldrb r1, [r4, #1]\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, .LCallWord583\n"
    "    cmp r0, r1\n"
    "    bne .LCallBranch1160\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r2, .LCallWord584\n"
    "    adds r4, r4, r2\n"
    "    adds r0, r4, #0\n"
    "    bl GetName__C6Farmer\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl SetSpouseNickname__6FarmerPCc\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord582:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallWord583:\n"
    "    .word 0xff21\n"
    ".LCallWord584:\n"
    "    .word 0x1be8\n"
    ".LCallBranch1160:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord585\n"
    "    adds r0, r0, r6\n"
    "    adds r1, r4, #0\n"
    "    bl SetSpouseNickname__6FarmerPCc\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord585:\n"
    "    .word 0x1be8\n"
    ".LCallEnableScriptedNpcControl:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1161\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1161:\n"
    "    bl EnableScriptedNpcControl__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallDisableScriptedNpcControl:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1162\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1162:\n"
    "    bl DisableScriptedNpcControl__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallLightFireplaceOnMap:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1163\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1163:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1164\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1164:\n"
    "    bl LightFireplaceAtLocation__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallIsFireplaceLitOnMap:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    ldr r3, [r1]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r2, r0\n"
    "    ldr r4, [r0]\n"
    "    adds r7, r1, #0\n"
    "    mov r8, r2\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1165\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r7]\n"
    ".LCallBranch1165:\n"
    "    cmp r4, #0x1d\n"
    "    beq .LCallBranch1166\n"
    "    cmp r4, #0x1d\n"
    "    bgt .LCallBranch1167\n"
    "    cmp r4, #0x12\n"
    "    beq .LCallBranch1168\n"
    "    b .LCallBranch1169\n"
    ".LCallBranch1167:\n"
    "    cmp r4, #0x27\n"
    "    beq .LCallBranch1170\n"
    ".LCallBranch1169:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1171\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1171:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #0\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallBranch1166:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    bl IsFireplaceLighted__C9FarmHouse\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch1172\n"
    ".LCallBranch1168:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldrb r0, [r0, #3]\n"
    "    lsrs r1, r0, #7\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1173\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1173:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallBranch1170:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldrb r0, [r0, #4]\n"
    "    lsls r0, r0, #0x1f\n"
    "    lsrs r1, r0, #0x1f\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1174\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1174:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    bl .LCallBranch894\n"
    ".LCallSetVaseArticleId:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1175\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1175:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1176\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1176:\n"
    "    bl SetVaseArticleId__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetVaseArticleId:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r5, r3\n"
    "    ldr r0, [r4]\n"
    "    movs r6, #0xfa\n"
    "    lsls r6, r6, #1\n"
    "    adds r0, r0, r6\n"
    "    bl GetVaseArticleId__C9FarmHouse\n"
    "    cmp r0, #0x6a\n"
    "    bne .LCallBranch1177\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r2, r5, r0\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1178\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1178:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r1, r0\n"
    "    movs r1, #1\n"
    "    rsbs r1, r1, #0\n"
    "    bl .LCallBranch905\n"
    ".LCallBranch1177:\n"
    "    ldr r0, [r4]\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    bl GetVaseArticleId__C9FarmHouse\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallBeginEggIncubation:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1179\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1179:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1180\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1180:\n"
    "    bl BeginEggIncubation__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallIsIncubatorOccupied:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1181\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1181:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0x84\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl IsIncubatorOccupied__C4CoopUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallGetBlacksmithOrderId:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord586\n"
    "    adds r0, r0, r6\n"
    "    bl GetOrder__C7Saibara\n"
    "    adds r4, r0, #0\n"
    "    bl .LCallBranch1040\n"
    "    movs r0, r0\n"
    ".LCallWord586:\n"
    "    .word 0x1dbc\n"
    ".LCallIsBlacksmithOrderReady:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord587\n"
    "    adds r0, r0, r2\n"
    "    bl IsOrderComplete__C7Saibara\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    "    movs r0, r0\n"
    ".LCallWord587:\n"
    "    .word 0x1dbc\n"
    ".LCallCollectBlacksmithOrder:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord588\n"
    "    adds r0, r0, r6\n"
    "    bl GetOrder__C7Saibara\n"
    "    mov sl, r0\n"
    "    movs r6, #0x51\n"
    "    movs r7, #0x6a\n"
    "    subs r0, #1\n"
    "    cmp r0, #0x24\n"
    "    bls .LCallBranch1182\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallBranch1182:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord589\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord588:\n"
    "    .word 0x1dbc\n"
    ".LCallWord589:\n"
    "    .word .LCallCollectBlacksmithOrderTable1\n"
    ".LCallCollectBlacksmithOrderTable1:\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case5\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case5\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case5\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case5\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case5\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case10\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case10\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case10\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case10\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case10\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case15\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case15\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case15\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case15\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case15\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case20\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case20\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case20\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case20\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case20\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case25\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case25\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case25\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case25\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case25\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case30\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case31\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case32\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case33\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case34\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case34\n"
    "    .word .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable1Case0:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1183\n"
    "    mov r0, sl\n"
    "    subs r0, #1\n"
    "    cmp r0, #4\n"
    "    bhi .LCallCollectBlacksmithOrderTable2Case0\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord590\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord590:\n"
    "    .word .LCallCollectBlacksmithOrderTable2\n"
    ".LCallCollectBlacksmithOrderTable2:\n"
    "    .word .LCallCollectBlacksmithOrderTable2Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable2Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable2Case2\n"
    "    .word .LCallCollectBlacksmithOrderTable2Case3\n"
    "    .word .LCallCollectBlacksmithOrderTable2Case4\n"
    ".LCallCollectBlacksmithOrderTable2Case0:\n"
    "    movs r6, #1\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable2Case1:\n"
    "    movs r6, #2\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable2Case2:\n"
    "    movs r6, #3\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable2Case3:\n"
    "    movs r6, #4\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable2Case4:\n"
    "    movs r6, #7\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallBranch1183:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord591\n"
    "    adds r0, r0, r2\n"
    "    movs r1, #1\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #0\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    "    movs r0, r0\n"
    ".LCallWord591:\n"
    "    .word 0x1be8\n"
    ".LCallCollectBlacksmithOrderTable1Case5:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #8\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1184\n"
    "    mov r0, sl\n"
    "    subs r0, #6\n"
    "    cmp r0, #4\n"
    "    bhi .LCallCollectBlacksmithOrderTable3Case0\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord592\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord592:\n"
    "    .word .LCallCollectBlacksmithOrderTable3\n"
    ".LCallCollectBlacksmithOrderTable3:\n"
    "    .word .LCallCollectBlacksmithOrderTable3Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable3Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable3Case2\n"
    "    .word .LCallCollectBlacksmithOrderTable3Case3\n"
    "    .word .LCallCollectBlacksmithOrderTable3Case4\n"
    ".LCallCollectBlacksmithOrderTable3Case0:\n"
    "    movs r6, #9\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable3Case1:\n"
    "    movs r6, #0xa\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable3Case2:\n"
    "    movs r6, #0xb\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable3Case3:\n"
    "    movs r6, #0xc\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable3Case4:\n"
    "    movs r6, #0xf\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallBranch1184:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LCallWord593\n"
    "    adds r0, r0, r4\n"
    "    movs r1, #0\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #8\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    "    movs r0, r0\n"
    ".LCallWord593:\n"
    "    .word 0x1be8\n"
    ".LCallCollectBlacksmithOrderTable1Case10:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x10\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1185\n"
    "    mov r0, sl\n"
    "    subs r0, #0xb\n"
    "    cmp r0, #4\n"
    "    bhi .LCallCollectBlacksmithOrderTable4Case0\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord594\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord594:\n"
    "    .word .LCallCollectBlacksmithOrderTable4\n"
    ".LCallCollectBlacksmithOrderTable4:\n"
    "    .word .LCallCollectBlacksmithOrderTable4Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable4Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable4Case2\n"
    "    .word .LCallCollectBlacksmithOrderTable4Case3\n"
    "    .word .LCallCollectBlacksmithOrderTable4Case4\n"
    ".LCallCollectBlacksmithOrderTable4Case0:\n"
    "    movs r6, #0x11\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable4Case1:\n"
    "    movs r6, #0x12\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable4Case2:\n"
    "    movs r6, #0x13\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable4Case3:\n"
    "    movs r6, #0x14\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable4Case4:\n"
    "    movs r6, #0x17\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallBranch1185:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord595\n"
    "    adds r0, r0, r1\n"
    "    movs r1, #2\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #0x10\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    "    movs r0, r0\n"
    ".LCallWord595:\n"
    "    .word 0x1be8\n"
    ".LCallCollectBlacksmithOrderTable1Case15:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x18\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1186\n"
    "    mov r0, sl\n"
    "    subs r0, #0x10\n"
    "    cmp r0, #4\n"
    "    bhi .LCallCollectBlacksmithOrderTable5Case0\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord596\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord596:\n"
    "    .word .LCallCollectBlacksmithOrderTable5\n"
    ".LCallCollectBlacksmithOrderTable5:\n"
    "    .word .LCallCollectBlacksmithOrderTable5Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable5Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable5Case2\n"
    "    .word .LCallCollectBlacksmithOrderTable5Case3\n"
    "    .word .LCallCollectBlacksmithOrderTable5Case4\n"
    ".LCallCollectBlacksmithOrderTable5Case0:\n"
    "    movs r6, #0x19\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable5Case1:\n"
    "    movs r6, #0x1a\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable5Case2:\n"
    "    movs r6, #0x1b\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable5Case3:\n"
    "    movs r6, #0x1c\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable5Case4:\n"
    "    movs r6, #0x1f\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallBranch1186:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord597\n"
    "    adds r0, r0, r3\n"
    "    movs r1, #3\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #0x18\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    "    movs r0, r0\n"
    ".LCallWord597:\n"
    "    .word 0x1be8\n"
    ".LCallCollectBlacksmithOrderTable1Case20:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x20\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1187\n"
    "    mov r0, sl\n"
    "    subs r0, #0x15\n"
    "    cmp r0, #4\n"
    "    bhi .LCallCollectBlacksmithOrderTable6Case0\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord598\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord598:\n"
    "    .word .LCallCollectBlacksmithOrderTable6\n"
    ".LCallCollectBlacksmithOrderTable6:\n"
    "    .word .LCallCollectBlacksmithOrderTable6Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable6Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable6Case2\n"
    "    .word .LCallCollectBlacksmithOrderTable6Case3\n"
    "    .word .LCallCollectBlacksmithOrderTable6Case4\n"
    ".LCallCollectBlacksmithOrderTable6Case0:\n"
    "    movs r6, #0x21\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable6Case1:\n"
    "    movs r6, #0x22\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable6Case2:\n"
    "    movs r6, #0x23\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable6Case3:\n"
    "    movs r6, #0x24\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable6Case4:\n"
    "    movs r6, #0x27\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallBranch1187:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord599\n"
    "    adds r0, r0, r6\n"
    "    movs r1, #4\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #0x20\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    "    movs r0, r0\n"
    ".LCallWord599:\n"
    "    .word 0x1be8\n"
    ".LCallCollectBlacksmithOrderTable1Case25:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0x28\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1188\n"
    "    mov r0, sl\n"
    "    subs r0, #0x1a\n"
    "    cmp r0, #4\n"
    "    bhi .LCallCollectBlacksmithOrderTable7Case0\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord600\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord600:\n"
    "    .word .LCallCollectBlacksmithOrderTable7\n"
    ".LCallCollectBlacksmithOrderTable7:\n"
    "    .word .LCallCollectBlacksmithOrderTable7Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable7Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable7Case2\n"
    "    .word .LCallCollectBlacksmithOrderTable7Case3\n"
    "    .word .LCallCollectBlacksmithOrderTable7Case4\n"
    ".LCallCollectBlacksmithOrderTable7Case0:\n"
    "    movs r6, #0x29\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable7Case1:\n"
    "    movs r6, #0x2a\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable7Case2:\n"
    "    movs r6, #0x2b\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable7Case3:\n"
    "    movs r6, #0x2c\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable7Case4:\n"
    "    movs r6, #0x2f\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallBranch1188:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord601\n"
    "    adds r0, r0, r2\n"
    "    movs r1, #5\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl ApplyPendingToolUpgrade\n"
    "    movs r6, #0x28\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    "    movs r0, r0\n"
    ".LCallWord601:\n"
    "    .word 0x1be8\n"
    ".LCallCollectBlacksmithOrderTable1Case30:\n"
    "    movs r7, #0x2c\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable1Case31:\n"
    "    movs r7, #0x2d\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable1Case32:\n"
    "    movs r7, #0x2e\n"
    "    b .LCallCollectBlacksmithOrderTable1Case34\n"
    ".LCallCollectBlacksmithOrderTable1Case33:\n"
    "    movs r7, #0x2f\n"
    ".LCallCollectBlacksmithOrderTable1Case34:\n"
    "    movs r3, #3\n"
    "    mov sb, r3\n"
    "    movs r4, #0\n"
    "    mov r8, r4\n"
    "    cmp r6, #0x51\n"
    "    bne .LCallBranch1189\n"
    "    b .LCallBranch1190\n"
    ".LCallBranch1189:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord602\n"
    "    adds r7, r0, r2\n"
    "    adds r0, r7, #0\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1191\n"
    "    add r4, sp, #0x44\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r6, #0\n"
    "    bl __4ToolUi\n"
    "    ldrb r1, [r4]\n"
    "    add r0, sp, #0xc\n"
    "    movs r2, #1\n"
    "    bl __9ToolStackG4ToolUi\n"
    "    adds r0, r7, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #2\n"
    "    bl memcpy\n"
    "    movs r3, #0\n"
    "    mov sb, r3\n"
    "    movs r4, #1\n"
    "    mov r8, r4\n"
    "    b .LCallBranch1192\n"
    ".LCallWord602:\n"
    "    .word 0x1c44\n"
    ".LCallBranch1191:\n"
    "    movs r4, #0\n"
    "    adds r0, r7, #0\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x45\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, r6\n"
    "    bne .LCallBranch1193\n"
    "    adds r0, r7, #0\n"
    "    bl GetAmount__C9ToolStack\n"
    "    cmp r0, #0x62\n"
    "    bhi .LCallBranch1193\n"
    "    movs r4, #1\n"
    ".LCallBranch1193:\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch1194\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #1\n"
    "    bl AddAmount__9ToolStackUi\n"
    "    movs r6, #0\n"
    "    mov sb, r6\n"
    "    movs r0, #1\n"
    "    mov r8, r0\n"
    "    b .LCallBranch1192\n"
    ".LCallBranch1194:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r4, r5, r1\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, .LCallWord603\n"
    "    adds r0, r0, r2\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #1\n"
    "    bl AddAmountOfTool__8RucksackUiUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1195\n"
    "    movs r3, #1\n"
    "    mov sb, r3\n"
    "    mov r8, r3\n"
    "    b .LCallBranch1192\n"
    "    movs r0, r0\n"
    ".LCallWord603:\n"
    "    .word 0x1c48\n"
    ".LCallBranch1195:\n"
    "    ldr r0, [r4]\n"
    "    movs r4, #0xe0\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r0, r4\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #1\n"
    "    bl AddAmountOf__9ToolChestUiUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1196\n"
    "    movs r6, #2\n"
    "    mov sb, r6\n"
    "    movs r0, #1\n"
    "    mov r8, r0\n"
    ".LCallBranch1196:\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    bne .LCallBranch1192\n"
    "    b .LCallBranch1197\n"
    ".LCallBranch1192:\n"
    "    mov r0, sl\n"
    "    subs r0, #5\n"
    "    cmp r0, #0x19\n"
    "    bls .LCallBranch1198\n"
    "    b .LCallCollectBlacksmithOrderTable8Case1\n"
    ".LCallBranch1198:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LCallWord604\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord604:\n"
    "    .word .LCallCollectBlacksmithOrderTable8\n"
    ".LCallCollectBlacksmithOrderTable8:\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case0\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case1\n"
    "    .word .LCallCollectBlacksmithOrderTable8Case0\n"
    ".LCallCollectBlacksmithOrderTable8Case0:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    bl MarkMythicToolObtained__18GameStateSaveImage\n"
    "    b .LCallCollectBlacksmithOrderTable8Case1\n"
    ".LCallBranch1190:\n"
    "    cmp r7, #0x6a\n"
    "    beq .LCallBranch1199\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r5, r3\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LCallWord605\n"
    "    adds r6, r0, r1\n"
    "    adds r0, r6, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1200\n"
    "    mov r4, sp\n"
    "    adds r4, #0x46\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r7, #0\n"
    "    bl __7ArticleUi\n"
    "    ldrb r1, [r4]\n"
    "    adds r0, r6, #0\n"
    "    bl SetHeldArticle\n"
    "    movs r2, #0\n"
    "    mov sb, r2\n"
    "    b .LCallBranch1201\n"
    ".LCallWord605:\n"
    "    .word 0x1c3c\n"
    ".LCallBranch1200:\n"
    "    ldr r0, [r4]\n"
    "    ldr r3, .LCallWord606\n"
    "    adds r0, r0, r3\n"
    "    adds r1, r7, #0\n"
    "    movs r2, #1\n"
    "    bl AddAmountOfArticle__8RucksackUiUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1202\n"
    "    movs r4, #1\n"
    "    mov sb, r4\n"
    "    b .LCallBranch1201\n"
    ".LCallWord606:\n"
    "    .word 0x1c48\n"
    ".LCallBranch1202:\n"
    "    ldr r0, [r4]\n"
    "    movs r6, #0xfa\n"
    "    lsls r6, r6, #1\n"
    "    adds r0, r0, r6\n"
    "    bl GetShelf__9FarmHouse\n"
    "    cmp r0, #0\n"
    "    beq .LCallCollectBlacksmithOrderTable8Case1\n"
    "    adds r1, r7, #0\n"
    "    movs r2, #1\n"
    "    bl AddAmountOf__5ShelfUiUi\n"
    "    cmp r0, #0\n"
    "    bne .LCallCollectBlacksmithOrderTable8Case1\n"
    "    movs r0, #2\n"
    "    mov sb, r0\n"
    "    b .LCallBranch1201\n"
    ".LCallBranch1199:\n"
    "    movs r1, #1\n"
    "    mov r8, r1\n"
    ".LCallCollectBlacksmithOrderTable8Case1:\n"
    "    mov r2, r8\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1197\n"
    ".LCallBranch1201:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LCallWord607\n"
    "    adds r0, r0, r4\n"
    "    bl CollectOrder__7Saibara\n"
    ".LCallBranch1197:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1203\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1203:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    mov r2, sb\n"
    "    str r2, [r0]\n"
    "    bl .LCallBranch903\n"
    ".LCallWord607:\n"
    "    .word 0x1dbc\n"
    ".LCallSetGameTime:\n"
    "    adds r3, r5, #0\n"
    "    adds r3, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r4, r5, r6\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1204\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1204:\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r3, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1205\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1205:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    bne .LCallBranch1206\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1206:\n"
    "    lsls r3, r3, #0x18\n"
    "    lsrs r3, r3, #0x18\n"
    "    lsls r2, r2, #0x18\n"
    "    lsrs r2, r2, #0x18\n"
    "    add r1, sp, #0x48\n"
    "    movs r0, #0x1f\n"
    "    ands r3, r0\n"
    "    ldrb r4, [r1]\n"
    "    subs r0, #0x3f\n"
    "    ands r0, r4\n"
    "    orrs r0, r3\n"
    "    strb r0, [r1]\n"
    "    movs r0, #0x3f\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #5\n"
    "    ldrh r3, [r1]\n"
    "    ldr r0, .LCallWord608\n"
    "    ands r0, r3\n"
    "    orrs r0, r2\n"
    "    strh r0, [r1]\n"
    "    adds r0, r5, #0\n"
    "    bl SetGameTime__9GameSceneRC8GameTime\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord608:\n"
    "    .word 0xfffff81f\n"
    ".LCallIsLetterWaiting:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1207\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1207:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl IsLetterWaiting__C11FarmMailboxUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallIsLetterRead:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1208\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1208:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl IsLetterRead__C11FarmMailboxUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallDeliverLetter:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1209\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1209:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl DeliverLetter__11FarmMailboxUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallMarkLetterRead:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1210\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1210:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl MarkLetterRead__11FarmMailboxUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetWaitingLetterCount:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #0x80\n"
    "    lsls r4, r4, #3\n"
    "    adds r0, r0, r4\n"
    "    bl GetWaitingLetterCount__C11FarmMailbox\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    bl .LCallBranch876\n"
    ".LCallGetReadLetterCount:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetReadLetterCount__C11FarmMailbox\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallPlacePlayerAtFarmhouseBed:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r6, r5, r4\n"
    "    ldr r0, [r6]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1211\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1211:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r0, r2\n"
    "    bl GetUpgradeLevel__C9FarmHouse\n"
    "    ldr r2, [r6]\n"
    "    ldr r1, .LCallWord609\n"
    "    lsls r0, r0, #1\n"
    "    adds r0, r0, r1\n"
    "    ldrh r4, [r0]\n"
    "    adds r0, r2, #0\n"
    "    movs r1, #0x1d\n"
    "    adds r2, r4, #0\n"
    "    movs r3, #0x70\n"
    "    bl ChangeMap__9GameSceneUiii\n"
    "    ldr r0, [r6]\n"
    "    movs r1, #2\n"
    "    str r1, [sp]\n"
    "    movs r1, #0\n"
    "    adds r2, r4, #0\n"
    "    movs r3, #0x70\n"
    "    bl SetEntityPosition__9GameSceneUiiiUi\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord609:\n"
    "    .word gFarmHouseBedXPositions\n"
    ".LCallFlashScreenColor:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1212\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1212:\n"
    "    ldr r1, [r3]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1213\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1213:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1214\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1214:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r2, [r0]\n"
    "    cmp r2, #0\n"
    "    bne .LCallBranch1215\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1215:\n"
    "    lsls r0, r6, #5\n"
    "    orrs r1, r0\n"
    "    lsls r0, r7, #0xa\n"
    "    orrs r1, r0\n"
    "    adds r0, r2, #0\n"
    "    bl FlashScreenColor__9GameSceneUi\n"
    "    bl .LCallBranch684\n"
    ".LCallIsPlayerHoldingTool:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    bl IsPlayerHoldingTool__9GameScene\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    bl .LCallBranch876\n"
    ".LCallGenerateMineFloorLayout:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1216\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1216:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1217\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1217:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1218\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1218:\n"
    "    bl GenerateMineFloorLayout\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallRebuildMapEntitiesForNewDay:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1219\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1219:\n"
    "    bl RebuildMapEntitiesForNewDay__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallCanStoreTool:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1220\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1220:\n"
    "    adds r0, r5, #0\n"
    "    bl CanStoreScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallCanStoreFood:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1221\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1221:\n"
    "    adds r0, r5, #0\n"
    "    bl CanStoreScriptFood\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallCanStoreArticle:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1222\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1222:\n"
    "    adds r0, r5, #0\n"
    "    bl CanStoreScriptArticle\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallPlayerOwnsTool:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1223\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1223:\n"
    "    adds r0, r5, #0\n"
    "    bl HasScriptTool\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallPlayerOwnsFood:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1224\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1224:\n"
    "    adds r0, r5, #0\n"
    "    bl HasScriptFood\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallPlayerOwnsArticle:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1225\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1225:\n"
    "    adds r0, r5, #0\n"
    "    bl HasScriptArticle\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallEnableShootingStarShippingBonus:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord610\n"
    "    adds r0, r0, r3\n"
    "    movs r1, #1\n"
    "    strb r1, [r0]\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord610:\n"
    "    .word 0x3501\n"
    ".LCallGetProductShipmentCount:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1226\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1226:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r5, r5, r1\n"
    "    ldr r0, [r5]\n"
    "    adds r0, #0x54\n"
    "    adds r1, r7, #0\n"
    "    bl IsDisplayEnabled__C11ShippingBini\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    cmp r2, #0\n"
    "    bne .LCallBranch1227\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1227:\n"
    "    ldr r0, [r5]\n"
    "    adds r0, #0x54\n"
    "    adds r1, r7, #0\n"
    "    bl GetAmountShipped__C11ShippingBini\n"
    "    bl .LCallBranch651\n"
    ".LCallGetCowCount:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xc0\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl CountCows__C4Barn\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    bl .LCallBranch876\n"
    ".LCallGetSheepCount:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl CountSheeps__C4Barn\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallGetChickenCount:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0x84\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r0, r6\n"
    "    bl CountChickens__C4Coop\n"
    "    adds r4, r0, #0\n"
    "    bl .LCallBranch1040\n"
    ".LCallGivePlayerBasket:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord611\n"
    "    adds r0, r0, r2\n"
    "    bl MarkShippingBasketOwned__6Farmer\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1228\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1228:\n"
    "    bl GivePlayerBasket__9GameScene\n"
    "    bl .LCallBranch684\n"
    "    movs r0, r0\n"
    ".LCallWord611:\n"
    "    .word 0x1be8\n"
    ".LCallPlayerOwnsBasket:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord612\n"
    "    adds r0, r0, r6\n"
    "    bl HasShippingBasket__C6Farmer\n"
    "    bl .LCallBranch1089\n"
    ".LCallWord612:\n"
    "    .word 0x1be8\n"
    ".LCallUpgradeRucksack:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord613\n"
    "    adds r0, r0, r2\n"
    "    bl Upgrade__8Rucksack\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallWord613:\n"
    "    .word 0x1c48\n"
    ".LCallGetRucksackUpgradeLevel:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LCallWord614\n"
    "    adds r0, r0, r4\n"
    "    bl GetUpgradeLevel__C8Rucksack\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    bl .LCallBranch876\n"
    ".LCallWord614:\n"
    "    .word 0x1c48\n"
    ".LCallChangePlayerStaminaAndFatigue:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1229\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1229:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1230\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1230:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1231\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1231:\n"
    "    bl ChangePlayerStaminaAndFatigue__9GameSceneii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallRefreshAllNpcSchedules:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1232\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1232:\n"
    "    bl RefreshAllNpcSchedules__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallDoesAnimalExist:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1233\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1233:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1234\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1234:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    rsbs r1, r0, #0\n"
    "    orrs r1, r0\n"
    "    lsrs r1, r1, #0x1f\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bls .LCallBranch1235\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1235:\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    bl .LCallBranch882\n"
    ".LCallCreateFarmHorse:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r6, r5, r1\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1236\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1236:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1237\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1237:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1238\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1238:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1239\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1239:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch1240\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1240:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1241\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1241:\n"
    "    mov r6, r8\n"
    "    str r6, [sp]\n"
    "    mov r4, sb\n"
    "    str r4, [sp, #4]\n"
    "    bl CreateFarmHorse__9GameSceneiiiii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallRemoveFarmHorse:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1242\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1242:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1243\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1243:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1244\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1244:\n"
    "    bl RemoveFarmHorse__9GameSceneii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetTextVariableToAnimalName:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1245\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1245:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1246\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1246:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1247\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1247:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r1, r0, #0\n"
    "    cmp r1, #0\n"
    "    bne .LCallBranch1248\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1248:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r4, [r0]\n"
    "    cmp r4, #0\n"
    "    bne .LCallBranch1249\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1249:\n"
    "    adds r0, r1, #0\n"
    "    bl GetName__C6Animal\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl .LCallBranch1250\n"
    ".LCallGetInteractingAnimalIndex:\n"
    "    movs r4, #0\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1251\n"
    "    bl GetInteractingAnimalIndex__9GameScene\n"
    "    adds r4, r0, #0\n"
    ".LCallBranch1251:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    bl .LCallBranch876\n"
    ".LCallWasAnimalSpokenToToday:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1252\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1252:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1253\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1253:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LCallBranch1254\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1254:\n"
    "    bl HasBeenTalkedTo__C6Animal\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallMarkAnimalSpokenTo:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1255\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1255:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1256\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1256:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1257\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1257:\n"
    "    bl SetTalkedTo__6Animal\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetAnimalAge:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1258\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1258:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1259\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1259:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LCallBranch1260\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1260:\n"
    "    bl GetAge__C6Animal\n"
    "    bl .LCallBranch651\n"
    ".LCallAddAnimalAffection:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1261\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1261:\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1262\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1262:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1263\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1263:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1264\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1264:\n"
    "    adds r1, r7, #0\n"
    "    bl AddAffection__6Animali\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallIsAnimalUnhappy:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1265\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1265:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1266\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1266:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LCallBranch1267\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1267:\n"
    "    bl IsUnhappy__C9Livestock\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallIsAnimalSick:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1268\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1268:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1269\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1269:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LCallBranch1270\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1270:\n"
    "    bl IsSick__C9Livestock\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallIsAnimalPregnant:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1271\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1271:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1272\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1272:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LCallBranch1273\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1273:\n"
    "    bl IsPregnant__C10BarnAnimal\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallGetAnimalHealthyPregnancyDays:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1274\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1274:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1275\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1275:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LCallBranch1276\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1276:\n"
    "    bl GetDaysPregnantHealthy__C10BarnAnimal\n"
    "    bl .LCallBranch651\n"
    ".LCallGetAnimalAffection:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1277\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1277:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1278\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1278:\n"
    "    adds r0, r5, #0\n"
    "    bl GetScriptAnimal\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1279\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1279:\n"
    "    bl GetAffection__C6Animal\n"
    "    bl .LCallBranch651\n"
    ".LCallGetAnimalGrowthStage:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r3, [r1]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r2, r0\n"
    "    ldr r4, [r0]\n"
    "    adds r7, r1, #0\n"
    "    mov r8, r2\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1280\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r7]\n"
    ".LCallBranch1280:\n"
    "    ldr r1, [r7]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    add r0, r8\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1281\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r7]\n"
    ".LCallBranch1281:\n"
    "    movs r6, #0\n"
    "    cmp r2, #4\n"
    "    bhi .LCallBranch1282\n"
    "    lsls r0, r2, #2\n"
    "    ldr r1, .LCallWord615\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord615:\n"
    "    .word .LCallGetAnimalGrowthStageTable1\n"
    ".LCallGetAnimalGrowthStageTable1:\n"
    "    .word .LCallGetAnimalGrowthStageTable1Case0\n"
    "    .word .LCallGetAnimalGrowthStageTable1Case1\n"
    "    .word .LCallGetAnimalGrowthStageTable1Case2\n"
    "    .word .LCallGetAnimalGrowthStageTable1Case3\n"
    "    .word .LCallGetAnimalGrowthStageTable1Case4\n"
    ".LCallGetAnimalGrowthStageTable1Case0:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    adds r0, #0x14\n"
    "    bl GetHorse__4Farm\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1282\n"
    "    bl GetGrowthStage__C5Horse\n"
    "    b .LCallBranch1283\n"
    ".LCallGetAnimalGrowthStageTable1Case4:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xe4\n"
    "    lsls r1, r1, #5\n"
    "    adds r0, r0, r1\n"
    "    bl GetGrowthStage__C3Dog\n"
    "    b .LCallBranch1283\n"
    ".LCallGetAnimalGrowthStageTable1Case1:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xc0\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    adds r1, r4, #0\n"
    "    bl GetCow__4BarnUi\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1282\n"
    "    bl GetGrowthStage__C3Cow\n"
    "    b .LCallBranch1283\n"
    ".LCallGetAnimalGrowthStageTable1Case2:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    adds r1, r4, #0\n"
    "    bl GetSheep__4BarnUi\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1282\n"
    "    bl GetGrowthStage__C5Sheep\n"
    "    b .LCallBranch1283\n"
    ".LCallGetAnimalGrowthStageTable1Case3:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0x84\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl GetChicken__4CoopUi\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1282\n"
    "    bl GetGrowthStage__C7Chicken\n"
    ".LCallBranch1283:\n"
    "    adds r6, r0, #0\n"
    ".LCallBranch1282:\n"
    "    ldr r1, [r7]\n"
    "    cmp r1, #0x63\n"
    "    bls .LCallBranch1284\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1284:\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    str r6, [r0]\n"
    "    bl .LCallBranch1153\n"
    ".LCallIsSheepSheared:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r5, r2\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1285\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1285:\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #2\n"
    "    bl GetScriptAnimal\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LCallBranch1286\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1286:\n"
    "    bl IsSheared__C5Sheep\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallSetContestAnimal:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r1, [r4]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1287\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1287:\n"
    "    ldr r3, [r4]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1288\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1288:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1289\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1289:\n"
    "    bl SetContestAnimal__9GameSceneii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallClearContestAnimal:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1290\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1290:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1291\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1291:\n"
    "    bl ClearContestAnimal__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetContestAnimalIndex:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1292\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1292:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch650\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    bl GetContestAnimalIndex__9GameScenei\n"
    "    bl .LCallBranch651\n"
    ".LCallBranch650:\n"
    "    ldr r3, [r4]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1293\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1293:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r6, r0\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    str r0, [r4]\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallCountLivestockByLifeState:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r3, [r1]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r2, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    adds r7, r1, #0\n"
    "    mov r8, r2\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1294\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r7]\n"
    ".LCallBranch1294:\n"
    "    ldr r1, [r7]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    add r0, r8\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1295\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r7]\n"
    ".LCallBranch1295:\n"
    "    movs r6, #0\n"
    "    cmp r2, #4\n"
    "    bhi .LCallCountLivestockByLifeStateTable1Case0\n"
    "    lsls r0, r2, #2\n"
    "    ldr r1, .LCallWord616\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord616:\n"
    "    .word .LCallCountLivestockByLifeStateTable1\n"
    ".LCallCountLivestockByLifeStateTable1:\n"
    "    .word .LCallCountLivestockByLifeStateTable1Case0\n"
    "    .word .LCallCountLivestockByLifeStateTable1Case1\n"
    "    .word .LCallCountLivestockByLifeStateTable1Case2\n"
    "    .word .LCallCountLivestockByLifeStateTable1Case3\n"
    "    .word .LCallCountLivestockByLifeStateTable1Case0\n"
    ".LCallCountLivestockByLifeStateTable1Case1:\n"
    "    movs r4, #0\n"
    "    movs r0, #0xd4\n"
    "    lsls r0, r0, #2\n"
    "    adds r5, r5, r0\n"
    "    b .LCallBranch1296\n"
    ".LCallBranch1298:\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0xc0\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl GetCow__4BarnUi\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1297\n"
    "    bl GetLifeState__C9Livestock\n"
    "    cmp r0, sb\n"
    "    bne .LCallBranch1297\n"
    "    adds r6, #1\n"
    ".LCallBranch1297:\n"
    "    adds r4, #1\n"
    ".LCallBranch1296:\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetCapacity__C4Barn\n"
    "    cmp r4, r0\n"
    "    blo .LCallBranch1298\n"
    "    b .LCallCountLivestockByLifeStateTable1Case0\n"
    ".LCallCountLivestockByLifeStateTable1Case2:\n"
    "    movs r4, #0\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r5, r5, r3\n"
    "    b .LCallBranch1299\n"
    ".LCallBranch1301:\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0xc0\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl GetSheep__4BarnUi\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1300\n"
    "    bl GetLifeState__C9Livestock\n"
    "    cmp r0, sb\n"
    "    bne .LCallBranch1300\n"
    "    adds r6, #1\n"
    ".LCallBranch1300:\n"
    "    adds r4, #1\n"
    ".LCallBranch1299:\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetCapacity__C4Barn\n"
    "    cmp r4, r0\n"
    "    blo .LCallBranch1301\n"
    "    b .LCallCountLivestockByLifeStateTable1Case0\n"
    ".LCallCountLivestockByLifeStateTable1Case3:\n"
    "    movs r4, #0\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r5, r5, r3\n"
    "    b .LCallBranch1302\n"
    ".LCallBranch1304:\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0x84\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl GetChicken__4CoopUi\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1303\n"
    "    bl GetLifeState__C9Livestock\n"
    "    cmp r0, sb\n"
    "    bne .LCallBranch1303\n"
    "    adds r6, #1\n"
    ".LCallBranch1303:\n"
    "    adds r4, #1\n"
    ".LCallBranch1302:\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetCapacity__C4Coop\n"
    "    cmp r4, r0\n"
    "    blo .LCallBranch1304\n"
    ".LCallCountLivestockByLifeStateTable1Case0:\n"
    "    ldr r1, [r7]\n"
    "    cmp r1, #0x63\n"
    "    bls .LCallBranch1305\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1305:\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    str r6, [r0]\n"
    "    bl .LCallBranch1153\n"
    ".LCallShowLivestockNeglectDeathSummary:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1306\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1306:\n"
    "    bl ShowLivestockNeglectDeathSummary\n"
    "    bl .LCallBranch684\n"
    ".LCallRemoveLivestockDeadFromNeglect:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1307\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1307:\n"
    "    bl RemoveLivestockDeadFromNeglect\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallShowNaturalLivestockDeathSummary:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1308\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1308:\n"
    "    bl ShowNaturalLivestockDeathSummary\n"
    "    bl .LCallBranch684\n"
    ".LCallRemoveNaturallyDeadLivestock:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1309\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1309:\n"
    "    bl RemoveNaturallyDeadLivestock\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallObtainPowerBerry:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1310\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1310:\n"
    "    bl ObtainPowerBerry__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallObtainMysticBerry:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1311\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1311:\n"
    "    bl ObtainMysticBerry__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallIsPlayerRidingHorse:\n"
    "    movs r4, #0\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1312\n"
    "    bl .LCallBranch1040\n"
    ".LCallBranch1312:\n"
    "    bl IsPlayerRidingHorse__9GameScene\n"
    "    bl .LCallBranch1089\n"
    ".LCallGetPresentedItemKind:\n"
    "    movs r4, #0\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1313\n"
    "    bl GetPresentedItemKind__9GameScene\n"
    "    adds r4, r0, #0\n"
    ".LCallBranch1313:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallGetPresentedItemId:\n"
    "    movs r4, #0\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1314\n"
    "    bl .LCallBranch1040\n"
    ".LCallBranch1314:\n"
    "    bl GetPresentedItemId__9GameScene\n"
    "    adds r4, r0, #0\n"
    "    bl .LCallBranch1040\n"
    ".LCallIsPresentedItemGiftWrapped:\n"
    "    movs r4, #0\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1315\n"
    "    bl IsPresentedItemGiftWrapped__9GameScene\n"
    "    adds r4, r0, #0\n"
    ".LCallBranch1315:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallGetIncubatorCapacity:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0x84\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r0, r6\n"
    "    bl GetIncubatorCapacity__C4Coop\n"
    "    adds r4, r0, #0\n"
    "    bl .LCallBranch1040\n"
    ".LCallIsEggReadyToHatch:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1316\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1316:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0x84\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl ShouldHatch__4CoopUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallTryHatchEgg:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1317\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1317:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0x84\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl AttemptHatch__4CoopUi\n"
    "    adds r1, r0, #0\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bhi .LCallBranch1318\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    str r1, [r0]\n"
    "    adds r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1318:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1319\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1319:\n"
    "    adds r1, #0x2e\n"
    "    bl RefreshEntity__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetPregnancyStallCapacity:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0xc0\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    bl GetPregnancyStallCapacity__C4Barn\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallIsBarnAnimalReadyToGiveBirth:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1320\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1320:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xc0\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl IsReadyToGiveBirth__C4BarnUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    bl .LCallBranch880\n"
    ".LCallTryDeliverBarnAnimal:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1321\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1321:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0xc0\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    bl AttemptBirth__4BarnUi\n"
    "    adds r1, r0, #0\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bhi .LCallBranch1322\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    str r1, [r0]\n"
    "    adds r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1322:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1323\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1323:\n"
    "    adds r1, #0x36\n"
    "    bl RefreshEntity__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallIsCowAtBarnSlot:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1324\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1324:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r5, r5, r1\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    mov r1, r8\n"
    "    bl GetCow__4BarnUi\n"
    "    adds r7, r0, #0\n"
    "    cmp r7, #0\n"
    "    beq .LCallBranch1325\n"
    "    ldr r2, [r4]\n"
    "    cmp r2, #0x63\n"
    "    bls .LCallBranch1326\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1326:\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r6, r0\n"
    "    movs r1, #1\n"
    ".LCallBranch882:\n"
    "    str r1, [r0]\n"
    "    adds r0, r2, #1\n"
    "    str r0, [r4]\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1325:\n"
    "    ldr r0, [r5]\n"
    "    movs r3, #0xc0\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r0, r3\n"
    "    mov r1, r8\n"
    "    bl GetSheep__4BarnUi\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LCallBranch1327\n"
    "    bl .LCallBranch880\n"
    ".LCallBranch1327:\n"
    "    ldr r1, [r4]\n"
    "    cmp r1, #0x63\n"
    "    bls .LCallBranch1328\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1328:\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r6, r0\n"
    "    str r7, [r0]\n"
    "    bl .LCallBranch1329\n"
    ".LCallCreatePlayerChildEntity:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1330\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1330:\n"
    "    bl CreatePlayerChildEntity__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallDescendMineFloor:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1331\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1331:\n"
    "    bl DescendMineFloor\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetTextVariableToCaughtFishName:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r6, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1332\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LCallBranch1332:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r4, [r0]\n"
    "    cmp r4, #0\n"
    "    bne .LCallBranch1333\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1333:\n"
    "    adds r0, r4, #0\n"
    "    bl GetCaughtFish__9GameScene\n"
    "    ldr r2, [r0]\n"
    "    adds r0, r4, #0\n"
    "    bl .LCallBranch1250\n"
    ".LCallGetCaughtFishSizeInCentimeters:\n"
    "    movs r4, #0\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1334\n"
    "    bl GetCaughtFish__9GameScene\n"
    "    ldrh r4, [r0, #4]\n"
    ".LCallBranch1334:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallIsCaughtFishAtMaximumSize:\n"
    "    movs r4, #0\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1335\n"
    "    bl .LCallBranch1040\n"
    ".LCallBranch1335:\n"
    "    bl GetCaughtFish__9GameScene\n"
    "    ldrb r4, [r0, #0x14]\n"
    "    bl .LCallBranch1040\n"
    ".LCallIsKingFishCatch:\n"
    "    movs r4, #0\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1336\n"
    "    bl GetCaughtFish__9GameScene\n"
    "    ldrb r4, [r0, #0xd]\n"
    ".LCallBranch1336:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    bl .LCallBranch876\n"
    ".LCallShowTelevisionMessage:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r2, r5, r4\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1337\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch1337:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1338\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1338:\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r5, #0x10]\n"
    "    cmp r3, r0\n"
    "    bhi .LCallBranch1339\n"
    "    ldr r1, [r5, #0x14]\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r5, #0x18]\n"
    "    ldr r0, [r0]\n"
    "    adds r1, r1, r0\n"
    "    b .LCallBranch1340\n"
    ".LCallBranch1339:\n"
    "    ldr r1, .LCallWord617\n"
    ".LCallBranch1340:\n"
    "    adds r0, r2, #0\n"
    "    bl TalkTelevisionMessage__9GameScenePCc\n"
    "    bl .LCallBranch684\n"
    "    movs r0, r0\n"
    ".LCallWord617:\n"
    "    .word gText_ScriptEngineUi_Error\n"
    ".LCallBuildMountainCottage:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    bl MarkMountainCottageOwned__18GameStateSaveImage\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBuildSeasideCottage:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    bl MarkSeasideCottageOwned__18GameStateSaveImage\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallOpenDoor:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1341\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1341:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1342\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1342:\n"
    "    bl OpenDoor__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallCloseDoor:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1343\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1343:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1344\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1344:\n"
    "    bl CloseDoor__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallIsToolCursed:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r5, r3\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1345\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1345:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord618\n"
    "    adds r0, r0, r3\n"
    "    bl IsCursed__C15CursedToolStateUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    b .LCallBranch880\n"
    "    movs r0, r0\n"
    ".LCallWord618:\n"
    "    .word 0x34bc\n"
    ".LCallAdvanceCursedToolEquippedDays:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1346\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1346:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord619\n"
    "    adds r0, r0, r3\n"
    "    bl AdvanceEquippedDays__15CursedToolStateUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    b .LCallBranch880\n"
    "    movs r0, r0\n"
    ".LCallWord619:\n"
    "    .word 0x34bc\n"
    ".LCallTryRemoveCursedToolAtChurch:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1347\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1347:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord620\n"
    "    adds r0, r0, r3\n"
    "    bl AttemptChurchRemoval__15CursedToolStateUi\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    b .LCallBranch880\n"
    "    movs r0, r0\n"
    ".LCallWord620:\n"
    "    .word 0x34bc\n"
    ".LCallCreateNewYearSunriseEffect:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1348\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1348:\n"
    "    bl CreateNewYearSunriseEffect__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallPlayNewYearSunriseEffect:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1349\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1349:\n"
    "    bl PlayNewYearSunriseEffect__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallDestroyNewYearSunriseEffect:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1350\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1350:\n"
    "    bl DestroyNewYearSunriseEffect__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallPlayStarSparkleEffect:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1351\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1351:\n"
    "    bl PlayStarSparkleEffect__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallEnterHotSpringBathingState:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1352\n"
    "    bl EnterHotSpringBathingState__9GameScene\n"
    ".LCallBranch1352:\n"
    "    movs r0, #2\n"
    "    bl .LCallBranch925\n"
    ".LCallExitHotSpringBathingState:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1353\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1353:\n"
    "    bl ExitHotSpringBathingState__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallPreservePlayerLocationForNextDay:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1354\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1354:\n"
    "    bl PreservePlayerLocationForNextDay__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallClearPreservedPlayerLocation:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1355\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1355:\n"
    "    bl ClearPreservedPlayerLocation__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetPreservedPlayerMapId:\n"
    "    movs r4, #0x1d\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1356\n"
    "    bl GetPreservedPlayerMapId__9GameScene\n"
    "    adds r4, r0, #0\n"
    ".LCallBranch1356:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    b .LCallBranch876\n"
    ".LCallEatRandomMeal:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1357\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1357:\n"
    "    bl EatRandomMeal__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallPreparePlayerForScriptedAnimation:\n"
    "    movs r6, #0xd5\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1358\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1358:\n"
    "    bl PreparePlayerForScriptedAnimation__9GameScene\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallRestorePlayerAfterScriptedAnimation:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1359\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1359:\n"
    "    bl RestorePlayerAfterScriptedAnimation__9GameScene\n"
    "    bl .LCallBranch684\n"
    ".LCallCreateEventIcon:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r6, r5, r2\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1360\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1360:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1361\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1361:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1362\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1362:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1363\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1363:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch1364\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1364:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LCallBranch1365\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1365:\n"
    "    mov r6, r8\n"
    "    str r6, [sp]\n"
    "    mov r4, sb\n"
    "    lsls r0, r4, #0x10\n"
    "    lsrs r0, r0, #0x10\n"
    "    str r0, [sp, #4]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r7, #0\n"
    "    bl CreateEventIcon__9GameSceneiiiii\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallRemoveEventIcon:\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r3, r5, r6\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1366\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1366:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1367\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1367:\n"
    "    bl RemoveEventIcon__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetToolIconId:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r5, r5, r3\n"
    "    ldr r2, [r5]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1368\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r5]\n"
    ".LCallBranch1368:\n"
    "    mov r4, sp\n"
    "    adds r4, #0x4a\n"
    "    adds r0, r4, #0\n"
    "    bl __4ToolUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetIconId__C4Tool\n"
    "    b .LCallBranch1369\n"
    ".LCallGetFoodIconId:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1370\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1370:\n"
    "    add r0, sp, #0xc\n"
    "    bl __4FoodUi\n"
    "    add r0, sp, #0xc\n"
    "    bl GetIconId__C4Food\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r2, r0, #0x10\n"
    "    b .LCallBranch880\n"
    ".LCallGetArticleIconId:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r5, r5, r1\n"
    "    ldr r2, [r5]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1371\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r5]\n"
    ".LCallBranch1371:\n"
    "    mov r4, sp\n"
    "    adds r4, #0x4b\n"
    "    adds r0, r4, #0\n"
    "    bl __7ArticleUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetIconId__C7Article\n"
    ".LCallBranch1369:\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r2, r0, #0x10\n"
    "    ldr r1, [r5]\n"
    "    cmp r1, #0x63\n"
    "    bls .LCallBranch1372\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1372:\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r6, r0\n"
    "    str r2, [r0]\n"
    "    adds r0, r1, #1\n"
    "    str r0, [r5]\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallSetPlayerActorUpdateSuspended:\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r5, r2\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r3, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1373\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LCallBranch1373:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1374\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1374:\n"
    "    rsbs r1, r3, #0\n"
    "    orrs r1, r3\n"
    "    lsrs r1, r1, #0x1f\n"
    "    bl SetPlayerActorUpdateSuspended__9GameScenei\n"
    "    bl .LCallSetTutorialFieldPlot\n"
    ".LCallGetPlayerOutfitColor:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord621\n"
    "    adds r0, r0, r1\n"
    "    bl GetFarmerOutfitColor\n"
    "    adds r4, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    b .LCallBranch876\n"
    "    movs r0, r0\n"
    ".LCallWord621:\n"
    "    .word 0x1be8\n"
    ".LCallSetPlayerOutfitColor:\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r5, r4\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1375\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1375:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord622\n"
    "    adds r0, r0, r2\n"
    "    bl SetFarmerOutfitColor\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallWord622:\n"
    "    .word 0x1be8\n"
    ".LCallRemoveAllOwnedArticles:\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r2, r5, r3\n"
    "    ldr r1, [r2]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r0, [r0, #0x20]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1376\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r2]\n"
    ".LCallBranch1376:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord623\n"
    "    adds r4, r0, r6\n"
    "    adds r0, r4, #0\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1377\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C8HeldItem\n"
    "    cmp r0, #1\n"
    "    bne .LCallBranch1377\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C8HeldItem\n"
    "    add r1, sp, #0x4c\n"
    "    strb r0, [r1]\n"
    "    adds r0, r1, #0\n"
    "    bl GetId__C7Article\n"
    "    movs r1, #0\n"
    "    cmp r0, r8\n"
    "    bne .LCallBranch1378\n"
    "    movs r1, #1\n"
    ".LCallBranch1378:\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1377\n"
    "    adds r0, r4, #0\n"
    "    bl ClearHeldItem\n"
    ".LCallBranch1377:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord624\n"
    "    adds r7, r0, r2\n"
    "    movs r6, #0\n"
    "    b .LCallBranch1379\n"
    ".LCallWord623:\n"
    "    .word 0x1c3c\n"
    ".LCallWord624:\n"
    "    .word 0x1c48\n"
    ".LCallBranch1382:\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r6, #0\n"
    "    bl GetItemAt__8RucksackUi\n"
    "    adds r4, r0, #0\n"
    "    bl IsEmpty__C12RucksackItem\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1380\n"
    "    adds r0, r4, #0\n"
    "    bl GetKind__C12RucksackItem\n"
    "    cmp r0, #1\n"
    "    bne .LCallBranch1380\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C12RucksackItem\n"
    "    mov r1, sp\n"
    "    adds r1, #0x4d\n"
    "    strb r0, [r1]\n"
    "    adds r0, r1, #0\n"
    "    bl GetId__C7Article\n"
    "    movs r1, #0\n"
    "    cmp r0, r8\n"
    "    bne .LCallBranch1381\n"
    "    movs r1, #1\n"
    ".LCallBranch1381:\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1380\n"
    "    add r0, sp, #0xc\n"
    "    bl __12RucksackItem\n"
    "    ldr r0, [sp, #0xc]\n"
    "    str r0, [r4]\n"
    ".LCallBranch1380:\n"
    "    adds r6, #1\n"
    ".LCallBranch1379:\n"
    "    adds r0, r7, #0\n"
    "    bl GetSize__C8Rucksack\n"
    "    cmp r6, r0\n"
    "    blo .LCallBranch1382\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r5, r3\n"
    "    ldr r0, [r4]\n"
    "    movs r6, #0xfa\n"
    "    lsls r6, r6, #1\n"
    "    adds r0, r0, r6\n"
    "    bl GetShelf__9FarmHouse\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1383\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1383:\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r6\n"
    "    bl GetShelf__9FarmHouse\n"
    "    adds r7, r0, #0\n"
    "    movs r5, #0\n"
    ".LCallBranch1386:\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r5, #0\n"
    "    bl GetArticleStackAt__5ShelfUi\n"
    "    adds r4, r0, #0\n"
    "    adds r6, r4, #0\n"
    "    bl IsEmpty__C12ArticleStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1384\n"
    "    adds r0, r4, #0\n"
    "    bl GetArticle__C12ArticleStack\n"
    "    mov r1, sp\n"
    "    adds r1, #0x4e\n"
    "    strb r0, [r1]\n"
    "    adds r0, r1, #0\n"
    "    bl GetId__C7Article\n"
    "    movs r1, #0\n"
    "    cmp r0, r8\n"
    "    bne .LCallBranch1385\n"
    "    movs r1, #1\n"
    ".LCallBranch1385:\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1384\n"
    "    add r0, sp, #0xc\n"
    "    bl __12ArticleStack\n"
    "    adds r0, r6, #0\n"
    "    add r1, sp, #0xc\n"
    "    movs r2, #2\n"
    "    bl memcpy\n"
    ".LCallBranch1384:\n"
    "    adds r5, #1\n"
    "    cmp r5, #0x3f\n"
    "    bls .LCallBranch1386\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallAddAffectionToAllFarmAnimals:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    "    ldr r2, [r1]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r7, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1387\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r1]\n"
    ".LCallBranch1387:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r4, r5, r1\n"
    "    ldr r0, [r4]\n"
    "    movs r2, #0xe4\n"
    "    lsls r2, r2, #5\n"
    "    adds r0, r0, r2\n"
    "    adds r1, r7, #0\n"
    "    bl AddAffection__6Animali\n"
    "    ldr r0, [r4]\n"
    "    adds r0, #0x14\n"
    "    bl GetHorse__4Farm\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1388\n"
    "    ldr r0, [r4]\n"
    "    adds r0, #0x14\n"
    "    bl GetHorse__4Farm\n"
    "    adds r1, r7, #0\n"
    "    bl AddAffection__6Animali\n"
    ".LCallBranch1388:\n"
    "    ldr r0, [r4]\n"
    "    movs r3, #0x84\n"
    "    lsls r3, r3, #3\n"
    "    adds r6, r0, r3\n"
    "    movs r4, #0\n"
    "    b .LCallBranch1389\n"
    ".LCallBranch1391:\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r4, #0\n"
    "    bl GetChicken__4CoopUi\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1390\n"
    "    adds r1, r7, #0\n"
    "    bl AddAffection__6Animali\n"
    ".LCallBranch1390:\n"
    "    adds r4, #1\n"
    ".LCallBranch1389:\n"
    "    adds r0, r6, #0\n"
    "    bl GetCapacity__C4Coop\n"
    "    cmp r4, r0\n"
    "    blo .LCallBranch1391\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0xc0\n"
    "    lsls r6, r6, #3\n"
    "    adds r5, r0, r6\n"
    "    movs r4, #0\n"
    "    b .LCallBranch1392\n"
    ".LCallBranch1394:\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl GetBarnAnimal__4BarnUi\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1393\n"
    "    adds r1, r7, #0\n"
    "    bl AddAffection__6Animali\n"
    ".LCallBranch1393:\n"
    "    adds r4, #1\n"
    ".LCallBranch1392:\n"
    "    adds r0, r5, #0\n"
    "    bl GetCapacity__C4Barn\n"
    "    cmp r4, r0\n"
    "    blo .LCallBranch1394\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallCureAllSickLivestock:\n"
    "    movs r1, #0xd5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1395\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1395:\n"
    "    bl CureAllSickLivestock__9GameScene\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallRelocateEntityToMap:\n"
    "    adds r7, r5, #0\n"
    "    adds r7, #0x24\n"
    "    movs r2, #0xda\n"
    "    lsls r2, r2, #1\n"
    "    adds r6, r5, r2\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1396\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1396:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r3, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1397\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1397:\n"
    "    ldr r1, [r6]\n"
    "    lsls r0, r1, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r2, [r0]\n"
    "    cmp r1, #0\n"
    "    beq .LCallBranch1398\n"
    "    subs r0, r1, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1398:\n"
    "    ldr r4, [r6]\n"
    "    lsls r0, r4, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r7, r0\n"
    "    ldr r7, [r0]\n"
    "    cmp r4, #0\n"
    "    beq .LCallBranch1399\n"
    "    subs r0, r4, #1\n"
    "    str r0, [r6]\n"
    ".LCallBranch1399:\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r1, [r0]\n"
    "    cmp r1, #0\n"
    "    bne .LCallBranch1400\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1400:\n"
    "    mov r6, r8\n"
    "    str r6, [sp]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #4]\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r7, #0\n"
    "    bl RelocateEntityToMap__9GameSceneiUiiiUi\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallShowPlayerHoldingTool:\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1401\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1401:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1402\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1402:\n"
    "    bl ShowPlayerHoldingTool__9GameScenei\n"
    "    bl .LCallBranch684\n"
    ".LCallFadeOutBGM:\n"
    "    movs r3, #0xd5\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1403\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1403:\n"
    "    bl FadeOutBackgroundMusic__9GameScene\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallGetKnownRecipeCount:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord625\n"
    "    adds r0, r0, r6\n"
    "    bl CountLearnedRecipes__C22CookingRecipeInventory\n"
    "    adds r4, r0, #0\n"
    "    b .LCallBranch1040\n"
    ".LCallWord625:\n"
    "    .word 0x2250\n"
    ".LCallBeginHoldingActorGraphic:\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r3, r5, r1\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, [r0, #0x20]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1404\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1404:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1405\n"
    "    bl .LCallBranch684\n"
    ".LCallBranch1405:\n"
    "    lsls r1, r1, #0x10\n"
    "    lsrs r1, r1, #0x10\n"
    "    bl BeginHoldingActorGraphic__9GameScenei\n"
    "    bl .LCallBranch684\n"
    ".LCallGetEventContextValue:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r3, #0xd6\n"
    "    lsls r3, r3, #2\n"
    "    adds r1, r5, r3\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r2, r5, r6\n"
    "    ldr r3, [r2]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1406\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1406:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r4, r0\n"
    "    ldr r1, [r1]\n"
    ".LCallBranch905:\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    str r0, [r2]\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallSetTextVariableToProductName:\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r3, r5, r0\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1407\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1407:\n"
    "    ldr r2, [r3]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r4, r0\n"
    "    ldr r6, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1408\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r3]\n"
    ".LCallBranch1408:\n"
    "    movs r2, #0xd5\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r5, [r0]\n"
    "    cmp r5, #0\n"
    "    bne .LCallBranch1409\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1409:\n"
    "    mov r4, sp\n"
    "    adds r4, #0x4f\n"
    "    adds r0, r4, #0\n"
    "    bl __7ProductUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetName__C7Product\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r5, #0\n"
    ".LCallBranch1250:\n"
    "    adds r1, r6, #0\n"
    "    bl TextVariableSetString__9GameSceneUiPCc\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallIsMayonnaiseMakerInstalled:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #0x84\n"
    "    lsls r4, r4, #3\n"
    "    adds r0, r0, r4\n"
    "    bl method_0800C5C4__C4Coop\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r6, #0xda\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r5, r6\n"
    "    b .LCallBranch876\n"
    ".LCallIsCheeseMakerInstalled:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl method_0800CF00__C4Barn\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    b .LCallBranch876\n"
    ".LCallIsYarnMakerInstalled:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0xc0\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r0, r6\n"
    "    bl method_0800CF08__C4Barn\n"
    ".LCallBranch1089:\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r4, r0, #0x18\n"
    ".LCallBranch1040:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r5, r0\n"
    ".LCallBranch876:\n"
    "    ldr r3, [r1]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1410\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1410:\n"
    "    lsls r0, r3, #2\n"
    "    adds r0, r2, r0\n"
    "    str r4, [r0]\n"
    ".LCallBranch903:\n"
    "    adds r0, r3, #1\n"
    "    str r0, [r1]\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallGetFishCatchCount:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r5, r1\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1411\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1411:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord626\n"
    "    adds r0, r0, r3\n"
    "    bl GetCatchCount__C14FishingRecordsUi\n"
    "    b .LCallBranch651\n"
    "    movs r0, r0\n"
    ".LCallWord626:\n"
    "    .word 0x2cbc\n"
    ".LCallGetLargestCaughtFishSize:\n"
    "    adds r6, r5, #0\n"
    "    adds r6, #0x24\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    ldr r2, [r4]\n"
    "    lsls r0, r2, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r6, r0\n"
    "    ldr r1, [r0]\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1412\n"
    "    subs r0, r2, #1\n"
    "    str r0, [r4]\n"
    ".LCallBranch1412:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord627\n"
    "    adds r0, r0, r3\n"
    "    bl GetMaximumSize__C14FishingRecordsUi\n"
    ".LCallBranch651:\n"
    "    adds r2, r0, #0\n"
    ".LCallBranch880:\n"
    "    ldr r1, [r4]\n"
    "    cmp r1, #0x63\n"
    "    bls .LCallBranch1413\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1413:\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r6, r0\n"
    "    str r2, [r0]\n"
    ".LCallBranch1329:\n"
    "    adds r0, r1, #1\n"
    "    str r0, [r4]\n"
    "    b .LCallSetTutorialFieldPlot\n"
    "    movs r0, r0\n"
    ".LCallWord627:\n"
    "    .word 0x2cbc\n"
    ".LCallIsRecipeRegistered:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r5, r4\n"
    "    ldr r3, [r1]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r2, r0\n"
    "    ldrh r0, [r0]\n"
    "    str r0, [sp, #0x50]\n"
    "    adds r7, r1, #0\n"
    "    mov r8, r2\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1414\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r7]\n"
    ".LCallBranch1414:\n"
    "    movs r6, #0\n"
    "    mov sb, r6\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord628\n"
    "    adds r0, r0, r2\n"
    "    ldrb r0, [r0]\n"
    "    cmp sb, r0\n"
    "    bge .LCallBranch1415\n"
    "    add r4, sp, #0x18\n"
    "    mov sl, r6\n"
    "    mov r3, sp\n"
    "    adds r3, #0x1a\n"
    ".LCallBranch1418:\n"
    "    mov r6, sl\n"
    "    strh r6, [r4]\n"
    "    ldrh r0, [r4, #0x12]\n"
    "    ldr r2, .LCallWord629\n"
    "    adds r1, r2, #0\n"
    "    ands r0, r1\n"
    "    strh r0, [r4, #0x12]\n"
    "    ldrb r0, [r4, #0x13]\n"
    "    movs r6, #0x11\n"
    "    rsbs r6, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    ands r0, r1\n"
    "    strb r0, [r4, #0x13]\n"
    "    adds r0, r3, #0\n"
    "    adds r0, #0xe\n"
    ".LCallBranch1416:\n"
    "    mov r1, sl\n"
    "    strh r1, [r0]\n"
    "    subs r0, #2\n"
    "    cmp r0, r3\n"
    "    bge .LCallBranch1416\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r6, r5, r2\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, .LCallWord630\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    mov r2, sb\n"
    "    str r3, [sp, #0x58]\n"
    "    bl CopyRecipe__C22CookingRecipeInventoryP19CookingRecipeRecordUi\n"
    "    ldrh r0, [r4]\n"
    "    ldr r3, [sp, #0x58]\n"
    "    ldr r2, [sp, #0x50]\n"
    "    cmp r0, r2\n"
    "    bne .LCallBranch1417\n"
    "    ldr r2, [r7]\n"
    "    cmp r2, #0x63\n"
    "    bhi .LCallBranch1415\n"
    "    lsls r0, r2, #2\n"
    "    add r0, r8\n"
    "    movs r1, #1\n"
    "    str r1, [r0]\n"
    "    adds r0, r2, #1\n"
    "    str r0, [r7]\n"
    "    b .LCallBranch1415\n"
    ".LCallWord628:\n"
    "    .word 0x2c57\n"
    ".LCallWord629:\n"
    "    .word 0xfffff000\n"
    ".LCallWord630:\n"
    "    .word 0x2250\n"
    ".LCallBranch1417:\n"
    "    movs r0, #1\n"
    "    add sb, r0\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, .LCallWord631\n"
    "    adds r0, r0, r1\n"
    "    ldrb r0, [r0]\n"
    "    cmp sb, r0\n"
    "    blt .LCallBranch1418\n"
    ".LCallBranch1415:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord631\n"
    "    adds r0, r0, r3\n"
    "    ldrb r0, [r0]\n"
    "    cmp sb, r0\n"
    "    beq .LCallBranch1419\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1419:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1420\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1420:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #0\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    b .LCallBranch894\n"
    ".LCallWord631:\n"
    "    .word 0x2c57\n"
    ".LCallGetToolExperience:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r4, #0xda\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r5, r4\n"
    "    ldr r3, [r1]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r2, r0\n"
    "    ldr r4, [r0]\n"
    "    adds r7, r1, #0\n"
    "    mov r8, r2\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1421\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r7]\n"
    ".LCallBranch1421:\n"
    "    movs r2, #0\n"
    "    cmp r4, #5\n"
    "    bls .LCallBranch1422\n"
    "    b .LCallBranch1172\n"
    ".LCallBranch1422:\n"
    "    lsls r0, r4, #2\n"
    "    ldr r1, .LCallWord632\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    movs r0, r0\n"
    ".LCallWord632:\n"
    "    .word .LCallGetToolExperienceTable1\n"
    ".LCallGetToolExperienceTable1:\n"
    "    .word .LCallGetToolExperienceTable1Case0\n"
    "    .word .LCallGetToolExperienceTable1Case1\n"
    "    .word .LCallGetToolExperienceTable1Case2\n"
    "    .word .LCallGetToolExperienceTable1Case3\n"
    "    .word .LCallGetToolExperienceTable1Case4\n"
    "    .word .LCallGetToolExperienceTable1Case5\n"
    ".LCallGetToolExperienceTable1Case0:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord633\n"
    "    adds r0, r0, r1\n"
    "    movs r1, #1\n"
    "    b .LCallBranch1423\n"
    ".LCallWord633:\n"
    "    .word 0x1be8\n"
    ".LCallGetToolExperienceTable1Case1:\n"
    "    movs r2, #0xd4\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r5, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r3, .LCallWord634\n"
    "    adds r0, r0, r3\n"
    "    movs r1, #0\n"
    "    b .LCallBranch1423\n"
    ".LCallWord634:\n"
    "    .word 0x1be8\n"
    ".LCallGetToolExperienceTable1Case2:\n"
    "    movs r4, #0xd4\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    ldr r6, .LCallWord635\n"
    "    adds r0, r0, r6\n"
    "    movs r1, #2\n"
    "    b .LCallBranch1423\n"
    ".LCallWord635:\n"
    "    .word 0x1be8\n"
    ".LCallGetToolExperienceTable1Case3:\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, .LCallWord636\n"
    "    adds r0, r0, r2\n"
    "    movs r1, #3\n"
    "    b .LCallBranch1423\n"
    ".LCallWord636:\n"
    "    .word 0x1be8\n"
    ".LCallGetToolExperienceTable1Case4:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LCallWord637\n"
    "    adds r0, r0, r4\n"
    "    movs r1, #4\n"
    "    b .LCallBranch1423\n"
    ".LCallWord637:\n"
    "    .word 0x1be8\n"
    ".LCallGetToolExperienceTable1Case5:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r5, r6\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, .LCallWord638\n"
    "    adds r0, r0, r1\n"
    "    movs r1, #5\n"
    ".LCallBranch1423:\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl GetToolUpgradeExperience\n"
    "    adds r2, r0, #0\n"
    "    b .LCallBranch1172\n"
    "    movs r0, r0\n"
    ".LCallWord638:\n"
    "    .word 0x1be8\n"
    ".LCallCountFestivalWinningAnimals:\n"
    "    adds r2, r5, #0\n"
    "    adds r2, #0x24\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r5, r3\n"
    "    ldr r3, [r1]\n"
    "    lsls r0, r3, #2\n"
    "    subs r0, #4\n"
    "    adds r0, r2, r0\n"
    "    ldr r4, [r0]\n"
    "    adds r7, r1, #0\n"
    "    mov r8, r2\n"
    "    cmp r3, #0\n"
    "    beq .LCallBranch1424\n"
    "    subs r0, r3, #1\n"
    "    str r0, [r7]\n"
    ".LCallBranch1424:\n"
    "    cmp r4, #4\n"
    "    bls .LCallBranch1425\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1425:\n"
    "    lsls r0, r4, #2\n"
    "    ldr r1, .LCallWord639\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LCallWord639:\n"
    "    .word .LCallCountFestivalWinningAnimalsTable1\n"
    ".LCallCountFestivalWinningAnimalsTable1:\n"
    "    .word .LCallCountFestivalWinningAnimalsTable1Case0\n"
    "    .word .LCallCountFestivalWinningAnimalsTable1Case1\n"
    "    .word .LCallCountFestivalWinningAnimalsTable1Case2\n"
    "    .word .LCallCountFestivalWinningAnimalsTable1Case3\n"
    "    .word .LCallCountFestivalWinningAnimalsTable1Case4\n"
    ".LCallCountFestivalWinningAnimalsTable1Case0:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r4, r5, r6\n"
    "    ldr r0, [r4]\n"
    "    adds r0, #0x14\n"
    "    bl GetHorse__4Farm\n"
    "    adds r2, r0, #0\n"
    "    cmp r2, #0\n"
    "    bne .LCallBranch1426\n"
    "    b .LCallBranch1172\n"
    ".LCallBranch1426:\n"
    "    ldr r0, [r4]\n"
    "    adds r0, #0x14\n"
    "    bl GetHorse__4Farm\n"
    "    bl IsFestivalWinner__C6Animal\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LCallBranch1427\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1427:\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bls .LCallBranch1428\n"
    "    b .LCallSetTutorialFieldPlot\n"
    ".LCallBranch1428:\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #1\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    b .LCallBranch894\n"
    ".LCallCountFestivalWinningAnimalsTable1Case1:\n"
    "    movs r6, #0\n"
    "    movs r4, #0\n"
    "    movs r0, #0xd4\n"
    "    lsls r0, r0, #2\n"
    "    adds r5, r5, r0\n"
    "    b .LCallBranch1429\n"
    ".LCallBranch1431:\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0xc0\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl GetCow__4BarnUi\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1430\n"
    "    bl IsFestivalWinner__C6Animal\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1430\n"
    "    adds r6, #1\n"
    ".LCallBranch1430:\n"
    "    adds r0, r4, #1\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r4, r0, #0x10\n"
    ".LCallBranch1429:\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetCapacity__C4Barn\n"
    "    cmp r4, r0\n"
    "    blo .LCallBranch1431\n"
    "    ldr r1, [r7]\n"
    "    cmp r1, #0x63\n"
    "    bhi .LCallSetTutorialFieldPlot\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    str r6, [r0]\n"
    "    b .LCallBranch1153\n"
    ".LCallCountFestivalWinningAnimalsTable1Case2:\n"
    "    movs r6, #0\n"
    "    movs r4, #0\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r5, r5, r3\n"
    "    b .LCallBranch1432\n"
    ".LCallBranch1434:\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0xc0\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl GetSheep__4BarnUi\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1433\n"
    "    bl IsFestivalWinner__C6Animal\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1433\n"
    "    adds r6, #1\n"
    ".LCallBranch1433:\n"
    "    adds r0, r4, #1\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r4, r0, #0x10\n"
    ".LCallBranch1432:\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetCapacity__C4Barn\n"
    "    cmp r4, r0\n"
    "    blo .LCallBranch1434\n"
    "    ldr r1, [r7]\n"
    "    cmp r1, #0x63\n"
    "    bhi .LCallSetTutorialFieldPlot\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    str r6, [r0]\n"
    "    b .LCallBranch1153\n"
    ".LCallCountFestivalWinningAnimalsTable1Case3:\n"
    "    movs r6, #0\n"
    "    movs r4, #0\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r5, r5, r3\n"
    "    b .LCallBranch1435\n"
    ".LCallBranch1437:\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #0x84\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r4, #0\n"
    "    bl GetChicken__4CoopUi\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1436\n"
    "    bl IsFestivalWinner__C6Animal\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LCallBranch1436\n"
    "    adds r6, #1\n"
    ".LCallBranch1436:\n"
    "    adds r0, r4, #1\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r4, r0, #0x10\n"
    ".LCallBranch1435:\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetCapacity__C4Coop\n"
    "    cmp r4, r0\n"
    "    blo .LCallBranch1437\n"
    "    ldr r1, [r7]\n"
    "    cmp r1, #0x63\n"
    "    bhi .LCallSetTutorialFieldPlot\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    str r6, [r0]\n"
    "    b .LCallBranch1153\n"
    ".LCallCountFestivalWinningAnimalsTable1Case4:\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r5, r3\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #0xe4\n"
    "    lsls r4, r4, #5\n"
    "    adds r0, r0, r4\n"
    "    bl IsFestivalWinner__C6Animal\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r2, r0, #0x18\n"
    "    cmp r2, #0\n"
    "    beq .LCallBranch1172\n"
    "    ldr r3, [r7]\n"
    "    cmp r3, #0x63\n"
    "    bhi .LCallSetTutorialFieldPlot\n"
    "    lsls r0, r3, #2\n"
    "    add r0, r8\n"
    "    movs r1, #1\n"
    "    str r1, [r0]\n"
    "    adds r0, r3, #1\n"
    "    b .LCallBranch894\n"
    ".LCallBranch1172:\n"
    "    ldr r1, [r7]\n"
    "    cmp r1, #0x63\n"
    "    bhi .LCallSetTutorialFieldPlot\n"
    "    lsls r0, r1, #2\n"
    "    add r0, r8\n"
    "    str r2, [r0]\n"
    ".LCallBranch1153:\n"
    "    adds r0, r1, #1\n"
    ".LCallBranch894:\n"
    "    str r0, [r7]\n"
    ".LCallSetTutorialFieldPlot:\n"
    "    movs r0, #0\n"
    ".LCallBranch925:\n"
    "    add sp, #0x5c\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    movs r0, r0\n"
    "    .size OnCall__12ScriptEnginei, . - OnCall__12ScriptEnginei\n"
);

extern "C" u32 GetScriptDaysSinceFinalRomanceEvent(ScriptEngine * engine, u32 character_id, bool rival)
{
    Bachelor * candidate = engine->save->npcs.GetBachelor(character_id);
    if (candidate == nullptr)
        return 0;
    if (!rival)
    {
        if (candidate->GetPlayerEventCount() == 5)
            return candidate->GetDaysSincePlayerEvent_bugged();
    }
    else if (candidate->GetRivalEventCount() == 4)
        return candidate->GetDaysSinceRivalEvent();
    return 0;
}

extern "C" u32 GetScriptRomanceEventProgress(ScriptEngine * engine, u16 event_id,
    u32 character_id, u32 required_count, bool rival)
{
    if (engine->save->event_state.IsActiveRomanceEvent(event_id))
        return 1;
    Bachelor * candidate = engine->save->npcs.GetBachelor(character_id);
    if (candidate == nullptr)
        return 0;
    u32 count = !rival ? candidate->GetPlayerEventCount() : candidate->GetRivalEventCount();
    if (count >= required_count)
        return 2;
    return 0;
}

static inline void AdvanceWeddingYear(EncodedGameYear & year)
{
    u32 next = year.digits.remainder + 1;
    if (next > 6) {
        next = 0;
        u32 quotient = year.encoded >> 3;
        if (quotient <= 28)
            year.digits.quotient = quotient + 1;
    }
    year.digits.remainder = next;
}

static inline bool ConflictsWithWeddingDate(GameDate const & date,
    GameDate const & candidate_birthday, GameDate const & player_birthday)
{
    return date == candidate_birthday || date == player_birthday || IsWeddingDateUnavailable(date);
}

extern "C" void UpdateScriptRomanceEvent(ScriptEngine * engine, u16 event_id,
    i32 character_id, i32 mode, u32 required_count, bool rival)
{
    GameStateSaveImage * save = engine->save;
    GameEventState * events = &save->event_state;
    Bachelor * candidate = save->npcs.GetBachelor(character_id);
    if (candidate == nullptr)
        return;
    switch (mode) {
    case 0:
        if (events->IsActiveRomanceEvent(event_id))
            events->ClearActiveRomanceEvent(event_id);
        break;
    case 1: {
        u32 count = !rival ? candidate->GetPlayerEventCount() : candidate->GetRivalEventCount();
        if (count < required_count)
            events->SetActiveRomanceEvent(event_id);
        break;
    }
    case 2:
        while ((!rival ? candidate->GetPlayerEventCount() : candidate->GetRivalEventCount()) < required_count) {
            if (!rival)
                candidate->PlayerEventUpdate();
            else
                candidate->RivalEventUpdate();
        }
        if (events->IsActiveRomanceEvent(event_id))
            events->ClearActiveRomanceEvent(event_id);
        if (!rival && candidate->GetPlayerEventCount() == 5) {
            GameCalendar const & calendar = engine->save->clock.calendar;
            GameDate date = calendar.date + 7;
            EncodedGameYear year = calendar.year;
            if (date.GetSeason() == SEASON_SPRING && date.GetDay() + 1 <= 7)
                AdvanceWeddingYear(year);
            GameDate player_birthday = engine->save->farmer.GetBirthday();
            GameDate candidate_birthday = engine->save->npcs.GetCharacterBirthday(character_id, player_birthday);
            GameDate const first_day(SEASON_SPRING, 0);
            while (ConflictsWithWeddingDate(date, candidate_birthday, player_birthday)) {
                if (++date == first_day)
                    AdvanceWeddingYear(year);
            }
            engine->save->npcs.SetWeddingDate(WeddingDate(year, date));
        }
        break;
    }
}

int ScriptEngine::VarGet(u32 variable_id)
{
    ScriptEngine * const engine = this;
    switch (variable_id) {
    case VAR_YEAR: {
        GameCalendar const & calendar = engine->save->clock.calendar;
        return Min<u32 const &>(200, calendar.GetYear());
    }
    case VAR_SEASON:
        return engine->save->clock.calendar.date.GetSeason();
    case VAR_DAY:
        return engine->save->clock.calendar.date.GetDay() + 1;
    case VAR_HOUR:
        return static_cast<u8>(engine->save->clock.calendar.time.clock_hour);
    case VAR_MINUTE:
        return engine->save->clock.calendar.time.clock_minute;
    case VAR_DAY_OF_WEEK:
        return engine->save->clock.calendar.GetWeekday().value;
    case VAR_WEATHER_TODAY:
        return engine->save->clock.weather_today;
    case VAR_WEATHER_TOMORROW:
        return engine->save->clock.weather_tomorrow;
    case VAR_PLAYER_BIRTHDAY_SEASON:
        return engine->save->farmer.GetBirthday().GetSeason();
    case VAR_PLAYER_BIRTHDAY_DAY:
        return engine->save->farmer.GetBirthday().GetDay() + 1;
    case VAR_PLAYER_STAMINA:
        return GetFarmerStamina(engine->save->farmer);
    case VAR_PLAYER_MAX_STAMINA:
        return GetFarmerMaxStamina(engine->save->farmer);
    case VAR_PLAYER_FATIGUE:
        return GetFarmerFatigue(engine->save->farmer);
    case VAR_HAS_MYSTIC_BERRY:
        return HasFarmerMysticBerry(engine->save->farmer);
    case VAR_STORED_LUMBER:
        return engine->save->farm.GetStoredLumberCount();
    case VAR_BARN_STORED_FODDER:
        return engine->save->farm.barn.GetStoredBushelCount();
    case VAR_COOP_STORED_CHICKEN_FEED:
        return engine->save->farm.coop.GetStoredBushelCount();
    case VAR_BEEHIVE_HONEY_AVAILABLE:
        return engine->save->farm.HasBeehiveHoney();
    case VAR_FARMHOUSE_UPGRADE_LEVEL:
        return engine->save->farm.farm_house.GetUpgradeLevel();
    case VAR_COOP_UPGRADE_LEVEL:
        return engine->save->farm.coop.GetUpgradeLevel();
    case VAR_BARN_UPGRADE_LEVEL:
        return engine->save->farm.barn.GetUpgradeLevel();
    case VAR_HAS_MOUNTAIN_COTTAGE:
        return engine->save->HasMountainCottage();
    case VAR_HAS_TOWN_COTTAGE:
        return engine->save->HasTownCottage();
    case VAR_HAS_SEASIDE_COTTAGE:
        return engine->save->HasSeasideCottage();
    case VAR_HAS_BATHROOM:
        return engine->save->farm.farm_house.HasBathroom();
    case VAR_HAS_REFRIGERATOR:
        return engine->save->farm.farm_house.GetFridge() != nullptr;
    case VAR_HAS_SHELF:
        return engine->save->farm.farm_house.GetShelf() != nullptr;
    case VAR_HAS_CARPET:
        return engine->save->farm.farm_house.HasCarpet();
    case VAR_HAS_LARGE_BED:
        return engine->save->farm.farm_house.HasLargeBed();
    case VAR_HAS_MIRROR:
        return engine->save->farm.farm_house.HasMirror();
    case VAR_HAS_CLOCK:
        return engine->save->farm.farm_house.HasClock();
    case VAR_HAS_VASE:
        return engine->save->farm.farm_house.HasVase();
    case VAR_HAS_RECORD_PLAYER:
        return engine->save->farm.farm_house.GetRecordPlayer() != nullptr;
    case VAR_HAS_KITCHEN:
        return engine->save->farm.farm_house.HasKitchen();
    case VAR_HAS_KITCHEN_KNIFE:
        return engine->save->farm.farm_house.HasKitchenKnife();
    case VAR_HAS_KITCHEN_FRYING_PAN:
        return engine->save->farm.farm_house.HasKitchenFryingPan();
    case VAR_HAS_KITCHEN_POT:
        return engine->save->farm.farm_house.HasKitchenPot();
    case VAR_HAS_KITCHEN_MIXER:
        return engine->save->farm.farm_house.HasKitchenMixer();
    case VAR_HAS_KITCHEN_WHISK:
        return engine->save->farm.farm_house.HasKitchenWhisk();
    case VAR_HAS_KITCHEN_ROLLING_PIN:
        return engine->save->farm.farm_house.HasKitchenRollingPin();
    case VAR_HAS_KITCHEN_OVEN:
        return engine->save->farm.farm_house.HasKitchenOven();
    case VAR_HAS_KITCHEN_SEASONING_SET:
        return engine->save->farm.farm_house.HasKitchenSeasoningSet();
    case VAR_HAS_STOCKING:
        return engine->save->farm.farm_house.HasStocking();
    case VAR_RUCKSACK_UPGRADE_LEVEL:
        return engine->save->farmer.rucksack.GetUpgradeLevel();
    case VAR_DOG_GROWTH_STAGE:
        return engine->save->dog.GetGrowthStage();
    case VAR_DOG_AFFECTION:
        return engine->save->dog.GetAffection();
    case VAR_PLAYER_STEP_COUNT:
        return engine->save->farmer.GetStepCount();
    case VAR_STOCKING_ARTICLE_ID:
        return engine->save->farm.farm_house.GetStockingArticleId();
    case VAR_ZACK_EMPTY_SHIPPING_BIN_ADVICE_CYCLE:
        return engine->save->npcs.GetUnk03_2();
    case VAR_CHILD_AGE_DAYS: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return 0;
        return child->GetAgeDays();
    }
    case VAR_CHILD_CAN_WALK: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return 0;
        return child->CanWalk();
    }
    case VAR_CHILD_BIRTHDAY_SEASON: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return 0;
        return child->GetBirthday().GetSeason();
    }
    case VAR_CHILD_BIRTHDAY_DAY: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return 0;
        return child->GetBirthday().GetDay() + 1;
    }
    case VAR_BUGGED_RICK_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_RICK, false);
    case VAR_BUGGED_KAI_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_KAI, false);
    case VAR_BUGGED_GRAY_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_GRAY, false);
    case VAR_BUGGED_DOCTOR_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_DOCTOR, false);
    case VAR_BUGGED_CLIFF_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_CLIFF, false);
    case VAR_BUGGED_KAPPA_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_KAPPA, false);
    case VAR_BUGGED_WON_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_WON, false);
    case VAR_BUGGED_GOURMET_FINAL_PLAYER_EVENT_TIMER_READS_RIVAL_TIMER:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_GOURMET, false);
    case VAR_DAYS_SINCE_RICK_FINAL_RIVAL_EVENT:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_RICK, true);
    case VAR_DAYS_SINCE_KAI_FINAL_RIVAL_EVENT:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_KAI, true);
    case VAR_DAYS_SINCE_GRAY_FINAL_RIVAL_EVENT:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_GRAY, true);
    case VAR_DAYS_SINCE_DOCTOR_FINAL_RIVAL_EVENT:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_DOCTOR, true);
    case VAR_DAYS_SINCE_CLIFF_FINAL_RIVAL_EVENT:
        return GetScriptDaysSinceFinalRomanceEvent(engine, ENTITY_CLIFF, true);
    case VAR_DAYS_SINCE_PREGNANCY_EVENT: {
        GameEventState const & event = engine->save->event_state;
        if (event.kai_pregnancy_event_state == 2
            || event.cliff_pregnancy_event_state == 2
            || event.doctor_pregnancy_event_state == 2
            || event.rick_pregnancy_event_state == 2
            || event.gray_pregnancy_event_state == 2
            || event.kappa_pregnancy_event_state == 2
            || event.won_pregnancy_event_state == 2
            || event.gourmet_pregnancy_event_state == 2)
            return engine->save->npcs.days_since_pregnancy_event;
        return 0;
    }
    case VAR_WEDDING_SEASON:
        return engine->save->npcs.GetWeddingDate().date.GetSeason();
    case VAR_WEDDING_DAY:
        return engine->save->npcs.GetWeddingDate().date.GetDay() + 1;
    case VAR_UNKNOWN_SLOT_053:
        return engine->save->npcs.spouse_continues_family_work;
    case VAR_HAS_HORSE:
        return engine->save->farm.GetHorse() != nullptr;
    case VAR_HORSE_GROWTH_STAGE: {
        Horse * horse = engine->save->farm.GetHorse();
        if (horse == nullptr)
            return 0;
        return horse->GetGrowthStage();
    }
    case VAR_HORSE_AFFECTION: {
        if (Horse const * horse = engine->save->farm.GetHorse())
            return horse->GetAffection();
        return 0;
    }
    case VAR_COOKING_FESTIVAL_PLAYER_DISH_FOOD_ID:
        return gCurrentGameSceneScriptController->cooking_festival_player_dish_id;
    case VAR_COOKED_EVERY_RECIPE_ACHIEVEMENT_RECORDED:
        return engine->save->cooking_recipes.IsCookingAchievementRecorded();
    case VAR_SAVED_ONE_BILLION_G_ACHIEVEMENT_RECORDED: {
        MoneyAccount const & account = engine->save->money_account;
        return account.balance_reached_limit;
    }
    case VAR_RICK_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_BLACK_HEART_EVENT_STATE, ENTITY_RICK, 1, false);
    case VAR_RICK_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_PURPLE_HEART_EVENT_STATE, ENTITY_RICK, 2, false);
    case VAR_RICK_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_BLUE_HEART_EVENT_STATE, ENTITY_RICK, 3, false);
    case VAR_RICK_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_YELLOW_HEART_EVENT_STATE, ENTITY_RICK, 4, false);
    case VAR_RICK_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_PROPOSAL_EVENT_STATE, ENTITY_RICK, 5, false);
    case VAR_RICK_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_MARRIAGE_STATE, ENTITY_RICK, 6, false);
    case VAR_KAI_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAI_BLACK_HEART_EVENT_STATE, ENTITY_KAI, 1, false);
    case VAR_KAI_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAI_PURPLE_HEART_EVENT_STATE, ENTITY_KAI, 2, false);
    case VAR_KAI_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAI_BLUE_HEART_EVENT_STATE, ENTITY_KAI, 3, false);
    case VAR_KAI_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAI_YELLOW_HEART_EVENT_STATE, ENTITY_KAI, 4, false);
    case VAR_KAI_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAI_PROPOSAL_EVENT_STATE, ENTITY_KAI, 5, false);
    case VAR_KAI_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAI_MARRIAGE_STATE, ENTITY_KAI, 6, false);
    case VAR_CLIFF_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_CLIFF_BLACK_HEART_EVENT_STATE, ENTITY_CLIFF, 1, false);
    case VAR_CLIFF_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_CLIFF_PURPLE_HEART_EVENT_STATE, ENTITY_CLIFF, 2, false);
    case VAR_CLIFF_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_CLIFF_BLUE_HEART_EVENT_STATE, ENTITY_CLIFF, 3, false);
    case VAR_CLIFF_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_CLIFF_YELLOW_HEART_EVENT_STATE, ENTITY_CLIFF, 4, false);
    case VAR_CLIFF_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_CLIFF_PROPOSAL_EVENT_STATE, ENTITY_CLIFF, 5, false);
    case VAR_CLIFF_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_CLIFF_MARRIAGE_STATE, ENTITY_CLIFF, 6, false);
    case VAR_GRAY_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_GRAY_BLACK_HEART_EVENT_STATE, ENTITY_GRAY, 1, false);
    case VAR_GRAY_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_GRAY_PURPLE_HEART_EVENT_STATE, ENTITY_GRAY, 2, false);
    case VAR_GRAY_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_GRAY_BLUE_HEART_EVENT_STATE, ENTITY_GRAY, 3, false);
    case VAR_GRAY_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_GRAY_YELLOW_HEART_EVENT_STATE, ENTITY_GRAY, 4, false);
    case VAR_GRAY_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_GRAY_PROPOSAL_EVENT_STATE, ENTITY_GRAY, 5, false);
    case VAR_GRAY_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_GRAY_MARRIAGE_STATE, ENTITY_GRAY, 6, false);
    case VAR_DOCTOR_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_DOCTOR_BLACK_HEART_EVENT_STATE, ENTITY_DOCTOR, 1, false);
    case VAR_DOCTOR_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_DOCTOR_PURPLE_HEART_EVENT_STATE, ENTITY_DOCTOR, 2, false);
    case VAR_DOCTOR_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_DOCTOR_BLUE_HEART_EVENT_STATE, ENTITY_DOCTOR, 3, false);
    case VAR_DOCTOR_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_DOCTOR_YELLOW_HEART_EVENT_STATE, ENTITY_DOCTOR, 4, false);
    case VAR_DOCTOR_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_DOCTOR_PROPOSAL_EVENT_STATE, ENTITY_DOCTOR, 5, false);
    case VAR_DOCTOR_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_DOCTOR_MARRIAGE_STATE, ENTITY_DOCTOR, 6, false);
    case VAR_KAPPA_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAPPA_PROPOSAL_EVENT_STATE, ENTITY_KAPPA, 5, false);
    case VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE, ENTITY_KAPPA, 6, false);
    case VAR_WON_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_WON_PROPOSAL_EVENT_STATE, ENTITY_WON, 5, false);
    case VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE, ENTITY_WON, 6, false);
    case VAR_GOURMET_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_GOURMET_PROPOSAL_EVENT_STATE, ENTITY_GOURMET, 5, false);
    case VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE, ENTITY_GOURMET, 6, false);
    case VAR_RICK_KAREN_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_RIVAL_EVENT_1_STATE, ENTITY_RICK, 1, true);
    case VAR_RICK_KAREN_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_RIVAL_EVENT_2_STATE, ENTITY_RICK, 2, true);
    case VAR_RICK_KAREN_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_RIVAL_EVENT_3_STATE, ENTITY_RICK, 3, true);
    case VAR_RICK_KAREN_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_RIVAL_EVENT_4_STATE, ENTITY_RICK, 4, true);
    case VAR_RICK_KAREN_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_WEDDING_EVENT_STATE, ENTITY_RICK, 5, true);
    case VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE, ENTITY_RICK, 5, true);
    case VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, ENTITY_RICK, 5, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_RIVAL_EVENT_1_STATE, ENTITY_KAI, 1, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_RIVAL_EVENT_2_STATE, ENTITY_KAI, 2, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_RIVAL_EVENT_3_STATE, ENTITY_KAI, 3, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_RIVAL_EVENT_4_STATE, ENTITY_KAI, 4, true);
    case VAR_POPURI_KAI_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_WEDDING_EVENT_STATE, ENTITY_KAI, 5, true);
    case VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, ENTITY_KAI, 5, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE, ENTITY_CLIFF, 1, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE, ENTITY_CLIFF, 2, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE, ENTITY_CLIFF, 3, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE, ENTITY_CLIFF, 4, true);
    case VAR_ANN_CLIFF_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_WEDDING_EVENT_STATE, ENTITY_CLIFF, 5, true);
    case VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, ENTITY_CLIFF, 5, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_RIVAL_EVENT_1_STATE, ENTITY_GRAY, 1, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_RIVAL_EVENT_2_STATE, ENTITY_GRAY, 2, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_RIVAL_EVENT_3_STATE, ENTITY_GRAY, 3, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_RIVAL_EVENT_4_STATE, ENTITY_GRAY, 4, true);
    case VAR_MARY_GRAY_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_WEDDING_EVENT_STATE, ENTITY_GRAY, 5, true);
    case VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, ENTITY_GRAY, 5, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE, ENTITY_DOCTOR, 1, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE, ENTITY_DOCTOR, 2, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE, ENTITY_DOCTOR, 3, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE, ENTITY_DOCTOR, 4, true);
    case VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE, ENTITY_DOCTOR, 5, true);
    case VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventProgress(engine, VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, ENTITY_DOCTOR, 5, true);
    case VAR_RICK_NICKNAME_EVENT_STATE:
        return engine->save->event_state.rick_nickname_event_state;
    case VAR_KAI_NICKNAME_EVENT_STATE:
        return engine->save->event_state.kai_nickname_event_state;
    case VAR_CLIFF_NICKNAME_EVENT_STATE:
        return engine->save->event_state.cliff_nickname_event_state;
    case VAR_GRAY_NICKNAME_EVENT_STATE:
        return engine->save->event_state.gray_nickname_event_state;
    case VAR_DOCTOR_NICKNAME_EVENT_STATE:
        return engine->save->event_state.doctor_nickname_event_state;
    case VAR_RICK_BLACK_HEART_EVENT_CHOICE:
        return engine->save->event_state.rick_black_heart_event_choice;
    case VAR_RICK_PURPLE_HEART_EVENT_CHOICE:
        return engine->save->event_state.rick_purple_heart_event_choice;
    case VAR_RICK_BLUE_HEART_EVENT_CHOICE:
        return engine->save->event_state.rick_blue_heart_event_choice;
    case VAR_KAI_PURPLE_HEART_EVENT_CHOICE:
        return engine->save->event_state.kai_purple_heart_event_choice;
    case VAR_STU_AND_MAY_SCHEDULES_DISABLED:
        return engine->save->event_state.stu_and_may_schedules_disabled;
    case VAR_KAI_YELLOW_HEART_EVENT_CHOICE:
        return engine->save->event_state.kai_yellow_heart_event_choice;
    case VAR_UNKNOWN_SLOT_094:
        return engine->save->event_state.unknown_slot_094;
    case VAR_UNKNOWN_SLOT_096:
        return engine->save->event_state.unknown_slot_096;
    case VAR_CLIFF_YELLOW_HEART_EVENT_CHOICE:
        return engine->save->event_state.cliff_yellow_heart_event_choice;
    case VAR_GRAY_PURPLE_HEART_EVENT_CHOICE:
        return engine->save->event_state.gray_purple_heart_event_choice;
    case VAR_GRAY_YELLOW_HEART_EVENT_CHOICE:
        return engine->save->event_state.gray_yellow_heart_event_choice;
    case VAR_DOCTOR_BLACK_HEART_EVENT_CHOICE:
        return engine->save->event_state.doctor_black_heart_event_choice;
    case VAR_UNKNOWN_SLOT_115:
        return engine->save->event_state.unknown_slot_115;
    case VAR_DOCTOR_YELLOW_HEART_EVENT_CHOICE:
        return engine->save->event_state.doctor_yellow_heart_event_choice;
    case VAR_RICK_KAREN_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.rick_karen_wedding_attendance_deferred;
    case VAR_POPURI_KAI_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.popuri_kai_wedding_attendance_deferred;
    case VAR_ANN_CLIFF_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.ann_cliff_wedding_attendance_deferred;
    case VAR_MARY_GRAY_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.mary_gray_wedding_attendance_deferred;
    case VAR_ELLI_DOCTOR_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.elli_doctor_wedding_attendance_deferred;
    case VAR_RICK_KAREN_WEDDING_MISSED:
        return engine->save->event_state.rick_karen_wedding_missed;
    case VAR_POPURI_KAI_WEDDING_MISSED:
        return engine->save->event_state.popuri_kai_wedding_missed;
    case VAR_ANN_CLIFF_WEDDING_MISSED:
        return engine->save->event_state.ann_cliff_wedding_missed;
    case VAR_MARY_GRAY_WEDDING_MISSED:
        return engine->save->event_state.mary_gray_wedding_missed;
    case VAR_ELLI_DOCTOR_WEDDING_MISSED:
        return engine->save->event_state.elli_doctor_wedding_missed;
    case VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_refrigerator_delivery_state;
    case VAR_TV_SHOPPING_SHELF_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_shelf_delivery_state;
    case VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_kitchen_delivery_state;
    case VAR_TV_SHOPPING_CARPET_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_carpet_delivery_state;
    case VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_large_bed_delivery_state;
    case VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_knife_delivery_state;
    case VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_frying_pan_delivery_state;
    case VAR_TV_SHOPPING_POT_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_pot_delivery_state;
    case VAR_TV_SHOPPING_MIXER_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_mixer_delivery_state;
    case VAR_TV_SHOPPING_WHISK_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_whisk_delivery_state;
    case VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_rolling_pin_delivery_state;
    case VAR_TV_SHOPPING_OVEN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_oven_delivery_state;
    case VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_seasoning_set_delivery_state;
    case VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_power_berry_delivery_state;
    case VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_mirror_delivery_state;
    case VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_clock_delivery_state;
    case VAR_KAI_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.kai_anniversary_event_state;
    case VAR_KAI_ANNIVERSARY_MORNING_REMINDER_STATE:
        return engine->save->event_state.kai_anniversary_morning_reminder_state;
    case VAR_CLIFF_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.cliff_anniversary_event_state;
    case VAR_CLIFF_ANNIVERSARY_MORNING_REMINDER_STATE:
        return engine->save->event_state.cliff_anniversary_morning_reminder_state;
    case VAR_DOCTOR_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.doctor_anniversary_event_state;
    case VAR_DOCTOR_ANNIVERSARY_MORNING_REMINDER_STATE:
        return engine->save->event_state.doctor_anniversary_morning_reminder_state;
    case VAR_RICK_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.rick_anniversary_event_state;
    case VAR_RICK_ANNIVERSARY_MORNING_REMINDER_STATE:
        return engine->save->event_state.rick_anniversary_morning_reminder_state;
    case VAR_GRAY_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.gray_anniversary_event_state;
    case VAR_GRAY_ANNIVERSARY_MORNING_REMINDER_STATE:
        return engine->save->event_state.gray_anniversary_morning_reminder_state;
    case VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.kai_child_birthday_event_state;
    case VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.cliff_child_birthday_event_state;
    case VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.doctor_child_birthday_event_state;
    case VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.rick_child_birthday_event_state;
    case VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.gray_child_birthday_event_state;
    case VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.kai_family_event_child_stage_1_state;
    case VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.cliff_family_event_child_stage_1_state;
    case VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.doctor_family_event_child_stage_1_state;
    case VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.rick_family_event_child_stage_1_state;
    case VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.gray_family_event_child_stage_1_state;
    case VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.kai_family_event_child_stage_2_state;
    case VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.cliff_family_event_child_stage_2_state;
    case VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.doctor_family_event_child_stage_2_state;
    case VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.rick_family_event_child_stage_2_state;
    case VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.gray_family_event_child_stage_2_state;
    case VAR_KAI_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.kai_pregnancy_event_state;
    case VAR_CLIFF_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.cliff_pregnancy_event_state;
    case VAR_DOCTOR_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.doctor_pregnancy_event_state;
    case VAR_RICK_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.rick_pregnancy_event_state;
    case VAR_GRAY_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.gray_pregnancy_event_state;
    case VAR_KAI_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.kai_childbirth_event_state;
    case VAR_CLIFF_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.cliff_childbirth_event_state;
    case VAR_DOCTOR_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.doctor_childbirth_event_state;
    case VAR_RICK_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.rick_childbirth_event_state;
    case VAR_GRAY_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.gray_childbirth_event_state;
    case VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.kai_child_first_steps_event_state;
    case VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.cliff_child_first_steps_event_state;
    case VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.doctor_child_first_steps_event_state;
    case VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.rick_child_first_steps_event_state;
    case VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.gray_child_first_steps_event_state;
    case VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.kai_spouse_collapse_event_state;
    case VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.cliff_spouse_collapse_event_state;
    case VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.doctor_spouse_collapse_event_state;
    case VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.rick_spouse_collapse_event_state;
    case VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.gray_spouse_collapse_event_state;
    case VAR_KAI_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.kai_child_injury_event_state;
    case VAR_CLIFF_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.cliff_child_injury_event_state;
    case VAR_DOCTOR_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.doctor_child_injury_event_state;
    case VAR_RICK_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.rick_child_injury_event_state;
    case VAR_GRAY_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.gray_child_injury_event_state;
    case VAR_BARLEY_FOAL_OFFER_EVENT_STATE:
        return engine->save->event_state.barley_foal_offer_event_state;
    case VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE:
        return engine->save->event_state.barley_horse_year_evaluation_event_state;
    case VAR_DAYS_SINCE_FAILED_HORSE_YEAR_EVALUATION:
        return engine->save->event_state.days_since_failed_horse_year_evaluation;
    case VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE:
        return engine->save->event_state.barley_replacement_foal_event_state;
    case VAR_UNKNOWN_001:
        return engine->save->event_state.unknown_001;
    case VAR_UNKNOWN_002:
        return engine->save->event_state.unknown_002;
    case VAR_FESTIVAL_DAY_ANNOUNCEMENT_EVENT_STATE:
        return engine->save->event_state.festival_day_announcement_event_state;
    case VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE:
        return engine->save->event_state.player_collapse_recovery_event_state;
    case VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE:
        return engine->save->event_state.rick_and_popuri_rush_to_sick_lillia_event_state;
    case VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_STATE:
        return engine->save->event_state.rick_and_popuri_sick_lillia_followup_state;
    case VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE:
        return engine->save->event_state.lillia_reads_rods_letter_event_state;
    case VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE:
        return engine->save->event_state.rick_confronts_kai_about_popuri_event_state;
    case VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE:
        return engine->save->event_state.karen_comforts_lonely_rick_event_state;
    case VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE:
        return engine->save->event_state.popuri_asks_kai_for_necklace_event_state;
    case VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE:
        return engine->save->event_state.popuri_plans_lillia_birthday_gift_event_state;
    case VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE:
        return engine->save->event_state.barley_and_doug_discuss_joannas_phone_call_event_state;
    case VAR_UNKNOWN_003:
        return engine->save->event_state.unknown_003;
    case VAR_UNKNOWN_004:
        return engine->save->event_state.unknown_004;
    case VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE:
        return engine->save->event_state.may_phone_call_with_joanna_event_state;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE:
        return engine->save->event_state.saibara_visits_ellen_event_1_state;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE:
        return engine->save->event_state.saibara_visits_ellen_event_2_state;
    case VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE:
        return engine->save->event_state.gray_and_kai_friendship_event_state;
    case VAR_UNKNOWN_005:
        return engine->save->event_state.unknown_005;
    case VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE:
        return engine->save->event_state.duke_grape_harvest_invitation_event_state;
    case VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB:
        return engine->save->event_state.told_cliff_about_grape_harvest_job;
    case VAR_TOLD_GRAY_ABOUT_GRAPE_HARVEST_JOB:
        return engine->save->event_state.told_gray_about_grape_harvest_job;
    case VAR_TOLD_BASIL_ABOUT_GRAPE_HARVEST_JOB:
        return engine->save->event_state.told_basil_about_grape_harvest_job;
    case VAR_TOLD_JEFF_ABOUT_GRAPE_HARVEST_JOB:
        return engine->save->event_state.told_jeff_about_grape_harvest_job;
    case VAR_TOLD_CARTER_ABOUT_GRAPE_HARVEST_JOB:
        return engine->save->event_state.told_carter_about_grape_harvest_job;
    case VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE:
        return engine->save->event_state.cliff_permanent_winery_job_event_state;
    case VAR_CLIFF_WINERY_EMPLOYMENT_STATUS:
        return engine->save->event_state.cliff_winery_employment_status;
    case VAR_DUKE_AND_MANNA_MISSING_JUICE_ARGUMENT_EVENT_STATE:
        return engine->save->event_state.duke_and_manna_missing_juice_argument_event_state;
    case VAR_MANNA_FLATTERS_JEFF_EVENT_STATE:
        return engine->save->event_state.manna_flatters_jeff_event_state;
    case VAR_BASIL_LETTER_ADVICE_EVENT_STATE:
        return engine->save->event_state.basil_letter_advice_event_state;
    case VAR_BASIL_LETTER_ADVICE_CHOICE:
        return engine->save->event_state.basil_letter_advice_choice;
    case VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE:
        return engine->save->event_state.basil_publishing_award_event_state;
    case VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE:
        return engine->save->event_state.anna_cooking_lessons_invitation_event_state;
    case VAR_ANNA_COOKING_LESSONS_ACCEPTED:
        return engine->save->event_state.anna_cooking_lessons_accepted;
    case VAR_ANNA_COOKING_LESSON_EVENT_STATE:
        return engine->save->event_state.anna_cooking_lesson_event_state;
    case VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT:
        return engine->save->event_state.anna_cooking_lessons_completed_count;
    case VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE:
        return engine->save->event_state.mary_and_gray_book_and_health_event_state;
    case VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE:
        return engine->save->event_state.mary_married_life_and_writing_event_state;
    case VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_STATE:
        return engine->save->event_state.farm_introduction_and_shipping_tutorial_state;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE:
        return engine->save->event_state.thomas_random_item_request_event_state;
    case VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX:
        return engine->save->event_state.thomas_random_item_requested_item_index;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_CHOICE:
        return engine->save->event_state.thomas_random_item_request_choice;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE:
        return engine->save->event_state.thomas_random_item_request_delivery_state;
    case VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE:
        return engine->save->event_state.harris_aja_letter_advice_event_state;
    case VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE:
        return engine->save->event_state.harris_aja_letter_advice_choice;
    case VAR_DAYS_SINCE_HARRIS_AJA_LETTER_ADVICE:
        return engine->save->event_state.days_since_harris_aja_letter_advice;
    case VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_STATE:
        return engine->save->event_state.harris_aja_letter_rejection_followup_state;
    case VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE:
        return engine->save->event_state.ellen_white_flower_legend_event_state;
    case VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE:
        return engine->save->event_state.ellen_white_flower_discovery_event_state;
    case VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE:
        return engine->save->event_state.ellen_grandfathers_hidden_letter_event_state;
    case VAR_ELLEN_KNITS_STOCKING_EVENT_STATE:
        return engine->save->event_state.ellen_knits_stocking_event_state;
    case VAR_ELLEN_STOCKING_YARN_SPECIAL_RESPONSE_BLOCKED:
        return engine->save->event_state.ellen_stocking_yarn_special_response_blocked;
    case VAR_UNKNOWN_006:
        return engine->save->event_state.unknown_006;
    case VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE:
        return engine->save->event_state.elli_and_stu_play_together_event_state;
    case VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE:
        return engine->save->event_state.won_offers_to_buy_jeffs_painting_event_state;
    case VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE:
        return engine->save->event_state.jeff_and_sasha_store_credit_lesson_event_state;
    case VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE:
        return engine->save->event_state.manna_ajas_departure_advice_from_friends_event_state;
    case VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE:
        return engine->save->event_state.lillia_and_sasha_reminisce_about_jeffs_marriage_event_state;
    case VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE:
        return engine->save->event_state.karen_and_duke_drinking_contest_event_state;
    case VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE:
        return engine->save->event_state.won_and_karen_first_meeting_at_zacks_house_event_state;
    case VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE:
        return engine->save->event_state.doctor_reflects_on_parents_and_medical_calling_event_state;
    case VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE:
        return engine->save->event_state.jeff_blood_type_correction_event_state;
    case VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE:
        return engine->save->event_state.elli_studies_medicine_for_ellens_legs_event_state;
    case VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE:
        return engine->save->event_state.elli_treats_stus_cold_event_state;
    case VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE:
        return engine->save->event_state.carter_confessional_dream_predicts_good_fortune_event_state;
    case VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE:
        return engine->save->event_state.carter_church_back_door_mushroom_secret_event_state;
    case VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE:
        return engine->save->event_state.player_sneaks_past_sleeping_carter_event_state;
    case VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE:
        return engine->save->event_state.cliff_collapses_in_snow_event_state;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE:
        return engine->save->event_state.cliff_collapse_followup_event_state;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_DELAY_DAY_COUNTER:
        return engine->save->event_state.cliff_collapse_followup_delay_day_counter;
    case VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE:
        return engine->save->event_state.cliff_leaves_mineral_town_event_state;
    case VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.ann_mothers_death_anniversary_event_state;
    case VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE:
        return engine->save->event_state.doug_and_duke_argument_event_state;
    case VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE:
        return engine->save->event_state.doug_and_duke_argument_choice;
    case VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE:
        return engine->save->event_state.ann_gives_doug_birthday_present_event_state;
    case VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE:
        return engine->save->event_state.ann_and_cliff_sibling_comparison_argument_event_state;
    case VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE:
        return engine->save->event_state.popuri_brings_customers_to_kais_beach_cafe_event_state;
    case VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE:
        return engine->save->event_state.kai_returns_for_summer_event_state;
    case VAR_KAI_RETURN_GREETING_EVENT_STATE:
        return engine->save->event_state.kai_return_greeting_event_state;
    case VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE:
        return engine->save->event_state.kai_leaves_after_summer_event_state;
    case VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE:
        return engine->save->event_state.gotz_loses_motivation_event_state;
    case VAR_GOTZ_WORK_SUSPENDED:
        return engine->save->event_state.gotz_work_suspended;
    case VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE:
        return engine->save->event_state.gotz_regains_motivation_event_state;
    case VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE:
        return engine->save->event_state.gotz_and_harris_patrol_discussion_event_state;
    case VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE:
        return engine->save->event_state.zack_visits_sick_lillia_event_state;
    case VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE:
        return engine->save->event_state.zack_gives_fishing_rod_event_state;
    case VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE:
        return engine->save->event_state.zack_congratulates_catching_every_fish_event_state;
    case VAR_WON_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.won_introduction_event_state;
    case VAR_WON_APPLE_CHALLENGE_EVENT_STATE:
        return engine->save->event_state.won_apple_challenge_event_state;
    case VAR_WON_VASE_PURCHASE_EVENT_STATE:
        return engine->save->event_state.won_vase_purchase_event_state;
    case VAR_UNKNOWN_007:
        return engine->save->event_state.unknown_007;
    case VAR_VAN_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.van_introduction_event_state;
    case VAR_UNKNOWN_008:
        return engine->save->event_state.unknown_008;
    case VAR_UNKNOWN_009:
        return engine->save->event_state.unknown_009;
    case VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.lou_or_ruby_introduction_event_state;
    case VAR_UNKNOWN_010:
        return engine->save->event_state.unknown_010;
    case VAR_UNKNOWN_011:
        return engine->save->event_state.unknown_011;
    case VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE:
        return engine->save->event_state.harvest_sprite_tea_party_event_state;
    case VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_first_offering_event_state;
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_MATCHMAKING_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_ten_offerings_matchmaking_event_state;
    case VAR_HARVEST_GODDESS_CHOSEN_AS_FAVORITE_VALUE:
        return engine->save->event_state.harvest_goddess_chosen_as_favorite_value;
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_POWER_BERRY_STATE:
        return engine->save->event_state.harvest_goddess_ten_offerings_power_berry_state;
    case VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_STATE:
        return engine->save->event_state.harvest_goddess_jewel_exchange_state;
    case VAR_UNKNOWN_012:
        return engine->save->event_state.unknown_012;
    case VAR_KAPPA_FIRST_CUCUMBER_OFFERING_STATE:
        return engine->save->event_state.kappa_first_cucumber_offering_state;
    case VAR_COLLECT_POWER_BERRY_EVENT_STATE:
        return engine->save->event_state.collect_power_berry_event_state;
    case VAR_KAPPA_MYSTIC_BERRY_REWARD_STATE:
        return engine->save->event_state.kappa_mystic_berry_reward_state;
    case VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE:
        return engine->save->event_state.kappa_daily_appearance_event_state;
    case VAR_KAPPA_JEWEL_EXCHANGE_STATE:
        return engine->save->event_state.kappa_jewel_exchange_state;
    case VAR_UNKNOWN_013:
        return engine->save->event_state.unknown_013;
    case VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE:
        return engine->save->event_state.village_girls_cooking_request_event_state;
    case VAR_UNKNOWN_014:
        return engine->save->event_state.unknown_014;
    case VAR_UNKNOWN_015:
        return engine->save->event_state.unknown_015;
    case VAR_GOLDEN_LUMBER_ANGER_DIALOGUE_VARIANT_STATE:
        return engine->save->event_state.golden_lumber_anger_dialogue_variant_state;
    case VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE:
        return engine->save->event_state.golden_lumber_anger_event_today_state;
    case VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE:
        return engine->save->event_state.jewels_of_truth_exchange_retry_state;
    case VAR_JEWELS_OF_TRUTH_FOUND_COUNT:
        return engine->save->event_state.jewels_of_truth_found_count;
    case VAR_JEWELS_OF_TRUTH_REWARD_STATE:
        return engine->save->event_state.jewels_of_truth_reward_state;
    case VAR_SHOOTING_STAR_WISH_EVENT_STATE:
        return engine->save->event_state.shooting_star_wish_event_state;
    case VAR_UNKNOWN_016:
        return engine->save->event_state.unknown_016;
    case VAR_UNKNOWN_017:
        return engine->save->event_state.unknown_017;
    case VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_10000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_100000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_1000000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_10000000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_100000000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_1000000000_steps_state;
    case VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_10000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_100000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_1000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_10000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_100000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_1000000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE:
        return engine->save->event_state.achievement_shipped_every_item_kind_state;
    case VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE:
        return engine->save->event_state.achievement_caught_10000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE:
        return engine->save->event_state.achievement_caught_100000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_1000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_10000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_100000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_1000000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE:
        return engine->save->event_state.achievement_caught_every_fish_species_state;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE:
        return engine->save->event_state.achievement_reached_spring_mine_b100_state;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE:
        return engine->save->event_state.achievement_reached_spring_mine_b200_state;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE:
        return engine->save->event_state.achievement_reached_spring_mine_bottom_state;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE:
        return engine->save->event_state.achievement_collected_every_spring_mine_item_state;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE:
        return engine->save->event_state.achievement_collected_every_lake_mine_item_state;
    case VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.kappa_anniversary_and_birthday_event_state;
    case VAR_KAPPA_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.kappa_fiftieth_anniversary_gift_event_state;
    case VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.kappa_family_event_child_stage_1_state;
    case VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.kappa_family_event_child_stage_2_state;
    case VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE:
        return engine->save->event_state.kappa_family_event_child_stage_3_state;
    case VAR_KAPPA_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.kappa_pregnancy_event_state;
    case VAR_KAPPA_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.kappa_childbirth_event_state;
    case VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.kappa_child_first_steps_event_state;
    case VAR_KAPPA_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.kappa_child_injury_event_state;
    case VAR_WON_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.won_anniversary_and_birthday_event_state;
    case VAR_WON_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.won_fiftieth_anniversary_gift_event_state;
    case VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.won_family_event_child_stage_1_state;
    case VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.won_family_event_child_stage_2_state;
    case VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE:
        return engine->save->event_state.won_family_event_child_stage_3_state;
    case VAR_WON_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.won_pregnancy_event_state;
    case VAR_WON_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.won_childbirth_event_state;
    case VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.won_child_first_steps_event_state;
    case VAR_WON_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.won_child_injury_event_state;
    case VAR_GOURMET_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.gourmet_anniversary_and_birthday_event_state;
    case VAR_GOURMET_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.gourmet_fiftieth_anniversary_gift_event_state;
    case VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        return engine->save->event_state.gourmet_family_event_child_stage_1_state;
    case VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        return engine->save->event_state.gourmet_family_event_child_stage_2_state;
    case VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE:
        return engine->save->event_state.gourmet_family_event_child_stage_3_state;
    case VAR_GOURMET_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.gourmet_pregnancy_event_state;
    case VAR_GOURMET_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.gourmet_childbirth_event_state;
    case VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.gourmet_child_first_steps_event_state;
    case VAR_GOURMET_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.gourmet_child_injury_event_state;
    case VAR_UNKNOWN_018:
        return engine->save->event_state.unknown_018;
    case VAR_UNKNOWN_019:
        return engine->save->event_state.unknown_019;
    case VAR_UNKNOWN_020:
        return engine->save->event_state.unknown_020;
    case VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE:
        return engine->save->event_state.new_year_rice_cake_festival_event_state;
    case VAR_UNKNOWN_021:
        return engine->save->event_state.unknown_021;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_KAREN:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_karen;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_POPURI:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_popuri;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_MARY:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_mary;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_elli;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_ann;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_RICK:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_rick;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_KAI:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_kai;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_GRAY:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_gray;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_DOCTOR:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_doctor;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_CLIFF:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_cliff;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_WON:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_won;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_GOURMET:
        return engine->save->event_state.thanksgiving_gift_exchanged_with_gourmet;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_RICK:
        return engine->save->event_state.thanksgiving_gift_interaction_state_with_rick;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_KAI:
        return engine->save->event_state.thanksgiving_gift_interaction_state_with_kai;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_GRAY:
        return engine->save->event_state.thanksgiving_gift_interaction_state_with_gray;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_DOCTOR:
        return engine->save->event_state.thanksgiving_gift_interaction_state_with_doctor;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_CLIFF:
        return engine->save->event_state.thanksgiving_gift_interaction_state_with_cliff;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_WON:
        return engine->save->event_state.thanksgiving_gift_interaction_state_with_won;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_GOURMET:
        return engine->save->event_state.thanksgiving_gift_interaction_state_with_gourmet;
    case VAR_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
        return engine->save->event_state.festival_horse_race_invitation_event_state;
    case VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.festival_horse_race_player_entry_selected;
    case VAR_FESTIVAL_HORSE_RACE_FESTIVAL_SESSION_STATE:
        return engine->save->event_state.spring_festival_horse_race_festival_active;
    case VAR_SPRING_FESTIVAL_HORSE_RACE_RESULT:
        return engine->save->event_state.spring_festival_horse_race_result;
    case VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.cooking_festival_invitation_event_state;
    case VAR_COOKING_FESTIVAL_ACTIVE:
        return engine->save->event_state.cooking_festival_active;
    case VAR_COOKING_FESTIVAL_DISH_CATEGORY:
        return engine->save->event_state.cooking_festival_dish_category;
    case VAR_COOKING_FESTIVAL_COMPLETED:
        return engine->save->event_state.cooking_festival_completed;
    case VAR_COOKING_FESTIVAL_PLAYER_ENTERED:
        return engine->save->event_state.cooking_festival_player_entered;
    case VAR_COOKING_FESTIVAL_PLAYER_DISH_RATING:
        return engine->save->event_state.cooking_festival_player_dish_rating;
    case VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE:
        return engine->save->event_state.frisbee_tournament_invitation_event_state;
    case VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED:
        return engine->save->event_state.frisbee_tournament_player_dog_entry_selected;
    case VAR_FRISBEE_TOURNAMENT_SESSION_STATE:
        return engine->save->event_state.beach_day_festival_active;
    case VAR_FRISBEE_TOURNAMENT_RESULT:
        return engine->save->event_state.frisbee_tournament_result;
    case VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.chicken_festival_invitation_event_state;
    case VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.chicken_festival_player_entry_selected;
    case VAR_CHICKEN_FESTIVAL_ACTIVE:
        return engine->save->event_state.chicken_festival_active;
    case VAR_CHICKEN_FESTIVAL_RESULT:
        return engine->save->event_state.chicken_festival_result;
    case VAR_COW_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.cow_festival_invitation_event_state;
    case VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.cow_festival_player_entry_selected;
    case VAR_COW_FESTIVAL_ACTIVE:
        return engine->save->event_state.cow_festival_session_state;
    case VAR_COW_FESTIVAL_RESULT:
        return engine->save->event_state.cow_festival_player_result;
    case VAR_FIREWORKS_FESTIVAL_ACTIVE:
        return engine->save->event_state.fireworks_festival_active;
    case VAR_FIREWORKS_FESTIVAL_PARTNER:
        return engine->save->event_state.fireworks_festival_partner;
    case VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.music_festival_invitation_event_state;
    case VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED:
        return engine->save->event_state.music_festival_player_performance_accepted;
    case VAR_MUSIC_FESTIVAL_ACTIVE:
        return engine->save->event_state.music_festival_active;
    case VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.harvest_festival_invitation_event_state;
    case VAR_HARVEST_FESTIVAL_ACTIVE:
        return engine->save->event_state.harvest_festival_active;
    case VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED:
        return engine->save->event_state.harvest_festival_contributed_ingredient_accepted;
    case VAR_HARVEST_FESTIVAL_SESSION_PHASE:
        return engine->save->event_state.harvest_festival_session_phase;
    case VAR_UNKNOWN_022:
        return engine->save->event_state.unknown_022;
    case VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE:
        return engine->save->event_state.moon_viewing_festival_event_state;
    case VAR_FESTIVAL_MOON_VIEWING_PARTNER_INDEX:
        return engine->save->event_state.festival_moon_viewing_partner_index;
    case VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
        return engine->save->event_state.fall_festival_horse_race_invitation_event_state;
    case VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.fall_festival_horse_race_player_entry_selected;
    case VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE:
        return engine->save->event_state.fall_festival_horse_race_festival_active;
    case VAR_FALL_FESTIVAL_HORSE_RACE_RESULT:
        return engine->save->event_state.fall_festival_horse_race_result;
    case VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.sheep_festival_invitation_event_state;
    case VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.sheep_festival_player_entry_selected;
    case VAR_SHEEP_FESTIVAL_ACTIVE:
        return engine->save->event_state.sheep_festival_active;
    case VAR_SHEEP_FESTIVAL_RESULT:
        return engine->save->event_state.sheep_festival_result;
    case VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_STATE:
        return engine->save->event_state.pumpkin_festival_may_treat_visit_state;
    case VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_STATE:
        return engine->save->event_state.pumpkin_festival_stu_treat_visit_state;
    case VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_STATE:
        return engine->save->event_state.pumpkin_festival_popuri_treat_visit_state;
    case VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE:
        return engine->save->event_state.pumpkin_festival_farmhouse_spouse_event_state;
    case VAR_UNKNOWN_SLOT_482:
        return engine->save->event_state.unknown_slot_482;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_POPURI:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_popuri;
    case VAR_UNKNOWN_SLOT_484:
        return engine->save->event_state.unknown_slot_484;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ANN:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_ann;
    case VAR_UNKNOWN_SLOT_486:
        return engine->save->event_state.unknown_slot_486;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ELLI:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_elli;
    case VAR_UNKNOWN_SLOT_488:
        return engine->save->event_state.unknown_slot_488;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAREN:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_karen;
    case VAR_UNKNOWN_SLOT_490:
        return engine->save->event_state.unknown_slot_490;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_MARY:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_mary;
    case VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE:
        return engine->save->event_state.winter_thanksgiving_farmhouse_spouse_gift_event_state;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAI:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_kai;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_CLIFF:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_cliff;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_DOCTOR:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_doctor;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_RICK:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_rick;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GRAY:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_gray;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_WON:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_won;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GOURMET:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_gourmet;
    case VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE:
        return engine->save->event_state.starry_night_invitation_mail_delivery_event_state;
    case VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX:
        return engine->save->event_state.festival_starry_night_host_index;
    case VAR_STARRY_NIGHT_POPURI_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_popuri_invitation_handled;
    case VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_ann_invitation_handled;
    case VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_elli_invitation_handled;
    case VAR_STARRY_NIGHT_KAREN_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_karen_invitation_handled;
    case VAR_STARRY_NIGHT_MARY_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_mary_invitation_handled;
    case VAR_STARRY_NIGHT_KAI_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_kai_invitation_handled;
    case VAR_STARRY_NIGHT_CLIFF_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_cliff_invitation_handled;
    case VAR_STARRY_NIGHT_DOCTOR_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_doctor_invitation_handled;
    case VAR_STARRY_NIGHT_RICK_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_rick_invitation_handled;
    case VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_gray_invitation_handled;
    case VAR_STARRY_NIGHT_POPURI_HOUSEHOLD_EVENT_STATE:
        return engine->save->event_state.starry_night_popuri_household_event_state;
    case VAR_STARRY_NIGHT_ANN_HOUSEHOLD_EVENT_STATE:
        return engine->save->event_state.starry_night_ann_household_event_state;
    case VAR_STARRY_NIGHT_ELLI_HOUSEHOLD_EVENT_STATE:
        return engine->save->event_state.starry_night_elli_household_event_state;
    case VAR_STARRY_NIGHT_KAREN_HOUSEHOLD_EVENT_STATE:
        return engine->save->event_state.starry_night_karen_household_event_state;
    case VAR_STARRY_NIGHT_MARY_HOUSEHOLD_EVENT_STATE:
        return engine->save->event_state.starry_night_mary_household_event_state;
    case VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE:
        return engine->save->event_state.starry_night_farmhouse_spouse_event_state;
    case VAR_STARRY_NIGHT_KAI_EVENT_STATE:
        return engine->save->event_state.starry_night_kai_event_state;
    case VAR_STARRY_NIGHT_CLIFF_EVENT_STATE:
        return engine->save->event_state.starry_night_cliff_event_state;
    case VAR_STARRY_NIGHT_DOCTOR_EVENT_STATE:
        return engine->save->event_state.starry_night_doctor_event_state;
    case VAR_STARRY_NIGHT_RICK_EVENT_STATE:
        return engine->save->event_state.starry_night_rick_event_state;
    case VAR_STARRY_NIGHT_GRAY_EVENT_STATE:
        return engine->save->event_state.starry_night_gray_event_state;
    case VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE:
        return engine->save->event_state.thomas_stocking_delivery_event_state;
    case VAR_THOMAS_STOCKING_GIFT_SELECTION:
        return engine->save->event_state.thomas_stocking_gift_selection;
    case VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE:
        return engine->save->event_state.new_years_eve_noodle_festival_event_state;
    case VAR_NEW_YEAR_SUNRISE_EVENT_STATE:
        return engine->save->event_state.new_year_sunrise_event_state;
    case VAR_NEW_YEAR_SUNRISE_SCENE_WRITE_MARKER:
        return engine->save->event_state.new_year_sunrise_scene_write_marker;
    case VAR_KAREN_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.karen_introduction_event_state;
    case VAR_POPURI_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.popuri_introduction_event_state;
    case VAR_ANN_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.ann_introduction_event_state;
    case VAR_MARY_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.mary_introduction_event_state;
    case VAR_ELLI_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.elli_introduction_event_state;
    case VAR_RECIPE_LEARNED_FROM_LILLIA:
        return engine->save->event_state.recipe_learned_from_lillia;
    case VAR_RECIPE_LEARNED_FROM_BARLEY:
        return engine->save->event_state.recipe_learned_from_barley;
    case VAR_RECIPE_LEARNED_FROM_SAIBARA:
        return engine->save->event_state.recipe_learned_from_saibara;
    case VAR_RECIPE_LEARNED_FROM_MANNA:
        return engine->save->event_state.recipe_learned_from_manna;
    case VAR_RECIPE_LEARNED_FROM_BASIL:
        return engine->save->event_state.recipe_learned_from_basil;
    case VAR_RECIPE_LEARNED_FROM_HARRIS:
        return engine->save->event_state.recipe_learned_from_harris;
    case VAR_RECIPE_LEARNED_FROM_ELLEN:
        return engine->save->event_state.recipe_learned_from_ellen;
    case VAR_RECIPE_LEARNED_FROM_SASHA:
        return engine->save->event_state.recipe_learned_from_sasha;
    case VAR_RECIPE_LEARNED_FROM_DOCTOR:
        return engine->save->event_state.recipe_learned_from_doctor;
    case VAR_RECIPE_LEARNED_FROM_CARTER:
        return engine->save->event_state.recipe_learned_from_carter;
    case VAR_RECIPE_LEARNED_FROM_DOUG:
        return engine->save->event_state.recipe_learned_from_doug;
    case VAR_RECIPE_LEARNED_FROM_KAI:
        return engine->save->event_state.recipe_learned_from_kai;
    case VAR_RECIPE_LEARNED_FROM_GOTZ:
        return engine->save->event_state.recipe_learned_from_gotz;
    case VAR_RECIPE_LEARNED_FROM_ZACK:
        return engine->save->event_state.recipe_learned_from_zack;
    case VAR_RECIPE_LEARNED_FROM_CHEF:
        return engine->save->event_state.recipe_learned_from_chef;
    case VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX:
        return engine->save->event_state.tv_card_collector_chisato_episode_index;
    case VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX:
        return engine->save->event_state.tv_my_dear_princess_episode_index;
    case VAR_TV_DUELING_CHEFS_EPISODE_INDEX:
        return engine->save->event_state.tv_dueling_chefs_episode_index;
    case VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX:
        return engine->save->event_state.tv_fairy_and_me_his_story_episode_index;
    case VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX:
        return engine->save->event_state.tv_fairy_and_me_her_story_episode_index;
    case VAR_TV_AARON_CHANGES_EPISODE_INDEX:
        return engine->save->event_state.tv_aaron_changes_episode_index;
    case VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX:
        return engine->save->event_state.tv_mechabot_ultror_episode_index;
    case VAR_TV_MECHABOT_GENESIS_REMINDER_INDEX:
        return engine->save->event_state.tv_mechabot_genesis_reminder_index;
    case VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX:
        return engine->save->event_state.tv_star_lily_bandit_girl_episode_index;
    case VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX:
        return engine->save->event_state.tv_st_emerald_academy_episode_index;
    case VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX:
        return engine->save->event_state.tv_mine_research_group_episode_index;
    case VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX:
        return engine->save->event_state.tv_mineral_town_friends_profile_index;
    case VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS:
        return engine->save->event_state.tv_harvest_goddess_number_game_progress;
    case VAR_TV_FISHING_HOUR_SEGMENT_INDEX:
        return engine->save->event_state.tv_fishing_hour_segment_index;
    case VAR_GAMECUBE_LINK_VAN_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_van_dialogue_pending;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_lou_or_ruby_dialogue_pending;
    case VAR_GAMECUBE_LINK_ELLEN_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_ellen_dialogue_pending;
    case VAR_GAMECUBE_LINK_BARLEY_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_barley_dialogue_pending;
    case VAR_GAMECUBE_LINK_RICK_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_rick_dialogue_pending;
    case VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_thomas_dialogue_pending;
    case VAR_GAMECUBE_LINK_JEFF_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_jeff_dialogue_pending;
    case VAR_GAMECUBE_LINK_CARTER_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_carter_dialogue_pending;
    case VAR_GAMECUBE_LINK_GOTZ_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_gotz_dialogue_pending;
    case VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_harvest_sprites_dialogue_pending;
    case VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_thomas_cooking_record_dialogue_pending;
    case VAR_GAMECUBE_LINK_HARRIS_MURREY_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_harris_murrey_dialogue_pending;
    case VAR_GAMECUBE_LINK_CARTER_STRANGE_FOREST_CREATURE_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_carter_strange_forest_creature_dialogue_pending;
    case VAR_GAMECUBE_LINK_STU_VALLEY_LIZARD_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_stu_valley_lizard_dialogue_pending;
    case VAR_GAMECUBE_LINK_BASIL_TARTAN_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_basil_tartan_dialogue_pending;
    case VAR_GAMECUBE_LINK_SASHA_HUGH_TRACK_RECORD_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_sasha_hugh_track_record_dialogue_pending;
    case VAR_GAMECUBE_LINK_ZACK_TAKAKURA_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_zack_takakura_dialogue_pending;
    case VAR_GAMECUBE_LINK_JEFF_CODY_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_jeff_cody_dialogue_pending;
    case VAR_GAMECUBE_LINK_BARLEY_LAND_TURTLE_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_barley_land_turtle_dialogue_pending;
    case VAR_GAMECUBE_LINK_LILLIA_CHIHUAHUA_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_lillia_chihuahua_dialogue_pending;
    case VAR_GAMECUBE_LINK_DOUG_GRIFFIN_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_doug_griffin_dialogue_pending;
    case VAR_GAMECUBE_LINK_MAY_MOVING_TEDDY_BEAR_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_may_moving_teddy_bear_dialogue_pending;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_61:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_61;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_62:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_62;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_63:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_63;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_64:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_64;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_65:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_65;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_66:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_66;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_67:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_67;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_68:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_68;
    case VAR_GAMECUBE_LINK_VAN_ALBUM_UNLOCK_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_van_album_unlock_dialogue_pending;
    case VAR_GAMECUBE_LINK_UPDATE_IN_PROGRESS:
        return engine->save->event_state.gamecube_link_update_in_progress;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPES_LEARNED:
        return engine->save->event_state.gamecube_link_lou_or_ruby_recipes_learned;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_REWARD_DIALOGUES_PENDING:
        return engine->save->event_state.gamecube_link_lou_or_ruby_reward_dialogues_pending;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPE_UNLOCKS_PENDING:
        return engine->save->event_state.gamecube_link_lou_or_ruby_recipe_unlocks_pending;
    case VAR_GAMECUBE_LINK_VAN_INTRODUCTION_AVAILABLE:
        return engine->save->event_state.gamecube_link_van_introduction_available;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_INTRODUCTION_AVAILABLE:
        return engine->save->event_state.gamecube_link_lou_or_ruby_introduction_available;
    case VAR_GAMECUBE_LINK_HUNDRED_MILLION_G_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_vacation_villa_milestone_recorded;
    case VAR_GAMECUBE_LINK_VILLAGER_FRIENDSHIP_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_villagers_max_friendship_milestone_recorded;
    case VAR_GAMECUBE_LINK_ALL_CROPS_SHIPPED_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_crops_shipped_milestone_recorded;
    case VAR_GAMECUBE_LINK_FARM_ANIMAL_AFFECTION_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_farm_animals_max_affection_milestone_recorded;
    case VAR_GAMECUBE_LINK_ALL_MINERALS_SHIPPED_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_minerals_shipped_milestone_recorded;
    case VAR_GAMECUBE_LINK_ALL_FISH_SPECIES_CAUGHT_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_fish_species_caught_milestone_recorded;
    case VAR_GAMECUBE_LINK_ONE_MILLION_STEPS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_one_million_steps_milestone_recorded;
    case VAR_GAMECUBE_LINK_FIFTY_YEARS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_fifty_years_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_THOUSAND_FISH_CAUGHT_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_thousand_fish_caught_milestone_recorded;
    case VAR_GAMECUBE_LINK_GOLDEN_LUMBER_ON_FARM_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_golden_lumber_on_farm_milestone_recorded;
    case VAR_GAMECUBE_LINK_MOUNTAIN_AND_SEASIDE_COTTAGES_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_mountain_and_seaside_cottages_milestone_recorded;
    case VAR_GAMECUBE_LINK_MYTHIC_TOOL_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_mythic_tool_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_FRISBEE_WINS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_frisbee_wins_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_FESTIVAL_HORSE_RACE_WINS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_festival_horse_race_wins_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_CHICKEN_FESTIVAL_WINS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_chicken_festival_wins_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_COW_FESTIVAL_WINS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_cow_festival_wins_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_SHEEP_FESTIVAL_WINS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_sheep_festival_wins_milestone_recorded;
    case VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE:
        return engine->save->event_state.gamecube_link_thomas_cooking_record_dialogue_stage;
    case VAR_GAMECUBE_LINK_LEVEL:
        return engine->save->event_state.gamecube_link_level;
    case VAR_JEWEL_OF_TRUTH_FROM_REFRIGERATOR_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_refrigerator_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_FESTIVAL_HORSE_RACE_PRIZE_EXCHANGE_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_festival_horse_race_prize_exchange_collected;
    case VAR_JEWEL_OF_TRUTH_PURCHASED_FROM_WON:
        return engine->save->event_state.jewel_of_truth_purchased_from_won;
    case VAR_JEWEL_OF_TRUTH_FROM_CALENDAR_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_calendar_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_BOOKSHELF_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_bookshelf_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_HARVEST_GODDESS_MATH_QUIZ_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_harvest_goddess_math_quiz_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_DOG_HOUSE_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_dog_house_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_STREET_LAMP_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_street_lamp_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_WATER_TANK_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_water_tank_collected;
    case VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_player_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CHILD_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_child_profile_level;
    case VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_takakura_profile_level;
    case VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_romana_profile_level;
    case VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_lumina_profile_level;
    case VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_sebastian_profile_level;
    case VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_wally_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_chris_profile_level;
    case VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_hugh_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_grant_profile_level;
    case VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_samantha_profile_level;
    case VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_kate_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_galen_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nina_profile_level;
    case VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_daryl_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_gustafa_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_cody_profile_level;
    case VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_kassey_profile_level;
    case VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_patrick_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_murrey_profile_level;
    case VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_tim_profile_level;
    case VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_lou_or_ruby_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nami_profile_level;
    case VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_rock_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_griffin_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_muffy_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_carter_profile_level;
    case VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_flora_profile_level;
    case VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_vesta_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_marlin_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_celia_profile_level;
    case VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_hardy_profile_level;
    case VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_van_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_mooky_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nak_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nic_profile_level;
    case VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_flak_profile_level;
    case VAR_GOLDEN_LUMBER_WAS_ON_FARM_AT_DAY_START:
        return engine->save->event_state.golden_lumber_was_on_farm_at_day_start;
    case VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY:
        return engine->save->event_state.harvest_goddess_offering_made_today;
    case VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE:
        return engine->save->event_state.harvest_goddess_offering_reward_cycle;
    case VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY:
        return engine->save->event_state.kappa_cucumber_offering_made_today;
    case VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE:
        return engine->save->event_state.kappa_cucumber_offering_reward_cycle;
    case VAR_CHURCH_CONFESSION_USED_TODAY:
        return engine->save->event_state.church_confession_used_today;
    case VAR_ENTERED_FARMHOUSE_TODAY:
        return engine->save->event_state.entered_farmhouse_today;
    case VAR_KAPPA_MARRIAGE_BLESSING_RECEIVED:
        return engine->save->event_state.kappa_marriage_blessing_received;
    case VAR_SHARED_CALLED_SCRIPT_ARGUMENT:
        return engine->save->event_state.shared_called_script_argument;
    case VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE:
        return engine->save->event_state.rick_and_karen_rival_wedding_routing_state;
    case VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE:
        return engine->save->event_state.popuri_and_kai_rival_wedding_routing_state;
    case VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE:
        return engine->save->event_state.mary_and_gray_rival_wedding_routing_state;
    case VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE:
        return engine->save->event_state.elli_and_doctor_rival_wedding_routing_state;
    case VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE:
        return engine->save->event_state.ann_and_cliff_rival_wedding_routing_state;
    case VAR_WEDDING_ANNIVERSARIES_ELAPSED:
        return engine->save->event_state.wedding_anniversaries_elapsed;
    case VAR_FESTIVAL_HORSE_RACE_POWER_BERRY_OBTAINED:
        return engine->save->event_state.festival_horse_race_power_berry_obtained;
    case VAR_FRISBEE_TOURNAMENT_POWER_BERRY_OBTAINED:
        return engine->save->event_state.frisbee_tournament_power_berry_obtained;
    case VAR_FRISBEE_TOURNAMENT_WINS:
        return engine->save->event_state.frisbee_tournament_wins;
    case VAR_FESTIVAL_HORSE_RACE_WINS:
        return engine->save->event_state.festival_horse_race_wins;
    case VAR_CHICKEN_FESTIVAL_WINS:
        return engine->save->event_state.chicken_festival_wins;
    case VAR_COW_FESTIVAL_WINS:
        return engine->save->event_state.cow_festival_wins;
    case VAR_SHEEP_FESTIVAL_WINS:
        return engine->save->event_state.sheep_festival_wins;
    case VAR_COOKING_FESTIVAL_WINS:
        return engine->save->event_state.cooking_festival_wins;
    case VAR_SHOP_PURCHASE_COUNT_CYCLIC:
        return engine->save->event_state.shop_purchase_count_cyclic;
    case VAR_QUEEN_OF_THE_NIGHT_OFFERINGS_TOWARD_PRESSED_FLOWER:
        return engine->save->event_state.queen_of_the_night_offerings_toward_pressed_flower;
    case VAR_HARVEST_GODDESS_ROCK_PAPER_SCISSORS_100_WIN_ACHIEVEMENT_RECORDED:
        return engine->save->event_state.harvest_goddess_rock_paper_scissors_100_win_achievement_recorded;
    case VAR_HARVEST_GODDESS_NUMBER_GUESSING_100_WIN_ACHIEVEMENT_RECORDED:
        return engine->save->event_state.harvest_goddess_number_guessing_100_win_achievement_recorded;
    case VAR_GOURMET_LUNCH_VISIT_OCCURRED_THIS_MONTH:
        return engine->save->event_state.gourmet_lunch_visit_occurred_this_month;
    case VAR_GOURMET_DINNER_VISIT_OCCURRED_THIS_MONTH:
        return engine->save->event_state.gourmet_dinner_visit_occurred_this_month;
    case VAR_WON_PURPLE_HEART_APPLE_MIXUP_EVENT_COMPLETED:
        return engine->save->event_state.won_purple_heart_apple_mixup_event_completed;
    case VAR_WON_APPLE_SHUFFLE_GAME_INTRODUCED:
        return engine->save->event_state.won_apple_shuffle_game_introduced;
    case VAR_UNKNOWN_SLOT_705:
        return engine->save->event_state.unknown_slot_705;
    case VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED:
        return engine->save->event_state.won_item_selling_service_unlocked;
    case VAR_HUNDRED_QUESTION_QUIZ_SCORE_REWARD_RECEIVED:
        return engine->save->event_state.hundred_question_quiz_score_reward_received;
    case VAR_ALL_SEVEN_RINGS_COMPLETION_STATE:
        return engine->save->event_state.all_seven_rings_completion_state;
    case VAR_TV_FAIRY_AND_ME_HIS_STORY_COMPLETED:
        return engine->save->event_state.tv_fairy_and_me_his_story_completed;
    case VAR_TV_CARD_COLLECTOR_CHISATO_COMPLETED:
        return engine->save->event_state.tv_card_collector_chisato_completed;
    case VAR_TV_MY_DEAR_PRINCESS_COMPLETED:
        return engine->save->event_state.tv_my_dear_princess_completed;
    case VAR_TV_AARON_CHANGES_COMPLETED:
        return engine->save->event_state.tv_aaron_changes_completed;
    case VAR_TV_MECHABOT_ULTROR_COMPLETED:
        return engine->save->event_state.tv_mechabot_ultror_completed;
    case VAR_TV_MECHABOT_GENESIS_COMPLETED:
        return engine->save->event_state.tv_mechabot_genesis_completed;
    case VAR_TV_ST_EMERALD_ACADEMY_COMPLETED:
        return engine->save->event_state.tv_st_emerald_academy_completed;
    case VAR_TV_STAR_LILY_BANDIT_GIRL_COMPLETED:
        return engine->save->event_state.tv_star_lily_bandit_girl_completed;
    case VAR_TV_FAIRY_AND_ME_HER_STORY_COMPLETED:
        return engine->save->event_state.tv_fairy_and_me_her_story_completed;
    case VAR_GIRLS_SLEEP_OVER_EVENT_COMPLETED:
        return engine->save->event_state.girls_sleep_over_event_completed;
    case VAR_UNKNOWN_SLOT_697:
        return engine->save->event_state.unknown_slot_697;
    case VAR_POPURI_COOKING_REQUEST_STATE:
        return engine->save->event_state.popuri_cooking_request_state;
    case VAR_ANN_COOKING_REQUEST_STATE:
        return engine->save->event_state.ann_cooking_request_state;
    case VAR_ELLI_COOKING_REQUEST_STATE:
        return engine->save->event_state.elli_cooking_request_state;
    case VAR_KAREN_COOKING_REQUEST_STATE:
        return engine->save->event_state.karen_cooking_request_state;
    case VAR_MARY_COOKING_REQUEST_STATE:
        return engine->save->event_state.mary_cooking_request_state;
    case VAR_FISH_POND_LARGE_FISH_COUNT:
        return engine->save->event_state.fish_pond_large_fish_count;
    case VAR_FISH_POND_MEDIUM_FISH_COUNT:
        return engine->save->event_state.fish_pond_medium_fish_count;
    case VAR_FISH_POND_SMALL_FISH_COUNT:
        return engine->save->event_state.fish_pond_small_fish_count;
    case VAR_ANNIVERSARY_RING_OBTAINED:
        return engine->save->event_state.anniversary_ring_obtained;
    case VAR_TEN_MILLION_STEPS_RING_OBTAINED:
        return engine->save->event_state.ten_million_steps_ring_obtained;
    case VAR_BIRTHDAY_RING_OBTAINED:
        return engine->save->event_state.birthday_ring_obtained;
    case VAR_WEDDING_RING_OBTAINED:
        return engine->save->event_state.wedding_ring_obtained;
    case VAR_MAILBOX_RING_OBTAINED:
        return engine->save->event_state.mailbox_ring_obtained;
    case VAR_STARRY_NIGHT_RING_OBTAINED:
        return engine->save->event_state.starry_night_ring_obtained;
    case VAR_WINTER_THANKSGIVING_RING_OBTAINED:
        return engine->save->event_state.winter_thanksgiving_ring_obtained;
    }
    return 0;
}

void ScriptEngine::VarSet(u32 variable_id, int value)
{
    int const previous = VarGet(variable_id);
    switch (variable_id) {
    case VAR_BEEHIVE_HONEY_AVAILABLE:
        if (value == 0 && save->farm.HasBeehiveHoney())
            save->farm.ClearBeehiveHoney();
        break;
    case VAR_STORED_LUMBER: {
        i32 const delta = static_cast<u32>(value) - save->farm.GetStoredLumberCount();
        if (delta >= 0)
            save->farm.AddStoredLumber(delta);
        else
            save->farm.SubtractStoredLumber(0u - static_cast<u32>(delta));
        break;
    }
    case VAR_BARN_STORED_FODDER: {
        i32 const delta = static_cast<u32>(value) - save->farm.barn.GetStoredBushelCount();
        if (delta >= 0)
            save->farm.barn.AddStoredBushels(delta);
        else
            save->farm.barn.SubtractStoredBushels(0u - static_cast<u32>(delta));
        break;
    }
    case VAR_COOP_STORED_CHICKEN_FEED: {
        i32 const delta = static_cast<u32>(value) - save->farm.coop.GetStoredBushelCount();
        if (delta >= 0)
            save->farm.coop.AddStoredBushels(delta);
        else
            save->farm.coop.SubtractStoredBushels(0u - static_cast<u32>(delta));
        break;
    }
    case VAR_UNKNOWN_SLOT_053:
        save->npcs.spouse_continues_family_work = value != 0;
        break;
    case VAR_CHILD_CAN_WALK: {
        Child * child = save->npcs.GetChild();
        if (child != nullptr && value != 0 && !child->CanWalk())
            child->SetCanWalk();
        break;
    }
    case VAR_HAS_VASE:
        if (!save->farm.farm_house.HasVase() && value != 0)
            save->farm.farm_house.AddVase();
        break;
    case VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED:
        save->event_state.frisbee_tournament_player_dog_entry_selected = value;
        if (value != 0) {
            if (scene != nullptr)
                scene->SetContestAnimal(ANIMAL_KIND_DOG, ANIMAL_SLOT_1);
        } else {
            if (scene != nullptr)
                scene->ClearContestAnimal(ANIMAL_KIND_DOG);
        }
        break;
    case VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        save->event_state.festival_horse_race_player_entry_selected = value;
        if (value != 0) {
            if (scene != nullptr)
                scene->SetContestAnimal(ANIMAL_KIND_HORSE, ANIMAL_SLOT_1);
        } else {
            if (scene != nullptr)
                scene->ClearContestAnimal(ANIMAL_KIND_HORSE);
        }
        break;
    case VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        save->event_state.fall_festival_horse_race_player_entry_selected = value;
        if (value != 0) {
            if (scene != nullptr)
                scene->SetContestAnimal(ANIMAL_KIND_HORSE, ANIMAL_SLOT_1);
        } else {
            if (scene != nullptr)
                scene->ClearContestAnimal(ANIMAL_KIND_HORSE);
        }
        break;
    case VAR_HAS_STOCKING:
        save->farm.farm_house.AddStocking();
        if (scene != nullptr)
            scene->func_08016C10();
        break;
    case VAR_STOCKING_ARTICLE_ID:
        save->farm.farm_house.SetStockingArticleId(value);
        if (scene != nullptr)
            scene->func_08016C10();
        break;
    case VAR_ZACK_EMPTY_SHIPPING_BIN_ADVICE_CYCLE:
        save->npcs.SetUnk03_2(value);
        break;
    case VAR_SPRING_FESTIVAL_HORSE_RACE_RESULT:
        save->event_state.spring_festival_horse_race_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_HORSE);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_HORSE, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_FRISBEE_TOURNAMENT_RESULT:
        save->event_state.frisbee_tournament_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_DOG);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_DOG, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_CHICKEN_FESTIVAL_RESULT:
        save->event_state.chicken_festival_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_CHICKEN);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_CHICKEN, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_COW_FESTIVAL_RESULT:
        save->event_state.cow_festival_player_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_COW);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_COW, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_FALL_FESTIVAL_HORSE_RACE_RESULT:
        save->event_state.fall_festival_horse_race_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_HORSE);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_HORSE, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_SHEEP_FESTIVAL_RESULT:
        save->event_state.sheep_festival_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_SHEEP);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_SHEEP, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_COOKED_EVERY_RECIPE_ACHIEVEMENT_RECORDED:
        save->cooking_recipes.RecordCookingAchievement();
        break;
    case VAR_SAVED_ONE_BILLION_G_ACHIEVEMENT_RECORDED: {
        MoneyAccount & account = save->money_account;
        account.balance_reached_limit = 1;
        break;
    }
    case VAR_RICK_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_BLACK_HEART_EVENT_STATE, ENTITY_RICK, value, 1, false);
        break;
    case VAR_RICK_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_PURPLE_HEART_EVENT_STATE, ENTITY_RICK, value, 2, false);
        break;
    case VAR_RICK_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_BLUE_HEART_EVENT_STATE, ENTITY_RICK, value, 3, false);
        break;
    case VAR_RICK_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_YELLOW_HEART_EVENT_STATE, ENTITY_RICK, value, 4, false);
        break;
    case VAR_RICK_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_PROPOSAL_EVENT_STATE, ENTITY_RICK, value, 5, false);
        break;
    case VAR_RICK_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_MARRIAGE_STATE, ENTITY_RICK, value, 6, false);
        break;
    case VAR_KAI_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_BLACK_HEART_EVENT_STATE, ENTITY_KAI, value, 1, false);
        break;
    case VAR_KAI_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_PURPLE_HEART_EVENT_STATE, ENTITY_KAI, value, 2, false);
        break;
    case VAR_KAI_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_BLUE_HEART_EVENT_STATE, ENTITY_KAI, value, 3, false);
        break;
    case VAR_KAI_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_YELLOW_HEART_EVENT_STATE, ENTITY_KAI, value, 4, false);
        break;
    case VAR_KAI_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_PROPOSAL_EVENT_STATE, ENTITY_KAI, value, 5, false);
        break;
    case VAR_KAI_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_MARRIAGE_STATE, ENTITY_KAI, value, 6, false);
        break;
    case VAR_CLIFF_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_BLACK_HEART_EVENT_STATE, ENTITY_CLIFF, value, 1, false);
        break;
    case VAR_CLIFF_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_PURPLE_HEART_EVENT_STATE, ENTITY_CLIFF, value, 2, false);
        break;
    case VAR_CLIFF_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_BLUE_HEART_EVENT_STATE, ENTITY_CLIFF, value, 3, false);
        break;
    case VAR_CLIFF_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_YELLOW_HEART_EVENT_STATE, ENTITY_CLIFF, value, 4, false);
        break;
    case VAR_CLIFF_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_PROPOSAL_EVENT_STATE, ENTITY_CLIFF, value, 5, false);
        break;
    case VAR_CLIFF_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_MARRIAGE_STATE, ENTITY_CLIFF, value, 6, false);
        break;
    case VAR_GRAY_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_BLACK_HEART_EVENT_STATE, ENTITY_GRAY, value, 1, false);
        break;
    case VAR_GRAY_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_PURPLE_HEART_EVENT_STATE, ENTITY_GRAY, value, 2, false);
        break;
    case VAR_GRAY_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_BLUE_HEART_EVENT_STATE, ENTITY_GRAY, value, 3, false);
        break;
    case VAR_GRAY_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_YELLOW_HEART_EVENT_STATE, ENTITY_GRAY, value, 4, false);
        break;
    case VAR_GRAY_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_PROPOSAL_EVENT_STATE, ENTITY_GRAY, value, 5, false);
        break;
    case VAR_GRAY_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_MARRIAGE_STATE, ENTITY_GRAY, value, 6, false);
        break;
    case VAR_DOCTOR_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_BLACK_HEART_EVENT_STATE, ENTITY_DOCTOR, value, 1, false);
        break;
    case VAR_DOCTOR_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_PURPLE_HEART_EVENT_STATE, ENTITY_DOCTOR, value, 2, false);
        break;
    case VAR_DOCTOR_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_BLUE_HEART_EVENT_STATE, ENTITY_DOCTOR, value, 3, false);
        break;
    case VAR_DOCTOR_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_YELLOW_HEART_EVENT_STATE, ENTITY_DOCTOR, value, 4, false);
        break;
    case VAR_DOCTOR_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_PROPOSAL_EVENT_STATE, ENTITY_DOCTOR, value, 5, false);
        break;
    case VAR_DOCTOR_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_MARRIAGE_STATE, ENTITY_DOCTOR, value, 6, false);
        break;
    case VAR_KAPPA_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAPPA_PROPOSAL_EVENT_STATE, ENTITY_KAPPA, value, 5, false);
        break;
    case VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE, ENTITY_KAPPA, value, 6, false);
        break;
    case VAR_WON_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_WON_PROPOSAL_EVENT_STATE, ENTITY_WON, value, 5, false);
        break;
    case VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE, ENTITY_WON, value, 6, false);
        break;
    case VAR_GOURMET_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GOURMET_PROPOSAL_EVENT_STATE, ENTITY_GOURMET, value, 5, false);
        break;
    case VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE, ENTITY_GOURMET, value, 6, false);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_1_STATE, ENTITY_RICK, value, 1, true);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_2_STATE, ENTITY_RICK, value, 2, true);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_3_STATE, ENTITY_RICK, value, 3, true);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_4_STATE, ENTITY_RICK, value, 4, true);
        break;
    case VAR_RICK_KAREN_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_WEDDING_EVENT_STATE, ENTITY_RICK, value, 5, true);
        break;
    case VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE, ENTITY_RICK, value, 5, true);
        break;
    case VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, ENTITY_RICK, value, 5, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_1_STATE, ENTITY_KAI, value, 1, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_2_STATE, ENTITY_KAI, value, 2, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_3_STATE, ENTITY_KAI, value, 3, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_4_STATE, ENTITY_KAI, value, 4, true);
        break;
    case VAR_POPURI_KAI_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_WEDDING_EVENT_STATE, ENTITY_KAI, value, 5, true);
        break;
    case VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, ENTITY_KAI, value, 5, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE, ENTITY_CLIFF, value, 1, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE, ENTITY_CLIFF, value, 2, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE, ENTITY_CLIFF, value, 3, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE, ENTITY_CLIFF, value, 4, true);
        break;
    case VAR_ANN_CLIFF_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_WEDDING_EVENT_STATE, ENTITY_CLIFF, value, 5, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, ENTITY_CLIFF, value, 5, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_1_STATE, ENTITY_GRAY, value, 1, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_2_STATE, ENTITY_GRAY, value, 2, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_3_STATE, ENTITY_GRAY, value, 3, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_4_STATE, ENTITY_GRAY, value, 4, true);
        break;
    case VAR_MARY_GRAY_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_WEDDING_EVENT_STATE, ENTITY_GRAY, value, 5, true);
        break;
    case VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, ENTITY_GRAY, value, 5, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE, ENTITY_DOCTOR, value, 1, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE, ENTITY_DOCTOR, value, 2, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE, ENTITY_DOCTOR, value, 3, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE, ENTITY_DOCTOR, value, 4, true);
        break;
    case VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE, ENTITY_DOCTOR, value, 5, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, ENTITY_DOCTOR, value, 5, true);
        break;
    case VAR_RICK_NICKNAME_EVENT_STATE:
        save->event_state.rick_nickname_event_state = value;
        break;
    case VAR_KAI_NICKNAME_EVENT_STATE:
        save->event_state.kai_nickname_event_state = value;
        break;
    case VAR_CLIFF_NICKNAME_EVENT_STATE:
        save->event_state.cliff_nickname_event_state = value;
        break;
    case VAR_GRAY_NICKNAME_EVENT_STATE:
        save->event_state.gray_nickname_event_state = value;
        break;
    case VAR_DOCTOR_NICKNAME_EVENT_STATE:
        save->event_state.doctor_nickname_event_state = value;
        break;
    case VAR_RICK_BLACK_HEART_EVENT_CHOICE:
        save->event_state.rick_black_heart_event_choice = value;
        break;
    case VAR_RICK_PURPLE_HEART_EVENT_CHOICE:
        save->event_state.rick_purple_heart_event_choice = value;
        break;
    case VAR_RICK_BLUE_HEART_EVENT_CHOICE:
        save->event_state.rick_blue_heart_event_choice = value;
        break;
    case VAR_KAI_PURPLE_HEART_EVENT_CHOICE:
        save->event_state.kai_purple_heart_event_choice = value;
        break;
    case VAR_STU_AND_MAY_SCHEDULES_DISABLED:
        save->event_state.stu_and_may_schedules_disabled = value;
        break;
    case VAR_KAI_YELLOW_HEART_EVENT_CHOICE:
        save->event_state.kai_yellow_heart_event_choice = value;
        break;
    case VAR_UNKNOWN_SLOT_094:
        save->event_state.unknown_slot_094 = value;
        break;
    case VAR_UNKNOWN_SLOT_096:
        save->event_state.unknown_slot_096 = value;
        break;
    case VAR_CLIFF_YELLOW_HEART_EVENT_CHOICE:
        save->event_state.cliff_yellow_heart_event_choice = value;
        break;
    case VAR_GRAY_PURPLE_HEART_EVENT_CHOICE:
        save->event_state.gray_purple_heart_event_choice = value;
        break;
    case VAR_GRAY_YELLOW_HEART_EVENT_CHOICE:
        save->event_state.gray_yellow_heart_event_choice = value;
        break;
    case VAR_DOCTOR_BLACK_HEART_EVENT_CHOICE:
        save->event_state.doctor_black_heart_event_choice = value;
        break;
    case VAR_UNKNOWN_SLOT_115:
        save->event_state.unknown_slot_115 = value;
        break;
    case VAR_DOCTOR_YELLOW_HEART_EVENT_CHOICE:
        save->event_state.doctor_yellow_heart_event_choice = value;
        break;
    case VAR_RICK_KAREN_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.rick_karen_wedding_attendance_deferred = value;
        break;
    case VAR_POPURI_KAI_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.popuri_kai_wedding_attendance_deferred = value;
        break;
    case VAR_ANN_CLIFF_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.ann_cliff_wedding_attendance_deferred = value;
        break;
    case VAR_MARY_GRAY_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.mary_gray_wedding_attendance_deferred = value;
        break;
    case VAR_ELLI_DOCTOR_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.elli_doctor_wedding_attendance_deferred = value;
        break;
    case VAR_RICK_KAREN_WEDDING_MISSED:
        save->event_state.rick_karen_wedding_missed = value;
        break;
    case VAR_POPURI_KAI_WEDDING_MISSED:
        save->event_state.popuri_kai_wedding_missed = value;
        break;
    case VAR_ANN_CLIFF_WEDDING_MISSED:
        save->event_state.ann_cliff_wedding_missed = value;
        break;
    case VAR_MARY_GRAY_WEDDING_MISSED:
        save->event_state.mary_gray_wedding_missed = value;
        break;
    case VAR_ELLI_DOCTOR_WEDDING_MISSED:
        save->event_state.elli_doctor_wedding_missed = value;
        break;
    case VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE:
        save->event_state.tv_shopping_refrigerator_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_SHELF_DELIVERY_STATE:
        save->event_state.tv_shopping_shelf_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE:
        save->event_state.tv_shopping_kitchen_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_CARPET_DELIVERY_STATE:
        save->event_state.tv_shopping_carpet_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE:
        save->event_state.tv_shopping_large_bed_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE:
        save->event_state.tv_shopping_knife_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE:
        save->event_state.tv_shopping_frying_pan_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_POT_DELIVERY_STATE:
        save->event_state.tv_shopping_pot_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_MIXER_DELIVERY_STATE:
        save->event_state.tv_shopping_mixer_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_WHISK_DELIVERY_STATE:
        save->event_state.tv_shopping_whisk_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE:
        save->event_state.tv_shopping_rolling_pin_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_OVEN_DELIVERY_STATE:
        save->event_state.tv_shopping_oven_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE:
        save->event_state.tv_shopping_seasoning_set_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE:
        save->event_state.tv_shopping_power_berry_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE:
        save->event_state.tv_shopping_mirror_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE:
        save->event_state.tv_shopping_clock_delivery_state = value;
        break;
    case VAR_KAI_ANNIVERSARY_EVENT_STATE:
        save->event_state.kai_anniversary_event_state = value;
        break;
    case VAR_KAI_ANNIVERSARY_MORNING_REMINDER_STATE:
        save->event_state.kai_anniversary_morning_reminder_state = value;
        break;
    case VAR_CLIFF_ANNIVERSARY_EVENT_STATE:
        save->event_state.cliff_anniversary_event_state = value;
        break;
    case VAR_CLIFF_ANNIVERSARY_MORNING_REMINDER_STATE:
        save->event_state.cliff_anniversary_morning_reminder_state = value;
        break;
    case VAR_DOCTOR_ANNIVERSARY_EVENT_STATE:
        save->event_state.doctor_anniversary_event_state = value;
        break;
    case VAR_DOCTOR_ANNIVERSARY_MORNING_REMINDER_STATE:
        save->event_state.doctor_anniversary_morning_reminder_state = value;
        break;
    case VAR_RICK_ANNIVERSARY_EVENT_STATE:
        save->event_state.rick_anniversary_event_state = value;
        break;
    case VAR_RICK_ANNIVERSARY_MORNING_REMINDER_STATE:
        save->event_state.rick_anniversary_morning_reminder_state = value;
        break;
    case VAR_GRAY_ANNIVERSARY_EVENT_STATE:
        save->event_state.gray_anniversary_event_state = value;
        break;
    case VAR_GRAY_ANNIVERSARY_MORNING_REMINDER_STATE:
        save->event_state.gray_anniversary_morning_reminder_state = value;
        break;
    case VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.kai_child_birthday_event_state = value;
        break;
    case VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.cliff_child_birthday_event_state = value;
        break;
    case VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.doctor_child_birthday_event_state = value;
        break;
    case VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.rick_child_birthday_event_state = value;
        break;
    case VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.gray_child_birthday_event_state = value;
        break;
    case VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.kai_family_event_child_stage_1_state = value;
        break;
    case VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.cliff_family_event_child_stage_1_state = value;
        break;
    case VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.doctor_family_event_child_stage_1_state = value;
        break;
    case VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.rick_family_event_child_stage_1_state = value;
        break;
    case VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.gray_family_event_child_stage_1_state = value;
        break;
    case VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.kai_family_event_child_stage_2_state = value;
        break;
    case VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.cliff_family_event_child_stage_2_state = value;
        break;
    case VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.doctor_family_event_child_stage_2_state = value;
        break;
    case VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.rick_family_event_child_stage_2_state = value;
        break;
    case VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.gray_family_event_child_stage_2_state = value;
        break;
    case VAR_KAI_PREGNANCY_EVENT_STATE:
        save->event_state.kai_pregnancy_event_state = value;
        break;
    case VAR_CLIFF_PREGNANCY_EVENT_STATE:
        save->event_state.cliff_pregnancy_event_state = value;
        break;
    case VAR_DOCTOR_PREGNANCY_EVENT_STATE:
        save->event_state.doctor_pregnancy_event_state = value;
        break;
    case VAR_RICK_PREGNANCY_EVENT_STATE:
        save->event_state.rick_pregnancy_event_state = value;
        break;
    case VAR_GRAY_PREGNANCY_EVENT_STATE:
        save->event_state.gray_pregnancy_event_state = value;
        break;
    case VAR_KAI_CHILDBIRTH_EVENT_STATE:
        save->event_state.kai_childbirth_event_state = value;
        break;
    case VAR_CLIFF_CHILDBIRTH_EVENT_STATE:
        save->event_state.cliff_childbirth_event_state = value;
        break;
    case VAR_DOCTOR_CHILDBIRTH_EVENT_STATE:
        save->event_state.doctor_childbirth_event_state = value;
        break;
    case VAR_RICK_CHILDBIRTH_EVENT_STATE:
        save->event_state.rick_childbirth_event_state = value;
        break;
    case VAR_GRAY_CHILDBIRTH_EVENT_STATE:
        save->event_state.gray_childbirth_event_state = value;
        break;
    case VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.kai_child_first_steps_event_state = value;
        break;
    case VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.cliff_child_first_steps_event_state = value;
        break;
    case VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.doctor_child_first_steps_event_state = value;
        break;
    case VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.rick_child_first_steps_event_state = value;
        break;
    case VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.gray_child_first_steps_event_state = value;
        break;
    case VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.kai_spouse_collapse_event_state = value;
        break;
    case VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.cliff_spouse_collapse_event_state = value;
        break;
    case VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.doctor_spouse_collapse_event_state = value;
        break;
    case VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.rick_spouse_collapse_event_state = value;
        break;
    case VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.gray_spouse_collapse_event_state = value;
        break;
    case VAR_KAI_CHILD_INJURY_EVENT_STATE:
        save->event_state.kai_child_injury_event_state = value;
        break;
    case VAR_CLIFF_CHILD_INJURY_EVENT_STATE:
        save->event_state.cliff_child_injury_event_state = value;
        break;
    case VAR_DOCTOR_CHILD_INJURY_EVENT_STATE:
        save->event_state.doctor_child_injury_event_state = value;
        break;
    case VAR_RICK_CHILD_INJURY_EVENT_STATE:
        save->event_state.rick_child_injury_event_state = value;
        break;
    case VAR_GRAY_CHILD_INJURY_EVENT_STATE:
        save->event_state.gray_child_injury_event_state = value;
        break;
    case VAR_BARLEY_FOAL_OFFER_EVENT_STATE:
        save->event_state.barley_foal_offer_event_state = value;
        break;
    case VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE:
        save->event_state.barley_horse_year_evaluation_event_state = value;
        break;
    case VAR_DAYS_SINCE_FAILED_HORSE_YEAR_EVALUATION:
        save->event_state.days_since_failed_horse_year_evaluation = value;
        break;
    case VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE:
        save->event_state.barley_replacement_foal_event_state = value;
        break;
    case VAR_UNKNOWN_001:
        save->event_state.unknown_001 = value;
        break;
    case VAR_UNKNOWN_002:
        save->event_state.unknown_002 = value;
        break;
    case VAR_FESTIVAL_DAY_ANNOUNCEMENT_EVENT_STATE:
        save->event_state.festival_day_announcement_event_state = value;
        break;
    case VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE:
        save->event_state.player_collapse_recovery_event_state = value;
        break;
    case VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE:
        save->event_state.rick_and_popuri_rush_to_sick_lillia_event_state = value;
        break;
    case VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_STATE:
        save->event_state.rick_and_popuri_sick_lillia_followup_state = value;
        break;
    case VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE:
        save->event_state.lillia_reads_rods_letter_event_state = value;
        break;
    case VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE:
        save->event_state.rick_confronts_kai_about_popuri_event_state = value;
        break;
    case VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE:
        save->event_state.karen_comforts_lonely_rick_event_state = value;
        break;
    case VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE:
        save->event_state.popuri_asks_kai_for_necklace_event_state = value;
        break;
    case VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE:
        save->event_state.popuri_plans_lillia_birthday_gift_event_state = value;
        break;
    case VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE:
        save->event_state.barley_and_doug_discuss_joannas_phone_call_event_state = value;
        break;
    case VAR_UNKNOWN_003:
        save->event_state.unknown_003 = value;
        break;
    case VAR_UNKNOWN_004:
        save->event_state.unknown_004 = value;
        break;
    case VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE:
        save->event_state.may_phone_call_with_joanna_event_state = value;
        break;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE:
        save->event_state.saibara_visits_ellen_event_1_state = value;
        break;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE:
        save->event_state.saibara_visits_ellen_event_2_state = value;
        break;
    case VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE:
        save->event_state.gray_and_kai_friendship_event_state = value;
        break;
    case VAR_UNKNOWN_005:
        save->event_state.unknown_005 = value;
        break;
    case VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE:
        save->event_state.duke_grape_harvest_invitation_event_state = value;
        break;
    case VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB:
        save->event_state.told_cliff_about_grape_harvest_job = value;
        break;
    case VAR_TOLD_GRAY_ABOUT_GRAPE_HARVEST_JOB:
        save->event_state.told_gray_about_grape_harvest_job = value;
        break;
    case VAR_TOLD_BASIL_ABOUT_GRAPE_HARVEST_JOB:
        save->event_state.told_basil_about_grape_harvest_job = value;
        break;
    case VAR_TOLD_JEFF_ABOUT_GRAPE_HARVEST_JOB:
        save->event_state.told_jeff_about_grape_harvest_job = value;
        break;
    case VAR_TOLD_CARTER_ABOUT_GRAPE_HARVEST_JOB:
        save->event_state.told_carter_about_grape_harvest_job = value;
        break;
    case VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE:
        save->event_state.cliff_permanent_winery_job_event_state = value;
        break;
    case VAR_CLIFF_WINERY_EMPLOYMENT_STATUS:
        save->event_state.cliff_winery_employment_status = value;
        break;
    case VAR_DUKE_AND_MANNA_MISSING_JUICE_ARGUMENT_EVENT_STATE:
        save->event_state.duke_and_manna_missing_juice_argument_event_state = value;
        break;
    case VAR_MANNA_FLATTERS_JEFF_EVENT_STATE:
        save->event_state.manna_flatters_jeff_event_state = value;
        break;
    case VAR_BASIL_LETTER_ADVICE_EVENT_STATE:
        save->event_state.basil_letter_advice_event_state = value;
        break;
    case VAR_BASIL_LETTER_ADVICE_CHOICE:
        save->event_state.basil_letter_advice_choice = value;
        break;
    case VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE:
        save->event_state.basil_publishing_award_event_state = value;
        break;
    case VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE:
        save->event_state.anna_cooking_lessons_invitation_event_state = value;
        break;
    case VAR_ANNA_COOKING_LESSONS_ACCEPTED:
        save->event_state.anna_cooking_lessons_accepted = value;
        break;
    case VAR_ANNA_COOKING_LESSON_EVENT_STATE:
        save->event_state.anna_cooking_lesson_event_state = value;
        break;
    case VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT:
        save->event_state.anna_cooking_lessons_completed_count = value;
        break;
    case VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE:
        save->event_state.mary_and_gray_book_and_health_event_state = value;
        break;
    case VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE:
        save->event_state.mary_married_life_and_writing_event_state = value;
        break;
    case VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_STATE:
        save->event_state.farm_introduction_and_shipping_tutorial_state = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE:
        save->event_state.thomas_random_item_request_event_state = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX:
        save->event_state.thomas_random_item_requested_item_index = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_CHOICE:
        save->event_state.thomas_random_item_request_choice = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE:
        save->event_state.thomas_random_item_request_delivery_state = value;
        break;
    case VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE:
        save->event_state.harris_aja_letter_advice_event_state = value;
        break;
    case VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE:
        save->event_state.harris_aja_letter_advice_choice = value;
        break;
    case VAR_DAYS_SINCE_HARRIS_AJA_LETTER_ADVICE:
        save->event_state.days_since_harris_aja_letter_advice = value;
        break;
    case VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_STATE:
        save->event_state.harris_aja_letter_rejection_followup_state = value;
        break;
    case VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE:
        save->event_state.ellen_white_flower_legend_event_state = value;
        break;
    case VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE:
        save->event_state.ellen_white_flower_discovery_event_state = value;
        break;
    case VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE:
        save->event_state.ellen_grandfathers_hidden_letter_event_state = value;
        break;
    case VAR_ELLEN_KNITS_STOCKING_EVENT_STATE:
        save->event_state.ellen_knits_stocking_event_state = value;
        break;
    case VAR_ELLEN_STOCKING_YARN_SPECIAL_RESPONSE_BLOCKED:
        save->event_state.ellen_stocking_yarn_special_response_blocked = value;
        break;
    case VAR_UNKNOWN_006:
        save->event_state.unknown_006 = value;
        break;
    case VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE:
        save->event_state.elli_and_stu_play_together_event_state = value;
        break;
    case VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE:
        save->event_state.won_offers_to_buy_jeffs_painting_event_state = value;
        break;
    case VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE:
        save->event_state.jeff_and_sasha_store_credit_lesson_event_state = value;
        break;
    case VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE:
        save->event_state.manna_ajas_departure_advice_from_friends_event_state = value;
        break;
    case VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE:
        save->event_state.lillia_and_sasha_reminisce_about_jeffs_marriage_event_state = value;
        break;
    case VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE:
        save->event_state.karen_and_duke_drinking_contest_event_state = value;
        break;
    case VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE:
        save->event_state.won_and_karen_first_meeting_at_zacks_house_event_state = value;
        break;
    case VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE:
        save->event_state.doctor_reflects_on_parents_and_medical_calling_event_state = value;
        break;
    case VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE:
        save->event_state.jeff_blood_type_correction_event_state = value;
        break;
    case VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE:
        save->event_state.elli_studies_medicine_for_ellens_legs_event_state = value;
        break;
    case VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE:
        save->event_state.elli_treats_stus_cold_event_state = value;
        break;
    case VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE:
        save->event_state.carter_confessional_dream_predicts_good_fortune_event_state = value;
        break;
    case VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE:
        save->event_state.carter_church_back_door_mushroom_secret_event_state = value;
        break;
    case VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE:
        save->event_state.player_sneaks_past_sleeping_carter_event_state = value;
        break;
    case VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE:
        save->event_state.cliff_collapses_in_snow_event_state = value;
        break;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE:
        save->event_state.cliff_collapse_followup_event_state = value;
        break;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_DELAY_DAY_COUNTER:
        save->event_state.cliff_collapse_followup_delay_day_counter = value;
        break;
    case VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE:
        save->event_state.cliff_leaves_mineral_town_event_state = value;
        break;
    case VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE:
        save->event_state.ann_mothers_death_anniversary_event_state = value;
        break;
    case VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE:
        save->event_state.doug_and_duke_argument_event_state = value;
        break;
    case VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE:
        save->event_state.doug_and_duke_argument_choice = value;
        break;
    case VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE:
        save->event_state.ann_gives_doug_birthday_present_event_state = value;
        break;
    case VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE:
        save->event_state.ann_and_cliff_sibling_comparison_argument_event_state = value;
        break;
    case VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE:
        save->event_state.popuri_brings_customers_to_kais_beach_cafe_event_state = value;
        break;
    case VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE:
        save->event_state.kai_returns_for_summer_event_state = value;
        break;
    case VAR_KAI_RETURN_GREETING_EVENT_STATE:
        save->event_state.kai_return_greeting_event_state = value;
        break;
    case VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE:
        save->event_state.kai_leaves_after_summer_event_state = value;
        break;
    case VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE:
        save->event_state.gotz_loses_motivation_event_state = value;
        break;
    case VAR_GOTZ_WORK_SUSPENDED:
        save->event_state.gotz_work_suspended = value;
        break;
    case VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE:
        save->event_state.gotz_regains_motivation_event_state = value;
        break;
    case VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE:
        save->event_state.gotz_and_harris_patrol_discussion_event_state = value;
        break;
    case VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE:
        save->event_state.zack_visits_sick_lillia_event_state = value;
        break;
    case VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE:
        save->event_state.zack_gives_fishing_rod_event_state = value;
        break;
    case VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE:
        save->event_state.zack_congratulates_catching_every_fish_event_state = value;
        break;
    case VAR_WON_INTRODUCTION_EVENT_STATE:
        save->event_state.won_introduction_event_state = value;
        break;
    case VAR_WON_APPLE_CHALLENGE_EVENT_STATE:
        save->event_state.won_apple_challenge_event_state = value;
        break;
    case VAR_WON_VASE_PURCHASE_EVENT_STATE:
        save->event_state.won_vase_purchase_event_state = value;
        break;
    case VAR_UNKNOWN_007:
        save->event_state.unknown_007 = value;
        break;
    case VAR_VAN_INTRODUCTION_EVENT_STATE:
        save->event_state.van_introduction_event_state = value;
        break;
    case VAR_UNKNOWN_008:
        save->event_state.unknown_008 = value;
        break;
    case VAR_UNKNOWN_009:
        save->event_state.unknown_009 = value;
        break;
    case VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE:
        save->event_state.lou_or_ruby_introduction_event_state = value;
        break;
    case VAR_UNKNOWN_010:
        save->event_state.unknown_010 = value;
        break;
    case VAR_UNKNOWN_011:
        save->event_state.unknown_011 = value;
        break;
    case VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE:
        save->event_state.harvest_sprite_tea_party_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE:
        save->event_state.harvest_goddess_first_offering_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_MATCHMAKING_EVENT_STATE:
        save->event_state.harvest_goddess_ten_offerings_matchmaking_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_CHOSEN_AS_FAVORITE_VALUE:
        save->event_state.harvest_goddess_chosen_as_favorite_value = value;
        break;
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_POWER_BERRY_STATE:
        save->event_state.harvest_goddess_ten_offerings_power_berry_state = value;
        break;
    case VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_STATE:
        save->event_state.harvest_goddess_jewel_exchange_state = value;
        break;
    case VAR_UNKNOWN_012:
        save->event_state.unknown_012 = value;
        break;
    case VAR_KAPPA_FIRST_CUCUMBER_OFFERING_STATE:
        save->event_state.kappa_first_cucumber_offering_state = value;
        break;
    case VAR_COLLECT_POWER_BERRY_EVENT_STATE:
        save->event_state.collect_power_berry_event_state = value;
        break;
    case VAR_KAPPA_MYSTIC_BERRY_REWARD_STATE:
        save->event_state.kappa_mystic_berry_reward_state = value;
        break;
    case VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE:
        save->event_state.kappa_daily_appearance_event_state = value;
        break;
    case VAR_KAPPA_JEWEL_EXCHANGE_STATE:
        save->event_state.kappa_jewel_exchange_state = value;
        break;
    case VAR_UNKNOWN_013:
        save->event_state.unknown_013 = value;
        break;
    case VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE:
        save->event_state.village_girls_cooking_request_event_state = value;
        break;
    case VAR_UNKNOWN_014:
        save->event_state.unknown_014 = value;
        break;
    case VAR_UNKNOWN_015:
        save->event_state.unknown_015 = value;
        break;
    case VAR_GOLDEN_LUMBER_ANGER_DIALOGUE_VARIANT_STATE:
        save->event_state.golden_lumber_anger_dialogue_variant_state = value;
        break;
    case VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE:
        save->event_state.golden_lumber_anger_event_today_state = value;
        break;
    case VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE:
        save->event_state.jewels_of_truth_exchange_retry_state = value;
        break;
    case VAR_JEWELS_OF_TRUTH_FOUND_COUNT:
        save->event_state.jewels_of_truth_found_count = value;
        break;
    case VAR_JEWELS_OF_TRUTH_REWARD_STATE:
        save->event_state.jewels_of_truth_reward_state = value;
        break;
    case VAR_SHOOTING_STAR_WISH_EVENT_STATE:
        save->event_state.shooting_star_wish_event_state = value;
        break;
    case VAR_UNKNOWN_016:
        save->event_state.unknown_016 = value;
        break;
    case VAR_UNKNOWN_017:
        save->event_state.unknown_017 = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE:
        save->event_state.achievement_walked_10000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE:
        save->event_state.achievement_walked_100000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE:
        save->event_state.achievement_walked_1000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE:
        save->event_state.achievement_walked_10000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE:
        save->event_state.achievement_walked_100000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE:
        save->event_state.achievement_walked_1000000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE:
        save->event_state.achievement_shipped_10000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE:
        save->event_state.achievement_shipped_100000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE:
        save->event_state.achievement_shipped_1000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE:
        save->event_state.achievement_shipped_10000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE:
        save->event_state.achievement_shipped_100000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE:
        save->event_state.achievement_shipped_1000000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE:
        save->event_state.achievement_shipped_every_item_kind_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE:
        save->event_state.achievement_caught_10000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE:
        save->event_state.achievement_caught_100000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE:
        save->event_state.achievement_caught_1000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE:
        save->event_state.achievement_caught_10000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE:
        save->event_state.achievement_caught_100000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE:
        save->event_state.achievement_caught_1000000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE:
        save->event_state.achievement_caught_every_fish_species_state = value;
        break;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE:
        save->event_state.achievement_reached_spring_mine_b100_state = value;
        break;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE:
        save->event_state.achievement_reached_spring_mine_b200_state = value;
        break;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE:
        save->event_state.achievement_reached_spring_mine_bottom_state = value;
        break;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE:
        save->event_state.achievement_collected_every_spring_mine_item_state = value;
        break;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE:
        save->event_state.achievement_collected_every_lake_mine_item_state = value;
        break;
    case VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
        save->event_state.kappa_anniversary_and_birthday_event_state = value;
        break;
    case VAR_KAPPA_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.kappa_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.kappa_family_event_child_stage_1_state = value;
        break;
    case VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.kappa_family_event_child_stage_2_state = value;
        break;
    case VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE:
        save->event_state.kappa_family_event_child_stage_3_state = value;
        break;
    case VAR_KAPPA_PREGNANCY_EVENT_STATE:
        save->event_state.kappa_pregnancy_event_state = value;
        break;
    case VAR_KAPPA_CHILDBIRTH_EVENT_STATE:
        save->event_state.kappa_childbirth_event_state = value;
        break;
    case VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.kappa_child_first_steps_event_state = value;
        break;
    case VAR_KAPPA_CHILD_INJURY_EVENT_STATE:
        save->event_state.kappa_child_injury_event_state = value;
        break;
    case VAR_WON_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
        save->event_state.won_anniversary_and_birthday_event_state = value;
        break;
    case VAR_WON_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.won_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.won_family_event_child_stage_1_state = value;
        break;
    case VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.won_family_event_child_stage_2_state = value;
        break;
    case VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE:
        save->event_state.won_family_event_child_stage_3_state = value;
        break;
    case VAR_WON_PREGNANCY_EVENT_STATE:
        save->event_state.won_pregnancy_event_state = value;
        break;
    case VAR_WON_CHILDBIRTH_EVENT_STATE:
        save->event_state.won_childbirth_event_state = value;
        break;
    case VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.won_child_first_steps_event_state = value;
        break;
    case VAR_WON_CHILD_INJURY_EVENT_STATE:
        save->event_state.won_child_injury_event_state = value;
        break;
    case VAR_GOURMET_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
        save->event_state.gourmet_anniversary_and_birthday_event_state = value;
        break;
    case VAR_GOURMET_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.gourmet_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE:
        save->event_state.gourmet_family_event_child_stage_1_state = value;
        break;
    case VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE:
        save->event_state.gourmet_family_event_child_stage_2_state = value;
        break;
    case VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE:
        save->event_state.gourmet_family_event_child_stage_3_state = value;
        break;
    case VAR_GOURMET_PREGNANCY_EVENT_STATE:
        save->event_state.gourmet_pregnancy_event_state = value;
        break;
    case VAR_GOURMET_CHILDBIRTH_EVENT_STATE:
        save->event_state.gourmet_childbirth_event_state = value;
        break;
    case VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.gourmet_child_first_steps_event_state = value;
        break;
    case VAR_GOURMET_CHILD_INJURY_EVENT_STATE:
        save->event_state.gourmet_child_injury_event_state = value;
        break;
    case VAR_UNKNOWN_018:
        save->event_state.unknown_018 = value;
        break;
    case VAR_UNKNOWN_019:
        save->event_state.unknown_019 = value;
        break;
    case VAR_UNKNOWN_020:
        save->event_state.unknown_020 = value;
        break;
    case VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE:
        save->event_state.new_year_rice_cake_festival_event_state = value;
        break;
    case VAR_UNKNOWN_021:
        save->event_state.unknown_021 = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_KAREN:
        save->event_state.spring_thanksgiving_gift_exchanged_with_karen = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_POPURI:
        save->event_state.spring_thanksgiving_gift_exchanged_with_popuri = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_MARY:
        save->event_state.spring_thanksgiving_gift_exchanged_with_mary = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI:
        save->event_state.spring_thanksgiving_gift_exchanged_with_elli = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN:
        save->event_state.spring_thanksgiving_gift_exchanged_with_ann = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_RICK:
        save->event_state.thanksgiving_gift_exchanged_with_rick = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_KAI:
        save->event_state.thanksgiving_gift_exchanged_with_kai = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_GRAY:
        save->event_state.thanksgiving_gift_exchanged_with_gray = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_DOCTOR:
        save->event_state.thanksgiving_gift_exchanged_with_doctor = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_CLIFF:
        save->event_state.thanksgiving_gift_exchanged_with_cliff = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_WON:
        save->event_state.thanksgiving_gift_exchanged_with_won = value;
        break;
    case VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_GOURMET:
        save->event_state.thanksgiving_gift_exchanged_with_gourmet = value;
        break;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_RICK:
        save->event_state.thanksgiving_gift_interaction_state_with_rick = value;
        break;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_KAI:
        save->event_state.thanksgiving_gift_interaction_state_with_kai = value;
        break;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_GRAY:
        save->event_state.thanksgiving_gift_interaction_state_with_gray = value;
        break;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_DOCTOR:
        save->event_state.thanksgiving_gift_interaction_state_with_doctor = value;
        break;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_CLIFF:
        save->event_state.thanksgiving_gift_interaction_state_with_cliff = value;
        break;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_WON:
        save->event_state.thanksgiving_gift_interaction_state_with_won = value;
        break;
    case VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_GOURMET:
        save->event_state.thanksgiving_gift_interaction_state_with_gourmet = value;
        break;
    case VAR_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
        save->event_state.festival_horse_race_invitation_event_state = value;
        break;
    case VAR_FESTIVAL_HORSE_RACE_FESTIVAL_SESSION_STATE:
        save->event_state.spring_festival_horse_race_festival_active = value;
        break;
    case VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.cooking_festival_invitation_event_state = value;
        break;
    case VAR_COOKING_FESTIVAL_ACTIVE:
        save->event_state.cooking_festival_active = value;
        break;
    case VAR_COOKING_FESTIVAL_DISH_CATEGORY:
        save->event_state.cooking_festival_dish_category = value;
        break;
    case VAR_COOKING_FESTIVAL_COMPLETED:
        save->event_state.cooking_festival_completed = value;
        break;
    case VAR_COOKING_FESTIVAL_PLAYER_ENTERED:
        save->event_state.cooking_festival_player_entered = value;
        break;
    case VAR_COOKING_FESTIVAL_PLAYER_DISH_RATING:
        save->event_state.cooking_festival_player_dish_rating = value;
        break;
    case VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE:
        save->event_state.frisbee_tournament_invitation_event_state = value;
        break;
    case VAR_FRISBEE_TOURNAMENT_SESSION_STATE:
        save->event_state.beach_day_festival_active = value;
        break;
    case VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.chicken_festival_invitation_event_state = value;
        break;
    case VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED:
        save->event_state.chicken_festival_player_entry_selected = value;
        break;
    case VAR_CHICKEN_FESTIVAL_ACTIVE:
        save->event_state.chicken_festival_active = value;
        break;
    case VAR_COW_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.cow_festival_invitation_event_state = value;
        break;
    case VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED:
        save->event_state.cow_festival_player_entry_selected = value;
        break;
    case VAR_COW_FESTIVAL_ACTIVE:
        save->event_state.cow_festival_session_state = value;
        break;
    case VAR_FIREWORKS_FESTIVAL_ACTIVE:
        save->event_state.fireworks_festival_active = value;
        break;
    case VAR_FIREWORKS_FESTIVAL_PARTNER:
        save->event_state.fireworks_festival_partner = value;
        break;
    case VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.music_festival_invitation_event_state = value;
        break;
    case VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED:
        save->event_state.music_festival_player_performance_accepted = value;
        break;
    case VAR_MUSIC_FESTIVAL_ACTIVE:
        save->event_state.music_festival_active = value;
        break;
    case VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.harvest_festival_invitation_event_state = value;
        break;
    case VAR_HARVEST_FESTIVAL_ACTIVE:
        save->event_state.harvest_festival_active = value;
        break;
    case VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED:
        save->event_state.harvest_festival_contributed_ingredient_accepted = value;
        break;
    case VAR_HARVEST_FESTIVAL_SESSION_PHASE:
        save->event_state.harvest_festival_session_phase = value;
        break;
    case VAR_UNKNOWN_022:
        save->event_state.unknown_022 = value;
        break;
    case VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE:
        save->event_state.moon_viewing_festival_event_state = value;
        break;
    case VAR_FESTIVAL_MOON_VIEWING_PARTNER_INDEX:
        save->event_state.festival_moon_viewing_partner_index = value;
        break;
    case VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
        save->event_state.fall_festival_horse_race_invitation_event_state = value;
        break;
    case VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE:
        save->event_state.fall_festival_horse_race_festival_active = value;
        break;
    case VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.sheep_festival_invitation_event_state = value;
        break;
    case VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED:
        save->event_state.sheep_festival_player_entry_selected = value;
        break;
    case VAR_SHEEP_FESTIVAL_ACTIVE:
        save->event_state.sheep_festival_active = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_STATE:
        save->event_state.pumpkin_festival_may_treat_visit_state = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_STATE:
        save->event_state.pumpkin_festival_stu_treat_visit_state = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_STATE:
        save->event_state.pumpkin_festival_popuri_treat_visit_state = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE:
        save->event_state.pumpkin_festival_farmhouse_spouse_event_state = value;
        break;
    case VAR_UNKNOWN_SLOT_482:
        save->event_state.unknown_slot_482 = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_POPURI:
        save->event_state.winter_thanksgiving_gift_given_to_popuri = value;
        break;
    case VAR_UNKNOWN_SLOT_484:
        save->event_state.unknown_slot_484 = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ANN:
        save->event_state.winter_thanksgiving_gift_given_to_ann = value;
        break;
    case VAR_UNKNOWN_SLOT_486:
        save->event_state.unknown_slot_486 = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ELLI:
        save->event_state.winter_thanksgiving_gift_given_to_elli = value;
        break;
    case VAR_UNKNOWN_SLOT_488:
        save->event_state.unknown_slot_488 = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAREN:
        save->event_state.winter_thanksgiving_gift_given_to_karen = value;
        break;
    case VAR_UNKNOWN_SLOT_490:
        save->event_state.unknown_slot_490 = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_MARY:
        save->event_state.winter_thanksgiving_gift_given_to_mary = value;
        break;
    case VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE:
        save->event_state.winter_thanksgiving_farmhouse_spouse_gift_event_state = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAI:
        save->event_state.winter_thanksgiving_gift_given_to_kai = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_CLIFF:
        save->event_state.winter_thanksgiving_gift_given_to_cliff = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_DOCTOR:
        save->event_state.winter_thanksgiving_gift_given_to_doctor = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_RICK:
        save->event_state.winter_thanksgiving_gift_given_to_rick = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GRAY:
        save->event_state.winter_thanksgiving_gift_given_to_gray = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_WON:
        save->event_state.winter_thanksgiving_gift_given_to_won = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GOURMET:
        save->event_state.winter_thanksgiving_gift_given_to_gourmet = value;
        break;
    case VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE:
        save->event_state.starry_night_invitation_mail_delivery_event_state = value;
        break;
    case VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX:
        save->event_state.festival_starry_night_host_index = value;
        break;
    case VAR_STARRY_NIGHT_POPURI_INVITATION_HANDLED:
        save->event_state.starry_night_popuri_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED:
        save->event_state.starry_night_ann_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED:
        save->event_state.starry_night_elli_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_KAREN_INVITATION_HANDLED:
        save->event_state.starry_night_karen_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_MARY_INVITATION_HANDLED:
        save->event_state.starry_night_mary_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_KAI_INVITATION_HANDLED:
        save->event_state.starry_night_kai_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_CLIFF_INVITATION_HANDLED:
        save->event_state.starry_night_cliff_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_DOCTOR_INVITATION_HANDLED:
        save->event_state.starry_night_doctor_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_RICK_INVITATION_HANDLED:
        save->event_state.starry_night_rick_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED:
        save->event_state.starry_night_gray_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_POPURI_HOUSEHOLD_EVENT_STATE:
        save->event_state.starry_night_popuri_household_event_state = value;
        break;
    case VAR_STARRY_NIGHT_ANN_HOUSEHOLD_EVENT_STATE:
        save->event_state.starry_night_ann_household_event_state = value;
        break;
    case VAR_STARRY_NIGHT_ELLI_HOUSEHOLD_EVENT_STATE:
        save->event_state.starry_night_elli_household_event_state = value;
        break;
    case VAR_STARRY_NIGHT_KAREN_HOUSEHOLD_EVENT_STATE:
        save->event_state.starry_night_karen_household_event_state = value;
        break;
    case VAR_STARRY_NIGHT_MARY_HOUSEHOLD_EVENT_STATE:
        save->event_state.starry_night_mary_household_event_state = value;
        break;
    case VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE:
        save->event_state.starry_night_farmhouse_spouse_event_state = value;
        break;
    case VAR_STARRY_NIGHT_KAI_EVENT_STATE:
        save->event_state.starry_night_kai_event_state = value;
        break;
    case VAR_STARRY_NIGHT_CLIFF_EVENT_STATE:
        save->event_state.starry_night_cliff_event_state = value;
        break;
    case VAR_STARRY_NIGHT_DOCTOR_EVENT_STATE:
        save->event_state.starry_night_doctor_event_state = value;
        break;
    case VAR_STARRY_NIGHT_RICK_EVENT_STATE:
        save->event_state.starry_night_rick_event_state = value;
        break;
    case VAR_STARRY_NIGHT_GRAY_EVENT_STATE:
        save->event_state.starry_night_gray_event_state = value;
        break;
    case VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE:
        save->event_state.thomas_stocking_delivery_event_state = value;
        break;
    case VAR_THOMAS_STOCKING_GIFT_SELECTION:
        save->event_state.thomas_stocking_gift_selection = value;
        break;
    case VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE:
        save->event_state.new_years_eve_noodle_festival_event_state = value;
        break;
    case VAR_NEW_YEAR_SUNRISE_EVENT_STATE:
        save->event_state.new_year_sunrise_event_state = value;
        break;
    case VAR_NEW_YEAR_SUNRISE_SCENE_WRITE_MARKER:
        save->event_state.new_year_sunrise_scene_write_marker = value;
        break;
    case VAR_KAREN_INTRODUCTION_EVENT_STATE:
        save->event_state.karen_introduction_event_state = value;
        break;
    case VAR_POPURI_INTRODUCTION_EVENT_STATE:
        save->event_state.popuri_introduction_event_state = value;
        break;
    case VAR_ANN_INTRODUCTION_EVENT_STATE:
        save->event_state.ann_introduction_event_state = value;
        break;
    case VAR_MARY_INTRODUCTION_EVENT_STATE:
        save->event_state.mary_introduction_event_state = value;
        break;
    case VAR_ELLI_INTRODUCTION_EVENT_STATE:
        save->event_state.elli_introduction_event_state = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_LILLIA:
        save->event_state.recipe_learned_from_lillia = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_BARLEY:
        save->event_state.recipe_learned_from_barley = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_SAIBARA:
        save->event_state.recipe_learned_from_saibara = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_MANNA:
        save->event_state.recipe_learned_from_manna = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_BASIL:
        save->event_state.recipe_learned_from_basil = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_HARRIS:
        save->event_state.recipe_learned_from_harris = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_ELLEN:
        save->event_state.recipe_learned_from_ellen = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_SASHA:
        save->event_state.recipe_learned_from_sasha = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_DOCTOR:
        save->event_state.recipe_learned_from_doctor = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_CARTER:
        save->event_state.recipe_learned_from_carter = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_DOUG:
        save->event_state.recipe_learned_from_doug = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_KAI:
        save->event_state.recipe_learned_from_kai = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_GOTZ:
        save->event_state.recipe_learned_from_gotz = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_ZACK:
        save->event_state.recipe_learned_from_zack = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_CHEF:
        save->event_state.recipe_learned_from_chef = value;
        break;
    case VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX:
        save->event_state.tv_card_collector_chisato_episode_index = value;
        break;
    case VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX:
        save->event_state.tv_my_dear_princess_episode_index = value;
        break;
    case VAR_TV_DUELING_CHEFS_EPISODE_INDEX:
        save->event_state.tv_dueling_chefs_episode_index = value;
        break;
    case VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX:
        save->event_state.tv_fairy_and_me_his_story_episode_index = value;
        break;
    case VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX:
        save->event_state.tv_fairy_and_me_her_story_episode_index = value;
        break;
    case VAR_TV_AARON_CHANGES_EPISODE_INDEX:
        save->event_state.tv_aaron_changes_episode_index = value;
        break;
    case VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX:
        save->event_state.tv_mechabot_ultror_episode_index = value;
        break;
    case VAR_TV_MECHABOT_GENESIS_REMINDER_INDEX:
        save->event_state.tv_mechabot_genesis_reminder_index = value;
        break;
    case VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX:
        save->event_state.tv_star_lily_bandit_girl_episode_index = value;
        break;
    case VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX:
        save->event_state.tv_st_emerald_academy_episode_index = value;
        break;
    case VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX:
        save->event_state.tv_mine_research_group_episode_index = value;
        break;
    case VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX:
        save->event_state.tv_mineral_town_friends_profile_index = value;
        break;
    case VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS:
        save->event_state.tv_harvest_goddess_number_game_progress = value;
        break;
    case VAR_TV_FISHING_HOUR_SEGMENT_INDEX:
        save->event_state.tv_fishing_hour_segment_index = value;
        break;
    case VAR_GAMECUBE_LINK_VAN_DIALOGUE_PENDING:
        save->event_state.gamecube_link_van_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_DIALOGUE_PENDING:
        save->event_state.gamecube_link_lou_or_ruby_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_ELLEN_DIALOGUE_PENDING:
        save->event_state.gamecube_link_ellen_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_BARLEY_DIALOGUE_PENDING:
        save->event_state.gamecube_link_barley_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_RICK_DIALOGUE_PENDING:
        save->event_state.gamecube_link_rick_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING:
        save->event_state.gamecube_link_thomas_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_JEFF_DIALOGUE_PENDING:
        save->event_state.gamecube_link_jeff_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_CARTER_DIALOGUE_PENDING:
        save->event_state.gamecube_link_carter_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_GOTZ_DIALOGUE_PENDING:
        save->event_state.gamecube_link_gotz_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING:
        save->event_state.gamecube_link_harvest_sprites_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_PENDING:
        save->event_state.gamecube_link_thomas_cooking_record_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_HARRIS_MURREY_DIALOGUE_PENDING:
        save->event_state.gamecube_link_harris_murrey_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_CARTER_STRANGE_FOREST_CREATURE_DIALOGUE_PENDING:
        save->event_state.gamecube_link_carter_strange_forest_creature_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_STU_VALLEY_LIZARD_DIALOGUE_PENDING:
        save->event_state.gamecube_link_stu_valley_lizard_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_BASIL_TARTAN_DIALOGUE_PENDING:
        save->event_state.gamecube_link_basil_tartan_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_SASHA_HUGH_TRACK_RECORD_DIALOGUE_PENDING:
        save->event_state.gamecube_link_sasha_hugh_track_record_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_ZACK_TAKAKURA_DIALOGUE_PENDING:
        save->event_state.gamecube_link_zack_takakura_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_JEFF_CODY_DIALOGUE_PENDING:
        save->event_state.gamecube_link_jeff_cody_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_BARLEY_LAND_TURTLE_DIALOGUE_PENDING:
        save->event_state.gamecube_link_barley_land_turtle_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_LILLIA_CHIHUAHUA_DIALOGUE_PENDING:
        save->event_state.gamecube_link_lillia_chihuahua_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_DOUG_GRIFFIN_DIALOGUE_PENDING:
        save->event_state.gamecube_link_doug_griffin_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_MAY_MOVING_TEDDY_BEAR_DIALOGUE_PENDING:
        save->event_state.gamecube_link_may_moving_teddy_bear_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_61:
        save->event_state.gamecube_link_reserved_dialogue_pending_61 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_62:
        save->event_state.gamecube_link_reserved_dialogue_pending_62 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_63:
        save->event_state.gamecube_link_reserved_dialogue_pending_63 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_64:
        save->event_state.gamecube_link_reserved_dialogue_pending_64 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_65:
        save->event_state.gamecube_link_reserved_dialogue_pending_65 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_66:
        save->event_state.gamecube_link_reserved_dialogue_pending_66 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_67:
        save->event_state.gamecube_link_reserved_dialogue_pending_67 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_68:
        save->event_state.gamecube_link_reserved_dialogue_pending_68 = value;
        break;
    case VAR_GAMECUBE_LINK_VAN_ALBUM_UNLOCK_DIALOGUE_PENDING:
        save->event_state.gamecube_link_van_album_unlock_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_UPDATE_IN_PROGRESS:
        save->event_state.gamecube_link_update_in_progress = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPES_LEARNED:
        save->event_state.gamecube_link_lou_or_ruby_recipes_learned = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_REWARD_DIALOGUES_PENDING:
        save->event_state.gamecube_link_lou_or_ruby_reward_dialogues_pending = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPE_UNLOCKS_PENDING:
        save->event_state.gamecube_link_lou_or_ruby_recipe_unlocks_pending = value;
        break;
    case VAR_GAMECUBE_LINK_VAN_INTRODUCTION_AVAILABLE:
        save->event_state.gamecube_link_van_introduction_available = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_INTRODUCTION_AVAILABLE:
        save->event_state.gamecube_link_lou_or_ruby_introduction_available = value;
        break;
    case VAR_GAMECUBE_LINK_HUNDRED_MILLION_G_MILESTONE_RECORDED:
        save->event_state.gamecube_link_vacation_villa_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_VILLAGER_FRIENDSHIP_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_villagers_max_friendship_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ALL_CROPS_SHIPPED_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_crops_shipped_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_FARM_ANIMAL_AFFECTION_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_farm_animals_max_affection_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ALL_MINERALS_SHIPPED_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_minerals_shipped_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ALL_FISH_SPECIES_CAUGHT_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_fish_species_caught_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ONE_MILLION_STEPS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_one_million_steps_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_FIFTY_YEARS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_fifty_years_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_THOUSAND_FISH_CAUGHT_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_thousand_fish_caught_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_GOLDEN_LUMBER_ON_FARM_MILESTONE_RECORDED:
        save->event_state.gamecube_link_golden_lumber_on_farm_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_MOUNTAIN_AND_SEASIDE_COTTAGES_MILESTONE_RECORDED:
        save->event_state.gamecube_link_mountain_and_seaside_cottages_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_MYTHIC_TOOL_MILESTONE_RECORDED:
        save->event_state.gamecube_link_mythic_tool_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_FRISBEE_WINS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_frisbee_wins_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_FESTIVAL_HORSE_RACE_WINS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_festival_horse_race_wins_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_CHICKEN_FESTIVAL_WINS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_chicken_festival_wins_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_COW_FESTIVAL_WINS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_cow_festival_wins_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_SHEEP_FESTIVAL_WINS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_sheep_festival_wins_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE:
        save->event_state.gamecube_link_thomas_cooking_record_dialogue_stage = value;
        break;
    case VAR_GAMECUBE_LINK_LEVEL:
        save->event_state.gamecube_link_level = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_REFRIGERATOR_COLLECTED:
        save->event_state.jewel_of_truth_from_refrigerator_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_FESTIVAL_HORSE_RACE_PRIZE_EXCHANGE_COLLECTED:
        save->event_state.jewel_of_truth_from_festival_horse_race_prize_exchange_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_PURCHASED_FROM_WON:
        save->event_state.jewel_of_truth_purchased_from_won = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_CALENDAR_COLLECTED:
        save->event_state.jewel_of_truth_from_calendar_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_BOOKSHELF_COLLECTED:
        save->event_state.jewel_of_truth_from_bookshelf_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_HARVEST_GODDESS_MATH_QUIZ_COLLECTED:
        save->event_state.jewel_of_truth_from_harvest_goddess_math_quiz_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_DOG_HOUSE_COLLECTED:
        save->event_state.jewel_of_truth_from_dog_house_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_STREET_LAMP_COLLECTED:
        save->event_state.jewel_of_truth_from_street_lamp_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_WATER_TANK_COLLECTED:
        save->event_state.jewel_of_truth_from_water_tank_collected = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_player_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CHILD_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_child_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_takakura_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_romana_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_lumina_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_sebastian_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_wally_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_chris_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_hugh_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_grant_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_samantha_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_kate_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_galen_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nina_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_daryl_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_gustafa_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_cody_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_kassey_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_patrick_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_murrey_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_tim_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_lou_or_ruby_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nami_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_rock_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_griffin_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_muffy_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_carter_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_flora_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_vesta_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_marlin_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_celia_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_hardy_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_van_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_mooky_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nak_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nic_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_flak_profile_level = value;
        break;
    case VAR_GOLDEN_LUMBER_WAS_ON_FARM_AT_DAY_START:
        save->event_state.golden_lumber_was_on_farm_at_day_start = value;
        break;
    case VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY:
        save->event_state.harvest_goddess_offering_made_today = value;
        break;
    case VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE:
        save->event_state.harvest_goddess_offering_reward_cycle = value;
        break;
    case VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY:
        save->event_state.kappa_cucumber_offering_made_today = value;
        break;
    case VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE:
        save->event_state.kappa_cucumber_offering_reward_cycle = value;
        break;
    case VAR_CHURCH_CONFESSION_USED_TODAY:
        save->event_state.church_confession_used_today = value;
        break;
    case VAR_ENTERED_FARMHOUSE_TODAY:
        save->event_state.entered_farmhouse_today = value;
        break;
    case VAR_KAPPA_MARRIAGE_BLESSING_RECEIVED:
        save->event_state.kappa_marriage_blessing_received = value;
        break;
    case VAR_SHARED_CALLED_SCRIPT_ARGUMENT:
        save->event_state.shared_called_script_argument = value;
        break;
    case VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE:
        save->event_state.rick_and_karen_rival_wedding_routing_state = value;
        break;
    case VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE:
        save->event_state.popuri_and_kai_rival_wedding_routing_state = value;
        break;
    case VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE:
        save->event_state.mary_and_gray_rival_wedding_routing_state = value;
        break;
    case VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE:
        save->event_state.elli_and_doctor_rival_wedding_routing_state = value;
        break;
    case VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE:
        save->event_state.ann_and_cliff_rival_wedding_routing_state = value;
        break;
    case VAR_WEDDING_ANNIVERSARIES_ELAPSED:
        save->event_state.wedding_anniversaries_elapsed = value;
        break;
    case VAR_FESTIVAL_HORSE_RACE_POWER_BERRY_OBTAINED:
        save->event_state.festival_horse_race_power_berry_obtained = value;
        break;
    case VAR_FRISBEE_TOURNAMENT_POWER_BERRY_OBTAINED:
        save->event_state.frisbee_tournament_power_berry_obtained = value;
        break;
    case VAR_FRISBEE_TOURNAMENT_WINS:
        save->event_state.frisbee_tournament_wins = value;
        break;
    case VAR_FESTIVAL_HORSE_RACE_WINS:
        save->event_state.festival_horse_race_wins = value;
        break;
    case VAR_CHICKEN_FESTIVAL_WINS:
        save->event_state.chicken_festival_wins = value;
        break;
    case VAR_COW_FESTIVAL_WINS:
        save->event_state.cow_festival_wins = value;
        break;
    case VAR_SHEEP_FESTIVAL_WINS:
        save->event_state.sheep_festival_wins = value;
        break;
    case VAR_COOKING_FESTIVAL_WINS:
        save->event_state.cooking_festival_wins = value;
        break;
    case VAR_SHOP_PURCHASE_COUNT_CYCLIC:
        save->event_state.shop_purchase_count_cyclic = value;
        break;
    case VAR_QUEEN_OF_THE_NIGHT_OFFERINGS_TOWARD_PRESSED_FLOWER:
        save->event_state.queen_of_the_night_offerings_toward_pressed_flower = value;
        break;
    case VAR_HARVEST_GODDESS_ROCK_PAPER_SCISSORS_100_WIN_ACHIEVEMENT_RECORDED:
        save->event_state.harvest_goddess_rock_paper_scissors_100_win_achievement_recorded = value;
        break;
    case VAR_HARVEST_GODDESS_NUMBER_GUESSING_100_WIN_ACHIEVEMENT_RECORDED:
        save->event_state.harvest_goddess_number_guessing_100_win_achievement_recorded = value;
        break;
    case VAR_GOURMET_LUNCH_VISIT_OCCURRED_THIS_MONTH:
        save->event_state.gourmet_lunch_visit_occurred_this_month = value;
        break;
    case VAR_GOURMET_DINNER_VISIT_OCCURRED_THIS_MONTH:
        save->event_state.gourmet_dinner_visit_occurred_this_month = value;
        break;
    case VAR_WON_PURPLE_HEART_APPLE_MIXUP_EVENT_COMPLETED:
        save->event_state.won_purple_heart_apple_mixup_event_completed = value;
        break;
    case VAR_WON_APPLE_SHUFFLE_GAME_INTRODUCED:
        save->event_state.won_apple_shuffle_game_introduced = value;
        break;
    case VAR_UNKNOWN_SLOT_705:
        save->event_state.unknown_slot_705 = value;
        break;
    case VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED:
        save->event_state.won_item_selling_service_unlocked = value;
        break;
    case VAR_HUNDRED_QUESTION_QUIZ_SCORE_REWARD_RECEIVED:
        save->event_state.hundred_question_quiz_score_reward_received = value;
        break;
    case VAR_ALL_SEVEN_RINGS_COMPLETION_STATE:
        save->event_state.all_seven_rings_completion_state = value;
        break;
    case VAR_TV_FAIRY_AND_ME_HIS_STORY_COMPLETED:
        save->event_state.tv_fairy_and_me_his_story_completed = value;
        break;
    case VAR_TV_CARD_COLLECTOR_CHISATO_COMPLETED:
        save->event_state.tv_card_collector_chisato_completed = value;
        break;
    case VAR_TV_MY_DEAR_PRINCESS_COMPLETED:
        save->event_state.tv_my_dear_princess_completed = value;
        break;
    case VAR_TV_AARON_CHANGES_COMPLETED:
        save->event_state.tv_aaron_changes_completed = value;
        break;
    case VAR_TV_MECHABOT_ULTROR_COMPLETED:
        save->event_state.tv_mechabot_ultror_completed = value;
        break;
    case VAR_TV_MECHABOT_GENESIS_COMPLETED:
        save->event_state.tv_mechabot_genesis_completed = value;
        break;
    case VAR_TV_ST_EMERALD_ACADEMY_COMPLETED:
        save->event_state.tv_st_emerald_academy_completed = value;
        break;
    case VAR_TV_STAR_LILY_BANDIT_GIRL_COMPLETED:
        save->event_state.tv_star_lily_bandit_girl_completed = value;
        break;
    case VAR_TV_FAIRY_AND_ME_HER_STORY_COMPLETED:
        save->event_state.tv_fairy_and_me_her_story_completed = value;
        break;
    case VAR_GIRLS_SLEEP_OVER_EVENT_COMPLETED:
        save->event_state.girls_sleep_over_event_completed = value;
        break;
    case VAR_UNKNOWN_SLOT_697:
        save->event_state.unknown_slot_697 = value;
        break;
    case VAR_POPURI_COOKING_REQUEST_STATE:
        save->event_state.popuri_cooking_request_state = value;
        break;
    case VAR_ANN_COOKING_REQUEST_STATE:
        save->event_state.ann_cooking_request_state = value;
        break;
    case VAR_ELLI_COOKING_REQUEST_STATE:
        save->event_state.elli_cooking_request_state = value;
        break;
    case VAR_KAREN_COOKING_REQUEST_STATE:
        save->event_state.karen_cooking_request_state = value;
        break;
    case VAR_MARY_COOKING_REQUEST_STATE:
        save->event_state.mary_cooking_request_state = value;
        break;
    case VAR_FISH_POND_LARGE_FISH_COUNT:
        save->event_state.fish_pond_large_fish_count = value;
        break;
    case VAR_FISH_POND_MEDIUM_FISH_COUNT:
        save->event_state.fish_pond_medium_fish_count = value;
        break;
    case VAR_FISH_POND_SMALL_FISH_COUNT:
        save->event_state.fish_pond_small_fish_count = value;
        break;
    case VAR_ANNIVERSARY_RING_OBTAINED:
        save->event_state.anniversary_ring_obtained = value;
        break;
    case VAR_TEN_MILLION_STEPS_RING_OBTAINED:
        save->event_state.ten_million_steps_ring_obtained = value;
        break;
    case VAR_BIRTHDAY_RING_OBTAINED:
        save->event_state.birthday_ring_obtained = value;
        break;
    case VAR_WEDDING_RING_OBTAINED:
        save->event_state.wedding_ring_obtained = value;
        break;
    case VAR_MAILBOX_RING_OBTAINED:
        save->event_state.mailbox_ring_obtained = value;
        break;
    case VAR_STARRY_NIGHT_RING_OBTAINED:
        save->event_state.starry_night_ring_obtained = value;
        break;
    case VAR_WINTER_THANKSGIVING_RING_OBTAINED:
        save->event_state.winter_thanksgiving_ring_obtained = value;
        break;
    }

    int const stored = VarGet(variable_id);
    switch (variable_id) {
    case VAR_RICK_BLACK_HEART_EVENT_STATE:
    case VAR_RICK_PURPLE_HEART_EVENT_STATE:
    case VAR_RICK_BLUE_HEART_EVENT_STATE:
    case VAR_RICK_YELLOW_HEART_EVENT_STATE:
    case VAR_RICK_PROPOSAL_EVENT_STATE:
    case VAR_RICK_MARRIAGE_STATE:
    case VAR_RICK_NICKNAME_EVENT_STATE:
    case VAR_KAI_BLACK_HEART_EVENT_STATE:
    case VAR_KAI_PURPLE_HEART_EVENT_STATE:
    case VAR_KAI_BLUE_HEART_EVENT_STATE:
    case VAR_KAI_YELLOW_HEART_EVENT_STATE:
    case VAR_KAI_PROPOSAL_EVENT_STATE:
    case VAR_KAI_MARRIAGE_STATE:
    case VAR_KAI_NICKNAME_EVENT_STATE:
    case VAR_CLIFF_BLACK_HEART_EVENT_STATE:
    case VAR_CLIFF_PURPLE_HEART_EVENT_STATE:
    case VAR_CLIFF_BLUE_HEART_EVENT_STATE:
    case VAR_CLIFF_YELLOW_HEART_EVENT_STATE:
    case VAR_CLIFF_PROPOSAL_EVENT_STATE:
    case VAR_CLIFF_MARRIAGE_STATE:
    case VAR_CLIFF_NICKNAME_EVENT_STATE:
    case VAR_GRAY_BLACK_HEART_EVENT_STATE:
    case VAR_GRAY_PURPLE_HEART_EVENT_STATE:
    case VAR_GRAY_BLUE_HEART_EVENT_STATE:
    case VAR_GRAY_YELLOW_HEART_EVENT_STATE:
    case VAR_GRAY_PROPOSAL_EVENT_STATE:
    case VAR_GRAY_MARRIAGE_STATE:
    case VAR_GRAY_NICKNAME_EVENT_STATE:
    case VAR_DOCTOR_BLACK_HEART_EVENT_STATE:
    case VAR_DOCTOR_PURPLE_HEART_EVENT_STATE:
    case VAR_DOCTOR_BLUE_HEART_EVENT_STATE:
    case VAR_DOCTOR_YELLOW_HEART_EVENT_STATE:
    case VAR_DOCTOR_PROPOSAL_EVENT_STATE:
    case VAR_DOCTOR_MARRIAGE_STATE:
    case VAR_DOCTOR_NICKNAME_EVENT_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_1_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_2_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_3_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_4_STATE:
    case VAR_RICK_KAREN_WEDDING_EVENT_STATE:
    case VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE:
    case VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_1_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_2_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_3_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_4_STATE:
    case VAR_POPURI_KAI_WEDDING_EVENT_STATE:
    case VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE:
    case VAR_ANN_CLIFF_WEDDING_EVENT_STATE:
    case VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_1_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_2_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_3_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_4_STATE:
    case VAR_MARY_GRAY_WEDDING_EVENT_STATE:
    case VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE:
    case VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE:
    case VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE:
    case VAR_TV_SHOPPING_SHELF_DELIVERY_STATE:
    case VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_CARPET_DELIVERY_STATE:
    case VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE:
    case VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE:
    case VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_POT_DELIVERY_STATE:
    case VAR_TV_SHOPPING_MIXER_DELIVERY_STATE:
    case VAR_TV_SHOPPING_WHISK_DELIVERY_STATE:
    case VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_OVEN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE:
    case VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE:
    case VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE:
    case VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE:
    case VAR_KAI_ANNIVERSARY_EVENT_STATE:
    case VAR_KAI_ANNIVERSARY_MORNING_REMINDER_STATE:
    case VAR_CLIFF_ANNIVERSARY_EVENT_STATE:
    case VAR_CLIFF_ANNIVERSARY_MORNING_REMINDER_STATE:
    case VAR_DOCTOR_ANNIVERSARY_EVENT_STATE:
    case VAR_DOCTOR_ANNIVERSARY_MORNING_REMINDER_STATE:
    case VAR_RICK_ANNIVERSARY_EVENT_STATE:
    case VAR_RICK_ANNIVERSARY_MORNING_REMINDER_STATE:
    case VAR_GRAY_ANNIVERSARY_EVENT_STATE:
    case VAR_GRAY_ANNIVERSARY_MORNING_REMINDER_STATE:
    case VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_KAI_PREGNANCY_EVENT_STATE:
    case VAR_CLIFF_PREGNANCY_EVENT_STATE:
    case VAR_DOCTOR_PREGNANCY_EVENT_STATE:
    case VAR_RICK_PREGNANCY_EVENT_STATE:
    case VAR_GRAY_PREGNANCY_EVENT_STATE:
    case VAR_KAI_CHILDBIRTH_EVENT_STATE:
    case VAR_CLIFF_CHILDBIRTH_EVENT_STATE:
    case VAR_DOCTOR_CHILDBIRTH_EVENT_STATE:
    case VAR_RICK_CHILDBIRTH_EVENT_STATE:
    case VAR_GRAY_CHILDBIRTH_EVENT_STATE:
    case VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE:
    case VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE:
    case VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE:
    case VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE:
    case VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE:
    case VAR_KAI_CHILD_INJURY_EVENT_STATE:
    case VAR_CLIFF_CHILD_INJURY_EVENT_STATE:
    case VAR_DOCTOR_CHILD_INJURY_EVENT_STATE:
    case VAR_RICK_CHILD_INJURY_EVENT_STATE:
    case VAR_GRAY_CHILD_INJURY_EVENT_STATE:
    case VAR_BARLEY_FOAL_OFFER_EVENT_STATE:
    case VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE:
    case VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE:
    case VAR_UNKNOWN_001:
    case VAR_UNKNOWN_002:
    case VAR_FESTIVAL_DAY_ANNOUNCEMENT_EVENT_STATE:
    case VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE:
    case VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE:
    case VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE:
    case VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE:
    case VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE:
    case VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE:
    case VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE:
    case VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE:
    case VAR_UNKNOWN_003:
    case VAR_UNKNOWN_004:
    case VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE:
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE:
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE:
    case VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE:
    case VAR_UNKNOWN_005:
    case VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE:
    case VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE:
    case VAR_CLIFF_WINERY_EMPLOYMENT_STATUS:
    case VAR_DUKE_AND_MANNA_MISSING_JUICE_ARGUMENT_EVENT_STATE:
    case VAR_MANNA_FLATTERS_JEFF_EVENT_STATE:
    case VAR_BASIL_LETTER_ADVICE_EVENT_STATE:
    case VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE:
    case VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE:
    case VAR_ANNA_COOKING_LESSON_EVENT_STATE:
    case VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE:
    case VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE:
    case VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_STATE:
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE:
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE:
    case VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE:
    case VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_STATE:
    case VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE:
    case VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE:
    case VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE:
    case VAR_ELLEN_KNITS_STOCKING_EVENT_STATE:
    case VAR_UNKNOWN_006:
    case VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE:
    case VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE:
    case VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE:
    case VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE:
    case VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE:
    case VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE:
    case VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE:
    case VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE:
    case VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE:
    case VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE:
    case VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE:
    case VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE:
    case VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE:
    case VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE:
    case VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE:
    case VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE:
    case VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE:
    case VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE:
    case VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE:
    case VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE:
    case VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE:
    case VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE:
    case VAR_KAI_RETURN_GREETING_EVENT_STATE:
    case VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE:
    case VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE:
    case VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE:
    case VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE:
    case VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE:
    case VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE:
    case VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE:
    case VAR_WON_INTRODUCTION_EVENT_STATE:
    case VAR_WON_APPLE_CHALLENGE_EVENT_STATE:
    case VAR_WON_VASE_PURCHASE_EVENT_STATE:
    case VAR_VAN_INTRODUCTION_EVENT_STATE:
    case VAR_UNKNOWN_008:
    case VAR_UNKNOWN_009:
    case VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE:
    case VAR_UNKNOWN_010:
    case VAR_UNKNOWN_011:
    case VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE:
    case VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE:
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_MATCHMAKING_EVENT_STATE:
    case VAR_HARVEST_GODDESS_TEN_OFFERINGS_POWER_BERRY_STATE:
    case VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_STATE:
    case VAR_KAPPA_FIRST_CUCUMBER_OFFERING_STATE:
    case VAR_COLLECT_POWER_BERRY_EVENT_STATE:
    case VAR_KAPPA_MYSTIC_BERRY_REWARD_STATE:
    case VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE:
    case VAR_KAPPA_JEWEL_EXCHANGE_STATE:
    case VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE:
    case VAR_UNKNOWN_014:
    case VAR_UNKNOWN_015:
    case VAR_GOLDEN_LUMBER_ANGER_DIALOGUE_VARIANT_STATE:
    case VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE:
    case VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE:
    case VAR_JEWELS_OF_TRUTH_REWARD_STATE:
    case VAR_SHOOTING_STAR_WISH_EVENT_STATE:
    case VAR_UNKNOWN_017:
    case VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE:
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE:
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE:
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE:
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE:
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE:
    case VAR_KAPPA_PROPOSAL_EVENT_STATE:
    case VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE:
    case VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
    case VAR_KAPPA_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE:
    case VAR_KAPPA_PREGNANCY_EVENT_STATE:
    case VAR_KAPPA_CHILDBIRTH_EVENT_STATE:
    case VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_KAPPA_CHILD_INJURY_EVENT_STATE:
    case VAR_WON_PROPOSAL_EVENT_STATE:
    case VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE:
    case VAR_WON_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
    case VAR_WON_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE:
    case VAR_WON_PREGNANCY_EVENT_STATE:
    case VAR_WON_CHILDBIRTH_EVENT_STATE:
    case VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_WON_CHILD_INJURY_EVENT_STATE:
    case VAR_GOURMET_PROPOSAL_EVENT_STATE:
    case VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE:
    case VAR_GOURMET_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE:
    case VAR_GOURMET_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE:
    case VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE:
    case VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE:
    case VAR_GOURMET_PREGNANCY_EVENT_STATE:
    case VAR_GOURMET_CHILDBIRTH_EVENT_STATE:
    case VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_GOURMET_CHILD_INJURY_EVENT_STATE:
    case VAR_UNKNOWN_018:
    case VAR_UNKNOWN_019:
    case VAR_UNKNOWN_020:
    case VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE:
    case VAR_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
    case VAR_FESTIVAL_HORSE_RACE_FESTIVAL_SESSION_STATE:
    case VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_COOKING_FESTIVAL_ACTIVE:
    case VAR_COOKING_FESTIVAL_COMPLETED:
    case VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE:
    case VAR_FRISBEE_TOURNAMENT_SESSION_STATE:
    case VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_CHICKEN_FESTIVAL_ACTIVE:
    case VAR_COW_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_COW_FESTIVAL_ACTIVE:
    case VAR_FIREWORKS_FESTIVAL_ACTIVE:
    case VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_MUSIC_FESTIVAL_ACTIVE:
    case VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_HARVEST_FESTIVAL_ACTIVE:
    case VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE:
    case VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE:
    case VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE:
    case VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_SHEEP_FESTIVAL_ACTIVE:
    case VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_STATE:
    case VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_STATE:
    case VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_STATE:
    case VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE:
    case VAR_UNKNOWN_SLOT_482:
    case VAR_UNKNOWN_SLOT_484:
    case VAR_UNKNOWN_SLOT_486:
    case VAR_UNKNOWN_SLOT_488:
    case VAR_UNKNOWN_SLOT_490:
    case VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE:
    case VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE:
    case VAR_STARRY_NIGHT_POPURI_HOUSEHOLD_EVENT_STATE:
    case VAR_STARRY_NIGHT_ANN_HOUSEHOLD_EVENT_STATE:
    case VAR_STARRY_NIGHT_ELLI_HOUSEHOLD_EVENT_STATE:
    case VAR_STARRY_NIGHT_KAREN_HOUSEHOLD_EVENT_STATE:
    case VAR_STARRY_NIGHT_MARY_HOUSEHOLD_EVENT_STATE:
    case VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE:
    case VAR_STARRY_NIGHT_KAI_EVENT_STATE:
    case VAR_STARRY_NIGHT_CLIFF_EVENT_STATE:
    case VAR_STARRY_NIGHT_DOCTOR_EVENT_STATE:
    case VAR_STARRY_NIGHT_RICK_EVENT_STATE:
    case VAR_STARRY_NIGHT_GRAY_EVENT_STATE:
    case VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE:
    case VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE:
    case VAR_NEW_YEAR_SUNRISE_EVENT_STATE:
    case VAR_KAREN_INTRODUCTION_EVENT_STATE:
    case VAR_POPURI_INTRODUCTION_EVENT_STATE:
    case VAR_ANN_INTRODUCTION_EVENT_STATE:
    case VAR_MARY_INTRODUCTION_EVENT_STATE:
    case VAR_ELLI_INTRODUCTION_EVENT_STATE:
        if (stored != previous) {
            switch (stored) {
            case 1:
                if (scene != nullptr)
                    scene->ClearTalkWindowAndHud();
                save->event_state.RegisterEventVariable(variable_id);
                break;
            case 0:
            case 2:
                save->event_state.RemoveEventVariable(variable_id);
                break;
            }
        }
        break;
    }
}

bool CanStoreScriptTool(ScriptEngine * engine, u32 tool_id)
{
    ToolStack & stack =
        engine->save->farmer.held_tool;

    if (stack.IsEmpty())
        return true;

    if (stack.GetTool().GetId() == tool_id && stack.GetAmount() != 0x63)
        return true;

    if (engine->save->farmer.rucksack
            .GetAvailableSpaceForTool(tool_id) != 0)
        return true;

    if (engine->save->farm.farm_house
            .tool_chest.GetAvailableSpaceFor(tool_id) != 0)
        return true;

    return false;
}

EC bool CanStoreScriptFood(ScriptEngine * engine, u32 food_id)
{
    if (IsHeldItemEmpty(&engine->save->farmer.held_item))
        return true;
    if (engine->save->farmer.rucksack.GetEmptyItemSlotCount() != 0)
        return true;
    Fridge * fridge = engine->save->farm.farm_house.GetFridge();
    if (fridge != nullptr && fridge->GetAvailableSpaceFor(food_id) != 0)
        return true;
    return false;
}

EC bool CanStoreScriptArticle(ScriptEngine * engine, u32 article_id)
{
    if (IsHeldItemEmpty(&engine->save->farmer.held_item))
        return true;
    if (engine->save->farmer.rucksack.GetEmptyItemSlotCount() != 0)
        return true;
    Shelf * shelf = engine->save->farm.farm_house.GetShelf();
    if (shelf != nullptr && shelf->GetAvailableSpaceFor(article_id) != 0)
        return true;
    return false;
}

EC bool HasScriptArticle(ScriptEngine * engine, u32 article_id)
{
    HeldItem const & held = engine->save->farmer.held_item;
    if (!IsHeldItemEmpty(&held) && held.GetKind() == HELD_ITEM_KIND_ARTICLE) {
        Article article = held.GetArticle();
        bool matches = article.GetId() == article_id;
        if (matches)
            return true;
    }
    u32 slot = engine->save->farmer.rucksack.GetFirstSlotWithArticle(article_id);
    if (slot != static_cast<u32>(-1))
        return true;
    Shelf * shelf = engine->save->farm.farm_house.GetShelf();
    if (shelf != nullptr && shelf->GetFirstSlotWith(article_id) != slot)
        return true;
    return false;
}

EC bool HasScriptFood(ScriptEngine * engine, u32 food_id)
{
    HeldItem const & held = engine->save->farmer.held_item;
    if (!IsHeldItemEmpty(&held) && held.GetKind() == HELD_ITEM_KIND_FOOD) {
        Food food = GetHeldFood(&held);
        bool matches = food.GetId() == food_id;
        if (matches)
            return true;
    }
    u32 slot = engine->save->farmer.rucksack.GetFirstSlotWithFood(food_id);
    if (slot != static_cast<u32>(-1))
        return true;
    Fridge * fridge = engine->save->farm.farm_house.GetFridge();
    if (fridge != nullptr && fridge->GetFirstSlotWith(food_id) != slot)
        return true;
    return false;
}

EC bool HasScriptTool(ScriptEngine * engine, u32 tool_id)
{
    ToolStack const & stack = engine->save->farmer.held_tool;
    if (!stack.IsEmpty()) {
        Tool tool = stack.GetTool();
        bool matches = tool.GetId() == tool_id;
        if (matches)
            return true;
    }
    GameStateSaveImage * const & saved_state = engine->save;
    u32 slot = saved_state->farmer.rucksack.GetFirstSlotWithTool(tool_id);
    if (slot != static_cast<u32>(-1))
        return true;
    if (saved_state->farm.farm_house.tool_chest.GetFirstSlotWith(tool_id) != slot)
        return true;
    return false;
}

EC Animal * GetScriptAnimal(ScriptEngine * engine, i32 kind, i32 index)
{
    Animal * animal = nullptr;
    switch (kind) {
    case ANIMAL_KIND_HORSE:
        animal = engine->save->farm.GetHorse();
        break;
    case ANIMAL_KIND_COW:
        if (index < static_cast<i32>(engine->save->farm.barn.GetCapacity()))
            animal = engine->save->farm.barn.GetCow(index);
        break;
    case ANIMAL_KIND_SHEEP:
        if (index < static_cast<i32>(engine->save->farm.barn.GetCapacity()))
            animal = engine->save->farm.barn.GetSheep(index);
        break;
    case ANIMAL_KIND_CHICKEN:
        if (index < static_cast<i32>(engine->save->farm.coop.GetCapacity()))
            animal = engine->save->farm.coop.GetChicken(index);
        break;
    case ANIMAL_KIND_DOG:
        animal = &engine->save->dog;
        break;
    }
    return animal;
}

#include FOMT_TEXT_INCLUDE(script_engine.cc)
