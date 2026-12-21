#ifndef GAME_SCENE_STATE_HH
#define GAME_SCENE_STATE_HH

#include "game_scene.hh"
#include "hardware_manager.hh"
#include "hardware_display_state.hh"
#include "hardware_context.hh"

struct GameStateSaveImage;

struct GameSceneState {
    GameStateSaveImage * GetSave() const { return save; }
    HardwareDmaQueue dma_queue;
    HardwareDisplayState display;
    HardwareManagerOwner manager;
    HardwareLinkedList links;
    GameScene * scene;
    GameStateSaveImage * save;
};

extern char const gText_LoadError[];
extern char const gText_LoadErrorFallbackNone[];
extern char const gText_HelpMenu_Crops[];
extern char const gText_HelpMenu_Animals[];
extern char const gText_HelpMenu_UsefulTips[];
extern char const gText_HelpMenu_Exit[];

#endif // GAME_SCENE_STATE_HH
