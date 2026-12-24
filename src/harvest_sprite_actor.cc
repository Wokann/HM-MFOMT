#include "constants/animations.h"
#include "constants/articles.h"
#include "constants/entities.h"
#include "constants/field.h"
#include "constants/food.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "harvest_sprite_actor.hh"
#include "actor_movement.hh"
#include "npc_collection.hh"
#include "farm.hh"
#include "new.hh"
#include "animal_actor.hh"
#include "player_actor.hh"
#include "world_prop_entities.hh"
#include "random.hh"
#include "game_object.hh"
#include "time_of_day_types.hh"
#include "utility/algorithm.hh"
#include "utility/vec2.hh"
#include "mfomt_scripts.h"

extern "C" char const gCppRuntimeError_EntityUiAfterOffsets[] =
    "Error";

extern "C" ActorBehaviorTiming const gHarvestSpriteWanderTimings[HARVEST_SPRITE_BEHAVIOR_COUNT] = {
    { 20, 1, 3, 0 },
    { 50, 1, 3, 0 },
    { 20, 3, 3, 0 },
    { 10, 3, 3, 0 },
    {  0, 0, 0, 0 },
};

extern "C" u16 const gHarvestSpriteBehaviorAnimations[HARVEST_SPRITE_COUNT][HARVEST_SPRITE_BEHAVIOR_COUNT] = {
    {
        ANIMATION_STAID_IDLE,
        ANIMATION_STAID_WALK,
        ANIMATION_STAID_SLEEP,
        ANIMATION_STAID_HAPPY,
        ANIMATION_STAID_WORK,
    },
    {
        ANIMATION_NAPPY_IDLE,
        ANIMATION_NAPPY_WALK,
        ANIMATION_NAPPY_SLEEP,
        ANIMATION_NAPPY_HAPPY,
        ANIMATION_NAPPY_WORK,
    },
    {
        ANIMATION_BOLD_IDLE,
        ANIMATION_BOLD_WALK,
        ANIMATION_BOLD_SLEEP,
        ANIMATION_BOLD_HAPPY,
        ANIMATION_BOLD_WORK,
    },
    {
        ANIMATION_CHEF_IDLE,
        ANIMATION_CHEF_WALK,
        ANIMATION_CHEF_SLEEP,
        ANIMATION_CHEF_HAPPY,
        ANIMATION_CHEF_WORK,
    },
    {
        ANIMATION_AQUA_IDLE,
        ANIMATION_AQUA_WALK,
        ANIMATION_AQUA_SLEEP,
        ANIMATION_AQUA_HAPPY,
        ANIMATION_AQUA_WORK,
    },
    {
        ANIMATION_HOGGY_IDLE,
        ANIMATION_HOGGY_WALK,
        ANIMATION_HOGGY_SLEEP,
        ANIMATION_HOGGY_HAPPY,
        ANIMATION_HOGGY_WORK,
    },
    {
        ANIMATION_TIMID_IDLE,
        ANIMATION_TIMID_WALK,
        ANIMATION_TIMID_SLEEP,
        ANIMATION_TIMID_HAPPY,
        ANIMATION_TIMID_WORK,
    },
};

// The worker compares a roll below 200 with the threshold for its task.
extern "C" u8 const gHarvestSpriteWorkExperienceChances[] = {
    0x0A, 0x05, 0x14, 0x00, 0x00, 0x00,
};

extern "C" u32 const gHarvestSpriteCharacterIds[HARVEST_SPRITE_COUNT] = {
    ENTITY_STAID, ENTITY_NAPPY, ENTITY_BOLD, ENTITY_CHEF,
    ENTITY_AQUA, ENTITY_HOGGY, ENTITY_TIMID,
};

extern "C" u32 const gHarvestSpritePaletteKinds[HARVEST_SPRITE_COUNT] = {
    WORLD_PALETTE_STAID,
    WORLD_PALETTE_NAPPY,
    WORLD_PALETTE_BOLD,
    WORLD_PALETTE_CHEF,
    WORLD_PALETTE_AQUA,
    WORLD_PALETTE_HOGGY,
    WORLD_PALETTE_TIMID,
};

extern "C" u16 const gHarvestSpriteDialogueScripts[HARVEST_SPRITE_COUNT] = {
    EventScript_1068_NPCEvent_Staid_DialogueAndWorkChoices,
    EventScript_1070_NPCEvent_Nappy_DialogueAndWorkChoices,
    EventScript_1071_NPCEvent_Bold_DialogueAndWorkChoices,
    EventScript_1072_NPCEvent_Chef_DialogueAndWorkChoices,
    EventScript_1073_NPCEvent_Aqua_DialogueAndWorkChoices,
    EventScript_1074_NPCEvent_Hoggy_DialogueAndWorkChoices,
    EventScript_1069_NPCEvent_Timid_DialogueAndWorkChoices,
};

extern "C" u16 const gHarvestSpriteInitialAnimations[HARVEST_SPRITE_COUNT] = {
    ANIMATION_STAID_WALK,
    ANIMATION_NAPPY_WALK,
    ANIMATION_BOLD_WALK,
    ANIMATION_CHEF_WALK,
    ANIMATION_AQUA_WALK,
    ANIMATION_HOGGY_WALK,
    ANIMATION_TIMID_WALK,
};

extern "C" u16 const gHarvestSpriteEffectAnimations[] = {
    ANIMATION_STAID_WORK_EFFECT,
    ANIMATION_NAPPY_WORK_EFFECT,
    ANIMATION_BOLD_WORK_EFFECT,
    ANIMATION_CHEF_WORK_EFFECT,
    ANIMATION_AQUA_WORK_EFFECT,
    ANIMATION_HOGGY_WORK_EFFECT,
    ANIMATION_TIMID_WORK_EFFECT,
    0,
};

namespace
{

// Each getter returns an aligned coordinate pair before its distance is evaluated.
struct ALIGN(4) FeederPositions
{
    Vec2 pregnancy_result;
    Vec2 pregnancy_position;
    Vec2 barn_result;
    Vec2 barn_position;
    Vec2 coop_result;
    Vec2 coop_position;
};

} // namespace

