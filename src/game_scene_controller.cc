#include "prelude.h"
#include "game_scene_controller.hh"
#pragma implementation "game_scene_controller_lifetimes.hh"
#include "game_scene_controller_lifetimes.hh"
#include "game_scene.hh"
#include "game_scene_return.hh"
#include "hardware_manager.hh"

GameSceneScriptController * gCurrentGameSceneScriptController;

SceneTransitionOwner GameSceneScriptController::Run()
{
    HardwareManagerOwner hardware;
    SceneOwner scene;
    if (is_new_game != 0)
    {
        GameSceneResumeRequest request(GameSceneResumeRequest::NEW_GAME);
        scene = new GameScene(save.get(), request);
    }
    else
    {
        GameSceneResumeRequest request(GameSceneResumeRequest::RESUME_FIELD);
        scene = new GameScene(save.get(), request);
    }
    SceneMain(scene);
    return SceneTransitionOwner();
}

GameSceneControllerActorRecord * GetSceneActorRecords(void)
{
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    return controller->actor_records;
}

GameSceneEventIconRecord * GetSceneEventIconRecords(void)
{
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    return controller->event_icon_records;
}

GameSceneScriptQueue<2> * GetHighPrioritySceneScriptQueue(void)
{
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    return &controller->queues.high_priority;
}

GameScenePreservedPlayerLocation * GetScenePreservedPlayerLocation(void)
{
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    return &controller->preserved_player_location;
}

u32 * GetCookingFestivalPlayerFoodIdAddress(void)
{
    return &gCurrentGameSceneScriptController->cooking_festival_player_food_id;
}

u32 GetSceneControllerConstant25(void)
{
    return 25;
}

ScriptEngine * GetSceneScriptEngine(void)
{
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    return &controller->script_engine;
}

GameSceneScriptController::~GameSceneScriptController()
{
    gCurrentGameSceneScriptController = nullptr;
}
