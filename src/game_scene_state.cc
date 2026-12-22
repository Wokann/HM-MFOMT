#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/tutorial.h"
#include "game_scene_state.hh"
#include "hardware_input.hh"
#include "scene_clock_transition.hh"
#include FOMT_TEXT_INCLUDE(game_scene_state_1.cc)
#include "obj_palette_collection.hh"
#include "game_world_interface.hh"
#include "game_scene_controller.hh"
#include "game_scene_return.hh"
#include "hardware_dma_queue.hh"
#include "world_prop_entities.hh"
#include "town_map_transition.hh"
#include "new.hh"
#include "status_screen_transitions_construction.hh"
#include "farming_tutorial_transition.hh"
#include "scene_menu_transitions.hh"
#include "screen_flash.hh"
#include "thumb_register_scope.h"
#include "game_scene_actions.hh"
#include "npc_entity.hh"

EC void RefreshSceneNpcSchedules(GameSceneState * state)
{
    for (u32 id = ENTITY_LILLIA; id <= ENTITY_CHILD; ++id) {
        ANpcEntity * entity = static_cast<ANpcEntity *>(state->game_object->GetEntity(id));
        if (entity != nullptr)
            entity->UpdateSchedule(3);
    }
}

EC void SuspendSceneWorldForScript(GameSceneState * state)
{
    state->game_object->SuspendUpdates();
    state->script_state = 2;
}

EC void HideSceneDialogueHeartIndicator(GameSceneState * state)
{
    UiStateOwner * window = state->talk_window.Get();
    if (window != nullptr)
        window->HideHeartIndicator();
}

EC void ClearSceneDialoguePortrait(GameSceneState * state)
{
    UiStateOwner * window = state->talk_window.Get();
    if (window != nullptr)
        HideUiWindowPortrait(window);
}

EC void ClearSceneDialogueNameplate(GameSceneState * state)
{
    UiStateOwner * window = state->talk_window.Get();
    if (window != nullptr)
        HideUiWindowNameplate(window);
}