extern "C" HarvestSpriteWorkTarget SelectHarvestSpriteAnimalWorkTarget(
    Farm * farm, GameObject const * world, u32 map, i32 x, i32 y, HarvestSpriteWorkTarget const * reservations)
{
    HarvestSpriteWorkTarget result;
    // Each branch constructs its candidate in the same slot before the feeder coordinates.
    u8 candidate_storage[sizeof(HarvestSpriteWorkTarget)] ALIGN(4);
    FeederPositions positions;
    Vec2 const * feeder_position;
    i32 empty_feeders;
    u32 feeder_distance;
    u32 feeder_index;
    u32 hungry_count;
    // The barn and coop paths share one facility pointer across calls.
    void const * facility;

    u32 nearest_distance = 0;
    if (map == MAP_BARN)
    {
        facility = &farm->barn;
        if (static_cast<Barn const *>(facility)->GetStoredBushelCount() != 0)
        {
            u32 occupied_barn_feeders = 0;
            u32 pregnancy_index = 0;
            u32 pregnancy_capacity = static_cast<Barn const *>(facility)->GetPregnancyStallCapacity();
            if (nearest_distance < pregnancy_capacity)
            {
                Vec2 const * pregnancy_coordinates = &positions.pregnancy_position;
                do
                {
                    u32 has_linked_animal =
                        static_cast<u32>(
                            ~static_cast<Barn const *>(facility)->GetPregnancyStallLinkedStall(
                                pregnancy_index)) >>
                        31;
                    if (static_cast<Barn const *>(facility)->HasBushelForPregnancyStall(pregnancy_index))
                    {
                        if (has_linked_animal == 0)
                        {
                            ++occupied_barn_feeders;
                        }
                    }
                    else if (has_linked_animal != 0)
                    {
                        new (&positions.pregnancy_result) Vec2(
                            static_cast<Barn const *>(facility)->GetPregnancyStallPosition(pregnancy_index));
                        positions.pregnancy_position = positions.pregnancy_result;
                        i32 pregnancy_dx = pregnancy_coordinates->x - x;
                        i32 pregnancy_dy = pregnancy_coordinates->y - y;
                        u32 pregnancy_distance = (pregnancy_dx * pregnancy_dx) + (pregnancy_dy * pregnancy_dy);
                        if (result.kind == HARVEST_SPRITE_TARGET_NONE || pregnancy_distance < nearest_distance)
                        {
                            HarvestSpriteWorkTarget & candidate =
                                *new (InPlace, candidate_storage) HarvestSpriteWorkTarget;
                            candidate.kind = HARVEST_SPRITE_TARGET_PREGNANCY_STALL_TROUGH;
                            candidate.x_or_index = static_cast<u8>(pregnancy_index);
                            if (!HasHarvestSpriteWorkTarget(reservations, candidate))
                            {
                                result = candidate;
                                nearest_distance = pregnancy_distance;
                            }
                        }
                    }
                    ++pregnancy_index;
                } while (pregnancy_index < pregnancy_capacity);
            }
            hungry_count = 0;
            u32 barn_capacity = farm->barn.GetCapacity();
            u32 animal_index = 0;
            if (hungry_count < barn_capacity)
            {
                do
                {
                    BarnAnimal const * livestock =
                        static_cast<Barn const *>(facility)->GetBarnAnimal(animal_index);
                    if (livestock != nullptr)
                    {
                        AEntity const * barn_entity =
                            world->GetEntity(animal_index + ENTITY_BARN_ANIMAL_SLOT_1);
                        if (barn_entity != nullptr && barn_entity->GetMap() == MAP_BARN &&
                            !livestock->HasBeenFed() && !livestock->IsPregnant())
                        {
                            ++hungry_count;
                        }
                    }
                    ++animal_index;
                } while (animal_index < barn_capacity);
            }
            if (hungry_count != 0)
            {
                u32 barn_slots = barn_capacity;
                empty_feeders = 0;
                u32 barn_slot = 0;
                if (empty_feeders < barn_capacity)
                {
                    do
                    {
                        if (static_cast<Barn const *>(facility)->HasBushelForStall(barn_slot))
                        {
                            ++occupied_barn_feeders;
                        }
                        else if (barn_slot < Barn::MAX_CAPACITY)
                        {
                            empty_feeders |= 1 << (0x1F & barn_slot);
                        }
                        ++barn_slot;
                    } while (barn_slot < barn_slots);
                }
                if (hungry_count > occupied_barn_feeders)
                {
                    u32 barn_reservation_index = 0;
                    u32 shift_mask = 31;
                    u32 single_bit = 1;

                    do
                    {
                        if (reservations[barn_reservation_index].kind == HARVEST_SPRITE_TARGET_BARN_FEED_TROUGH)
                        {
                            ++occupied_barn_feeders;
                            u8 barn_reserved_slot = reservations[barn_reservation_index].x_or_index;
                            if (barn_reserved_slot < Barn::MAX_CAPACITY)
                            {
                                empty_feeders &= ~(single_bit << (barn_reserved_slot & shift_mask));
                            }
                        }

                        ++barn_reservation_index;
                    } while (barn_reservation_index < HARVEST_SPRITE_COUNT);
                    if (hungry_count > occupied_barn_feeders)
                    {
                        feeder_index = 0;
                        if (feeder_index < barn_slots)
                        {
                            feeder_position = &positions.barn_position;
                            do
                            {
                                u32 barn_feeder_empty = 0;
                                if (feeder_index < Barn::MAX_CAPACITY)
                                {
                                    i32 barn_feeder_bit = (1 << (0x1F & feeder_index)) & empty_feeders;
                                    barn_feeder_empty =
                                        static_cast<u32>((0 - barn_feeder_bit) | barn_feeder_bit) >> 31;
                                }
                                if (barn_feeder_empty != 0)
                                {
                                    new (&positions.barn_result) Vec2(
                                        static_cast<Barn const *>(facility)->GetStallPosition(feeder_index));
                                    positions.barn_position = positions.barn_result;
                                    i32 barn_feeder_dx = feeder_position->x - x;
                                    i32 barn_feeder_dy = feeder_position->y - y;
                                    feeder_distance =
                                        (barn_feeder_dx * barn_feeder_dx) + (barn_feeder_dy * barn_feeder_dy);
                                    if (result.kind == HARVEST_SPRITE_TARGET_NONE ||
                                        feeder_distance < nearest_distance)
                                    {
                                        HarvestSpriteWorkTarget & candidate =
                                            *new (InPlace, candidate_storage) HarvestSpriteWorkTarget;
                                        candidate.kind = HARVEST_SPRITE_TARGET_BARN_FEED_TROUGH;
                                        candidate.x_or_index = static_cast<u8>(feeder_index);
                                        result = candidate;
                                        nearest_distance = feeder_distance;
                                    }
                                }
                                ++feeder_index;
                            } while (feeder_index < barn_slots);
                        }
                    }
                }
            }
        }
    }
    if (map == MAP_CHICKEN_COOP)
    {
        facility = &farm->coop;
        if (static_cast<Coop const *>(facility)->GetStoredBushelCount() != 0)
        {
            u32 coop_capacity = static_cast<Coop const *>(facility)->GetCapacity();
            hungry_count = 0;
            u32 chicken_index = 0;
            if (hungry_count < coop_capacity)
            {
                do
                {
                    Chicken const * chicken =
                        static_cast<Coop const *>(facility)->GetChicken(chicken_index);
                    if (chicken != nullptr)
                    {
                        AEntity const * coop_entity =
                            world->GetEntity(chicken_index + ENTITY_ANIMAL_CHICKEN_SLOT_1);
                        if (coop_entity != nullptr && coop_entity->GetMap() == MAP_CHICKEN_COOP &&
                            !chicken->HasBeenFed())
                        {
                            ++hungry_count;
                        }
                    }
                    ++chicken_index;
                } while (chicken_index < coop_capacity);
            }
            if (hungry_count != 0)
            {
                u32 coop_slots = coop_capacity;
                u32 occupied_coop_feeders = 0;
                empty_feeders = 0;
                u32 coop_slot = 0;
                if (empty_feeders < coop_capacity)
                {
                    do
                    {
                        if (static_cast<Coop const *>(facility)->HasBushelForStall(coop_slot))
                        {
                            ++occupied_coop_feeders;
                        }
                        else if (coop_slot < Coop::MAX_CAPACITY)
                        {
                            empty_feeders |= 1 << (0x1F & coop_slot);
                        }
                        ++coop_slot;
                    } while (coop_slot < coop_slots);
                }
                if (hungry_count > occupied_coop_feeders)
                {
                    u32 coop_reservation_index = 0;
                    u32 shift_mask = 31;
                    u32 single_bit = 1;

                    do
                    {
                        if (reservations[coop_reservation_index].kind ==
                            HARVEST_SPRITE_TARGET_CHICKEN_FEED_TROUGH)
                        {
                            ++occupied_coop_feeders;
                            u8 coop_reserved_slot = reservations[coop_reservation_index].x_or_index;
                            if (coop_reserved_slot < Coop::MAX_CAPACITY)
                            {
                                empty_feeders &= ~(single_bit << (coop_reserved_slot & shift_mask));
                            }
                        }

                        ++coop_reservation_index;
                    } while (coop_reservation_index < HARVEST_SPRITE_COUNT);
                    if (hungry_count > occupied_coop_feeders)
                    {
                        feeder_index = 0;
                        if (feeder_index < coop_slots)
                        {
                            feeder_position = &positions.coop_position;
                            do
                            {
                                u32 coop_feeder_empty = 0;
                                if (feeder_index < Coop::MAX_CAPACITY)
                                {
                                    i32 coop_feeder_bit = (1 << (0x1F & feeder_index)) & empty_feeders;
                                    coop_feeder_empty =
                                        static_cast<u32>((0 - coop_feeder_bit) | coop_feeder_bit) >> 31;
                                }
                                if (coop_feeder_empty != 0)
                                {
                                    new (&positions.coop_result) Vec2(
                                        static_cast<Coop const *>(facility)->GetStallPosition(feeder_index));
                                    positions.coop_position = positions.coop_result;
                                    i32 coop_feeder_dx = feeder_position->x - x;
                                    i32 coop_feeder_dy = feeder_position->y - y;
                                    feeder_distance =
                                        (coop_feeder_dx * coop_feeder_dx) + (coop_feeder_dy * coop_feeder_dy);
                                    if (result.kind == HARVEST_SPRITE_TARGET_NONE ||
                                        feeder_distance < nearest_distance)
                                    {
                                        HarvestSpriteWorkTarget & candidate =
                                            *new (InPlace, candidate_storage) HarvestSpriteWorkTarget;
                                        candidate.kind = HARVEST_SPRITE_TARGET_CHICKEN_FEED_TROUGH;
                                        candidate.x_or_index = static_cast<u8>(feeder_index);
                                        result = candidate;
                                        nearest_distance = feeder_distance;
                                    }
                                }
                                ++feeder_index;
                            } while (feeder_index < coop_slots);
                        }
                    }
                }
            }
        }
    }
    u32 animal_id = ENTITY_BARN_ANIMAL_SLOT_1;
    do
    {
        AnimalActor const * work_animal = static_cast<AnimalActor *>(world->GetEntity(animal_id));
        if (work_animal != nullptr && work_animal->GetMap() == map &&
            (work_animal->CanBeBrushed() || work_animal->CanBeMilked() || work_animal->CanBeSheared()))
        {
            i32 animal_dx = (work_animal->GetQ16X() >> 16) - x;
            i32 animal_dy = (work_animal->GetQ16Y() >> 16) - y;
            u32 animal_distance = (animal_dx * animal_dx) + (animal_dy * animal_dy);
            // Keep the checked distance live across the reservation lookup.
            u32 selected_distance = animal_distance;
            if ((result.kind == HARVEST_SPRITE_TARGET_NONE) || (animal_distance < nearest_distance))
            {
                HarvestSpriteWorkTarget & candidate =
                    *new (InPlace, candidate_storage) HarvestSpriteWorkTarget;
                candidate.kind = HARVEST_SPRITE_TARGET_BARN_ANIMAL;
                candidate.x_or_index = static_cast<u8>(animal_id - ENTITY_BARN_ANIMAL_SLOT_1);
                if (!HasHarvestSpriteWorkTarget(reservations, candidate))
                {
                    result = candidate;
                    nearest_distance = selected_distance;
                }
            }
        }
        ++animal_id;
    } while (animal_id <= ENTITY_BARN_ANIMAL_SLOT_16);
    // The original still queries each chicken entity without selecting it.
    u32 chicken_id = ENTITY_ANIMAL_CHICKEN_SLOT_1;
    do
    {
        world->GetEntity(chicken_id);
        ++chicken_id;
    } while (chicken_id <= ENTITY_ANIMAL_CHICKEN_SLOT_8);
    u32 egg_id = ENTITY_COOP_EGG_SLOT_1;
    do
    {
        AEntity const * egg = world->GetEntity(egg_id);
        if (egg != nullptr && egg->GetMap() == map)
        {
            i32 egg_dx = (egg->GetQ16X() >> 16) - x;
            i32 egg_dy = (egg->GetQ16Y() >> 16) - y;
            u32 egg_distance = (egg_dx * egg_dx) + (egg_dy * egg_dy);
            // Keep the checked distance live across the reservation lookup.
            u32 selected_distance = egg_distance;
            if ((result.kind == HARVEST_SPRITE_TARGET_NONE) || (egg_distance < nearest_distance))
            {
                HarvestSpriteWorkTarget & candidate =
                    *new (InPlace, candidate_storage) HarvestSpriteWorkTarget;
                candidate.kind = HARVEST_SPRITE_TARGET_EGG;
                candidate.x_or_index = static_cast<u8>(egg_id - ENTITY_COOP_EGG_SLOT_1);
                if (!HasHarvestSpriteWorkTarget(reservations, candidate))
                {
                    result = candidate;
                    nearest_distance = selected_distance;
                }
            }
        }
        ++egg_id;
    } while (egg_id <= ENTITY_COOP_EGG_SLOT_8);
    return result;
}

