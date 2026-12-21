#ifndef SCENE_REFERENCE_PAGE_HH
#define SCENE_REFERENCE_PAGE_HH

#include "prelude.h"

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

#endif // SCENE_REFERENCE_PAGE_HH
