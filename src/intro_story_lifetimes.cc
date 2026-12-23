#pragma implementation "intro_story_lifetimes.hh"
#include "intro_story_lifetimes.hh"

UiTextSubstitution IntroStoryTextVariables::Lookup(u32 code)
{
    if (code == PLAYER_NAME)
        return UiTextSubstitution(true, FixedStr<31>(player_name));
    return UiTextSubstitution(false, FixedStr<31>());
}