namespace {

static inline u32 GetPlotFoodPrice(RucksackItem const & item)
{
    return Product(item.GetFood()).GetPrice();
}

static inline u32 DistanceSquaredToPlot(u32 col, u32 row, i32 x, i32 y)
{
    i32 dx = (col * 2 + 35) * 8 - x;
    i32 dy = (row * 2 + 23) * 8 - y;
    return dx * dx + dy * dy;
}

static inline bool CanSellPlotContents(FieldPlot const & cell)
{
    if (cell.GetContentsStage() != FIELD_STAGE_MATURE)
        return false;

    // Test the harvested item without changing the field.
    FieldPlot plot = cell;
    RucksackItem const & item = plot.PickUpContents();
    if (item.IsEmpty())
        return false;

    switch (item.GetKind()) {
    default:
        return false;
    case RucksackItem::KIND_FOOD:
        return GetPlotFoodPrice(item) != 0;
    case RucksackItem::KIND_ARTICLE:
        return Product(item.GetArticle()).GetPrice() != 0;
    }
}
}

extern "C" HarvestSpriteWorkTarget SelectHarvestSpriteWorkTarget(Farm * farm, GameObject * world,
    Location const & origin, HarvestSpriteTask task, HarvestSpriteWorkTarget const * reservations)
{
    HarvestSpriteWorkTarget result;
    i32 x = origin.x;
    i32 y = origin.y;
    switch (task) {
    case HARVEST_SPRITE_TASK_HARVEST: {
        u32 best_distance = 0;
        u32 row = 0;
        Field<Farm::FIELD_WIDTH, Farm::FIELD_HEIGHT> * grid;
        // Keep the field base in the native search register.
        do {
            grid = &farm->field;
        } while (0);
        do {
            u32 col = 0;
            do {
                u32 distance = DistanceSquaredToPlot(col, row, x, y);
                if (result.kind == HARVEST_SPRITE_TARGET_NONE || distance < best_distance) {
                    FieldPlot const & cell = grid->PlotAt(col, row);
                    if (CanSellPlotContents(cell)) {
                        HarvestSpriteWorkTarget candidate;
                        candidate.kind = HARVEST_SPRITE_TARGET_HARVEST_PLOT;
                        candidate.x_or_index = col;
                        candidate.y = row;
                        if (!HasHarvestSpriteWorkTarget(reservations, candidate)) {
                            result = candidate;
                            best_distance = distance;
                        }
                    }
                }
                col++;
            } while (col < Farm::FIELD_WIDTH);
            row++;
        } while (row < Farm::FIELD_HEIGHT);
        break;
    }
    case HARVEST_SPRITE_TASK_WATER: {
        u32 best_distance = 0;
        u32 row = 0;
        Field<Farm::FIELD_WIDTH, Farm::FIELD_HEIGHT> * grid = &farm->field;
        do {
            u32 col = 0;
            do {
                FieldPlot const & plot = grid->PlotAt(col, row);
                u32 growth_stage = plot.GetContentsStage();
                u32 can_water = 0;
                if (plot.GetSoilState() == FIELD_SOIL_TILLED
                    && growth_stage - FIELD_STAGE_SEEDED <= FIELD_STAGE_GROWING_3 - FIELD_STAGE_SEEDED)
                    can_water = static_cast<u32>(
                        -static_cast<i32>(plot.GetContentsType() ^ FIELD_PLOT_PASTURE_GRASS)) >> 31;
                if (can_water) {
                    u32 distance = DistanceSquaredToPlot(col, row, x, y);
                    if (result.kind == HARVEST_SPRITE_TARGET_NONE || distance < best_distance) {
                        HarvestSpriteWorkTarget candidate;
                        candidate.kind = HARVEST_SPRITE_TARGET_WATER_PLOT;
                        candidate.x_or_index = col;
                        candidate.y = row;
                        if (!HasHarvestSpriteWorkTarget(reservations, candidate)) {
                            result = candidate;
                            best_distance = distance;
                        }
                    }
                }
                col++;
            } while (col < Farm::FIELD_WIDTH);
            row++;
        } while (row < Farm::FIELD_HEIGHT);
        break;
    }
    case HARVEST_SPRITE_TASK_ANIMALS: {
        Vec2 const & barn_exit = Farm::GetBarnExitPosition();
        Vec2 const & coop_exit = Farm::GetCoopExitPosition();
        Vec2 const & barn_entry = Barn::GetEntrancePosition();
        Vec2 const & coop_entry = Coop::GetEntrancePosition();
        switch ((i32)origin.map) {
        case MAP_FARM:
            result = SelectHarvestSpriteAnimalWorkTarget(farm, world, MAP_FARM, x, y, reservations);
            if (result.kind != HARVEST_SPRITE_TARGET_NONE)
                break;
            {
                i32 dx, dy;
                u32 barn_distance, coop_distance;
                dx = barn_exit.x - x;
                dy = barn_exit.y - y;
                barn_distance = dx * dx + dy * dy;
                dx = coop_exit.x - x;
                dy = coop_exit.y - y;
                coop_distance = dx * dx + dy * dy;
                if (barn_distance <= coop_distance) {
                    result = SelectHarvestSpriteAnimalWorkTarget(farm, world, MAP_BARN,
                        barn_entry.x, barn_entry.y, reservations);
                    if (result.kind != HARVEST_SPRITE_TARGET_NONE)
                        break;
                    result = SelectHarvestSpriteAnimalWorkTarget(farm, world, MAP_CHICKEN_COOP,
                        coop_entry.x, coop_entry.y, reservations);
                }
                else {
                    result = SelectHarvestSpriteAnimalWorkTarget(farm, world, MAP_CHICKEN_COOP,
                        coop_entry.x, coop_entry.y, reservations);
                    if (result.kind != HARVEST_SPRITE_TARGET_NONE)
                        break;
                    result = SelectHarvestSpriteAnimalWorkTarget(farm, world, MAP_BARN,
                        barn_entry.x, barn_entry.y, reservations);
                }
            }
            break;
        case MAP_BARN:
            result = SelectHarvestSpriteAnimalWorkTarget(farm, world, MAP_BARN, x, y, reservations);
            if (result.kind != HARVEST_SPRITE_TARGET_NONE)
                break;
            result = SelectHarvestSpriteAnimalWorkTarget(
                farm, world, MAP_FARM, barn_exit.x, barn_exit.y, reservations);
            if (result.kind != HARVEST_SPRITE_TARGET_NONE)
                break;
            result = SelectHarvestSpriteAnimalWorkTarget(farm, world, MAP_CHICKEN_COOP,
                coop_entry.x, coop_entry.y, reservations);
            break;
        case MAP_CHICKEN_COOP:
            result = SelectHarvestSpriteAnimalWorkTarget(
                farm, world, MAP_CHICKEN_COOP, x, y, reservations);
            if (result.kind != HARVEST_SPRITE_TARGET_NONE)
                break;
            result = SelectHarvestSpriteAnimalWorkTarget(
                farm, world, MAP_FARM, coop_exit.x, coop_exit.y, reservations);
            if (result.kind != HARVEST_SPRITE_TARGET_NONE)
                break;
            result = SelectHarvestSpriteAnimalWorkTarget(
                farm, world, MAP_BARN, barn_entry.x, barn_entry.y, reservations);
            break;
        }
        break;
    }
    }
    return result;
}

