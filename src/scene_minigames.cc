#pragma implementation "scene_minigames.cc"
#include "constants/entities.h"
#include "prelude.h"
#include "scene_minigames.hh"
#include "game_scene.hh"
#include "game_state.hh"
#include "game_scene_return.hh"
#include "scene_animal_care_minigame.hh"
#include "scene_harvesting_minigame.hh"
#include "scene_watering_minigame.hh"
#include "scene_chicken_festival.hh"
#include "time_of_day.hh"

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global Run__27ChickenFestivalContestScene\n"
    "    .type Run__27ChickenFestivalContestScene, %function\n"
    "    .thumb_func\n"
    "Run__27ChickenFestivalContestScene:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x40\n"
    "    mov sb, r0\n"
    "    adds r6, r1, #0\n"
    "    ldr r0, [r6, #8]\n"
    "    movs r1, #0x84\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    bl GetContestAnimalIndex__C4Coop\n"
    "    adds r1, r0, #0\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    cmp r1, r0\n"
    "    bne .LRun__27ChickenFestivalContestScene_60\n"
    "    ldr r0, [r6, #4]\n"
    "    movs r2, #0\n"
    "    str r2, [r6, #4]\n"
    "    str r0, [sp]\n"
    "    mov r1, sp\n"
    "    str r1, [sp, #0x20]\n"
    "    str r0, [sp, #0x24]\n"
    "    str r2, [r1]\n"
    "    mov r2, sb\n"
    "    str r0, [r2]\n"
    "    b .LRun__27ChickenFestivalContestScene_98\n"
    ".LRun__27ChickenFestivalContestScene_60:\n"
    "    ldr r0, [r6, #8]\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    bl GetChicken__4CoopUi\n"
    "    mov r8, r0\n"
    "    cmp r0, #0\n"
    "    bne .LRun__27ChickenFestivalContestScene_118\n"
    "    ldr r1, [r6, #4]\n"
    "    str r0, [r6, #4]\n"
    "    str r1, [sp]\n"
    "    mov r0, sp\n"
    "    str r0, [sp, #0x28]\n"
    "    str r1, [sp, #0x2c]\n"
    "    mov r2, r8\n"
    "    str r2, [r0]\n"
    "    mov r0, sb\n"
    "    str r1, [r0]\n"
    ".LRun__27ChickenFestivalContestScene_98:\n"
    "    ldr r1, [sp]\n"
    "    cmp r1, #0\n"
    "    beq .LRun__27ChickenFestivalContestScene_332\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    "    b .LRun__27ChickenFestivalContestScene_332\n"
    ".LRun__27ChickenFestivalContestScene_118:\n"
    "    add r5, sp, #4\n"
    "    adds r0, r5, #0\n"
    "    bl __22ChickenFestivalEntrant\n"
    "    ldr r0, [r6, #8]\n"
    "    movs r3, #0xc8\n"
    "    str r3, [sp, #0x30]\n"
    "    ldrb r0, [r0, #0x10]\n"
    "    lsrs r2, r0, #3\n"
    "    lsls r1, r2, #3\n"
    "    subs r1, r1, r2\n"
    "    lsls r0, r0, #0x1d\n"
    "    lsrs r0, r0, #0x1d\n"
    "    adds r1, r1, r0\n"
    "    str r1, [sp, #0x34]\n"
    "    add r2, sp, #0x34\n"
    "    add r0, sp, #0x30\n"
    "    cmp r3, r1\n"
    "    bls .LRun__27ChickenFestivalContestScene_158\n"
    "    adds r0, r2, #0\n"
    ".LRun__27ChickenFestivalContestScene_158:\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0\n"
    "    mov sl, r1\n"
    "    strb r0, [r5, #0x10]\n"
    "    mov r0, r8\n"
    "    bl GetName__C6Animal\n"
    "    adds r7, r0, #0\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, #0xc\n"
    "    bls .LRun__27ChickenFestivalContestScene_186\n"
    "    movs r4, #0xc\n"
    ".LRun__27ChickenFestivalContestScene_186:\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r7, #0\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r0, r5, r4\n"
    "    mov r2, sl\n"
    "    strb r2, [r0]\n"
    "    mov r0, r8\n"
    "    bl GetAffection__C6Animal\n"
    "    strb r0, [r5, #0x11]\n"
    "    ldr r0, [r6, #8]\n"
    "    ldr r1, .LRun__27ChickenFestivalContestSceneWord0\n"
    "    adds r0, r0, r1\n"
    "    bl GetFarmerOutfitColor\n"
    "    strb r0, [r5, #0x12]\n"
    "    add r7, sp, #0x18\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r5, #0\n"
    "    bl __28ChickenFestivalMinigameSceneRC22ChickenFestivalEntrant\n"
    "    mov r0, sp\n"
    "    adds r1, r7, #0\n"
    "    bl Run__28ChickenFestivalMinigameScene\n"
    "    ldr r1, [sp]\n"
    "    cmp r1, #0\n"
    "    beq .LRun__27ChickenFestivalContestScene_258\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".LRun__27ChickenFestivalContestScene_258:\n"
    "    adds r0, r7, #0\n"
    "    bl HasWon__C28ChickenFestivalMinigameScene\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LRun__27ChickenFestivalContestScene_276\n"
    "    mov r0, r8\n"
    "    bl SetFestivalWinner__6Animal\n"
    ".LRun__27ChickenFestivalContestScene_276:\n"
    "    ldr r4, [r6, #4]\n"
    "    adds r0, r7, #0\n"
    "    bl HasWon__C28ChickenFestivalMinigameScene\n"
    "    strb r0, [r4, #0xc]\n"
    "    ldr r1, [r6, #4]\n"
    "    mov r2, sl\n"
    "    str r2, [r6, #4]\n"
    "    str r1, [sp]\n"
    "    mov r0, sp\n"
    "    str r0, [sp, #0x38]\n"
    "    str r1, [sp, #0x3c]\n"
    "    str r2, [r0]\n"
    "    mov r2, sb\n"
    "    str r1, [r2]\n"
    "    ldr r1, [sp]\n"
    "    cmp r1, #0\n"
    "    beq .LRun__27ChickenFestivalContestScene_324\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".LRun__27ChickenFestivalContestScene_324:\n"
    "    adds r0, r7, #0\n"
    "    movs r1, #2\n"
    "    bl _._28ChickenFestivalMinigameScene\n"
    ".LRun__27ChickenFestivalContestScene_332:\n"
    "    mov r0, sb\n"
    "    add sp, #0x40\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    movs r0, r0\n"
    ".LRun__27ChickenFestivalContestSceneWord0:\n"
    "    .word 0x1be8\n"
    "    .size Run__27ChickenFestivalContestScene, . - Run__27ChickenFestivalContestScene\n"
);

