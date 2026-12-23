#pragma implementation "farming_tutorial_scene_base.hh"
#pragma implementation "farming_tutorial_transition.hh"

#include "constants/entities.h"
#include "farming_tutorial_transition.hh"
#include "farming_tutorial.hh"
#include "new.hh"
#include "farming_tutorial_player.hh"
#include "hardware_dma_queue_storage.hh"

static inline u32 IsTutorialFading(HardwareBlendController * blend)
{
    return blend->GetStep() != 0;
}

static inline void QueueTutorialBackdrop(HardwareDmaQueue * output, u16 color)
{
    DmaTransferDescriptor fill;
    // Keep the queue address live across SetFill.
    HardwareDmaQueue & queue = *output;
    fill.SetFill(color, BG_PLTT_BANKS[0], sizeof(u16));
    queue.PushBack(fill);
}

SceneTransitionOwner FarmingTutorialScene::Run()
{
    {
        HardwareDisplayRegisterValue control;
        EnableHardwareForcedBlank(this);
        // Keep the halfword lvalues explicit so agbcp reuses each staged value.
        {
            HardwareDisplayState * display = GetHardwareDisplayState(&state);
            static_cast<volatile u16 &>(control.value) = DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP;
            u16 & dispcnt = display->registers.control.dispcnt;
            dispcnt = DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP;
        }
        {
            HardwareDisplayState * display = GetHardwareDisplayState(&state);
            control.value = BLDCNT_TGT1_ALL;
            display->registers.blend.control = control.value;
        }

        song_players.Add<false>(music_player_1);
        song_players.Add<false>(music_player_2);
        song_players.Add<false>(music_player_3);
        song_players.Add<false>(music_player_4);

        AScriptEngine::Load(gEventScriptTable[gFarmingTutorialScriptIds[kind]]);
        script_state = 0;
        game_object = CreateFarmingTutorialWorld();
    }
    screen_blend = new HardwareBlendController(GetHardwareDisplayState(&state));

    for (;;) {
        UpdateHardwareInput(&state);
        if (script_state != 1)
        {
            u32 const keys = GetHardwareCoreState(&state)->input.repeated;
            if ((keys & START_BUTTON) && !IsTutorialFading(screen_blend.Get())
                && (!talk_window.Get() || (talk_window->GetState() != UI_WINDOW_OPENING && talk_window->GetState() != UI_WINDOW_CLOSING))) {
                screen_blend->End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                script_state = 1;
            }
        }

        if (talk_window.Get()) {
            u32 keys = GetHardwareCoreState(&state)->input.repeated;
            u32 mask = ~START_BUTTON;
            u32 buttons = static_cast<u8>(keys & mask);
            u32 message_keys = keys & ~0xFFu;
            message_keys |= buttons;
            UiStateOwner const * window = talk_window.Get();
            HardwareInputState input(message_keys);
            HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&state);
            HardwareDisplayState * display = GetHardwareDisplayState(&state);
            HardwareLinkedList * commands = GetHardwareCommandList(&state);
            HardwareInterruptList * interrupts = GetHardwareInterruptList(&state);
            HardwareMusicPlayerSlot * music = &music_player_3;
            window->Update(&input, sprites, display, commands, interrupts, music);
        }

        u32 suspend_world = false;
        switch (script_state) {
        case 0:
            suspend_world = true;
            if (static_cast<AScriptEngine *>(this)->RunUntilYield() == 0)
                return continuation;
            break;
        case 1:
            suspend_world = true;
            if (!IsTutorialFading(screen_blend.Get()))
                return continuation;
            break;
        case 2:
            suspend_world = true;
            if (talk_window->GetState() == UI_WINDOW_READY)
                script_state = 0;
            break;
        case 3:
            suspend_world = true;
            if (talk_window->GetState() == UI_WINDOW_HIDDEN) {
                talk_window = nullptr;
                script_state = 0;
            }
            break;
        case 4:
            suspend_world = true;
            if (talk_window->GetState() == UI_WINDOW_READY)
                script_state = 0;
            break;
        case 7:
            suspend_world = true;
            if (talk_window->GetState() != UI_WINDOW_CHOICES) {
                Push(talk_window->GetChoiceResult());
                script_state = 0;
            }
            break;
        case 5: {
            u32 fading = IsTutorialFading(screen_blend.Get());
            if (!fading) {
                world_hidden = 1;
                GetHardwareDisplayState(&state)->registers.control.dispcnt &=
                    ~(DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON);
                GetHardwareDisplayState(&state)->registers.blend.control &= ~BLDCNT_EFFECT_MASK;
                GetHardwareDisplayState(&state)->registers.mosaic = fading;
                script_state = fading;
            }
            break;
        }
        case 6: {
            u32 fading = IsTutorialFading(screen_blend.Get());
            if (!fading)
                script_state = fading;
            break;
        }
        case 8:
            if (--wait_frames == 0)
                script_state = 0;
            break;
        case 9:
            if (IsActorAxisMotionComplete(*waiting_entity)) {
                waiting_entity = nullptr;
                script_state = 0;
            }
            break;
        case 10:
            if (game_object->IsCameraMovementComplete())
                script_state = 0;
            break;
        case 11:
            if (!static_cast<FarmingTutorialPlayer *>(game_object->GetEntity(
                ENTITY_TUTORIAL_PLAYER))->IsActionActive())
                script_state = 0;
            break;
        }

        if (!suspend_world) {
            GameObjectUpdateContext context;
            HardwareInputState * input = &GetHardwareCoreState(&state)->input;
            // Take the context address before storing its input pointer.
            GameObjectUpdateContext * update = &context;
            update->input = input;
            game_object->Update(*update);
        }

        if (world_hidden) {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&state);
            u8 black = fade_to_black;
            u32 color = 0xFFFF;
            if (black)
                color = 0;
            QueueTutorialBackdrop(queue, color);
        } else {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&state);
            HardwareDisplayState * display = GetHardwareDisplayState(&state);
            HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&state);
            HardwareLinkedList * commands = GetHardwareCommandList(&state);
            GameObjectDrawContext context;
            context.queue = queue;
            context.display = display;
            context.sprites = sprites;
            context.commands = commands;
            game_object->Draw(context);
        }
        screen_blend->Update();
        UpdateHardwareFrame(this);
    }
}

FarmingTutorialScene::~FarmingTutorialScene()
{
}
