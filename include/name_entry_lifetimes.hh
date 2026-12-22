#ifndef NAME_ENTRY_LIFETIMES_HH
#define NAME_ENTRY_LIFETIMES_HH

#include "prelude.h"
#include "scene.hh"

struct GameStateSaveImage;

#pragma interface "name_entry_lifetimes.hh"

// Run edits the selected saved name; cleanup owns only the continuation.
struct SavedNameEntryScene : AScene {
    SavedNameEntryScene(SceneTransitionOwner next, GameStateSaveImage * image,
        i32 input_kind, u8 index);
    virtual SceneTransitionOwner Run();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 kind;
    u8 target_index;
};



#endif // NAME_ENTRY_LIFETIMES_HH
