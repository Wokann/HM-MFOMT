#include "constants/songs.h"
#include "hardware_dma_queue.hh"
#include "hardware_blend_owner.hh"
#include "obj_palette_collection.hh"
#include "intro_story_scene.hh"
#include "game_scene.hh"

#include "hardware_context.hh"
#include "hardware_input.hh"
#include "hardware_display_state.hh"
#include "hardware_dma.hh"
#include "compression.hh"
#include "gbaio.h"
#include "game_state.hh"

IntroStorySceneCore::IntroStorySceneCore(GameStateSaveImage * saved)
    : HardwareContext(HardwareInputRepeatParameters(30, 1)), saved(saved), talk_window_mode(0),
      ui_state(new UiStateOwner(0, 31, 15, talk_window_mode, ObjTileCollection(), ObjPaletteCollection())),
      music_player_1(1), music_player_0(0), music_player_2(2)
{
    DisableUiWindowSounds(*ui_state.Get(), UI_SOUND_OPEN | UI_SOUND_UNUSED | UI_SOUND_WAIT);
    scene_step = STORY_SCENE_FAMILY_TRIP;
    transition_phase = STORY_TRANSITION_IDLE;
    dialogue_state = STORY_DIALOGUE_FINISHED;
    dialogue_line = STORY_LINE_TRAVEL_GREETING;
    variables.player_name = this->saved->farmer.GetName();
}

static inline void FadeInIntroStory(IntroStorySceneCore * core, HardwareBlendOwner const & blend, u32 mode)
{
    HardwareBlendObject * fade = blend.object;
    i16 step = BLEND_STEP_NORMAL;
    fade->blend.Begin(step, mode, 0);
    GetHardwareCommandList(&core->state)->Append(blend.object);
}

static inline void FadeOutIntroStory(IntroStorySceneCore * core, HardwareBlendOwner const & blend,
    u32 mode, u32 mosaic)
{
    HardwareBlendObject * fade = blend.object;
    i16 step = BLEND_STEP_NORMAL;
    fade->blend.End(step, mode, mosaic);
    GetHardwareCommandList(&core->state)->Append(blend.object);
}

