#ifndef GAME_SCENE_HH
#define GAME_SCENE_HH

#include "config.h"
#include "scene.hh"

// Memorial pieces are assembled by this scene and its save-image helper.
extern char const gText_AnimalMemorial_LineBreak[];
extern char const gText_AnimalMemorial_Continue[];
extern char const gText_AnimalMemorial_PageBreak[];
extern char const gText_AnimalMemorial_Header[];
extern char const gText_AnimalMemorial_FarmSuffix[];
extern char const gText_AnimalMemorial_PassedAway[];
extern char const gText_AnimalMemorial_NamesIntro[];
extern char const gText_AnimalMemorial_PrayerIntro[];
extern char const gText_AnimalMemorial_PrayerEnding[];
#if defined(BUGFIX) || defined(LANGUAGE_JP)
extern char const gText_AnimalMemorial_PassedNaturalLife[];
#endif
#if defined(LANGUAGE_US) && !defined(I18N)
extern char const gText_AnimalMemorial_Header_2[];
extern char const gText_AnimalMemorial_FarmSuffix_2[];
extern char const gText_AnimalMemorial_NamesIntro_2[];
extern char const gText_AnimalMemorial_HappyLife[];
extern char const gText_AnimalMemorial_NaturalDeathBlessing[];
#endif

struct GameSceneState;
struct GameStateSaveImage;
// The town-map return packet stores a byte flag, a 16-bit map field and
// signed coordinates. Its natural padding remains untouched when unused.
struct GameSceneTownMapSelection {
    bool has_selection;
    u32 map : 16;
    i16 x;
    i16 y;
};

// The return transition and the native GameScene constructor copy this whole
// three-word record. Shop commands initialize only kind.
struct GameSceneResumeRequest {
    enum Kind {
        NEW_GAME = 0,
        RESUME_FIELD = 1,
#if defined(ROM_REGION_US)
        DEFAULT_SCENE_ENTRY,
#endif
        RESUME_DIARY_MENU,
        RESUME_RUCKSACK_MENU,
        RESUME_TOWN_MAP_MENU,
        RESUME_FARM_MAP_MENU,
        RESUME_FARM_STATUS_MENU,
        RESUME_RECORDS_MENU,
        RESUME_HELP_MENU,

        AFTER_SUPERMARKET_SHOP,
        AFTER_SUPERMARKET_PURCHASE,
        AFTER_WON_SHOP,
        AFTER_CARPENTER_SHOP,
        AFTER_BLACKSMITH_SHOP,
        AFTER_CLINIC_SHOP,
        AFTER_BEACH_CAFE_SHOP,
        AFTER_YODEL_RANCH_SHOP,
        AFTER_WINERY_SHOP,
        AFTER_INN_SHOP,
        AFTER_POULTRY_FARM_SHOP,
        AFTER_UNUSED_SHOP,
        AFTER_SPECIAL_MERCHANT_SHOP,

        AFTER_GIFT_WRAPPING,
        AFTER_REFERENCE_PAGE,
        AFTER_CALENDAR,
        AFTER_TOOL_CHEST,
        AFTER_REFRIGERATOR,
        AFTER_SHELF,
        AFTER_CLOCK,
        AFTER_COOKING_MENU,
        AFTER_RECIPE_LIST,

        AFTER_GAMECUBE_LINK,
        AFTER_HARVEST_SPRITE_ANIMAL_CARE_MINIGAME,
        AFTER_HARVEST_SPRITE_HARVESTING_MINIGAME,
        AFTER_HARVEST_SPRITE_WATERING_MINIGAME,
        AFTER_CHICKEN_FESTIVAL_CONTEST,
        AFTER_HORSE_RACE,
        AFTER_HORSE_RACE_MEDAL_EXCHANGE,
        AFTER_FRISBEE_GAME,
        AFTER_FRISBEE_SCOREBOARD,
        AFTER_FARM_INHERITANCE_FLASHBACK,
        AFTER_TOWN_MAP,
        AFTER_RUCKSACK_MENU,
        AFTER_NAME_ENTRY,
        AFTER_FESTIVAL_ANIMAL_SELECTION,
        AFTER_STAFF_CREDITS,
        AFTER_FARMING_TUTORIAL,
    };
    i32 kind;
    union {
        u8 payload_bytes[8];
        GameSceneTownMapSelection town_map_selection;
        i32 gamecube_link_result;
        bool harvest_sprite_minigame_succeeded;
        bool chicken_festival_won;
        i32 festival_animal_index;  // Original livestock slot, or -1 on cancellation.
    };

    // The returning scene writes the payload for its request kind.
    GameSceneResumeRequest() {}
    explicit GameSceneResumeRequest(i32 value) : kind(value) {}
    GameSceneResumeRequest(GameSceneResumeRequest const & other)
    {
        *this = other;
    }

};

