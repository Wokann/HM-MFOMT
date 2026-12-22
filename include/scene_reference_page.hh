#ifndef SCENE_REFERENCE_PAGE_HH
#define SCENE_REFERENCE_PAGE_HH

#include "scene.hh"
#include "smart_ptr.hh"

struct GameStateSaveImage;

// The list initializer reads 32-bit source slots before storing each low
// halfword in the active Library entry list.
extern u32 const gReferencePageInitialEntryIds[];

// The native selector uses two fixed fields: 9 encoded bytes in JP,
// 12 in the overseas versions, including the C string terminator.
enum {
#if defined(REGION_JP)
    REFERENCE_PAGE_MENU_WIDTH = 9,
#elif defined(REGION_US)
    REFERENCE_PAGE_MENU_WIDTH = 12,
#endif
};
extern char const gText_ReferencePage_Menu[2][REFERENCE_PAGE_MENU_WIDTH];

#pragma interface "scene_reference_page.hh"
struct ReferencePageSceneCore;

struct ReferencePageScene : AScene {
    enum SpecialPage {
        BOOK_LIST = 0x1000,
        LETTER_LIST = 0x1001,
    };

    ReferencePageScene(SceneTransitionOwner next, GameStateSaveImage * image, i32 page);
    virtual ~ReferencePageScene();
    virtual SceneTransitionOwner Run();

    SmartPtr<ReferencePageSceneCore> core;
    SceneTransitionOwner continuation;
};

#endif // SCENE_REFERENCE_PAGE_HH