asm_unified(
    "    .text\n"
    "    .align 2, 0\n"
    "    .thumb\n"
    "    .global RelocateEntityToMap__FP14GameSceneStateiUiiiUi\n"
    "    .type RelocateEntityToMap__FP14GameSceneStateiUiiiUi, %function\n"
    "    .thumb_func\n"
    "RelocateEntityToMap__FP14GameSceneStateiUiiiUi:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x18\n"
    "    str r0, [sp, #0x10]\n"
    "    str r1, [sp, #0x14]\n"
    "    adds r4, r3, #0\n"
    "    mov sl, r2\n"
    "    cmp r1, #0x49\n"
    "    bgt .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_188\n"
    "    adds r0, #0xa8\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    ldr r1, [sp, #0x14]\n"
    "    bl _call_via_r2\n"
    "    adds r7, r0, #0\n"
    "    cmp r7, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_46\n"
    "    b .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_362\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_46:\n"
    "    add r1, sp, #8\n"
    "    ldr r0, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord0\n"
    "    mov r8, r0\n"
    "    mov r2, sl\n"
    "    mov r0, r8\n"
    "    ands r2, r0\n"
    "    ldrh r3, [r1]\n"
    "    ldr r5, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord1\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r3\n"
    "    orrs r0, r2\n"
    "    strh r0, [r1]\n"
    "    lsls r4, r4, #0x10\n"
    "    lsrs r2, r4, #0x10\n"
    "    movs r0, #0x3f\n"
    "    mov sb, r0\n"
    "    ands r2, r0\n"
    "    lsls r2, r2, #2\n"
    "    ldrb r6, [r1, #1]\n"
    "    movs r3, #3\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r6\n"
    "    orrs r0, r2\n"
    "    strb r0, [r1, #1]\n"
    "    lsrs r4, r4, #0x16\n"
    "    mov r2, r8\n"
    "    ands r4, r2\n"
    "    ldrh r2, [r1, #2]\n"
    "    adds r0, r5, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r4\n"
    "    strh r0, [r1, #2]\n"
    "    ldr r4, [sp, #0x38]\n"
    "    lsls r2, r4, #0x10\n"
    "    lsrs r0, r2, #0x10\n"
    "    mov r4, sb\n"
    "    ands r0, r4\n"
    "    lsls r0, r0, #2\n"
    "    ldrb r4, [r1, #3]\n"
    "    ands r3, r4\n"
    "    orrs r3, r0\n"
    "    strb r3, [r1, #3]\n"
    "    lsrs r2, r2, #0x16\n"
    "    mov r0, r8\n"
    "    ands r2, r0\n"
    "    ldrh r0, [r1, #4]\n"
    "    ands r5, r0\n"
    "    orrs r5, r2\n"
    "    strh r5, [r1, #4]\n"
    "    mov r4, sp\n"
    "    mov r0, sp\n"
    "    movs r2, #6\n"
    "    bl memcpy\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    strb r0, [r4, #6]\n"
    "    adds r0, r7, #0\n"
    "    mov r1, sp\n"
    "    bl SetLocation__12AActorEntityRC13ActorLocation\n"
    "    ldr r0, [r7, #0x14]\n"
    "    ldr r1, [r0, #0x20]\n"
    "    adds r0, r7, #0\n"
    "    bl _call_via_r1\n"
    "    b .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_362\n"
    "    movs r0, r0\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord0:\n"
    "    .word 0x3ff\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord1:\n"
    "    .word 0xfffffc00\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_188:\n"
    "    ldr r0, [sp, #0x10]\n"
    "    adds r0, #0xa8\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1, #0x40]\n"
    "    ldr r1, [sp, #0x14]\n"
    "    bl _call_via_r2\n"
    "    adds r7, r0, #0\n"
    "    cmp r7, #0\n"
    "    beq .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_362\n"
    "    mov r5, sp\n"
    "    ldr r1, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord2\n"
    "    mov r8, r1\n"
    "    mov r1, sl\n"
    "    mov r2, r8\n"
    "    ands r1, r2\n"
    "    ldrh r2, [r5]\n"
    "    ldr r3, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord3\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r2\n"
    "    orrs r0, r1\n"
    "    strh r0, [r5]\n"
    "    lsls r2, r4, #0x10\n"
    "    lsrs r0, r2, #0x10\n"
    "    movs r4, #0x3f\n"
    "    mov sb, r4\n"
    "    ands r0, r4\n"
    "    lsls r0, r0, #2\n"
    "    ldrb r1, [r5, #1]\n"
    "    movs r4, #3\n"
    "    adds r6, r4, #0\n"
    "    ands r6, r1\n"
    "    orrs r6, r0\n"
    "    strb r6, [r5, #1]\n"
    "    lsrs r2, r2, #0x16\n"
    "    mov r0, r8\n"
    "    ands r2, r0\n"
    "    ldrh r1, [r5, #2]\n"
    "    adds r0, r3, #0\n"
    "    ands r0, r1\n"
    "    orrs r0, r2\n"
    "    strh r0, [r5, #2]\n"
    "    ldr r2, [sp, #0x38]\n"
    "    lsls r1, r2, #0x10\n"
    "    lsrs r0, r1, #0x10\n"
    "    mov r2, sb\n"
    "    ands r0, r2\n"
    "    lsls r0, r0, #2\n"
    "    ldrb r2, [r5, #3]\n"
    "    ands r4, r2\n"
    "    orrs r4, r0\n"
    "    strb r4, [r5, #3]\n"
    "    lsrs r1, r1, #0x16\n"
    "    mov r0, r8\n"
    "    ands r1, r0\n"
    "    ldrh r0, [r5, #4]\n"
    "    ands r3, r0\n"
    "    orrs r3, r1\n"
    "    strh r3, [r5, #4]\n"
    "    mov r0, sp\n"
    "    ldrh r1, [r0]\n"
    "    lsls r1, r1, #0x16\n"
    "    lsrs r1, r1, #0x16\n"
    "    lsrs r6, r6, #2\n"
    "    ldrh r2, [r0, #2]\n"
    "    ldr r5, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord2\n"
    "    ands r2, r5\n"
    "    lsls r2, r2, #6\n"
    "    orrs r2, r6\n"
    "    lsls r2, r2, #0x10\n"
    "    asrs r2, r2, #0x10\n"
    "    lsrs r4, r4, #2\n"
    "    ldrh r3, [r0, #4]\n"
    "    ands r3, r5\n"
    "    lsls r3, r3, #6\n"
    "    orrs r3, r4\n"
    "    lsls r3, r3, #0x10\n"
    "    asrs r3, r3, #0x10\n"
    "    adds r0, r7, #0\n"
    "    bl SetLocation__7AEntityUiii\n"
    "    ldr r0, [r7, #0x14]\n"
    "    ldr r1, [r0, #0x20]\n"
    "    adds r0, r7, #0\n"
    "    bl _call_via_r1\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_362:\n"
    "    ldr r1, [sp, #0x14]\n"
    "    cmp r1, #0\n"
    "    beq .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_370\n"
    "    b .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_690\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_370:\n"
    "    mov r2, sl\n"
    "    cmp r2, #0xc\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r4, [sp, #0x10]\n"
    "    adds r4, #0x8c\n"
    "    ldr r0, [r4]\n"
    "    ldr r5, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord4\n"
    "    adds r0, r0, r5\n"
    "    movs r1, #0x50\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r5\n"
    "    movs r1, #0x5a\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r5\n"
    "    movs r1, #0x64\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r5\n"
    "    movs r1, #0x6d\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r5\n"
    "    movs r1, #0x77\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord5\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r5\n"
    "    movs r1, #0xc3\n"
    "    lsls r1, r1, #1\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r5\n"
    "    ldr r1, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord6\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r2, [r4]\n"
    "    movs r1, #0x87\n"
    "    lsls r1, r1, #6\n"
    "    adds r0, r2, r1\n"
    "    ldrb r1, [r0]\n"
    "    movs r0, #0x30\n"
    "    ands r0, r1\n"
    "    cmp r0, #0x10\n"
    "    beq .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    adds r0, r2, r5\n"
    "    movs r1, #0x5c\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r5\n"
    "    movs r1, #0x5d\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r5\n"
    "    movs r1, #0x5f\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r5\n"
    "    movs r1, #0x61\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r5\n"
    "    movs r1, #0x63\n"
    "    bl IsActiveRomanceEvent__C14GameEventStateUs\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord7\n"
    "    adds r0, r0, r2\n"
    "    bl RecordChurchVisit__13NpcCollection\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_618:\n"
    "    movs r1, #0\n"
    "    mov r0, sl\n"
    "    subs r0, #0x3b\n"
    "    cmp r0, #0xfe\n"
    "    bhi .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_660\n"
    "    mov r1, sl\n"
    "    subs r1, #0x3a\n"
    "    b .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_672\n"
    "    movs r0, r0\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord2:\n"
    "    .word 0x3ff\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord3:\n"
    "    .word 0xfffffc00\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord4:\n"
    "    .word 0x2164\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord5:\n"
    "    .word 0x17b\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord6:\n"
    "    .word 0x191\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord7:\n"
    "    .word 0x1ce4\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_660:\n"
    "    ldr r0, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord8\n"
    "    add r0, sl\n"
    "    cmp r0, #0xfe\n"
    "    bhi .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_672\n"
    "    ldr r1, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord9\n"
    "    add r1, sl\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_672:\n"
    "    cmp r1, #0\n"
    "    ble .LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_690\n"
    "    ldr r0, [sp, #0x10]\n"
    "    adds r0, #0x8c\n"
    "    ldr r0, [r0]\n"
    "    ldr r4, .LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord10\n"
    "    adds r0, r0, r4\n"
    "    bl UpdateDeepestMineFloor\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUi_690:\n"
    "    add sp, #0x18\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    movs r0, r0\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord8:\n"
    "    .word 0xfffffec5\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord9:\n"
    "    .word 0xfffffec6\n"
    ".LRelocateEntityToMap__FP14GameSceneStateiUiiiUiWord10:\n"
    "    .word 0x1be8\n"
    "    .size RelocateEntityToMap__FP14GameSceneStateiUiiiUi, . - RelocateEntityToMap__FP14GameSceneStateiUiiiUi\n"
);

