#ifndef INTRO_STORY_SCENE_HH
#define INTRO_STORY_SCENE_HH

#include "scene.hh"
#include "smart_ptr.hh"

#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "ui_state.hh"

enum IntroStoryTransitionPhase {
    STORY_TRANSITION_IDLE = 0,
    STORY_FADE_IN_FROM_BLACK = 1,
    STORY_WAIT_BEFORE_FADE_IN = 2,
    STORY_FADE_IN_FROM_WHITE = 3,
    STORY_WAIT_FOR_FADE_IN = 4,
    STORY_WAIT_BEFORE_DIALOGUE = 5,
    STORY_WAIT_FOR_DIALOGUE = 6,
    STORY_HOLD_PICTURE = 7,
    STORY_ADVANCE = 8,
    STORY_PREPARE_PICTURE = 9,
    STORY_WAIT_FOR_EXIT = 10,
};

enum {
    STORY_BG1_SCREEN = 28,
    STORY_BG2_SCREEN = 29,
    STORY_BG3_SCREEN = 30,
    STORY_FRAME_COUNT = 10,
    STORY_LAYERS_PER_FRAME = 2,
    STORY_TILEMAP_COUNT = STORY_FRAME_COUNT * STORY_LAYERS_PER_FRAME,
};

enum IntroStorySceneStep {
    STORY_SCENE_FAMILY_TRIP = 0,
    STORY_SCENE_LOST_CHILD = 1,
    STORY_SCENE_FARM_INVITATION = 2,
    STORY_SCENE_AT_COOP = 3,
    STORY_SCENE_AT_BARN = 4,
    STORY_SCENE_BUTTERFLY = 5,
    STORY_SCENE_AT_PIER = 6,
    STORY_SCENE_WITH_DOG = 7,
    STORY_SCENE_BY_WOODS = 8,
    STORY_SCENE_CHILD_CALLS = 9,
    STORY_SCENE_GIRL_MEETS_PLAYER = 10,
    STORY_SCENE_OLD_MAN_FAREWELL = 11,
    STORY_SCENE_GIRL_FAREWELL = 12,
    STORY_SCENE_LETTER_PROMISE = 13,
};

enum IntroStoryDialogueState {
    STORY_DIALOGUE_OPEN = 0,
    STORY_DIALOGUE_CLOSING = 1,
    STORY_DIALOGUE_FINISHED = 2,
    STORY_DIALOGUE_SHOW_LINE = 3,
    STORY_DIALOGUE_CLOSE = 5,
    STORY_DIALOGUE_REOPEN = 6,
};

enum IntroStoryLine {
    STORY_LINE_TRAVEL_GREETING = 0,
    STORY_LINE_FISHING_INVITATION = 1,
    STORY_LINE_MOTHER_LOSES_CHILD = 2,
    STORY_LINE_FATHER_REACTS = 3,
    STORY_LINE_OLD_MAN_FINDS_CHILD = 4,
    STORY_LINE_MOTHER_THANKS_OLD_MAN = 5,
    STORY_LINE_FATHER_EXPLAINS_TRIP = 6,
    STORY_LINE_OLD_MAN_OFFERS_STAY = 7,
    STORY_LINE_UNUSED_08 = 8,
    STORY_LINE_FATHER_ASKS_ABOUT_STAY = 9,
    STORY_LINE_OLD_MAN_WELCOMES_FAMILY = 10,
    STORY_LINE_MOTHER_SENDS_CHILD_TO_PLAY = 11,
    STORY_LINE_UNUSED_12 = 12,
    STORY_LINE_UNUSED_13 = 13,
    STORY_LINE_CALL_TO_PLAYER = 14,
    STORY_LINE_FIND_PLAYER = 15,
    STORY_LINE_GIRL_THINKS_PLAYER_DEAD = 16,
    STORY_LINE_GIRL_INVITES_PLAYER = 17,
    STORY_LINE_GIRL_ASKS_ABOUT_PLAYER = 18,
    STORY_LINE_OLD_MAN_FAREWELL = 19,
    STORY_LINE_LETTER_REQUEST = 20,
    STORY_LINE_GIVE_ADDRESS = 21,
    STORY_LINE_GIRL_SAYS_GOODBYE = 22,
    STORY_LINE_GIRL_ASKS_PLAYER_TO_RETURN = 23,
    STORY_LINE_OLD_MAN_NOTES_FRIEND = 24,
    STORY_LINE_WAIT_FOR_LETTER = 25,
};

struct GameStateSaveImage;

struct IntroStorySceneCore;

#pragma interface "intro_story_lifetimes.hh"
struct IntroStoryScene : AScene
{
    SmartPtr<IntroStorySceneCore> core;
    SceneTransitionOwner continuation;

    IntroStoryScene(SceneTransitionOwner next, GameStateSaveImage * saved);
    virtual ~IntroStoryScene();
    virtual SceneTransitionOwner Run();

private:
    IntroStoryScene(IntroStoryScene const &);
    IntroStoryScene & operator=(IntroStoryScene const &);
};

