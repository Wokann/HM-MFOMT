#ifndef NEW_GAME_IDENTITY_HH
#define NEW_GAME_IDENTITY_HH

#include "scene.hh"
#include "unknown_types.hh"

#pragma interface "new_game_identity.hh"
struct NewGameIdentityCore;

struct NewGameIdentityScene : AScene {
    NewGameIdentityScene(char const * player_name, GameDate birthday,
        char const * farm_name, char const * dog_name);
    virtual ~NewGameIdentityScene();
    virtual SceneTransitionOwner Run();
    u8 GetConfirmed() const;
    NewGameIdentityCore * core;
};

#endif // NEW_GAME_IDENTITY_HH