// Keep the descriptor address distinct from the destination iterator during DMA insertion.
static inline DmaTransferDescriptor * SceneFillDescriptor(DmaTransferDescriptor & fill)
{
    return &fill;
}

// Reload the staged register value as a halfword before updating the display shadow.
static inline u16 * SceneHalfword(u16 & value)
{
    return &value;
}

static inline void CommitSceneDisplay(GameSceneState * state, HardwareDisplayState * display)
{
    HardwareDisplayCommand command(display);
    HardwareManagerOwner * manager = &state->manager;
    GetHardwareManagerFrameCommands(manager)->Append(&command);
    WaitForHardwareVBlank(manager);
}

static inline void UpdateSceneDialogue(UiStateOwner * window, HardwareInputState * input,
    HardwareSpriteBufferState * sprites, HardwareDisplayState * display, HardwareLinkedList * commands,
    HardwareInterruptList * interrupts, HardwareMusicPlayerSlot * music)
{
    window->Update(input, sprites, display, commands, interrupts, music);
}

static inline void ShiftPendingRequests(GameSceneScriptRequest * first, GameSceneScriptRequest * last,
    GameSceneScriptRequest * destination)
{
    for (i32 count = last - first; count > 0; --count)
        *destination++ = *first++;
}

template<u32 Capacity>
static inline void EraseSceneRequest(GameSceneScriptQueue<Capacity> & queue, GameSceneScriptRequest * position)
{
    if (queue.count != 0) {
        GameSceneScriptRequest * last = queue.End();
        GameSceneScriptRequest * next = position + 1;
        if (next != last)
            ShiftPendingRequests(next, last, position);
        --queue.count;
    }
}

template<u32 Capacity>
static inline GameSceneScriptRequest TakeFirstRequest(GameSceneScriptQueue<Capacity> & queue)
{
    GameSceneScriptRequest * first = queue.Data();
    GameSceneScriptRequest request = *first;
    // The first queue shares its base with the enclosing queue list.
    if (Capacity == 2)
        EraseSceneRequest(queue, first);
    else {
        GameSceneScriptQueue<Capacity> & source = queue;
        EraseSceneRequest(source, first);
    }
    return request;
}

template<u32 Capacity>
static inline bool QueueEmpty(GameSceneScriptQueue<Capacity> const & queue)
{
    return queue.count == 0;
}

static inline bool RequestsEmpty(GameSceneScriptQueues const & queues)
{
    return QueueEmpty(queues.queue_0) && QueueEmpty(queues.queue_1) && QueueEmpty(queues.queue_2);
}

template<u32 selection>
static inline void ShowPauseMenu(GameSceneState * state)
{
    state->pause_menu_selector = new MainMenuWidget(0, 31, 0, 1, selection);
    state->pause_menu_selector->Open();
}

static inline void InitializeSceneClock(GameSceneState * state, bool immediate)
{
    GameStateSaveImage * save = state->save;
    if (save->display_options.show_clock && !save->scripted_npc_control) {
        if (immediate)
            state->time_window->OpenImmediate();
        else
            state->time_window->Open();
    }
    RefreshSceneClock(state);
    MapClockStatusHudWidget * weather = state->time_window.Get();
    u32 const today_weather = state->save->clock.weather_today;
    SetMapClockStatusHudWeather(&weather->content, today_weather);
}

static inline void OfferHelpTopics(UiStateOwner * window, char const * first, char const * second,
    char const * third, char const * fourth)
{
    char const * empty = nullptr;
    SetUiWindowChoices(window, first, second, third, fourth, empty, empty, nullptr);
}

static inline void ClearSceneLayers(GameSceneState * state)
{
    state->display.registers.control.dispcnt &=
        ~(DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON);
    state->display.registers.blend.control &= ~BLDCNT_EFFECT_MASK;
    state->display.registers.mosaic = 0;
}

static inline void HideSceneWorld(GameSceneState * state)
{
    state->world_display_hidden = true;
    state->fade_uses_black = false;
    ClearSceneLayers(state);
}

static inline bool IsScreenFading(HardwareBlendController * blend)
{
    return blend->GetStep() != 0;
}

static inline HardwareLinkedList * SceneCommands(GameSceneState * state)
{
    return &state->links;
}

// Allocate the return scene, reserve the owner, then copy the resume request.
// A helper returning the owner moves its slot past the three-word request.
// Install the constructed pointer before passing the owner to the menu.
#define PREPARE_GAME_RETURN(owner, resume_kind) \
    Request request(resume_kind); \
    void * storage = ::operator new(sizeof(ReturnToGameScene)); \
    GameStateSaveImage * image = state->save; \
    SceneTransitionOwner owner(SceneTransitionOwner::Pending); \
    { \
        Request copy; \
        copy = request; \
        ReturnToGameScene * scene = new (InPlace, storage) ReturnToGameScene(image, &copy); \
        owner.value = scene; \
    }