extern "C" bool IsHarvestSpriteWorkTargetAvailable(HarvestSpriteWorkTarget const * target,
    Farm const * farm, GameObject const * world)
{
    switch (target->kind)
    {
    case HARVEST_SPRITE_TARGET_WATER_PLOT:
    {
        FieldPlot const & plot = farm->field.PlotAt(target->x_or_index, target->y);
        u32 growth_stage = plot.GetContentsStage();
        bool available = false;
        // This check returns a normalized Thumb boolean for the six-bit crop field.
        if (plot.GetSoilState() == FIELD_SOIL_TILLED
            && growth_stage - FIELD_STAGE_SEEDED <= FIELD_STAGE_GROWING_3 - FIELD_STAGE_SEEDED)
            available = static_cast<u32>(-static_cast<i32>(plot.GetContentsType() ^ FIELD_PLOT_PASTURE_GRASS)) >> 31;
        return available;
    }
    case HARVEST_SPRITE_TARGET_HARVEST_PLOT:
    {
        FieldPlot const & plot = farm->field.PlotAt(target->x_or_index, target->y);
        if (plot.GetContentsStage() == FIELD_STAGE_MATURE) {
            FieldPlot harvest = plot;
            RucksackItem item = harvest.PickUpContents();
            if (!item.IsEmpty()) {
                bool sellable;
                switch (item.GetKind()) {
                default:
                    return false;
                case RucksackItem::KIND_FOOD:
                    sellable = (GetPlotFoodPrice(item) != 0);
                    break;
                case RucksackItem::KIND_ARTICLE:
                    sellable = (Product(item.GetArticle()).GetPrice() != 0);
                    break;
                }
                return sellable;
            }
        }
        return false;
    }
    case HARVEST_SPRITE_TARGET_NONE:
    default:
        return false;
    case HARVEST_SPRITE_TARGET_CHICKEN_FEED_TROUGH:
    {
        bool available = false;
        if (farm->coop.GetStoredBushelCount() != 0
            && !farm->coop.HasBushelForStall(target->x_or_index))
            available = true;
        return available;
    }
    case HARVEST_SPRITE_TARGET_BARN_FEED_TROUGH:
    {
        bool available = false;
        if (farm->barn.GetStoredBushelCount() != 0
            && !farm->barn.HasBushelForStall(target->x_or_index))
            available = true;
        return available;
    }
    case HARVEST_SPRITE_TARGET_PREGNANCY_STALL_TROUGH:
    {
        bool available = false;
        if (farm->barn.GetStoredBushelCount() != 0
            && !farm->barn.HasBushelForPregnancyStall(target->x_or_index))
            available = true;
        return available;
    }
    case HARVEST_SPRITE_TARGET_BARN_ANIMAL:
    {
        u32 const entity_id = target->x_or_index + ENTITY_BARN_ANIMAL_SLOT_1;
        AnimalActor * animal = static_cast<AnimalActor *>(world->GetEntity(entity_id));
        bool available = false;
        if (animal != nullptr && (animal->CanBeBrushed()
            || animal->CanBeMilked() || animal->CanBeSheared()))
            available = true;
        return available;
    }
    case HARVEST_SPRITE_TARGET_CHICKEN:
    {
        u32 const entity_id = target->x_or_index + ENTITY_ANIMAL_CHICKEN_SLOT_1;
        // The original queries the chicken entity and still rejects this target.
        world->GetEntity(entity_id);
        return false;
    }
    case HARVEST_SPRITE_TARGET_EGG:
    {
        u32 const entity_id = target->x_or_index + ENTITY_COOP_EGG_SLOT_1;
        return world->GetEntity(entity_id) != nullptr;
    }
    }
}