struct GameSceneScriptRequest;
struct GameSceneBgmSettings;
struct GameSceneSongPlayerPool;
struct GameTime;
struct RucksackItem;
struct FishingCatchResult;
struct HardwareSpriteBufferState;

#pragma interface "game_scene.hh"

enum RandomMealSlot {
    RANDOM_MEAL_RICE_BALL,
    RANDOM_MEAL_BREAD,
    RANDOM_MEAL_FIRST_RECIPE,
};

struct GameScene : AScene {
    GameScene(GameStateSaveImage * image, GameSceneResumeRequest const & request);
#if defined(ROM_REGION_US)
    explicit GameScene(GameStateSaveImage * image);
#endif
    virtual ~GameScene();
    virtual SceneTransitionOwner Run();

    GameSceneState * state;

    void SetEntityPosition(u32 id, i32 x, i32 y, u32 facing);
    void RelocateEntityToMap(i32 entity_id, u32 map, i32 x, i32 y, u32 facing);
    i32 GetEntityX(u32 id);
    i32 GetEntityY(u32 id);
    void SetEntityFacing(u32 id, u32 facing);
    u32 GetEntityFacing(u32 id);
    u32 GetEntityMapId(u32 id);
    void SetEntitySpritePriority(u32 id, u32 priority);
    void MoveEntityXTo(u32 id, u32 target, i32 speed_q16);
    void MoveEntityYTo(u32 id, u32 target, i32 speed_q16);
    void WaitForEntityMovement(u32 id);
    void SetEntityAnimation(u32 id, u32 animation);
    void IgnoreScriptArgument(i32 unused_value);
    void MoveEntityOffMap(u32 id);
    void ShowHarvestSpriteEffectAtOffset(u32 id, i32 delta_x, i32 delta_y);
    void ShowEntityEmote(u32 id, u32 effect, u32 persistent);
    void HideEntityEmote(u32 id);
    void SetEntityAuxRenderProfile(u32 id, u32 profile);
    void ChangeMap(u32 map, i32 x, i32 y);
    void PanCameraTo(i32 x, i32 y, u32 speed);
    void WaitForCameraMovement();
    void PlayBGM(i32 mode, u32 sequence, GameSceneBgmSettings const & settings);
    void StopBGM();
    void PlaySoundSequence(i32 mode, u32 sequence);
    void StopAllSoundSequences();
    void OpenSupermarketShop();
    void OpenSupermarketPurchase(i32 item);
    void OpenBeachCafeShop();
    void OpenYodelRanchShop();
    void OpenWineryShop();
    void OpenInnShop();
    void OpenPoultryFarmShop();
    void OpenVanShop();
    void OpenGiftWrappingMenu();
    void ShowReferencePage(i32 page_id);
    void OpenBookList();
    void OpenLetterList();
    void OpenCalendar();
    void OpenToolChest();
    void OpenRefrigerator();
    void OpenShelf();
    void OpenDiary();
    void OpenCookingMenu();
    void OpenRecipeList();
    void RunGameCubeLink();
    void StartFarmInheritanceFlashback();
    void OpenRucksackMenu();
    void OpenTownMap(u8 allow_teleport);
    void SelectFestivalAnimal(i32 kind);
    void RunStaffCredits();
    void OpenFarmingTutorial(i32 kind);
    void OpenNameEntry(i32 kind, i32 target_index);
    void FlashScreenColor(u32 color);
    void RebuildMapEntitiesForNewDay();
    void RunHarvestSpriteAnimalCareMinigame(i32 sprite_id);
    void RunHarvestSpriteHarvestingMinigame(i32 sprite_id);
    void RunHarvestSpriteWateringMinigame(i32 sprite_id);
    void OpenWonShop();
    void OpenCarpenterShop();
    void OpenBlacksmithShop();
    void OpenClinicShop();
    void OpenTalkWindow();
    void OpenTalkWindowWithoutPortrait();
    void ClearTalkWindowAndHud();
    void CloseTalkWindow();
    void ShowTalkMessage(char const * text, u32 rate);
    void TalkTelevisionMessage(char const * text);
    void TalkSetNameplateCharacter(u32 id);
    void TalkSetNameplateText(char const * text);
    void TalkClearNameplate();
    void TalkSetPortrait(u32 id);
    void TalkClearPortrait();
    void TalkShowHeartIndicator(u32 id);
    void TalkHideHeartIndicator();
    void ShowTalkPromptChoices(char const * prompt, char const * first, char const * second,
        char const * third, char const * fourth);
    void ShowTalkChoices(char const * first, char const * second, char const * third,
        char const * fourth, char const * fifth, char const * sixth);
    void FadeScreen(u32 style, i32 speed, bool fade_out, bool call_scene_hook);
    void TextVariableSetNumber(u32 slot, i32 value);
    void TextVariableSetString(u32 slot, char const * text);
    void TextVariableSetNumberFieldWidth(u32 slot, i32 value, u32 width);
    void JumpToScript(i32 script_id, i32 context_value);
    void QueueScript(GameSceneScriptRequest const & request, i32 priority);
    void WaitFrames(i32 frames);
    // The native command borrows the script VM's packed hour/minute value.
    void SetGameTime(GameTime const & time);
    void RunChickenFestivalContest();
    void RunHorseRace(i32 mode);
    void OpenHorseRaceMedalExchange();
    void RunFrisbeeGame(bool contest);
    void ShowFrisbeeScoreboard();
    void PrepareToolChestMenuTransition();
    void RestoreAfterToolChestMenu();
    void PrepareCookingMenuTransition();
    void RestoreAfterCookingMenu();
    void PrepareRecipeMenuTransition();
    void RestoreAfterRecipeMenu();
    void RefreshBarnFeedTrough(i32 trough);
    void RefreshChickenFeedTrough(i32 trough);
    void StartShipmentBoxDepositAnimation();
    bool IsPlayerRidingHorse();
    bool TryShipPlayerHeldItem();
    bool SetPlayerHeldItem(RucksackItem const & item, bool wrapped);
    bool GivePlayerBasket();
    void ThrowPlayerHeldItem();
    void UsePlayerHeldItem();
    void ClearPlayerHeldItem();
    i32 RemoveRecordPlayerAlbum();
    i32 SwapRecordPlayerAlbum(i32 article);
    void SetEntityEventScript(u32 entity_id, i32 script_id);
    void ClearEntityEventScript(u32 entity_id);
    void SetTelevisionProgram(i32 program);
    void EndTelevisionProgram();
    void EnableScriptedNpcControl();
    void DisableScriptedNpcControl();
    void LightFireplaceAtLocation(i32 map);
    void SetVaseArticleId(i32 article);
    void BeginEggIncubation(i32 incubator);
    void RefreshAllNpcSchedules();
    void ChangePlayerStaminaAndFatigue(i32 stamina_delta, i32 fatigue_delta);
    void CreateFarmHorse(i32 skip_creation, i32 age_stage, i32 map, i32 x, i32 y);
    void RemoveFarmHorse(i32 skip_removal, i32 unused_value);
    i32 GetInteractingAnimalIndex();
    bool IsPlayerHoldingTool();
    void BeginHoldingActorGraphic(i32 animation_id);
    void ObtainPowerBerry();
    void ObtainMysticBerry();
    bool IsHarvestSpriteDailyWorkComplete(i32 sprite_id);
    i32 GetPresentedItemKind();
    i32 GetPresentedItemId();
    i32 IsPresentedItemGiftWrapped();
    FishingCatchResult const * GetCaughtFish();
    bool IsBackgroundMusicActive();
    void StartWorldBackgroundMusic();
    // Returns whether a fade was requested; it does not wait for completion.
    bool FadeOutBackgroundMusic();
    void CreatePlayerChildEntity();
    void SetContestAnimal(i32 animal_kind, i32 animal_index);
    void ClearContestAnimal(i32 animal_kind);
    i32 GetContestAnimalIndex(i32 animal_kind);
    void OpenDoor(i32 door_index);
    void CloseDoor(i32 door_index);
    void RedrawRucksackShelfAfterPurchase();
    void RedrawBlueFeatherShelfAfterPurchase();
    void RefreshFarmhouseStocking();
    void CreateNewYearSunriseEffect();
    void PlayNewYearSunriseEffect();
    void DestroyNewYearSunriseEffect();
    void PlayStarSparkleEffect();
    void EnterHotSpringBathingState();
    void ExitHotSpringBathingState();
    void RefreshEntity(i32 entity_id);
    void RemoveEntity(i32 entity_id);
    void PreservePlayerLocationForNextDay();
    void ClearPreservedPlayerLocation();
    i32 GetPreservedPlayerMapId();
    void EatRandomMeal();
    void PreparePlayerForScriptedAnimation();
    void RestorePlayerAfterScriptedAnimation();
    void CreateEventIcon(i32 slot, i32 x, i32 y, i32 priority, i32 icon_id);
    void RemoveEventIcon(i32 slot);
    void SetPlayerActorUpdateSuspended(i32 suspended);
    void ShowPlayerHoldingTool(i32 tool_id);
    void CureAllSickLivestock();
};

EXTERN_C

void RemoveLivestockDeadFromNeglect(GameScene * scene);
void RemoveNaturallyDeadLivestock(GameScene * scene);
void UpdateGameSceneHardwareFrame(GameSceneState * state, HardwareSpriteBufferState * buffer);
GameSceneSongPlayerPool & GetSceneSongPlayerPool(GameScene & scene);

EXTERN_C_END

#endif // GAME_SCENE_HH