SceneTransitionOwner RunGameSceneState(GameSceneState * state)
{
    HardwareInputState input(30, 4);
    HardwareSpriteBufferState sprites(0, 32);

    HardwareDisplayState * display = &state->display;
    u16 & control = display->registers.control.dispcnt;
    // Materialize zero before the first halfword write for the frame command.
    u16 zero = 0;
    control = control | static_cast<u16>(DISPCNT_FORCED_BLANK + zero);
    CommitSceneDisplay(state, display);

    enum {
        VisibleDisplayFlags = DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON
                            | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON
    };
    {
        HardwareDisplayRegisterValue value;
        u16 * target = &value.value;
        u16 * staged = SceneHalfword(value.value);
        *target = VisibleDisplayFlags;
        state->display.registers.control.dispcnt = *staged;
        *target = BLDCNT_TGT1_ALL;
        u16 & blend = state->display.registers.blend.control;
        blend = *staged;
    }

    state->song_players.Add<true>(state->music_player_1);
    state->song_players.Add<true>(state->music_player_2);
    state->song_players.Add<true>(state->music_player_3);
    state->song_players.Add<true>(state->music_player_4);

    state->screen_blend = new HardwareBlendController(&state->display);
    state->text_variables = new GameSceneTextVariables(state->save);

    if (state->resume_request.kind == GameSceneResumeRequest::AFTER_TOWN_MAP
        && state->resume_request.town_map_selection.has_selection) {
        state->game_object = CreateGameWorld(state->save, state->scene, false);
        i32 map = state->resume_request.town_map_selection.map;
        i32 x = state->resume_request.town_map_selection.x;
        i32 y = state->resume_request.town_map_selection.y;
        ChangeSceneMap(state, map, x, y);
        RelocateEntityInSceneMap(state, ENTITY_PLAYER, x, y, 0);
    } else {
        state->game_object = CreateGameWorld(state->save, state->scene, true);
    }
    state->script_state = 0;

    typedef GameSceneResumeRequest Request;
    enum {
        FROM_FIELD = 1,
#if defined(REGION_JP)
        FROM_CLOCK = 2,
#elif defined(REGION_US)
        FROM_CLOCK = 3,
#endif
        FROM_RUCKSACK,
        FROM_TOWN_MAP,
        FROM_FARM_MAP,
        FROM_FARM_STATUS,
        FROM_RECORDS,
        FROM_HELP
    };
    switch (state->resume_request.kind) {
    case 0:
        StartSceneEventScript(state, 0x396, 0);
        {
            GameScenePreservedPlayerLocation & home = gCurrentGameSceneScriptController->preserved_player_location;
            GameTime morning(6, 0);
            i32 location = MAP_FARMHOUSE;
            home.active = true;
            home.map = location;
            memcpy(&home.time.encoded, &morning, sizeof(morning));
        }
        break;
    case FROM_FIELD:
        state->game_object->ResumeUpdates();
        state->time_window = new MapClockStatusHudWidget(0, 31, 0, 1);
        InitializeSceneClock(state, false);
        state->screen_blend->Begin(0x889, 1, 1);
        break;
    case FROM_FARM_STATUS:
        state->script_state = 1;
        ShowPauseMenu<4>(state);
        state->screen_blend->Begin(0x889, 1, 1);
        break;
    case FROM_RECORDS:
        state->script_state = 1;
        ShowPauseMenu<5>(state);
        state->screen_blend->Begin(0x889, 1, 1);
        break;
    case FROM_RUCKSACK:
        state->script_state = 1;
        ShowPauseMenu<1>(state);
        state->screen_blend->Begin(0x889, 1, 1);
        break;
    case FROM_CLOCK:
        state->script_state = 1;
        state->game_object->ResumeUpdates();
        ShowPauseMenu<0>(state);
        state->screen_blend->Begin(0x889, 1, 1);
        break;
    case FROM_TOWN_MAP:
        state->script_state = 1;
        ShowPauseMenu<2>(state);
        state->screen_blend->Begin(0x889, 1, 1);
        break;
    case FROM_FARM_MAP:
        state->script_state = 1;
        ShowPauseMenu<3>(state);
        state->screen_blend->Begin(0x889, 1, 1);
        break;
    case FROM_HELP:
        state->script_state = 6;
        state->talk_window = new UiStateOwner(0, 31, 0, 1, ObjTileCollection(), ObjPaletteCollection());
        OpenUiWindowImmediately(state->talk_window.Get());
        OfferHelpTopics(state->talk_window.Get(), gText_HelpMenu_Crops, gText_HelpMenu_Animals,
            gText_HelpMenu_UsefulTips, gText_HelpMenu_Exit);
        state->screen_blend->Begin(0x889, 1, 1);
        break;
    case Request::AFTER_FARM_INHERITANCE_FLASHBACK:
        {
            GameScenePreservedPlayerLocation & home = gCurrentGameSceneScriptController->preserved_player_location;
            GameTime morning(6, 0);
            i32 location = MAP_FARMHOUSE;
            home.active = true;
            home.map = location;
            memcpy(&home.time.encoded, &morning, sizeof(morning));
        }
    case Request::AFTER_SUPERMARKET_SHOP:
    case Request::AFTER_SUPERMARKET_PURCHASE:
    case Request::AFTER_WON_SHOP:
    case Request::AFTER_CARPENTER_SHOP:
    case Request::AFTER_BLACKSMITH_SHOP:
    case Request::AFTER_CLINIC_SHOP:
    case Request::AFTER_BEACH_CAFE_SHOP:
    case Request::AFTER_YODEL_RANCH_SHOP:
    case Request::AFTER_WINERY_SHOP:
    case Request::AFTER_INN_SHOP:
    case Request::AFTER_POULTRY_FARM_SHOP:
    case Request::AFTER_POULTRY_FARM_SHOP + 1:
    case Request::AFTER_SPECIAL_MERCHANT_SHOP:
    case Request::AFTER_GIFT_WRAPPING:
    case Request::AFTER_REFERENCE_PAGE:
    case Request::AFTER_CALENDAR:
    case Request::AFTER_TOOL_CHEST:
    case Request::AFTER_REFRIGERATOR:
    case Request::AFTER_SHELF:
    case Request::AFTER_CLOCK:
    case Request::AFTER_COOKING_MENU:
    case Request::AFTER_RECIPE_LIST:
    case Request::AFTER_HORSE_RACE_MEDAL_EXCHANGE:
    case Request::AFTER_FRISBEE_SCOREBOARD:
    case Request::AFTER_TOWN_MAP:
    case Request::AFTER_RUCKSACK_MENU:
    case Request::AFTER_NAME_ENTRY:
    case Request::AFTER_STAFF_CREDITS:
    case Request::AFTER_FARMING_TUTORIAL:
        HideSceneWorld(state);
        SuspendSceneWorldForScript(state);
        break;
    case Request::AFTER_GAMECUBE_LINK:
        HideSceneWorld(state);
        gCurrentGameSceneScriptController->script_engine.Push(state->resume_request.gamecube_link_result);
        SuspendSceneWorldForScript(state);
        break;
    case Request::AFTER_HORSE_RACE: {
        HideSceneWorld(state);
        HorseRaceSaveData const & race = state->save->horse_race;
        i32 result;
        if (race.race_cancelled)
            result = -1;
        else if (race.round_index == 3)
            result = race.player_horse_won ? 1 : 2;
        else
            result = 0;
        gCurrentGameSceneScriptController->script_engine.Push(result);
        SuspendSceneWorldForScript(state);
        break;
    }
    case Request::AFTER_FESTIVAL_ANIMAL_SELECTION:
        HideSceneWorld(state);
        gCurrentGameSceneScriptController->script_engine.Push(state->resume_request.festival_animal_index);
        SuspendSceneWorldForScript(state);
        break;
    case Request::AFTER_FRISBEE_GAME:
        HideSceneWorld(state);
        {
            ScriptEngine & engine = gCurrentGameSceneScriptController->script_engine;
            u8 const * selected = &state->save->animal_festival_opponents.entries[0].animal_index;
            i32 result = *selected == 0;
            engine.Push(result);
        }
        SuspendSceneWorldForScript(state);
        break;
    case Request::AFTER_HARVEST_SPRITE_ANIMALCARE_MINIGAME:
    case Request::AFTER_HARVEST_SPRITE_HARVESTING_MINIGAME:
    case Request::AFTER_HARVEST_SPRITE_WATERING_MINIGAME:
    case Request::AFTER_CHICKEN_FESTIVAL_CONTEST:
        HideSceneWorld(state);
        gCurrentGameSceneScriptController->script_engine.Push(state->resume_request.harvest_sprite_minigame_succeeded);
        SuspendSceneWorldForScript(state);
        break;
    default:
        break;
    }

    for (;;) {
        UpdateHardwareKeyRepeat(&input);
        GameCalendar previous = state->save->clock.calendar;
        rand();
        u32 busy = 0;
        switch (state->script_state) {
        case 0:
            busy = IsScreenFading(state->screen_blend.Get());
            break;
        case 1: case 2: case 3: case 4: case 5:
        case 6: case 7: case 8: case 9: case 10:
        case 11: case 12: case 13: case 14: case 15:
        case 16: case 17: case 20: case 24:
            busy = true;
            break;
        case 18: case 19: case 21: case 22: case 23:
        case 25: case 26: case 27: case 28: case 29:
            busy = false;
            break;
        }
        switch (state->script_state) {
        case 0: case 3: case 4: case 5: case 7: {
            MapClockStatusHudWidget * clock = state->time_window.Get();
            clock->Draw(&sprites, &state->display, SceneCommands(state),
                GetHardwareManagerFrameCommands(&state->manager));
            break;
        }
        case 1: case 8: case 9: case 13: {
            MainMenuWidget * menu = state->pause_menu_selector.Get();
            menu->Update(&input,
                &sprites, &state->display, SceneCommands(state), GetHardwareManagerFrameCommands(&state->manager),
                &state->music_player_3);
            break;
        }
        case 6: case 10: case 11: case 12: {
            UiStateOwner * window = state->talk_window.Get();
            UpdateSceneDialogue(window, &input, &sprites, &state->display, SceneCommands(state),
                GetHardwareManagerFrameCommands(&state->manager), &state->music_player_3);
            break;
        }
        case 2:
            if (UiStateOwner * window = state->talk_window.Get())
                UpdateSceneDialogue(window, &input, &sprites, &state->display, SceneCommands(state),
                    GetHardwareManagerFrameCommands(&state->manager), &state->music_player_3);
            // Fall through to draw the clock alongside the dialogue.
        case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29:
            if (!state->world_display_hidden)
                if (MapClockStatusHudWidget * clock = state->time_window.Get())
                    clock->Draw(&sprites, &state->display, SceneCommands(state),
                    GetHardwareManagerFrameCommands(&state->manager));
            break;
        case 14: case 15: case 16: case 20:
            if (UiStateOwner * window = state->talk_window.Get())
                UpdateSceneDialogue(window, &input, &sprites, &state->display, SceneCommands(state),
                    GetHardwareManagerFrameCommands(&state->manager), &state->music_player_3);
            break;
        case 17:
            if (UiStateOwner * window = state->talk_window.Get()) {
                HardwareKeySnapshot keys;
                keys.value = input.repeated;
                // Filter the repeat snapshot without changing the live input.
                HardwareKeySnapshot::Buttons & buttons = keys.buttons;
                buttons.b = 0;
                buttons.up = 0;
                buttons.down = 0;
                buttons.left = 0;
                buttons.right = 0;
                HardwareInputState filtered(keys.value);
                UpdateSceneDialogue(window, &filtered, &sprites, &state->display, SceneCommands(state),
                    GetHardwareManagerFrameCommands(&state->manager), &state->music_player_3);
            }
            break;
        case 18:
            if (IsScreenFading(state->screen_blend.Get()) && !state->world_display_hidden)
                if (MapClockStatusHudWidget * clock = state->time_window.Get())
                    clock->Draw(&sprites, &state->display, SceneCommands(state),
                        GetHardwareManagerFrameCommands(&state->manager));
            break;
        case 19:
            if (!state->world_display_hidden)
                if (MapClockStatusHudWidget * clock = state->time_window.Get())
                    clock->Draw(&sprites, &state->display, SceneCommands(state),
                        GetHardwareManagerFrameCommands(&state->manager));
            break;
        }

        switch (state->script_state) {
        case 0: {
            u32 pressed = input.pressed;
            HardwareKeySnapshot held;
            held.value = input.held;
            if (pressed & (START_BUTTON | SELECT_BUTTON)) {
                u32 phase = state->time_window->GetPhase();
                DogBallEntity * ball = static_cast<DogBallEntity *>(state->game_object->GetEntity(ENTITY_BALL));
                GameSceneScriptQueues & queues = gCurrentGameSceneScriptController->queues;
                PlayerActor * player = static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER));
                if ((phase == 3 || phase == 0) && RequestsEmpty(queues)
                    && (!ball || !ball->IsInFlight()) && player->vfunc_94()) {
                    u8 const & shoulders = held.bytes[1];
                    if (shoulders & (L_BUTTON >> 8)) {
                        if (pressed & START_BUTTON) {
                            state->script_state = 4;
                            state->screen_blend->End(0x889, 1, 1);
                        } else if (pressed & SELECT_BUTTON) {
                            state->script_state = 5;
                            state->screen_blend->End(0x889, 1, 1);
                        }
                    } else if (!state->save->scripted_npc_control && (pressed & START_BUTTON)) {
                        state->time_window->Close();
                        state->script_state = 7;
                    } else if (pressed & SELECT_BUTTON) {
                        state->script_state = 3;
                        state->screen_blend->End(0x889, 1, 1);
                    }
                }
            }
            break;
        }
        case 3:
            if (!IsScreenFading(state->screen_blend.Get())) {
                PREPARE_GAME_RETURN(next, FROM_FIELD);
                state->pending_transition = new FarmStatusScreenTransition(next, state->save, 1);
                return state->pending_transition;
            }
            break;
        case 4: {
            if (!IsScreenFading(state->screen_blend.Get())) {
                state->pending_transition = new TownMapTransition(0, state->save);
                return state->pending_transition;
            }
            break;
        }
        case 5:
            if (!IsScreenFading(state->screen_blend.Get())) {
                PREPARE_GAME_RETURN(next, FROM_FIELD);
                state->pending_transition = new FarmMapScreenTransition(state->save, next);
                return state->pending_transition;
            }
            break;
        case 13:
            if (state->pause_menu_selector->GetPhase() == 0) {
                state->pause_menu_selector = nullptr;
                state->talk_window = new UiStateOwner(0, 31, 0, 1, ObjTileCollection(), ObjPaletteCollection());
                OpenUiWindow(state->talk_window.Get());
                state->script_state = 12;
            }
            break;
        case 12:
            if (state->talk_window->GetState() == 3) {
                OfferHelpTopics(state->talk_window.Get(), gText_HelpMenu_Crops, gText_HelpMenu_Animals,
                    gText_HelpMenu_UsefulTips, gText_HelpMenu_Exit);
                state->script_state = 6;
            }
            break;
        case 6:
            if (!IsScreenFading(state->screen_blend.Get())) {
                if (state->talk_window->GetState() == 6) {
                    u32 pressed = input.pressed;
                    if (pressed & B_BUTTON) {
                        CloseUiWindow(state->talk_window.Get());
                        state->script_state = 10;
                    }
                } else {
                    switch (static_cast<i32>(state->talk_window->GetChoiceResult())) {
                    case 1: {
                        state->screen_blend->End(0x889, 1, 1);
                        state->script_state = 11;
                        PREPARE_GAME_RETURN(next, FROM_HELP);
                        state->pending_transition = new FarmingTutorialTransition(next, FARMING_TUTORIAL_CROPS);
                        break;
                    }
                    case 2: {
                        state->screen_blend->End(0x889, 1, 1);
                        state->script_state = 11;
                        PREPARE_GAME_RETURN(next, FROM_HELP);
                        state->pending_transition = new FarmingTutorialTransition(next, FARMING_TUTORIAL_ANIMALS);
                        break;
                    }
                    case 3: {
                        state->screen_blend->End(0x889, 1, 1);
                        state->script_state = 11;
                        PREPARE_GAME_RETURN(next, FROM_HELP);
                        state->pending_transition = new ReferencePageTransition(next, state->save, 189);
                        break;
                    }
                    case 4:
                        CloseUiWindow(state->talk_window.Get());
                        state->script_state = 10;
                        break;
                    }
                }
            }
            break;
        case 10:
            if (state->talk_window->GetState() == 0) {
                state->talk_window = nullptr;
                ShowPauseMenu<6>(state);
                state->script_state = 1;
            }
            break;
        case 11:
            if (!IsScreenFading(state->screen_blend.Get()))
                return state->pending_transition;
            break;
        case 7:
            if (state->time_window->GetPhase() == 0) {
                state->time_window = nullptr;
                ShowPauseMenu<0>(state);
                state->script_state = 1;
            }
            break;
        case 1:
            if (state->pause_menu_selector->GetPhase() == 3) {
                u32 pressed = input.pressed;
                // Start and B are tested independently on the same pressed snapshot.
                if (pressed & A_BUTTON) {
                    u32 help = 0;
                    switch (state->pause_menu_selector->GetSelection()) {
                    case 0: {
                        PREPARE_GAME_RETURN(next, FROM_CLOCK);
                        state->pending_transition = new ClockTransition(state->save, next);
                        break;
                    }
                    case 2: {
                        void * map = ::operator new(sizeof(TownMapTransition));
                        GameStateSaveImage * game = state->save;
                        state->pending_transition = new (InPlace, map) TownMapTransition(1, game);
                        break;
                    }
                    case 3: {
                        PREPARE_GAME_RETURN(next, FROM_FARM_MAP);
                        state->pending_transition = new FarmMapScreenTransition(state->save, next);
                        break;
                    }
                    case 4: {
                        PREPARE_GAME_RETURN(next, FROM_FARM_STATUS);
                        state->pending_transition = new FarmStatusScreenTransition(next, state->save, 0);
                        break;
                    }
                    case 5: {
                        PREPARE_GAME_RETURN(next, FROM_RECORDS);
                        state->pending_transition = new RecordsScreenTransition(next, state->save);
                        break;
                    }
                    case 1: {
                        PREPARE_GAME_RETURN(next, FROM_RUCKSACK);
                        state->pending_transition = new RucksackMenuTransition(next, state->save);
                        break;
                    }
                    case 6:
                        help = true;
                        state->pause_menu_selector->Close();
                        state->script_state = 13;
                        break;
                    }
                    if (!help) {
                        state->pause_menu_selector->DisableInput();
                        state->screen_blend->End(0x889, 1, 1);
                        state->script_state = 9;
                    }
                } else if (((pressed << 28) >> 31) + ((pressed << 30) >> 31)) {
                    state->pause_menu_selector->Close();
                    state->script_state = 8;
                }
            }
            break;
        case 8:
            if (state->pause_menu_selector->GetPhase() == 0) {
                state->pause_menu_selector = nullptr;
                state->time_window = new MapClockStatusHudWidget(0, 31, 0, 1);
                InitializeSceneClock(state, false);
                state->script_state = 0;
            }
            break;
        case 9:
            if (!IsScreenFading(state->screen_blend.Get()))
                return state->pending_transition;
            break;
        case 2: {
            AScriptEngine * engine = &gCurrentGameSceneScriptController->script_engine;
            if (!engine->RunUntilYield()) {
                GameSceneScriptQueues & queues = gCurrentGameSceneScriptController->queues;
                if (!RequestsEmpty(queues)) {
                    GameSceneScriptRequest request;
                    if (!QueueEmpty(queues.queue_0))
                        request = TakeFirstRequest(queues.queue_0);
                    else if (!QueueEmpty(queues.queue_1))
                        request = TakeFirstRequest(queues.queue_1);
                    else if (!QueueEmpty(queues.queue_2))
                        request = TakeFirstRequest(queues.queue_2);
                    else
                        request.Assign(0, 0);
                    gCurrentGameSceneScriptController->script_engine.LoadById(
                        request.script_id, request.context_value);
                } else {
                    if (state->talk_window.Get())
                        state->talk_window = nullptr;
                    FixedStr<899> ** slot = &state->memorial_text;
                    FixedStr<899> * cleared = nullptr;
                    if (cleared != *slot)
                        delete *slot;
                    *slot = cleared;
                    state->game_object->ResumeUpdates();
                    if (!state->time_window.Get())
                        state->time_window = new MapClockStatusHudWidget(0, 31, 0, 1);
                    InitializeSceneClock(state, true);
                    state->script_state = 0;
                }
            }
            break;
        }
        case 14:
            if (state->talk_window->GetState() == 3)
                state->script_state = 2;
            break;
        case 15:
            if (state->talk_window->GetState() == 0) {
                state->talk_window = nullptr;
                state->script_state = 2;
            }
            break;
        case 16:
            if (state->talk_window->GetState() == 3)
                state->script_state = 2;
            break;
        case 17: {
            u32 keys = input.repeated;
            switch (state->talk_window->GetState()) {
            case 0: case 1: case 2: case 3: case 6:
                state->script_state = 2;
                gCurrentGameSceneScriptController->script_engine.Push(4);
                break;
            case 4: case 5:
                if (keys & B_BUTTON) {
                    state->script_state = 2;
                    gCurrentGameSceneScriptController->script_engine.Push(5);
                } else if (keys & DPAD_UP) {
                    state->script_state = 2;
                    gCurrentGameSceneScriptController->script_engine.Push(0);
                } else if (keys & DPAD_DOWN) {
                    state->script_state = 2;
                    gCurrentGameSceneScriptController->script_engine.Push(1);
                } else if (keys & DPAD_LEFT) {
                    state->script_state = 2;
                    gCurrentGameSceneScriptController->script_engine.Push(2);
                } else if (keys & DPAD_RIGHT) {
                    state->script_state = 2;
                    gCurrentGameSceneScriptController->script_engine.Push(3);
                }
                break;
            }
            break;
        }
        case 18:
            if (!IsScreenFading(state->screen_blend.Get())) {
                state->world_display_hidden = true;
                ClearSceneLayers(state);
                state->script_state = 2;
            }
            break;
        case 19:
            if (!IsScreenFading(state->screen_blend.Get()))
                state->script_state = 2;
            break;
        case 21:
            if (--state->wait_frames == 0)
                state->script_state = 2;
            break;
        case 22:
            if (IsActorAxisMotionComplete(*state->waiting_entity)) {
                state->waiting_entity = nullptr;
                state->script_state = 2;
            }
            break;
        case 20:
            if (state->talk_window->GetState() != 6) {
                gCurrentGameSceneScriptController->script_engine.Push(state->talk_window->GetChoiceResult());
                state->script_state = 2;
            }
            break;
        case 23:
            if (state->game_object->IsCameraMovementComplete())
                state->script_state = 2;
            break;
        case 25:
            if (!static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER))->vfunc_3C())
                state->script_state = 2;
            break;
        case 26:
            if (state->screen_flash_frame == ARRAY_COUNT(gScreenFlashBlendStrengths)) {
                state->screen_flash_active = 0;
                state->display.registers.control.dispcnt &= ~DISPCNT_BG0_ON;
                HardwareDisplayRegisterValue value;
                u16 * target = &value.value;
                *target = BLDCNT_TGT1_ALL;
                u16 * staged = SceneHalfword(value.value);
                u16 & control = state->display.registers.blend.control;
                control = *staged;
                *target = 0;
                u16 & alpha = state->display.registers.blend.alpha;
                alpha = *staged;
                state->script_state = 2;
            } else {
                {
                    u16 color = state->screen_flash_color;
                    HardwareDmaQueue * dma = &state->dma_queue;
                    DmaTransferDescriptor fill;
                    fill.SetFill(color, &BG_PLTT_BANKS[0][1], sizeof(u16));
                    DmaTransferDescriptor const * source = SceneFillDescriptor(fill);
                    dma->PushBack(*source);
                }
                state->screen_flash_strength = gScreenFlashBlendStrengths[state->screen_flash_frame];
                HardwareDisplayRegisterValue value;
                value.value = 0x1000 + state->screen_flash_strength;
                u16 & alpha = state->display.registers.blend.alpha;
                alpha = *SceneHalfword(value.value);
                ++state->screen_flash_frame;
            }
            break;
        case 24:
            return state->pending_transition;
        case 27:
            if (!HasEntityStarSparkleEffect(state->game_object->GetEntity(93)))
                state->script_state = 2;
            break;
        case 28:
            if (IsEntityNewYearSunriseEffectComplete(state->game_object->GetEntity(93)))
                state->script_state = 2;
            break;
        case 29:
            if (!state->bgm_player.IsUnpaused())
                state->script_state = 2;
            break;
        }

        if (!busy) {
            GameObjectUpdateContext update;
            GameObjectUpdateContext * context = &update;
            update.input = &input;
            state->game_object->Update(*context);
        }
        if (state->world_display_hidden) {
            u32 black = state->fade_uses_black;
            u32 color = 0xffff;
            if (black)
                color = 0;
            {
                HardwareDmaQueue * dma = &state->dma_queue;
                DmaTransferDescriptor fill;
                fill.SetFill(color, BG_PLTT_BANKS[0], sizeof(u16));
                DmaTransferDescriptor const * source = SceneFillDescriptor(fill);
                dma->PushBack(*source);
            }
        } else {
            GameObjectDrawContext draw;
            HardwareLinkedList * links = &state->links;
            draw.queue = &state->dma_queue;
            draw.display = &state->display;
            draw.sprites = &sprites;
            draw.commands = links;
            state->game_object->Draw(draw);
        }

        MapClockStatusHudWidget * clock = state->time_window.Get();
        if (clock) {
            GameStateSaveImage * save = state->save;
            GameCalendar const * today;
            // Keep the calendar pointer live through the final colon update.
            THUMB_REGISTER_SCOPE(2, today = &save->clock.calendar);

            u32 old_minute = previous.time.clock_minute;
            u32 minute = today->time.clock_minute;
            // Match the register priority of the saved minute.
            THUMB_REGISTER_SCOPE(2, old_minute = static_cast<u8>(old_minute));
            minute = static_cast<u8>(minute);
            if (old_minute != minute) {
                if (static_cast<u8>(minute % 10) == 0) {
                    u32 digits = today->time.clock_minute / 10u * 10;
                    SetMapClockStatusHudMinuteDigits(&clock->content, digits);
                    if (previous.time.clock_hour != today->time.clock_hour) {
                        MapClockStatusHudWidget * hours = state->time_window.Get();
                        u32 displayed_hour = today->time.clock_hour;
                        SetMapClockStatusHudHour(&hours->content, displayed_hour);
                        u32 old_day;
                        // Read the saved day before advancing the weekday calculation.
                        do {
                            old_day = previous.date.GetDay() + 1;
                        } while (0);
                        u32 day = save->clock.calendar.date.GetDay() + 1;
                        if (old_day != day) {
                            clock = state->time_window.Get();
                            u32 year = save->clock.calendar.year.GetCycleYear();
                            u32 season = save->clock.calendar.date.GetSeason();
                            year += 6;
                            GameWeekday weekday(year * 120 + season * 30 + day - 1);
                            u8 day_of_week = weekday.value;
                            SetMapClockStatusHudDayAndWeekday(&clock->content, day, day_of_week);
                            if (previous.date.GetSeason() != save->clock.calendar.date.GetSeason())
                                SetMapClockStatusHudSeason(&state->time_window->content,
                                    save->clock.calendar.date.GetSeason());
                        }
                    }
                }
                MapClockStatusHudWidget * indicator = state->time_window.Get();
                u8 colon = today->time.clock_minute & 1;
                SetMapClockStatusHudColonVisible(&indicator->content, colon);
            }
            MapClockStatusHudWidget * weather = state->time_window.Get();
            u32 const today_weather = state->save->clock.weather_today;
            SetMapClockStatusHudWeather(&weather->content, today_weather);
            ToolStack const & held = state->save->farmer.held_tool;
            if (held.IsEmpty()) {
                ClearMapClockStatusHudToolIcon(&state->time_window->content);
            } else {
                Tool tool = state->save->farmer.GetUpgradedTool(held.GetTool());
                u32 icon = tool.GetIconId();
                SetMapClockStatusHudToolIcon(&state->time_window->content, icon);
            }
        }
        if (!state->screen_flash_active)
            state->screen_blend->Update();
        if (state->script_state == 0) {
            GameSceneScriptQueues & queues = gCurrentGameSceneScriptController->queues;
            if (!RequestsEmpty(queues) && !IsScreenFading(state->screen_blend.Get())) {
                PlayerActor * player = static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER));
                if (!player || !player->IsClockPausedByAction()) {
                    GameSceneScriptRequest request;
                    if (!QueueEmpty(queues.queue_0))
                        request = TakeFirstRequest(queues.queue_0);
                    else if (!QueueEmpty(queues.queue_1))
                        request = TakeFirstRequest(queues.queue_1);
                    else if (!QueueEmpty(queues.queue_2))
                        request = TakeFirstRequest(queues.queue_2);
                    else
                        request.Assign(0, 0);
                    StartSceneEventScript(state, request.script_id, request.context_value);
                }
            }
        }
        UpdateGameSceneHardwareFrame(state, &sprites);
    }
}

#undef PREPARE_GAME_RETURN

GameSceneState::~GameSceneState()
{
    delete memorial_text;
}

#include FOMT_TEXT_INCLUDE(game_scene_state_2.cc)