extern "C" u32 GetHarvestSpriteWorkTargetMap(HarvestSpriteWorkTarget const * target,
    Farm const *, GameObject const * world)
{
    u32 entity_id;
    switch (target->kind) {
    case HARVEST_SPRITE_TARGET_WATER_PLOT:
    case HARVEST_SPRITE_TARGET_HARVEST_PLOT:
        return MAP_FARM;
    case HARVEST_SPRITE_TARGET_CHICKEN_FEED_TROUGH:
        return MAP_CHICKEN_COOP;
    case HARVEST_SPRITE_TARGET_BARN_FEED_TROUGH:
    case HARVEST_SPRITE_TARGET_PREGNANCY_STALL_TROUGH:
        return MAP_BARN;
    case HARVEST_SPRITE_TARGET_BARN_ANIMAL:
        entity_id = target->x_or_index;
        entity_id += ENTITY_BARN_ANIMAL_SLOT_1;
        break;
    case HARVEST_SPRITE_TARGET_CHICKEN:
        entity_id = target->x_or_index;
        entity_id += ENTITY_ANIMAL_CHICKEN_SLOT_1;
        break;
    case HARVEST_SPRITE_TARGET_EGG:
        entity_id = target->x_or_index;
        entity_id += ENTITY_COOP_EGG_SLOT_1;
        break;
    default:
    case HARVEST_SPRITE_TARGET_NONE:
        return MAP_NONE;
    }
    AEntity * entity = world->GetEntity(entity_id);
    if (entity != nullptr)
        return entity->GetMap();
    return MAP_NONE;
}

extern "C" Vec2 GetHarvestSpriteTargetEntityPosition(GameObject const * world, u32 entity_id)
{
    AEntity * entity = world->GetEntity(entity_id);
    if (entity != nullptr)
        return Vec2(entity->GetQ16X() >> 16, entity->GetQ16Y() >> 16);
    return Vec2(0, 0);
}

extern "C" Vec2 GetHarvestSpriteWorkTargetPosition(
    HarvestSpriteWorkTarget const * target, Farm const * farm, GameObject const * world)
{
    switch (target->kind) {
    default:
    case HARVEST_SPRITE_TARGET_NONE:
        return Vec2(0, 0);
    case HARVEST_SPRITE_TARGET_WATER_PLOT:
    case HARVEST_SPRITE_TARGET_HARVEST_PLOT:
        return Vec2(target->x_or_index * 16 + 280, target->y * 16 + 184);
    case HARVEST_SPRITE_TARGET_CHICKEN_FEED_TROUGH:
        return farm->coop.GetStallPosition(target->x_or_index);
    case HARVEST_SPRITE_TARGET_BARN_FEED_TROUGH:
        return farm->barn.GetStallPosition(target->x_or_index);
    case HARVEST_SPRITE_TARGET_PREGNANCY_STALL_TROUGH:
        return farm->barn.GetPregnancyStallPosition(target->x_or_index);
    case HARVEST_SPRITE_TARGET_BARN_ANIMAL:
        return GetHarvestSpriteTargetEntityPosition(world,
            ENTITY_BARN_ANIMAL_SLOT_1 + target->x_or_index);
    case HARVEST_SPRITE_TARGET_CHICKEN:
        return GetHarvestSpriteTargetEntityPosition(world,
            ENTITY_ANIMAL_CHICKEN_SLOT_1 + target->x_or_index);
    case HARVEST_SPRITE_TARGET_EGG:
        return GetHarvestSpriteTargetEntityPosition(world, ENTITY_COOP_EGG_SLOT_1 + target->x_or_index);
    }
}

extern "C" bool RollHarvestSpriteWorkChance(u32 friendship)
{
    u32 roll = RandomBelow(512);
    bool success = false;
    if (roll < friendship + 256)
        success = true;
    return success;
}

extern "C" u32 GetHarvestSpriteWorkMovementSpeed(u32 task_experience)
{
    u32 scale = 0xC0;
    scale <<= 9;

    task_experience++;
    task_experience *= scale;
    task_experience >>= 8;

    u32 base = 0x80;
    base <<= 8;
    return task_experience + base;
}

HarvestSpriteActor::HarvestSpriteActor(GameObject * world, u32 index,
    NpcCollection * npcs, Farm * farm)
    : AActorEntity(world, npcs->GetNpcLocation(gHarvestSpriteCharacterIds[index]),
          2, gHarvestSpriteInitialAnimations[index]),
      entry_index(index),
      harvest_sprite(npcs->GetHarvestSpriteByIndex(index)),
      entries(npcs->work_targets.values),
      farm(farm)
{
    work_target_search_exhausted = 0;
    refresh_behavior_animation = 0;
    i32 behavior = HARVEST_SPRITE_BEHAVIOR_IDLE;
    i32 speed = 0x8000;
    switch (harvest_sprite->work_state) {
    case HarvestSprite::WORK_AFTER_TASK_DELAY:
        behavior = HARVEST_SPRITE_BEHAVIOR_WORK;
        break;
    case HarvestSprite::WORK_WANDERING:
        behavior = harvest_sprite->work_state_data.wander_behavior;
        break;
    case HarvestSprite::WORK_AT_HUT: {
        ActorLocation location;
        InitializeHarvestSpriteHutLocation(&location, index);
        SetLocation(location);
        break;
    }
    case HarvestSprite::WORK_APPROACHING_TARGET: {
        behavior = HARVEST_SPRITE_BEHAVIOR_WALK;
        HarvestSprite * sprite = harvest_sprite;
        speed = GetHarvestSpriteWorkMovementSpeed(sprite->GetTaskExperience(sprite->GetCurrentTask()));
        break;
    }
    case HarvestSprite::WORK_ENTERING_FARM:
    case HarvestSprite::WORK_RETURNING_HOME:
        behavior = HARVEST_SPRITE_BEHAVIOR_WALK;
        break;
    }
    current_behavior = ~behavior;
    SetHarvestSpriteBehavior(this, behavior, GetFacing(), speed);
}

HarvestSpriteActor::~HarvestSpriteActor()
{
    harvest_sprite->SetLocation(GetLocation());
}

EntityVisualController * HarvestSpriteActor::CreateVisualController()
{
    EntitySpriteController * controller = new HarvestSpriteController(this);
    i32 effect = -1;
    switch (current_behavior) {
    case HARVEST_SPRITE_BEHAVIOR_SLEEP:
        effect = ENTITY_EMOTE_SLEEP;
        break;
    case HARVEST_SPRITE_BEHAVIOR_HAPPY:
        effect = ENTITY_EMOTE_HAPPY;
        break;
    }
    if (effect >= 0)
        StartEntitySpriteEffect(controller, effect, ENTITY_SPRITE_EFFECT_PERSISTENT);
    return controller;
}

void HarvestSpriteActor::ResumeNormalUpdates()
{
    normal_update_suspended = false;
    refresh_behavior_animation = 1;
    ResetHarvestSpriteWorkTargetSearch(this);
}

u32 HarvestSpriteActor::GetInteractionScriptId()
{
    return gHarvestSpriteDialogueScripts[entry_index];
}

void HarvestSpriteActor::ReleaseVisualController()
{
    AEntity::ReleaseVisualController();
    harvest_sprite->SetChangedLocation();
}

extern "C" bool HasNoAvailableHarvestSpriteWorkTarget(HarvestSpriteActor * state)
{
    u32 index = state->entry_index;
    HarvestSpriteWorkTarget const * entry = state->entries;
    entry += index;
    if (entry->kind != HARVEST_SPRITE_TARGET_NONE)
        return false;
    GameObject * world = GetGameWorld(*state);
    HarvestSpriteWorkTarget target = SelectHarvestSpriteWorkTarget(state->farm,
        world, state->AEntity::GetLocation(),
        state->harvest_sprite->GetCurrentTask(), state->entries);
    HarvestSpriteWorkTarget const * result = &target;
    u32 value = 0;
    if (result->kind == HARVEST_SPRITE_TARGET_NONE)
        value = 1;
    return value;
}

extern "C" void ResetHarvestSpriteWorkTargetSearch(HarvestSpriteActor * state)
{
    state->work_target_search_exhausted = 0;
}

extern "C" void ShowHarvestSpriteEffect(HarvestSpriteActor * state,
    u32 sprite_index, u32 world_x, u32 world_y)
{
    if (static_cast<HarvestSpriteController *>(state->visual_controller.Get()) != nullptr)
        StartHarvestSpriteEffect(static_cast<HarvestSpriteController *>(state->visual_controller.Get()),
            sprite_index, world_x, world_y);
}

extern "C" bool TryPerformHarvestSpriteWork(HarvestSpriteActor * state);

static inline i32 AbsoluteValue(i32 value)
{
    return value < 0 ? -value : value;
}

