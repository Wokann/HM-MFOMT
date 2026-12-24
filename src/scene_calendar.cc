#include "scene_calendar.hh"
#include "scene_calendar_core.hh"
#include <new>

CalendarScene::CalendarScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new CalendarSceneCore(image)), continuation(next)
{
}

SceneTransitionOwner CalendarScene::Run()
{
    core->Run();
    return continuation;
}

// Preserve the original calendar-theme trailer after this scene's allocation.
char const gText_Calendar_FallbackNone[] =
#if defined(LANGUAGE_JP)
    "\x82\xC8\x82\xB5"; // "なし"
#else
    "N/A ";
#endif
