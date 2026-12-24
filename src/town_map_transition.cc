#include "town_map_transition.hh"
#include "town_map.hh"
#include "game_scene.hh"
#include "game_scene_return.hh"
#include "game_state.hh"

SceneOwner TownMapTransition::CreateScene()
{
    bool allow_teleport = false;
    if (mode == TOWN_MAP_TELEPORT)
        allow_teleport = true;
    SceneTransition * next = result.release();
    return SceneOwner(new TownMapUiScene(save, SceneTransitionOwner(next), allow_teleport));
}

SceneOwner TownMapReturnTransition::CreateScene()
{
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_TOWN_MAP);
    switch (mode) {
    case TOWN_MAP_FROM_FIELD:
        request = GameSceneResumeRequest(GameSceneResumeRequest::RESUME_FIELD);
        break;
    case TOWN_MAP_FROM_MENU:
        request = GameSceneResumeRequest(GameSceneResumeRequest::RESUME_TOWN_MAP_MENU);
        break;
    case TOWN_MAP_TELEPORT:
        request.town_map_selection.has_selection = has_selection;
        if (has_selection) {
            request.town_map_selection.map = location.map;
            request.town_map_selection.x = location.x;
            request.town_map_selection.y = location.y;
        }
        break;
    }
    return SceneOwner(new GameScene(save, request));
}