void HarvestSpriteActor::Update(EntityUpdateContext const & context)
{
    HarvestSprite * sprite = harvest_sprite;
    GameObject * world = GetGameWorld(*this);
    switch (sprite->work_state) {
    default:
    case HarvestSprite::WORK_AT_HUT:
        if (!context.minute_advanced)
            break;
        if (sprite->GetCurrentTask() == HARVEST_SPRITE_TASK_NONE)
            break;
        if (sprite->GetWorkDaysLeft() == 0)
            break;
        {
            GameStateClock const * clock = world->GetClock();
            if (clock->calendar.time.clock_hour == 6
                && clock->calendar.time.clock_minute == entry_index + 1) {
                if (clock->weather_today != WEATHER_TYPHOON && clock->weather_today != WEATHER_SNOWSTORM) {
                    AEntity::SetLocation(MAP_FARM, 360, -8);
                    HarvestSpriteWorkStateData work;
                    sprite->SetEnteringFarmState(&work);
                    SetHarvestSpriteBehavior(this, HARVEST_SPRITE_BEHAVIOR_WALK, FACING_DOWN, 0x8000);
                } else {
                    sprite->TaskDayUpdate();
                }
            }
        }
        break;
    case HarvestSprite::WORK_ENTERING_FARM:
        if (location_map != MAP_FARM) {
            AEntity::SetLocation(MAP_FARM, 360, -8);
            SetHarvestSpriteBehavior(this, HARVEST_SPRITE_BEHAVIOR_WALK, FACING_DOWN, 0x8000);
        }
        if ((y_q16 >> 16) > 119)
            AttemptHarvestSpriteWork(this);
        break;
    case HarvestSprite::WORK_WANDERING: {
        HarvestSpriteWorkStateData & work = sprite->work_state_data;
        if (work.frames_remaining == 0) {
            if (TryStartHarvestSpriteReturnHome(this))
                break;
            if (work.wander_cycles_until_target == 0 || --work.wander_cycles_until_target == 0) {
                if (TryAssignHarvestSpriteWorkTarget(this))
                    break;
            }
            ActorBehaviorTiming const * timings = gHarvestSpriteWanderTimings;
            u32 index = SelectActorBehaviorTimingIndex(timings, HARVEST_SPRITE_BEHAVIOR_COUNT);
            ActorBehaviorTiming const & timing = timings[index];
            work.wander_behavior = index;
            work.frames_remaining = timing.SelectDuration(60);
            i32 map = location_map;
            Vec2 target(0, 0);
            switch (map) {
            case MAP_FARM:
                target.x = RandomBelow(72) + 128;
                target.y = RandomBelow(72) + 296;
                break;
            case MAP_BARN:
                target.x = RandomBelow(104) + 72;
                target.y = RandomBelow(48) + 96;
                break;
            case MAP_CHICKEN_COOP:
                target.x = RandomBelow(64) + 144;
                target.y = RandomBelow(48) + 112;
                break;
            }
            u32 current_facing = facing;
            MapTerrainView terrain = world->GetMapTerrain(map);
            ActorBounds box(GetBox());
            ActorMovementBounds limits(terrain, box, 32);
            i32 next_facing = SelectApproachFacing(x_q16 >> 16, y_q16 >> 16,
                target.x, target.y, limits, current_facing);
            SetHarvestSpriteBehavior(this, work.wander_behavior, next_facing, 0x8000);
        } else {
            --work.frames_remaining;
        }
        break;
    }
    case HarvestSprite::WORK_APPROACHING_TARGET: {
        HarvestSpriteWorkStateData & work = sprite->work_state_data;
        u32 slot = entry_index;
        HarvestSpriteWorkTarget const * reservations = entries;
        HarvestSpriteWorkTarget const & target = reservations[slot];
        u32 target_map = GetHarvestSpriteWorkTargetMap(&target, farm, world);
        i32 map = location_map;
        i32 x = x_q16 >> 16;
        i32 y = y_q16 >> 16;
        Vec2 destination(x, y);
        if (target_map == map) {
            destination = GetHarvestSpriteWorkTargetPosition(&target, farm, world);
        } else {
            switch (map) {
            case MAP_FARM:
                switch (static_cast<i32>(target_map)) {
                case MAP_BARN:
                    destination = Farm::GetBarnExitPosition();
                    break;
                case MAP_CHICKEN_COOP:
                    destination = Farm::GetCoopExitPosition();
                    break;
                default:
                    target_map = MAP_NONE;
                    break;
                }
                break;
            case MAP_BARN:
                destination = Barn::GetEntrancePosition();
                break;
            case MAP_CHICKEN_COOP:
                destination = Coop::GetEntrancePosition();
                break;
            default:
                target_map = MAP_NONE;
                break;
            }
        }
        if (target_map != MAP_NONE && AbsoluteValue(destination.x - x) <= 7
            && AbsoluteValue(destination.y - y) <= 7) {
            if (TryStartHarvestSpriteReturnHome(this))
                break;
            if (target_map == map) {
                if (TryPerformHarvestSpriteWork(this)) {
                    HarvestSpriteWorkStateData next;
                    next.frames_remaining = 60;
                    sprite->SetPostTaskDelayState(next);
                    SetHarvestSpriteBehavior(this, HARVEST_SPRITE_BEHAVIOR_WORK, facing, 0);
                } else {
                    AttemptHarvestSpriteWork(this);
                }
            } else {
                i32 next_map = MAP_FARM;
                Vec2 entrance(0, 0);
                switch (map) {
                case MAP_FARM:
                    switch (static_cast<i32>(target_map)) {
                    case MAP_BARN:
                        next_map = MAP_BARN;
                        entrance = Barn::GetEntrancePosition();
                        break;
                    case MAP_CHICKEN_COOP:
                        next_map = MAP_CHICKEN_COOP;
                        entrance = Coop::GetEntrancePosition();
                        break;
                    }
                    break;
                case MAP_BARN:
                    entrance = Farm::GetBarnExitPosition();
                    break;
                case MAP_CHICKEN_COOP:
                    entrance = Farm::GetCoopExitPosition();
                    break;
                }
                AEntity::SetLocation(next_map, entrance.x, entrance.y);
                SetHarvestSpriteBehavior(this, HARVEST_SPRITE_BEHAVIOR_IDLE, facing, 0);
                work.frames_remaining = 0;
            }
        } else if (work.frames_remaining == 0) {
            if (TryStartHarvestSpriteReturnHome(this))
                break;
            u32 slot = entry_index;
            HarvestSpriteWorkTarget const * reservations = entries;
            if (!IsHarvestSpriteWorkTargetAvailable(&reservations[slot], farm, world)) {
                AttemptHarvestSpriteWork(this);
                break;
            }
            i32 speed = GetHarvestSpriteWorkMovementSpeed(sprite->GetTaskExperience(sprite->GetCurrentTask()));
            i32 dx = destination.x - x;
            i32 dy = destination.y - y;
            i32 distance = (AbsoluteValue(dx) + AbsoluteValue(dy)) / 2;
            u32 frames = (distance << 16) / speed;
            work.frames_remaining = RandomBelow(Min<u32 const &>(180u, frames));
            u32 current_facing = facing;
            ActorMovementBounds limits = ActorMovementBounds::Empty();
            i32 next_facing = SelectApproachFacing(x, y, destination.x,
                destination.y, limits, current_facing);
            SetHarvestSpriteBehavior(this, HARVEST_SPRITE_BEHAVIOR_WALK, next_facing, speed);
        } else {
            --work.frames_remaining;
        }
        break;
    }
    case HarvestSprite::WORK_AFTER_TASK_DELAY:
        if (sprite->work_state_data.frames_remaining == 0) {
            if (!TryStartHarvestSpriteReturnHome(this))
                AttemptHarvestSpriteWork(this);
        } else {
            --sprite->work_state_data.frames_remaining;
        }
        break;
    case HarvestSprite::WORK_RETURNING_HOME: {
        i32 x = x_q16 >> 16;
        if (x == 360) {
            if (static_cast<i32>(y_speed_q16) >= 0) {
                SetHarvestSpriteBehavior(this, HARVEST_SPRITE_BEHAVIOR_WALK, FACING_UP, 0x8000);
            } else if ((y_q16 >> 16) <= -8) {
                sprite->TaskDayUpdate();
                HarvestSpriteWorkStateData work;
                sprite->SetAtHutState(&work);
                ActorLocation location;
                InitializeHarvestSpriteHutLocation(&location, entry_index);
                SetLocation(location);
                SetHarvestSpriteBehavior(this, HARVEST_SPRITE_BEHAVIOR_IDLE, facing, 0);
            }
        } else {
            i32 speed = x_speed_q16;
            bool on_left = x < 360;
            if ((on_left && speed <= 0) || (!on_left && speed >= 0))
                SetHarvestSpriteBehavior(this, HARVEST_SPRITE_BEHAVIOR_WALK, on_left ? FACING_RIGHT : FACING_LEFT, 0x8000);
        }
        break;
    }
    }
    if (refresh_behavior_animation != 0) {
        u32 animation = GetHarvestSpriteBehaviorAnimation(this, current_behavior);
        if (anim_id != animation)
            SetAnim(animation);
        refresh_behavior_animation = 0;
    }
    if (y_speed_q16 != 0)
        y_q16 += y_speed_q16;
    if (x_speed_q16 != 0)
        x_q16 += x_speed_q16;
    if (animation_countdown != 0)
        --animation_countdown;
    else
        animation_countdown = animation_reload;
    EntityVisualController * visual = visual_controller.Get();
    if (visual != nullptr)
        visual->Update();
}