SceneTransitionOwner RunIntroStorySceneCore(IntroStorySceneCore * core)
{
    i16 countdown = 0;
    bool finished = false;
    HardwareDisplayRegisterValue display_flags;

    EnableHardwareForcedBlank(core);
    GetHardwareDisplayState(&core->state)->SetBlendControl(display_flags = BLDCNT_TGT1_ALL);

    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&core->state)));
    InitializeIntroStoryGraphics(core);
    core->music_player_0.Start(AUDIO_BGM_CHILDHOOD);
    FadeInIntroStory(core, blend, BLEND_MODE_LIGHTEN);
    core->transition_phase = STORY_WAIT_FOR_FADE_IN;

    do {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);

        switch (core->transition_phase) {
        case STORY_FADE_IN_FROM_BLACK:
            FadeInIntroStory(core, blend, BLEND_MODE_DARKEN);
            core->transition_phase = STORY_WAIT_FOR_FADE_IN;
            break;
        case STORY_WAIT_BEFORE_FADE_IN:
            if (--countdown < 0)
                core->transition_phase = STORY_FADE_IN_FROM_WHITE;
            break;
        case STORY_FADE_IN_FROM_WHITE:
            FadeInIntroStory(core, blend, BLEND_MODE_LIGHTEN);
            core->transition_phase = STORY_WAIT_FOR_FADE_IN;
            break;
        case STORY_WAIT_FOR_FADE_IN:
            if (!blend.IsQueued()) {
                core->transition_phase = STORY_WAIT_BEFORE_DIALOGUE;
                switch (core->scene_step) {
                case STORY_SCENE_LOST_CHILD:
                case STORY_SCENE_OLD_MAN_FAREWELL:
                case STORY_SCENE_GIRL_FAREWELL:
                    countdown = 60;
                    break;
                default:
                    countdown = 0;
                    break;
                }
            }
            break;
        case STORY_WAIT_BEFORE_DIALOGUE:
            if (--countdown < 0) {
                core->transition_phase = STORY_WAIT_FOR_DIALOGUE;
                core->dialogue_state = STORY_DIALOGUE_OPEN;
                switch (core->scene_step) {
                case STORY_SCENE_FAMILY_TRIP:
                    core->dialogue_line = STORY_LINE_TRAVEL_GREETING;
                    break;
                case STORY_SCENE_LOST_CHILD:
                    core->dialogue_line = STORY_LINE_OLD_MAN_FINDS_CHILD;
                    break;
                case STORY_SCENE_FARM_INVITATION:
                    core->dialogue_line = STORY_LINE_MOTHER_THANKS_OLD_MAN;
                    break;
                case STORY_SCENE_CHILD_CALLS:
                    core->dialogue_line = STORY_LINE_CALL_TO_PLAYER;
                    break;
                case STORY_SCENE_GIRL_MEETS_PLAYER:
                    core->dialogue_line = STORY_LINE_GIRL_THINKS_PLAYER_DEAD;
                    break;
                case STORY_SCENE_OLD_MAN_FAREWELL:
                    core->dialogue_line = STORY_LINE_OLD_MAN_FAREWELL;
                    break;
                case STORY_SCENE_GIRL_FAREWELL:
                    core->dialogue_line = STORY_LINE_GIRL_SAYS_GOODBYE;
                    break;
                case STORY_SCENE_LETTER_PROMISE:
                    core->dialogue_line = STORY_LINE_WAIT_FOR_LETTER;
                    break;
                default:
                    countdown = 180;
                    core->dialogue_state = STORY_DIALOGUE_FINISHED;
                    core->transition_phase = STORY_HOLD_PICTURE;
                    break;
                }
            }
            break;
        case STORY_WAIT_FOR_DIALOGUE:
            if (core->dialogue_state == STORY_DIALOGUE_FINISHED)
                core->transition_phase = STORY_ADVANCE;
            break;
        case STORY_HOLD_PICTURE:
            if (--countdown < 0)
                core->transition_phase = STORY_ADVANCE;
            break;
        case STORY_ADVANCE:
            ++core->scene_step;
            if (core->scene_step <= STORY_SCENE_LETTER_PROMISE) {
                if (core->scene_step >= STORY_SCENE_CHILD_CALLS
                    && core->scene_step <= STORY_SCENE_OLD_MAN_FAREWELL)
                    FadeOutIntroStory(core, blend, BLEND_MODE_LIGHTEN, 0);
                else
                    FadeOutIntroStory(core, blend, BLEND_MODE_DARKEN, 0);
                core->transition_phase = STORY_PREPARE_PICTURE;
            } else {
                FadeOutIntroStory(core, blend, BLEND_MODE_LIGHTEN, 1);
                core->transition_phase = STORY_WAIT_FOR_EXIT;
            }
            // Fall through so a completed fade can load the next picture this frame.
        case STORY_PREPARE_PICTURE:
            if (!blend.IsQueued()) {
                i32 tilemap = -1;
                switch (core->scene_step) {
                case STORY_SCENE_LOST_CHILD:
                    tilemap = 0;
                    core->transition_phase = STORY_FADE_IN_FROM_BLACK;
                    break;
                case STORY_SCENE_FARM_INVITATION:
                case STORY_SCENE_LETTER_PROMISE:
                {
                    u16 & control = GetHardwareDisplayState(&core->state)->registers.control.dispcnt;
                    u16 & flags = display_flags.value;
                    flags = DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_OBJ_ON;
                    control = ReadHardwareDisplayHalfword(flags);
                    core->transition_phase = STORY_FADE_IN_FROM_BLACK;
                    break;
                }
                case STORY_SCENE_CHILD_CALLS:
                {
                    u16 & control = GetHardwareDisplayState(&core->state)->registers.control.dispcnt;
                    u16 & flags = display_flags.value;
                    flags = DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON;
                    control = ReadHardwareDisplayHalfword(flags);
                    core->transition_phase = STORY_FADE_IN_FROM_WHITE;
                    break;
                }
                // Skip the opening and invitation scenes. Frame 1 starts at scene 3.
                case STORY_SCENE_AT_COOP:
                case STORY_SCENE_AT_BARN:
                case STORY_SCENE_BUTTERFLY:
                case STORY_SCENE_AT_PIER:
                case STORY_SCENE_WITH_DOG:
                case STORY_SCENE_BY_WOODS:
                    tilemap = (core->scene_step - 2) * STORY_LAYERS_PER_FRAME;
                    core->transition_phase = STORY_FADE_IN_FROM_BLACK;
                    break;
                // The call is also dialogue only. Frame 7 starts at scene 10.
                case STORY_SCENE_GIRL_MEETS_PLAYER:
                    core->transition_phase = STORY_FADE_IN_FROM_WHITE;
                    tilemap = (core->scene_step - 3) * STORY_LAYERS_PER_FRAME;
                    break;
                case STORY_SCENE_OLD_MAN_FAREWELL:
                    countdown = 120;
                    core->transition_phase = STORY_WAIT_BEFORE_FADE_IN;
                    tilemap = (core->scene_step - 3) * STORY_LAYERS_PER_FRAME;
                    break;
                case STORY_SCENE_GIRL_FAREWELL:
                    core->transition_phase = STORY_FADE_IN_FROM_BLACK;
                    tilemap = (core->scene_step - 3) * STORY_LAYERS_PER_FRAME;
                    break;
                }

                if (tilemap != -1) {
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        core->background_tilemaps[tilemap], BG_SCREEN_BLOCKS[STORY_BG3_SCREEN],
                        sizeof(core->background_tilemaps[tilemap]));
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        core->background_tilemaps[tilemap + 1], BG_SCREEN_BLOCKS[STORY_BG2_SCREEN],
                        sizeof(core->background_tilemaps[tilemap + 1]));

                    u16 & control = GetHardwareDisplayState(&core->state)->registers.control.dispcnt;
                    u16 & flags = display_flags.value;
                    flags = DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON;
                    control = ReadHardwareDisplayHalfword(flags);
                }
            }
            break;
        case STORY_WAIT_FOR_EXIT:
            if (!blend.IsQueued())
                finished = true;
            break;
        }

        UpdateIntroStoryUi(core);
    } while (!finished);

    return SceneTransitionOwner();
}

