#ifndef FARMING_TUTORIAL_HH
#define FARMING_TUTORIAL_HH
#include "farming_tutorial_scene_base.hh"
#include "smart_ptr.hh"

#include "hardware_context.hh"
#include "script_engine.hh"
#include "game_scene.hh"
#include "game_scene_state.hh"
#include "farming_tutorial_world.hh"
#include "farming_tutorial_script.hh"

#pragma interface "farming_tutorial.hh"

enum FarmingTutorialScriptState {
    TUTORIAL_RUN_SCRIPT = 0,
    TUTORIAL_SKIP_FADE_OUT = 1,
    TUTORIAL_WAIT_WINDOW_OPEN = 2,
    TUTORIAL_WAIT_WINDOW_CLOSE = 3,
    TUTORIAL_WAIT_MESSAGE = 4,
    TUTORIAL_WAIT_FADE_OUT = 5,
    TUTORIAL_WAIT_FADE_IN = 6,
    TUTORIAL_WAIT_CHOICE = 7,
    TUTORIAL_WAIT_FRAMES = 8,
    TUTORIAL_WAIT_ENTITY_MOVEMENT = 9,
    TUTORIAL_WAIT_CAMERA_MOVEMENT = 10,
    TUTORIAL_WAIT_PLAYER_ACTION = 11,
};

struct FarmingTutorialScene : FarmingTutorialSceneBase, HardwareContext, AScriptEngine {
    FarmingTutorialScene(SceneTransitionOwner next, i32 value);
    virtual SceneTransitionOwner Run();
    virtual int OnCall(int id);
    virtual ~FarmingTutorialScene();
    void Push(i32 value);

    SceneTransitionOwner continuation;
    // Run indexes gFarmingTutorialScriptIds before the event script table.
    i32 kind;
    u32 script_state;
    SmartPtr<FarmingTutorialWorldBase> game_object;
    GameSceneTalkWindowOwner talk_window;
    SmartPtr<HardwareBlendController> screen_blend;
    HardwareMusicPlayerSlot music_player_0;
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_2;
    HardwareMusicPlayerSlot music_player_3;
    HardwareMusicPlayerSlot music_player_4;
    GameSceneSongPlayerPool song_players;
    u16 wait_frames;
    AActorEntity * waiting_entity;
    u8 world_hidden;
    u8 fade_to_black;
};

#endif