extern "C" void SetHarvestSpriteBehavior(HarvestSpriteActor * state, i32 behavior,
    i32 facing, i32 speed)
{
    u32 animation = GetHarvestSpriteBehaviorAnimation(state, behavior);
    if (state->anim_id != animation)
        state->SetAnim(animation);
    if (state->facing != facing)
        state->SetAnimFacing(facing);
    state->refresh_behavior_animation = 0;
    switch (behavior) {
    case HARVEST_SPRITE_BEHAVIOR_IDLE:
    case HARVEST_SPRITE_BEHAVIOR_SLEEP:
    case HARVEST_SPRITE_BEHAVIOR_HAPPY:
    case HARVEST_SPRITE_BEHAVIOR_WORK:
        state->x_speed_q16 = 0;
        state->y_speed_q16 = 0;
        break;
    case HARVEST_SPRITE_BEHAVIOR_WALK:
        speed = AbsoluteValue(speed);
        switch (facing) {
        case FACING_DOWN:
            state->y_speed_q16 = speed;
            state->x_speed_q16 = 0;
            break;
        case FACING_UP:
            state->y_speed_q16 = -speed;
            state->x_speed_q16 = 0;
            break;
        case FACING_LEFT:
            state->x_speed_q16 = -speed;
            state->y_speed_q16 = 0;
            break;
        case FACING_RIGHT:
            state->x_speed_q16 = speed;
            state->y_speed_q16 = 0;
            break;
        }
        break;
    }
    if (behavior != state->current_behavior) {
        i32 effect = -1;
        switch (behavior) {
        case HARVEST_SPRITE_BEHAVIOR_SLEEP:
            effect = ENTITY_EMOTE_SLEEP;
            break;
        case HARVEST_SPRITE_BEHAVIOR_HAPPY:
            effect = ENTITY_EMOTE_HAPPY;
            break;
        }
        if (effect >= 0)
            StartActorSpriteEffect(*state, effect, true);
        else
            StopActorSpriteEffect(*state);
    }
    state->current_behavior = behavior;
}

extern "C" u32 GetHarvestSpriteBehaviorAnimation(HarvestSpriteActor const * state, u32 behavior)
{
    return gHarvestSpriteBehaviorAnimations[state->entry_index][behavior];
}

extern "C" bool TryAssignHarvestSpriteWorkTarget(HarvestSpriteActor * state)
{
    bool assigned;
    if (state->work_target_search_exhausted) {
        assigned = false;
    } else {
        GameObject * world = GetGameWorld(*state);
        HarvestSpriteWorkTarget target = SelectHarvestSpriteWorkTarget(
            state->farm, world, state->AEntity::GetLocation(),
            state->harvest_sprite->GetCurrentTask(), state->entries);
        if (target.kind == HARVEST_SPRITE_TARGET_NONE) {
            state->work_target_search_exhausted = 1;
            assigned = false;
        } else {
            SetHarvestSpriteWorkTarget(state->entries, state->entry_index, target);
            HarvestSpriteWorkStateData work;
            work.frames_remaining = 0;
            state->harvest_sprite->SetWorkTargetState(work);
            assigned = true;
        }
    }
    return assigned;
}

extern "C" void AttemptHarvestSpriteWork(HarvestSpriteActor * state)
{
    if (RollHarvestSpriteWorkChance(state->harvest_sprite->GetFriendship())
        && TryAssignHarvestSpriteWorkTarget(state))
        return;
    HarvestSpriteWorkStateData data;
    data.frames_remaining = RandomBelow(180);
    data.wander_behavior = HARVEST_SPRITE_BEHAVIOR_IDLE;
    u32 experience = state->harvest_sprite->GetTaskExperience(
        state->harvest_sprite->GetCurrentTask());
    data.wander_cycles_until_target = (RandomBelow(256 - experience) >> 6) + 2;
    state->harvest_sprite->SetWorkMovementState(data);
    SetHarvestSpriteBehavior(state, HARVEST_SPRITE_BEHAVIOR_IDLE, state->GetFacing(), 0);
}

// Keep the reservation base operand separate from the local copy in agbcp.
static inline HarvestSpriteWorkTarget const & ReadWorkEntry(HarvestSpriteWorkTarget const * entries, u32 index)
{
    return entries[index];
}