void UpdateIntroStoryUi(IntroStorySceneCore * core)
{
    UiStateOwner * ui = core->ui_state.Get();
    HardwareCoreState * state = static_cast<HardwareCoreState *>(GetHardwareCoreState(&core->state));
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    HardwareLinkedList * links = GetHardwareCommandList(&core->state);
    HardwareInterruptList * manager = GetHardwareInterruptList(&core->state);
    HardwareMusicPlayerSlot * music = &core->music_player_1;
    switch (ui->Update(&state->input, sprites, display, links, manager, music))
    {
    case UI_WINDOW_HIDDEN:
        if (core->dialogue_state == STORY_DIALOGUE_OPEN)
        {
            HideUiWindowNameplate(core->ui_state.Get());
            OpenUiWindow(core->ui_state.Get());
            core->dialogue_state = STORY_DIALOGUE_SHOW_LINE;
        }
        else if (core->dialogue_state == STORY_DIALOGUE_REOPEN)
            core->dialogue_state = STORY_DIALOGUE_OPEN;
        else
            core->dialogue_state = STORY_DIALOGUE_FINISHED;
        break;
    case UI_WINDOW_OPENING:
    case UI_WINDOW_CLOSING:
        break;
    case UI_WINDOW_READY:
        if (core->dialogue_state == STORY_DIALOGUE_CLOSE)
        {
            CloseUiWindow(core->ui_state.Get());
            core->dialogue_state = STORY_DIALOGUE_CLOSING;
        }
        else if (core->dialogue_state == STORY_DIALOGUE_REOPEN)
            CloseUiWindow(core->ui_state.Get());
        else if (core->dialogue_state == STORY_DIALOGUE_SHOW_LINE)
        {
            core->dialogue_state = STORY_DIALOGUE_CLOSE;
            switch (core->dialogue_line)
            {
            case STORY_LINE_TRAVEL_GREETING:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_MotherName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_MotherTravelGreeting, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_FISHING_INVITATION;
                break;
            case STORY_LINE_FISHING_INVITATION:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_FatherName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_FatherFishingInvitation, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_MOTHER_LOSES_CHILD;
                break;
            case STORY_LINE_MOTHER_LOSES_CHILD:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_MotherName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_MotherCannotFindPlayer, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_FATHER_REACTS;
                break;
            case STORY_LINE_FATHER_REACTS:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_FatherName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_FatherReaction, &core->variables);
                break;
            case STORY_LINE_OLD_MAN_FINDS_CHILD:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_OldManName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_OldManFindsPlayer, &core->variables);
                break;
            case STORY_LINE_MOTHER_THANKS_OLD_MAN:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_MotherName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_MotherThanksOldMan, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_FATHER_EXPLAINS_TRIP;
                break;
            case STORY_LINE_FATHER_EXPLAINS_TRIP:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_FatherName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_FatherExplainsVacation, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_OLD_MAN_OFFERS_STAY;
                break;
            case STORY_LINE_OLD_MAN_OFFERS_STAY:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_OldManName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_OldManOffersStay, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_FATHER_ASKS_ABOUT_STAY;
                break;
            case STORY_LINE_UNUSED_08:
                break;
            case STORY_LINE_FATHER_ASKS_ABOUT_STAY:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_FatherName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_FatherAsksAboutStay, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_OLD_MAN_WELCOMES_FAMILY;
                break;
            case STORY_LINE_OLD_MAN_WELCOMES_FAMILY:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_OldManName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_OldManWelcomesFamily, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_MOTHER_SENDS_CHILD_TO_PLAY;
                break;
            case STORY_LINE_MOTHER_SENDS_CHILD_TO_PLAY:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_MotherName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_MotherTellsPlayerToPlay, &core->variables);
                break;
            case STORY_LINE_UNUSED_12:
                break;
            case STORY_LINE_UNUSED_13:
                break;
            case STORY_LINE_CALL_TO_PLAYER:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_CallerName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_CallerCallsOut, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_FIND_PLAYER;
                break;
            case STORY_LINE_FIND_PLAYER:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_CallerFindsPlayer, &core->variables);
                break;
            case STORY_LINE_GIRL_THINKS_PLAYER_DEAD:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_GirlName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_GirlThinksPlayerDead, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_GIRL_INVITES_PLAYER;
                break;
            case STORY_LINE_GIRL_INVITES_PLAYER:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_GirlName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_GirlInvitesPlayerToPlay, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_GIRL_ASKS_ABOUT_PLAYER;
                break;
            case STORY_LINE_GIRL_ASKS_ABOUT_PLAYER:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_GirlName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_GirlAsksPlayerStory, &core->variables);
                break;
            case STORY_LINE_OLD_MAN_FAREWELL:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_OldManName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_OldManFarewell, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_LETTER_REQUEST;
                break;
            case STORY_LINE_LETTER_REQUEST:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_OldManName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_OldManRequestsLetter, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_GIVE_ADDRESS;
                break;
            case STORY_LINE_GIVE_ADDRESS:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_OldManName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_OldManGivesAddress, &core->variables);
                break;
            case STORY_LINE_GIRL_SAYS_GOODBYE:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_GirlName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_GirlSaysGoodbye, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_GIRL_ASKS_PLAYER_TO_RETURN;
                break;
            case STORY_LINE_GIRL_ASKS_PLAYER_TO_RETURN:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_GirlName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_GirlAsksPlayerToReturn, &core->variables);
                core->dialogue_state = STORY_DIALOGUE_REOPEN;
                core->dialogue_line = STORY_LINE_OLD_MAN_NOTES_FRIEND;
                break;
            case STORY_LINE_OLD_MAN_NOTES_FRIEND:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_OldManName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_OldManNotesFriend, &core->variables);
                break;
            case STORY_LINE_WAIT_FOR_LETTER:
                SetUiWindowNameplate(core->ui_state.Get(), gText_IntroScene_OldManName);
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_IntroScene_OldManWaitsForLetter, &core->variables);
                break;
            }
        }
        break;
    case UI_WINDOW_PRINTING:
    case UI_WINDOW_WAITING:
    case UI_WINDOW_CHOICES:
        break;
    }
}