SceneTransitionOwner HarvestSpriteAnimalCareScene::Run()
{
    HarvestSpriteAnimalCareSetup setup;
    switch (sprite_id)
    {
    case ENTITY_STAID: setup.sprite_variant = 0; break;
    case ENTITY_NAPPY: setup.sprite_variant = 2; break;
    case ENTITY_BOLD: setup.sprite_variant = 3; break;
    case ENTITY_CHEF: setup.sprite_variant = 4; break;
    case ENTITY_AQUA: setup.sprite_variant = 5; break;
    case ENTITY_HOGGY: setup.sprite_variant = 6; break;
    case ENTITY_TIMID: setup.sprite_variant = 1; break;
    }
    HarvestSprite * sprite = save->npcs.GetHarvestSpriteByCharacterId(sprite_id);
    setup.experience = sprite->GetMinigameExp(HarvestSprite::TASK_ANIMALS);
    HarvestSpriteAnimalCareUiScene ui(setup);
    ui.Run();
    bool succeeded = ui.Succeeded();
    sprite->SetPlayedMinigame(HarvestSprite::TASK_ANIMALS, succeeded);
    static_cast<ReturnToGameScene *>(continuation.get())->request.harvest_sprite_minigame_succeeded = succeeded;
    save->UpdateAnimalCareMinigameRecord(ui.GetScore());
    return SceneTransitionOwner(continuation.release());
}

SceneTransitionOwner HarvestSpriteHarvestingScene::Run()
{
    HarvestSpriteHarvestingSetup setup;
    switch (sprite_id)
    {
    case ENTITY_STAID: setup.sprite_variant = 0; break;
    case ENTITY_NAPPY: setup.sprite_variant = 2; break;
    case ENTITY_BOLD: setup.sprite_variant = 3; break;
    case ENTITY_CHEF: setup.sprite_variant = 4; break;
    case ENTITY_AQUA: setup.sprite_variant = 5; break;
    case ENTITY_HOGGY: setup.sprite_variant = 6; break;
    case ENTITY_TIMID: setup.sprite_variant = 1; break;
    }
    HarvestSprite * sprite = save->npcs.GetHarvestSpriteByCharacterId(sprite_id);
    setup.experience = sprite->GetMinigameExp(HarvestSprite::TASK_HARVEST);
    HarvestSpriteHarvestingUiScene ui(setup);
    ui.Run();
    bool succeeded = ui.Succeeded();
    sprite->SetPlayedMinigame(HarvestSprite::TASK_HARVEST, succeeded);
    static_cast<ReturnToGameScene *>(continuation.get())->request.harvest_sprite_minigame_succeeded = succeeded;
    save->UpdateHarvestingMinigameRecord(ui.GetScore());
    return SceneTransitionOwner(continuation.release());
}

SceneTransitionOwner HarvestSpriteWateringScene::Run()
{
    HarvestSpriteWateringSetup setup;
    switch (sprite_id)
    {
    case ENTITY_STAID: setup.sprite_variant = 0; break;
    case ENTITY_NAPPY: setup.sprite_variant = 2; break;
    case ENTITY_BOLD: setup.sprite_variant = 3; break;
    case ENTITY_CHEF: setup.sprite_variant = 4; break;
    case ENTITY_AQUA: setup.sprite_variant = 5; break;
    case ENTITY_HOGGY: setup.sprite_variant = 6; break;
    case ENTITY_TIMID: setup.sprite_variant = 1; break;
    }
    HarvestSprite * sprite = save->npcs.GetHarvestSpriteByCharacterId(sprite_id);
    setup.experience = sprite->GetMinigameExp(HarvestSprite::TASK_WATER);
    HarvestSpriteWateringUiScene ui(setup);
    ui.Run();
    bool succeeded = ui.Succeeded();
    sprite->SetPlayedMinigame(HarvestSprite::TASK_WATER, succeeded);
    static_cast<ReturnToGameScene *>(continuation.get())->request.harvest_sprite_minigame_succeeded = succeeded;
    save->UpdateWateringMinigameRecord(ui.GetScore());
    return SceneTransitionOwner(continuation.release());
}