extern "C" bool TryPerformHarvestSpriteWork(HarvestSpriteActor * state)
{
    GameObject * world = GetGameWorld(*state);
    HarvestSpriteWorkTarget target = ReadWorkEntry(state->entries, state->entry_index);
    ClearHarvestSpriteWorkTarget(state->entries, state->entry_index);
    if (!IsHarvestSpriteWorkTargetAvailable(&target, state->farm, world))
        goto failure;

    if (HarvestSpriteController * visual = static_cast<HarvestSpriteController *>(state->visual_controller.Get()))
    {
        Vec2 position = GetHarvestSpriteWorkTargetPosition(&target, state->farm, world);
        switch (target.kind)
        {
            case HARVEST_SPRITE_TARGET_CHICKEN_FEED_TROUGH:
                position.y -= 24;
                break;
            case HARVEST_SPRITE_TARGET_BARN_FEED_TROUGH: {
                i32 original_y = position.y;
                u32 slot_in_row = target.x_or_index;
                slot_in_row &= 7;
                i32 feed_y = original_y + 24;
                if (slot_in_row <= 3)
                    feed_y -= 56;
                position.y = feed_y;
                break;
            }
            case HARVEST_SPRITE_TARGET_PREGNANCY_STALL_TROUGH:
                position.y -= 40;
                break;
        }
        StartHarvestSpriteEffect(visual, state->entry_index, position.x, position.y);
    }

    HarvestSpriteTask task;
    switch (target.kind)
    {
        case HARVEST_SPRITE_TARGET_NONE:
            goto failure;
        case HARVEST_SPRITE_TARGET_WATER_PLOT:
            world->WaterFarmSoil(Location(MAP_FARM, state->GetQ16X() >> 16, state->GetQ16Y() >> 16));
            task = HARVEST_SPRITE_TASK_WATER;
            break;
        case HARVEST_SPRITE_TARGET_HARVEST_PLOT: {
            RucksackItem item;
            world->PickUpItemAtLocation(Location(MAP_FARM, state->GetQ16X() >> 16, state->GetQ16Y() >> 16), item);
            if (item.IsEmpty())
                goto failure;
            switch (item.GetKind())
            {
                case RucksackItem::KIND_FOOD:
                    world->ShipProduct(Product(item.GetFood()));
                    break;
                case RucksackItem::KIND_ARTICLE:
                    world->ShipProduct(Product(item.GetArticle()));
                    break;
                default:
                    goto failure;
            }
            task = HARVEST_SPRITE_TASK_HARVEST;
            break;
        }
        case HARVEST_SPRITE_TARGET_CHICKEN_FEED_TROUGH:
            state->farm->coop.SubtractStoredBushels(1);
            state->farm->coop.SetBushelForStall(target.x_or_index);
            world->RefreshChickenFeedTrough(target.x_or_index);
            task = HARVEST_SPRITE_TASK_ANIMALS;
            break;
        case HARVEST_SPRITE_TARGET_BARN_FEED_TROUGH:
            state->farm->barn.SubtractStoredBushels(1);
            state->farm->barn.SetBushelForStall(target.x_or_index);
            world->RefreshBarnFeedTrough(target.x_or_index);
            task = HARVEST_SPRITE_TASK_ANIMALS;
            break;
        case HARVEST_SPRITE_TARGET_PREGNANCY_STALL_TROUGH:
            state->farm->barn.SubtractStoredBushels(1);
            state->farm->barn.SetBushelForPregnancyStall(target.x_or_index);
            world->RefreshBarnFeedTrough(target.x_or_index + Barn::MAX_CAPACITY);
            task = HARVEST_SPRITE_TASK_ANIMALS;
            break;
        case HARVEST_SPRITE_TARGET_BARN_ANIMAL: {
            u32 entity_id = target.x_or_index + ENTITY_BARN_ANIMAL_SLOT_1;
            AnimalActor * entity = static_cast<AnimalActor *>(world->GetEntity(entity_id));
            if (entity == nullptr)
                goto failure;
            if (entity->CanBeBrushed())
                entity->Brush();
            if (entity->CanBeMilked())
            {
                u32 food = Livestock::GetMilkFoodId(entity->Milk());
                world->ShipProduct(Product(Food(food)));
            }
            if (entity->CanBeSheared())
            {
                u32 article = Livestock::GetWoolArticleId(entity->Shear());
                world->ShipProduct(Product(Article(article)));
            }
            entity->PauseMovement(60);
            task = HARVEST_SPRITE_TASK_ANIMALS;
            break;
        }
        case HARVEST_SPRITE_TARGET_CHICKEN: {
            u32 entity_id = target.x_or_index + ENTITY_ANIMAL_CHICKEN_SLOT_1;
            AnimalActor * const entity = static_cast<AnimalActor *>(world->GetEntity(entity_id));
            if (entity == nullptr)
                goto failure;
            if (entity->CanBeBrushed())
                entity->Brush();
            entity->PauseMovement(60);
            task = HARVEST_SPRITE_TASK_ANIMALS;
            break;
        }
        case HARVEST_SPRITE_TARGET_EGG: {
            u32 entity_id = target.x_or_index + ENTITY_COOP_EGG_SLOT_1;
            Coop::Egg const * egg = static_cast<Coop const &>(state->farm->coop).GetEgg(target.x_or_index);
            if (egg == nullptr)
                goto failure;
            u32 food = Livestock::GetEggFoodId(egg->quality);
            GetGameWorld(*state)->RemoveEntity(entity_id);
            state->farm->coop.RemoveEgg(target.x_or_index);
            world->ShipProduct(Product(Food(food)));
            task = HARVEST_SPRITE_TASK_ANIMALS;
            break;
        }
        default:
        failure:
            // The target checks share this Thumb return path.
            return false;
    }

    u8 experience_chances[HARVEST_SPRITE_TASK_COUNT];
    memcpy(experience_chances, gHarvestSpriteWorkExperienceChances, sizeof(experience_chances));
    if (task != HARVEST_SPRITE_TASK_NONE && RandomBelow(200) < experience_chances[task])
        state->harvest_sprite->AddTaskExperience(task, 1);
    return true;
}

extern "C" bool TryStartHarvestSpriteReturnHome(HarvestSpriteActor * state)
{
    GameTime const & time = GetGameWorld(*state)->GetClock()->calendar.time;
    u32 hour = time.clock_hour;
    bool returning;
    if (hour <= 5 || (hour - 6) * 60 + time.clock_minute >= 15 * 60 + 1 + state->entry_index) {
        switch (static_cast<i32>(state->GetMap())) {
        case MAP_FARM:
            break;
        case MAP_BARN: {
            Vec2 door = Farm::GetBarnExitPosition();
            state->AEntity::SetLocation(MAP_FARM, door.x, door.y);
            break;
        }
        case MAP_CHICKEN_COOP: {
            Vec2 door = Farm::GetCoopExitPosition();
            state->AEntity::SetLocation(MAP_FARM, door.x, door.y);
            break;
        }
        }
        ClearHarvestSpriteWorkTarget(state->entries, state->entry_index);
        HarvestSpriteWorkStateData work;
        state->harvest_sprite->SetReturningHomeState(&work);
        i32 x = state->GetQ16X() >> 16;
        i32 facing;
        if (x == 360)
            facing = FACING_UP;
        else
            facing = x < 360 ? FACING_RIGHT : FACING_LEFT;
        SetHarvestSpriteBehavior(state, HARVEST_SPRITE_BEHAVIOR_WALK, facing, 0x8000);
        returning = true;
    } else {
        returning = false;
    }
    return returning;
}

static inline u32 GetHarvestSpriteEffectIndex(AActorEntity const * entity)
{
    return static_cast<HarvestSpriteActor const *>(entity)->entry_index;
}

HarvestSpriteController::HarvestSpriteController(AActorEntity * entity)
    : EntitySpriteController(entity, 3,
          gHarvestSpritePaletteKinds[GetHarvestSpriteEffectIndex(entity)],
          ENTITY_AUX_RENDER_SMALL_ANIMAL, ENTITY_EFFECT_OFFSET_LOW, ACTOR_SPRITE_PRIORITY_UNIFORM, false),
      effect_sprite(entity->GetGameObject()->GetActorAnimationArchive(),
          gHarvestSpriteEffectAnimations[GetHarvestSpriteEffectIndex(entity)],
          entity->GetGameObject(), 2,
          gHarvestSpritePaletteKinds[GetHarvestSpriteEffectIndex(entity)], false),
      duration(0)
{
}

void HarvestSpriteController::Update()
{
    EntitySpriteController::Update();
    if (duration != 0) {
        effect_sprite.UpdateAnimation();
        --duration;
    }
}

void HarvestSpriteController::Draw(EntityDrawContext const & context)
{
    EntitySpriteController::Draw(context);
    if (duration != 0) {
        GameSceneSpriteDrawContext sprites(context.queue, context.buffer);
        i32 world_x = effect_x;
        i32 world_y = effect_y;
        i32 x = world_x - context.camera_x;
        i32 y = world_y - context.camera_y;
        u32 sort_key = 0x8000 - world_y;
        effect_sprite.Draw(sprites, x, y, 0x55, sort_key);
    }
}

extern "C" void StartHarvestSpriteEffect(HarvestSpriteController * state,
    u32 sprite_index, u32 world_x, u32 world_y)
{
    state->effect_sprite.SetAnimation(gHarvestSpriteEffectAnimations[sprite_index]);
    state->effect_x = world_x;
    state->effect_y = world_y;
    state->duration = 0x3C;
}

extern "C" u32 GetHarvestSpriteActorIndex(HarvestSpriteActor const * state)
{
    return state->entry_index;
}

extern "C" HarvestSpriteController * GetHarvestSpriteController(HarvestSpriteActor const * state)
{
    return static_cast<HarvestSpriteController *>(state->visual_controller.Get());
}

extern "C" void ShowHarvestSpriteWorkEffect(HarvestSpriteActor * state,
    u32 world_x, u32 world_y)
{
    ShowHarvestSpriteEffect(state, state->entry_index, world_x, world_y);
}