extern u8 const gIntroStoryBackgroundTiles[];
extern u16 const gIntroStoryBackgroundPalettes[];

void InitializeIntroStoryGraphics(IntroStorySceneCore * core)
{
    FillHardwareDma3(0, BG_VRAM_TILES[1023], TILE_SIZE_4BPP);
    FillHardwareDma3(0x10661066, BG_SCREEN_BLOCKS[STORY_BG1_SCREEN], BG_SCREEN_SIZE);
    FillHardwareDma3(0x10661066, BG_SCREEN_BLOCKS[STORY_BG2_SCREEN], BG_SCREEN_SIZE);
    FillHardwareDma3(0x10661066, BG_SCREEN_BLOCKS[STORY_BG3_SCREEN], BG_SCREEN_SIZE);
    Unpack(gIntroStoryBackgroundTiles, BG_CHAR_BLOCKS[0]);
    CopyHardwareDma3(gIntroStoryBackgroundPalettes, BG_PLTT_BANKS[0], 2 * PLTT_SIZE_4BPP);
    volatile u16 * const backdrop_palette = BG_PLTT_BANKS[0];
    *backdrop_palette = RGB(31, 31, 31);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(3,
        BGCNT_PRIORITY(3) | BGCNT_MOSAIC | BGCNT_SCREENBASE(STORY_BG3_SCREEN));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(STORY_BG2_SCREEN));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(STORY_BG1_SCREEN));
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(2, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(2, 0);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(3, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(3, 0);
    for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(gIntroStoryTilemapSources)); ++i)
        Unpack(gIntroStoryTilemapSources[i], core->background_tilemaps[i]);
}

