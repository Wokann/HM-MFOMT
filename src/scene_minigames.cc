#pragma implementation "scene_minigames.cc"
#include "constants/entities.h"
#include "prelude.h"
#include "scene_minigames.hh"
#include "game_scene.hh"
#include "game_state.hh"
#include "game_scene_return.hh"
#include "scene_animal_care_minigame.hh"
#include "scene_harvesting_minigame.hh"
#include "scene_watering_minigame.hh"
#include "scene_chicken_festival.hh"
#include "time_of_day.hh"

SceneTransitionOwner ChickenFestivalContestScene::Run()
{
    i32 index = save->farm.coop.GetContestAnimalIndex();
    if (index == -1)
        return SceneTransitionOwner(continuation);

    // Keep the scene in r6 so r7 can hold the name and then the festival.
    Chicken * chicken;
    do {
        chicken = save->farm.coop.GetChicken(index);
    } while (0);
    if (chicken == nullptr)
        return SceneTransitionOwner(continuation);

    ChickenFestivalEntrant entrant;
    entrant.year = save->clock.calendar.GetYear(200);
    entrant.name = chicken->GetName();
    entrant.affection = chicken->GetAffection();
    entrant.outfit_color = GetFarmerOutfitColor(save->farmer);

    ChickenFestivalMinigameScene festival(entrant);
    festival.Run();
    if (festival.HasWon())
        chicken->SetFestivalWinner();
    static_cast<ReturnToGameScene *>(continuation.get())->request.chicken_festival_won = festival.HasWon();

    return SceneTransitionOwner(continuation);
}

SceneTransitionOwner HarvestSpriteAnimalCareScene::Run()
{
    HarvestSpriteAnimalCareSetup setup;
    switch (sprite_id)
    {
    case ENTITY_STAID: setup.sprite_variant = SPRITE_GAME_STAID; break;
    case ENTITY_NAPPY: setup.sprite_variant = SPRITE_GAME_NAPPY; break;
    case ENTITY_BOLD: setup.sprite_variant = SPRITE_GAME_BOLD; break;
    case ENTITY_CHEF: setup.sprite_variant = SPRITE_GAME_CHEF; break;
    case ENTITY_AQUA: setup.sprite_variant = SPRITE_GAME_AQUA; break;
    case ENTITY_HOGGY: setup.sprite_variant = SPRITE_GAME_HOGGY; break;
    case ENTITY_TIMID: setup.sprite_variant = SPRITE_GAME_TIMID; break;
    }
    HarvestSprite * sprite = save->npcs.GetHarvestSpriteByCharacterId(sprite_id);
    setup.experience = sprite->GetMinigameExperience(HARVEST_SPRITE_TASK_ANIMALS);
    HarvestSpriteAnimalCareUiScene ui(setup);
    ui.Run();
    bool succeeded = ui.Succeeded();
    sprite->SetPlayedMinigame(HARVEST_SPRITE_TASK_ANIMALS, succeeded);
    static_cast<ReturnToGameScene *>(continuation.get())->request.harvest_sprite_minigame_succeeded = succeeded;
    save->UpdateAnimalCareMinigameRecord(ui.GetScore());
    return SceneTransitionOwner(continuation.release());
}

SceneTransitionOwner HarvestSpriteHarvestingScene::Run()
{
    HarvestSpriteHarvestingSetup setup;
    switch (sprite_id)
    {
    case ENTITY_STAID: setup.sprite_variant = SPRITE_GAME_STAID; break;
    case ENTITY_NAPPY: setup.sprite_variant = SPRITE_GAME_NAPPY; break;
    case ENTITY_BOLD: setup.sprite_variant = SPRITE_GAME_BOLD; break;
    case ENTITY_CHEF: setup.sprite_variant = SPRITE_GAME_CHEF; break;
    case ENTITY_AQUA: setup.sprite_variant = SPRITE_GAME_AQUA; break;
    case ENTITY_HOGGY: setup.sprite_variant = SPRITE_GAME_HOGGY; break;
    case ENTITY_TIMID: setup.sprite_variant = SPRITE_GAME_TIMID; break;
    }
    HarvestSprite * sprite = save->npcs.GetHarvestSpriteByCharacterId(sprite_id);
    setup.experience = sprite->GetMinigameExperience(HARVEST_SPRITE_TASK_HARVEST);
    HarvestSpriteHarvestingUiScene ui(setup);
    ui.Run();
    bool succeeded = ui.Succeeded();
    sprite->SetPlayedMinigame(HARVEST_SPRITE_TASK_HARVEST, succeeded);
    static_cast<ReturnToGameScene *>(continuation.get())->request.harvest_sprite_minigame_succeeded = succeeded;
    save->UpdateHarvestingMinigameRecord(ui.GetScore());
    return SceneTransitionOwner(continuation.release());
}

SceneTransitionOwner HarvestSpriteWateringScene::Run()
{
    HarvestSpriteWateringSetup setup;
    switch (sprite_id)
    {
    case ENTITY_STAID: setup.sprite_variant = SPRITE_GAME_STAID; break;
    case ENTITY_NAPPY: setup.sprite_variant = SPRITE_GAME_NAPPY; break;
    case ENTITY_BOLD: setup.sprite_variant = SPRITE_GAME_BOLD; break;
    case ENTITY_CHEF: setup.sprite_variant = SPRITE_GAME_CHEF; break;
    case ENTITY_AQUA: setup.sprite_variant = SPRITE_GAME_AQUA; break;
    case ENTITY_HOGGY: setup.sprite_variant = SPRITE_GAME_HOGGY; break;
    case ENTITY_TIMID: setup.sprite_variant = SPRITE_GAME_TIMID; break;
    }
    HarvestSprite * sprite = save->npcs.GetHarvestSpriteByCharacterId(sprite_id);
    setup.experience = sprite->GetMinigameExperience(HARVEST_SPRITE_TASK_WATER);
    HarvestSpriteWateringUiScene ui(setup);
    ui.Run();
    bool succeeded = ui.Succeeded();
    sprite->SetPlayedMinigame(HARVEST_SPRITE_TASK_WATER, succeeded);
    static_cast<ReturnToGameScene *>(continuation.get())->request.harvest_sprite_minigame_succeeded = succeeded;
    save->UpdateWateringMinigameRecord(ui.GetScore());
    return SceneTransitionOwner(continuation.release());
}
