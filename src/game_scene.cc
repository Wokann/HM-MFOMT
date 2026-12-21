#include "game_scene.hh"
#include "hardware_manager.hh"
#include "hardware_context.hh"
#include "gbaio.h"

#include "game_scene_state.hh"
#include "game_scene_controller.hh"

void UpdateGameSceneHardwareFrame(GameSceneState * state, HardwareSpriteBufferState * buffer)
{
    HardwareDisplayCommand display(&state->display);
    HardwareSpriteBufferCommand sprite(buffer);
    HardwareDmaQueueCommand dma(&state->dma_queue);
    HardwareLinkedList commands;

    commands.Append(&state->links);
    commands.Append(&display);
    commands.Append(&dma);
    commands.Append(&sprite);

    HardwareManagerOwner * manager = &state->manager;
    GetHardwareManagerFrameCommands(manager)->Append(&commands);
    WaitForHardwareVBlank(manager);
    GetHardwareManagerFrameCommands(manager)->Remove(&commands);

    // The temporary list and commands unlink in reverse construction order.
}

GameScene::GameScene(GameStateSaveImage * image, GameSceneResumeRequest const & request)
{
    GameSceneState * core = new GameSceneState(this, image, request);
    u16 status = core->display.registers.status;
    status |= 8;
    core->display.registers.status = status;
    REG_DISPSTAT = status;
    state = core;
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    controller->script_engine.SetScene(this);
}


#if defined(REGION_US)
GameScene::GameScene(GameStateSaveImage * image)
{
    GameSceneState * core = new GameSceneState(this, image, GameSceneResumeRequest(2));
    u16 status = core->display.registers.status;
    status |= 8;
    core->display.registers.status = status;
    REG_DISPSTAT = status;
    state = core;
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    controller->script_engine.SetScene(this);
}
#endif

GameScene::~GameScene()
{
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    controller->script_engine.ClearScene();
    delete state;
}

SceneTransitionOwner GameScene::Run()
{
    return RunGameSceneState(state);
}