IntroStoryScene::IntroStoryScene(SceneTransitionOwner next, GameStateSaveImage * saved)
    : core(new IntroStorySceneCore(saved)), continuation(next) {}

IntroStoryScene::~IntroStoryScene() {}

SceneTransitionOwner IntroStoryScene::Run()
{
    RunIntroStorySceneCore(core.Get());
    return continuation;
}

EXTERN_C

// Ten pairs of compressed 32x20 BG tilemaps, in the loader's exact order.
// They are map entries, not 4bpp pixels or OAM descriptors.
u8 const * const gIntroStoryTilemapSources[STORY_TILEMAP_COUNT] = {
    gIntroStoryFrame00Bg3Tilemap, gIntroStoryFrame00Bg2Tilemap,
    gIntroStoryFrame01Bg3Tilemap, gIntroStoryFrame01Bg2Tilemap,
    gIntroStoryFrame02Bg3Tilemap, gIntroStoryFrame02Bg2Tilemap,
    gIntroStoryFrame03Bg3Tilemap, gIntroStoryFrame03Bg2Tilemap,
    gIntroStoryFrame04Bg3Tilemap, gIntroStoryFrame04Bg2Tilemap,
    gIntroStoryFrame05Bg3Tilemap, gIntroStoryFrame05Bg2Tilemap,
    gIntroStoryFrame06Bg3Tilemap, gIntroStoryFrame06Bg2Tilemap,
    gIntroStoryFrame07Bg3Tilemap, gIntroStoryFrame07Bg2Tilemap,
    gIntroStoryFrame08Bg3Tilemap, gIntroStoryFrame08Bg2Tilemap,
    gIntroStoryFrame09Bg3Tilemap, gIntroStoryFrame09Bg2Tilemap,
};

EXTERN_C_END

#include FOMT_TEXT_INCLUDE(intro_story_scene.cc)