// Variable context embedded in the childhood story. Its local selector is
// 0xFF; do not confuse this with a complete encoded control sequence.
struct IntroStoryTextVariables : ScriptTextVariableStore
{
    enum { PLAYER_NAME = 0xFF };

    char const * player_name;
#pragma interface "intro_story_scene.hh"
    IntroStoryTextVariables() : player_name(nullptr) {}
#pragma interface "intro_story_lifetimes.hh"
    virtual ~IntroStoryTextVariables() {}
    virtual UiTextSubstitution Lookup(u32 code);
};

struct IntroStorySceneCore : HardwareContext
{
    explicit IntroStorySceneCore(GameStateSaveImage * saved);
    GameStateSaveImage * saved;
    u32 talk_window_mode;
    GameSceneTalkWindowOwner ui_state;
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_0;
    HardwareMusicPlayerSlot music_player_2;
    // Twenty 32-column, 20-row BG maps. Consecutive pairs upload to BG3/BG2.
    // Initialization leaves their storage untouched until the maps are unpacked.
    u16 background_tilemaps[STORY_TILEMAP_COUNT][20][32];
    i16 scene_step;
    i16 transition_phase;
    i16 dialogue_line;
    i16 dialogue_state;
    IntroStoryTextVariables variables;
};

EXTERN_C
SceneTransitionOwner RunIntroStorySceneCore(IntroStorySceneCore *);
void UpdateIntroStoryUi(IntroStorySceneCore *);
void InitializeIntroStoryGraphics(IntroStorySceneCore *);
EXTERN_C_END

// The flashback transition owns its continuation and borrows saved world state.

EXTERN_C

extern u8 const gIntroStoryFrame00Bg3Tilemap[];
extern u8 const gIntroStoryFrame00Bg2Tilemap[];
extern u8 const gIntroStoryFrame01Bg3Tilemap[];
extern u8 const gIntroStoryFrame01Bg2Tilemap[];
extern u8 const gIntroStoryFrame02Bg3Tilemap[];
extern u8 const gIntroStoryFrame02Bg2Tilemap[];
extern u8 const gIntroStoryFrame03Bg3Tilemap[];
extern u8 const gIntroStoryFrame03Bg2Tilemap[];
extern u8 const gIntroStoryFrame04Bg3Tilemap[];
extern u8 const gIntroStoryFrame04Bg2Tilemap[];
extern u8 const gIntroStoryFrame05Bg3Tilemap[];
extern u8 const gIntroStoryFrame05Bg2Tilemap[];
extern u8 const gIntroStoryFrame06Bg3Tilemap[];
extern u8 const gIntroStoryFrame06Bg2Tilemap[];
extern u8 const gIntroStoryFrame07Bg3Tilemap[];
extern u8 const gIntroStoryFrame07Bg2Tilemap[];
extern u8 const gIntroStoryFrame08Bg3Tilemap[];
extern u8 const gIntroStoryFrame08Bg2Tilemap[];
extern u8 const gIntroStoryFrame09Bg3Tilemap[];
extern u8 const gIntroStoryFrame09Bg2Tilemap[];

// Physical order is BG3 then BG2 for each of the ten background frames.
extern u8 const * const gIntroStoryTilemapSources[STORY_TILEMAP_COUNT];

EXTERN_C_END

extern char const gText_IntroScene_MotherName[];
extern char const gText_IntroScene_MotherTravelGreeting[];
extern char const gText_IntroScene_FatherName[];
extern char const gText_IntroScene_FatherFishingInvitation[];
extern char const gText_IntroScene_MotherCannotFindPlayer[];
extern char const gText_IntroScene_FatherReaction[];
extern char const gText_IntroScene_OldManName[];
extern char const gText_IntroScene_OldManFindsPlayer[];
extern char const gText_IntroScene_MotherThanksOldMan[];
extern char const gText_IntroScene_FatherExplainsVacation[];
extern char const gText_IntroScene_OldManOffersStay[];
extern char const gText_IntroScene_FatherAsksAboutStay[];
extern char const gText_IntroScene_OldManWelcomesFamily[];
extern char const gText_IntroScene_MotherTellsPlayerToPlay[];
extern char const gText_IntroScene_CallerName[];
extern char const gText_IntroScene_CallerCallsOut[];
extern char const gText_IntroScene_CallerFindsPlayer[];
extern char const gText_IntroScene_GirlName[];
extern char const gText_IntroScene_GirlThinksPlayerDead[];
extern char const gText_IntroScene_GirlInvitesPlayerToPlay[];
extern char const gText_IntroScene_GirlAsksPlayerStory[];
extern char const gText_IntroScene_OldManFarewell[];
extern char const gText_IntroScene_OldManRequestsLetter[];
extern char const gText_IntroScene_OldManGivesAddress[];
extern char const gText_IntroScene_GirlSaysGoodbye[];
extern char const gText_IntroScene_GirlAsksPlayerToReturn[];
extern char const gText_IntroScene_OldManNotesFriend[];
extern char const gText_IntroScene_OldManWaitsForLetter[];

#include "intro_story_lifetimes.hh"

#endif // INTRO_STORY_SCENE_HH
