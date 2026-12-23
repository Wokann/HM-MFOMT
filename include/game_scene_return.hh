#ifndef GAME_SCENE_RETURN_HH
#define GAME_SCENE_RETURN_HH

#include "game_scene.hh"
#include "new.hh"

struct GameStateSaveImage;

#pragma interface "game_scene_return.hh"

struct ReturnToGameScene : SceneTransition {
    ReturnToGameScene(GameStateSaveImage * image, GameSceneResumeRequest value);
    ReturnToGameScene(GameStateSaveImage * image, GameSceneResumeRequest const * value);
    virtual SceneOwner CreateScene();

    GameStateSaveImage * save;
    GameSceneResumeRequest request;
};

// Reserve the owner before copying the resume request into the return scene.
#define PREPARE_GAME_RETURN(owner, save_image, resume_kind) \
    GameSceneResumeRequest request(resume_kind); \
    void * storage = ::operator new(sizeof(ReturnToGameScene)); \
    GameStateSaveImage * image = (save_image); \
    SceneTransitionOwner owner(SceneTransitionOwner::Pending); \
    { \
        GameSceneResumeRequest copy; \
        copy = request; \
        ReturnToGameScene * scene = new (InPlace, storage) ReturnToGameScene(image, &copy); \
        owner.value = scene; \
    }

#pragma interface "game_scene.hh"

inline ReturnToGameScene::ReturnToGameScene(GameStateSaveImage * image, GameSceneResumeRequest value)
    : save(image), request(value) {}

inline ReturnToGameScene::ReturnToGameScene(GameStateSaveImage * image, GameSceneResumeRequest const * value)
    : save(image), request(*value) {}

#endif // GAME_SCENE_RETURN_HH
