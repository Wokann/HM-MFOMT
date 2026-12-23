#include "constants/articles.h"
#include "constants/calendar.h"
#include "constants/weather.h"
#include "constants/field.h"
#include "field.hh"
#include "field_data.hh"
#include "mfomt_scripts.h"

FieldPlot::FieldPlot()
    : soil_state(FIELD_SOIL_UNTILLED), contents_type(0), contents_stage(FIELD_STAGE_EMPTY),
      growth_days(0), obstacle_durability(GetInitialObstacleDurability())
{
}

FieldPlot::FieldPlot(u32 soil, u32 type, u32 stage)
    : soil_state(soil), contents_type(type), contents_stage(stage),
      growth_days(0), obstacle_durability(GetInitialObstacleDurability())
{
}

// TODO: move those around

extern u16 const gFieldPlotUntilledGroundTiles[];
extern u16 const gFieldPlotTilledGroundTiles[];
extern u16 const gFieldPlotWateredGroundTiles[];

extern FieldPlotRenderData SHOULD_BE(const) gFieldPlotEmptyOverlayTiles;
extern FieldPlotRenderData SHOULD_BE(const) gFieldPlotSeededOverlayTiles;

u32 FieldPlot::GetInitialObstacleDurability() const
{
    u32 result = 1;

    if (GetContentsStage() != FIELD_STAGE_EMPTY)
    {
        switch (contents_type)
        {
            case FIELD_PLOT_GOLDEN_LUMBER:
                result = 6;
                break;

            case FIELD_PLOT_STUMP_TOP_LEFT:
            case FIELD_PLOT_STUMP_TOP_RIGHT:
            case FIELD_PLOT_STUMP_BOTTOM_LEFT:
            case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
                result = 6;
                break;

            case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
            case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
            case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
            case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
                result = 6;
                break;

            case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
            case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
            case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
            case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
                result = 3;
                break;
        }
    }

    return result;
}

bool FieldPlot::IsTerrainBlocking() const
{
    int stage = contents_stage;

    switch (stage)
    {
        case FIELD_STAGE_EMPTY:
        case FIELD_STAGE_SEEDED:
            return false;

        case FIELD_STAGE_GROWING_1:
        case FIELD_STAGE_GROWING_2:
        case FIELD_STAGE_GROWING_3:
        case FIELD_STAGE_MATURE:
        case FIELD_STAGE_WITHERED:
        case FIELD_STAGE_CUT_GRASS:
        case FIELD_STAGE_OBJECT:
            if (contents_type != FIELD_PLOT_PASTURE_GRASS)
                return true;

            return false;
    }

    return false;
}

i32 FieldPlot::GetInteractionScriptId() const
{
    int stage = contents_stage;

    switch (stage)
    {
        case FIELD_STAGE_EMPTY:
        case FIELD_STAGE_SEEDED:
        case FIELD_STAGE_GROWING_1:
        case FIELD_STAGE_GROWING_2:
        case FIELD_STAGE_GROWING_3:
        case FIELD_STAGE_MATURE:
        case FIELD_STAGE_WITHERED:
        case FIELD_STAGE_CUT_GRASS:
            return EventScript_None;

        case FIELD_STAGE_OBJECT:
            switch (contents_type)
            {
                case FIELD_PLOT_STUMP_TOP_LEFT:
                case FIELD_PLOT_STUMP_TOP_RIGHT:
                case FIELD_PLOT_STUMP_BOTTOM_LEFT:
                case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
                    return EventScript_1040_LocationInteraction_InspectUncuttableStump;

                case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
                case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
                case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
                case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
                    return EventScript_1039_LocationInteraction_InspectUnbreakableStone;

                case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
                case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
                case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
                case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
                    return EventScript_1038_LocationInteraction_InspectLargeStoneRequiresHigherHammerLevel;
            }

            return EventScript_None;
    }

    return EventScript_None;
}

void FieldPlot::SetSoilState(int soil)
{
    soil_state = soil;
}

void FieldPlot::SetContents(int type, int stage)
{
    contents_type = type;
    contents_stage = stage;
    obstacle_durability = GetInitialObstacleDurability();

    if (stage == FIELD_STAGE_OBJECT && GetSoilState() != FIELD_SOIL_SNOW_COVERED)
    {
        soil_state = FIELD_SOIL_UNTILLED;
    }
}

u32 FieldPlot::TillSoil(bool sunny)
{
    u32 result = FIELD_TILL_NO_EFFECT;

    u32 soil = GetSoilState();

    if (soil == FIELD_SOIL_UNTILLED)
    {
        if (GetContentsStage() == FIELD_STAGE_EMPTY)
        {
            soil_state = sunny ? FIELD_SOIL_TILLED : FIELD_SOIL_WATERED;
            contents_stage = FIELD_STAGE_EMPTY;
            result = FIELD_TILL_SUCCESS;
        }

        if (result == FIELD_TILL_SUCCESS)
        {
            u32 r = rand() & 0xFF;

            if (r < 10)
            {
                result = FIELD_TILL_COINS;
            }
            else if ((r -= 10) < 3)
            {
                result = FIELD_TILL_POWER_BERRY;
            }
            else if ((r -= 3) < 5)
            {
                result = FIELD_TILL_MOLE;
            }
        }
    }
    else if (soil == FIELD_SOIL_TILLED || soil == FIELD_SOIL_WATERED)
    {
        switch (GetContentsStage())
        {
            case FIELD_STAGE_SEEDED:
                contents_stage = FIELD_STAGE_EMPTY;
                result = FIELD_TILL_SUCCESS;
                break;

            case FIELD_STAGE_CUT_GRASS:
                soil_state = sunny ? FIELD_SOIL_TILLED : FIELD_SOIL_WATERED;
                contents_stage = FIELD_STAGE_EMPTY;
                result = FIELD_TILL_SUCCESS;
                break;

            case FIELD_STAGE_OBJECT:
                result = FIELD_TILL_NO_EFFECT;
                break;
        }
    }

    return result;
}

u32 FieldPlot::HitWithHammer(int power)
{
    if (GetContentsStage() == FIELD_STAGE_EMPTY)
    {
        u32 soil = GetSoilState();

        if (soil == FIELD_SOIL_TILLED || soil == FIELD_SOIL_WATERED)
            soil_state = FIELD_SOIL_UNTILLED;

        return FIELD_HAMMER_EMPTY_PLOT;
    }

    int required_power, break_result;

    switch (contents_type)
    {
        default:
            return FIELD_HAMMER_NO_EFFECT;

        case FIELD_PLOT_STONE:
            required_power = 0;
            break_result = FIELD_HAMMER_BREAK_STONE;
            break;

        case FIELD_PLOT_LUMBER:
            required_power = 0;
            break_result = FIELD_HAMMER_BREAK_LUMBER;
            break;

        case FIELD_PLOT_DECAYED_LUMBER:
            required_power = 0;
            break_result = FIELD_HAMMER_BREAK_DECAYED_LUMBER;
            break;

        case FIELD_PLOT_GOLDEN_LUMBER:
            required_power = 3;
            break_result = FIELD_HAMMER_BREAK_GOLDEN_LUMBER;
            break;

        case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
        case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
        case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
        case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
            required_power = 1;
            break_result = FIELD_HAMMER_BREAK_LARGE_STONE;
            break;

        case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
        case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
        case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
        case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
            required_power = 2;
            break_result = FIELD_HAMMER_BREAK_HUGE_STONE;
            break;
    }

    if (power - required_power > 0)
    {
        power = power - required_power;

        u32 const durability = obstacle_durability;
        if (power >= durability)
        {
            obstacle_durability = 0;
            contents_stage = FIELD_STAGE_EMPTY;

            if (GetSoilState() != FIELD_SOIL_SNOW_COVERED)
                soil_state = FIELD_SOIL_UNTILLED;

            return break_result;
        }
        else
        {
            obstacle_durability -= power;
        }
    }

    return FIELD_HAMMER_OBSTACLE_REMAINS;
}

u32 FieldPlot::HitWithAxe(int power)
{
    if (GetContentsStage() == FIELD_STAGE_EMPTY)
        return FIELD_AXE_NO_EFFECT;

    int required_power, break_result;

    switch (GetContentsType())
    {
        default:
            return FIELD_AXE_NO_EFFECT;

        case FIELD_PLOT_BRANCH:
            required_power = 0;
            break_result = FIELD_AXE_CUT_BRANCH;
            break;

        case FIELD_PLOT_STUMP_TOP_LEFT:
        case FIELD_PLOT_STUMP_TOP_RIGHT:
        case FIELD_PLOT_STUMP_BOTTOM_LEFT:
        case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
            required_power = 1;
            break_result = FIELD_AXE_CUT_STUMP;
            break;
    }

    if (power - required_power > 0)
    {
        power = power - required_power;

        u32 const durability = obstacle_durability;
        if (power >= durability)
        {
            obstacle_durability = 0;
            contents_stage = FIELD_STAGE_EMPTY;

            if (GetSoilState() != FIELD_SOIL_SNOW_COVERED)
                soil_state = FIELD_SOIL_UNTILLED;

            return break_result;
        }
        else
        {
            obstacle_durability -= power;
        }
    }

    return FIELD_AXE_OBSTACLE_REMAINS;
}

u32 FieldPlot::CutWithSickle()
{
    if (static_cast<int>(contents_stage) != FIELD_STAGE_EMPTY)
    {
        if (GetContentsType() == FIELD_PLOT_PASTURE_GRASS)
        {
            if (static_cast<int>(contents_stage) == FIELD_STAGE_MATURE)
            {
                contents_stage = FIELD_STAGE_CUT_GRASS;
                growth_days = 0;
                return FIELD_SICKLE_HARVEST_FODDER;
            }
        }
        else if (GetContentsType() != FIELD_PLOT_WEED)
        {
            u32 soil = GetSoilState();

            if (soil == FIELD_SOIL_TILLED || soil == FIELD_SOIL_WATERED)
            {
                if (static_cast<int>(contents_stage) == FIELD_STAGE_WITHERED ||
                    static_cast<int>(contents_stage) == FIELD_STAGE_GROWING_1 ||
                    static_cast<int>(contents_stage) == FIELD_STAGE_GROWING_2 ||
                    static_cast<int>(contents_stage) == FIELD_STAGE_GROWING_3 ||
                    static_cast<int>(contents_stage) == FIELD_STAGE_MATURE)
                {
                    contents_stage = FIELD_STAGE_EMPTY;
                    return FIELD_SICKLE_CLEAR_VEGETATION;
                }
            }
        }
        else
        {
            contents_stage = FIELD_STAGE_EMPTY;
            return FIELD_SICKLE_CLEAR_VEGETATION;
        }
    }

    return FIELD_SICKLE_NO_EFFECT;
}

u32 FieldPlot::WaterSoil()
{
    if (GetSoilState() == FIELD_SOIL_TILLED)
    {
        soil_state = FIELD_SOIL_WATERED;
        return 1;
    }

    return 0;
}

void FieldPlot::PlantSeeds(int type)
{
    u32 soil = GetSoilState();

    if (soil == FIELD_SOIL_TILLED || soil == FIELD_SOIL_WATERED)
    {
        if (GetContentsStage() == FIELD_STAGE_EMPTY)
        {
            contents_stage = FIELD_STAGE_SEEDED;
            contents_type = type;
            growth_days = 0;
        }
    }
}

RucksackItem FieldPlot::PickUpContents()
{
    switch (GetContentsStage())
    {
        case FIELD_STAGE_MATURE:
            switch (GetContentsType())
            {
                case FIELD_PLOT_CUCUMBER:
                    contents_stage = FIELD_STAGE_GROWING_1;
                    growth_days = 4;
                    break;

                case FIELD_PLOT_STRAWBERRY:
                    contents_stage = FIELD_STAGE_GROWING_2;
                    growth_days = 6;
                    break;

                case FIELD_PLOT_TOMATO:
                    contents_stage = FIELD_STAGE_GROWING_3;
                    growth_days = 6;
                    break;

                case FIELD_PLOT_CORN:
                    contents_stage = FIELD_STAGE_GROWING_3;
                    growth_days = 11;
                    break;

                case FIELD_PLOT_PINEAPPLE:
                    contents_stage = FIELD_STAGE_GROWING_3;
                    growth_days = 15;
                    break;

                case FIELD_PLOT_EGGPLANT:
                    contents_stage = FIELD_STAGE_GROWING_2;
                    growth_days = 6;
                    break;

                case FIELD_PLOT_SWEET_POTATO:
                    contents_stage = FIELD_STAGE_GROWING_1;
                    growth_days = 3;
                    break;

                case FIELD_PLOT_GREEN_PEPPER:
                    contents_stage = FIELD_STAGE_GROWING_3;
                    growth_days = 5;
                    break;

                case FIELD_PLOT_PASTURE_GRASS:
                    return RucksackItem();

                default:
                    contents_stage = FIELD_STAGE_EMPTY;
                    growth_days = 0;
                    break;
            }

            break;

        case FIELD_STAGE_OBJECT:
            if (gFieldPlotTypeDefinitions[contents_type].result_item_id != 0xFF)
            {
                contents_stage = FIELD_STAGE_EMPTY;
            }

            break;

        default:
            return RucksackItem();
    }

    fu16 id = gFieldPlotTypeDefinitions[GetContentsType()].result_item_id;

    if (id == 0xFF)
        return RucksackItem();

    if (GetContentsType() < FIELD_PLOT_MOON_DROP)
        return RucksackItem(Food(id));
    else
        return RucksackItem(Article(id));
}

bool FieldPlot::CanPlaceArticle(Article const & article) const
{
    if (GetContentsStage() == FIELD_STAGE_EMPTY)
    {
        switch (article.GetId())
        {
            case ITEM_ARTICLE_STONES:
            case ITEM_ARTICLE_BRANCHES:
            case ITEM_ARTICLE_LUMBER:
            case ITEM_ARTICLE_GOLDEN_LUMBER:
                return true;
        }
    }

    return false;
}

void FieldPlot::PlaceArticle(Article const & article)
{
    if (CanPlaceArticle(article))
    {
        switch (article.GetId())
        {
            case ITEM_ARTICLE_STONES:
                contents_type = FIELD_PLOT_STONE;
                break;

            case ITEM_ARTICLE_LUMBER:
                contents_type = FIELD_PLOT_LUMBER;
                break;

            case ITEM_ARTICLE_GOLDEN_LUMBER:
                contents_type = FIELD_PLOT_GOLDEN_LUMBER;
                break;

            case ITEM_ARTICLE_BRANCHES:
                contents_type = FIELD_PLOT_BRANCH;
                break;

            default:
                return;
        }

        contents_stage = FIELD_STAGE_OBJECT;

        if (GetSoilState() != FIELD_SOIL_SNOW_COVERED)
            soil_state = FIELD_SOIL_UNTILLED;

        obstacle_durability = GetInitialObstacleDurability();
    }
}

bool FieldPlot::HasLargeObstacle() const
{
    if (GetContentsStage() != FIELD_STAGE_EMPTY)
    {
        switch (GetContentsType())
        {
            case FIELD_PLOT_STUMP_TOP_LEFT:
            case FIELD_PLOT_STUMP_TOP_RIGHT:
            case FIELD_PLOT_STUMP_BOTTOM_LEFT:
            case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
            case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
            case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
            case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
            case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
            case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
            case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
            case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
            case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
                return true;

            default:
                return false;
        }
    }

    return false;
}

void FieldPlot::DayUpdate(int weather, GameDate const & date)
{
    if (GetContentsStage() == FIELD_STAGE_SEEDED)
    {
        switch (GetContentsType())
        {
            case FIELD_PLOT_TURNIP:
            case FIELD_PLOT_POTATO:
            case FIELD_PLOT_CUCUMBER:
            case FIELD_PLOT_STRAWBERRY:
            case FIELD_PLOT_CABBAGE:
            case FIELD_PLOT_MOON_DROP:
            case FIELD_PLOT_TOY_FLOWER:
                if (date.season != SEASON_SPRING)
                    contents_stage = FIELD_STAGE_EMPTY;

                break;

            case FIELD_PLOT_TOMATO:
            case FIELD_PLOT_CORN:
            case FIELD_PLOT_ONION:
            case FIELD_PLOT_PUMPKIN:
            case FIELD_PLOT_PINEAPPLE:
            case FIELD_PLOT_PINK_CAT:
                if (date.season != SEASON_SUMMER)
                    contents_stage = FIELD_STAGE_EMPTY;

                break;

            case FIELD_PLOT_EGGPLANT:
            case FIELD_PLOT_CARROT:
            case FIELD_PLOT_SWEET_POTATO:
            case FIELD_PLOT_SPINACH:
            case FIELD_PLOT_GREEN_PEPPER:
            case FIELD_PLOT_BLUE_MAGIC_GRASS:
            case FIELD_PLOT_RED_MAGIC_GRASS:
                if (date.season != SEASON_FALL)
                    contents_stage = FIELD_STAGE_EMPTY;

                break;
        }
    }

    if (GetContentsStage() != FIELD_STAGE_EMPTY)
    {
        switch (GetContentsType())
        {
            case FIELD_PLOT_TURNIP:
            case FIELD_PLOT_POTATO:
            case FIELD_PLOT_CUCUMBER:
            case FIELD_PLOT_STRAWBERRY:
            case FIELD_PLOT_CABBAGE:
            case FIELD_PLOT_MOON_DROP:
            case FIELD_PLOT_TOY_FLOWER:
            case FIELD_PLOT_TOMATO:
            case FIELD_PLOT_CORN:
            case FIELD_PLOT_ONION:
            case FIELD_PLOT_PUMPKIN:
            case FIELD_PLOT_PINEAPPLE:
            case FIELD_PLOT_PINK_CAT:
            case FIELD_PLOT_EGGPLANT:
            case FIELD_PLOT_CARROT:
            case FIELD_PLOT_SWEET_POTATO:
            case FIELD_PLOT_SPINACH:
            case FIELD_PLOT_GREEN_PEPPER:
            case FIELD_PLOT_BLUE_MAGIC_GRASS:
            case FIELD_PLOT_RED_MAGIC_GRASS:
                switch (GetContentsStage())
                {
                    case FIELD_STAGE_GROWING_3:
                    case FIELD_STAGE_GROWING_2:
                    case FIELD_STAGE_GROWING_1:
                    case FIELD_STAGE_SEEDED:
                        if (GetSoilState() == FIELD_SOIL_WATERED)
                        {
                            growth_days = growth_days + 1;

                            int current_stage = GetContentsStage();

                            if (current_stage != gFieldPlotGrowthStageTransitions[contents_type][growth_days])
                            {
                                contents_stage = gFieldPlotGrowthStageTransitions[contents_type][growth_days];
                            }
                        }

                        break;

                    case FIELD_STAGE_MATURE:
                        break;
                }

                break;

            case FIELD_PLOT_PASTURE_GRASS:
                if (date.season != SEASON_WINTER && GetContentsStage() != FIELD_STAGE_MATURE)
                {
                    growth_days = growth_days + 1;

                    int current_stage = GetContentsStage();

                    if (current_stage == FIELD_STAGE_CUT_GRASS)
                        current_stage = FIELD_STAGE_SEEDED;

                    if (current_stage != gFieldPlotGrowthStageTransitions[contents_type][growth_days])
                    {
                        contents_stage = gFieldPlotGrowthStageTransitions[contents_type][growth_days];
                    }
                }

                break;

            case FIELD_PLOT_WEED:
            case FIELD_PLOT_STONE:
            case FIELD_PLOT_BRANCH:
            case FIELD_PLOT_LUMBER:
            case FIELD_PLOT_DECAYED_LUMBER:
            case FIELD_PLOT_GOLDEN_LUMBER:
            case FIELD_PLOT_STUMP_TOP_LEFT:
            case FIELD_PLOT_STUMP_TOP_RIGHT:
            case FIELD_PLOT_STUMP_BOTTOM_LEFT:
            case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
            case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
            case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
            case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
            case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
            case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
            case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
            case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
            case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
                break;
        }
    }

    if (GetSoilState() == FIELD_SOIL_WATERED)
    {
        soil_state = FIELD_SOIL_TILLED;
    }

    FieldPlotWeatherRule const * weather_rule;

    switch (weather)
    {
        case WEATHER_SUNNY:
        case WEATHER_RAIN:
        case WEATHER_SNOW:
        default:
            weather_rule = &gFieldPlotOrdinaryWeatherRules[date.season][weather == WEATHER_SUNNY];
            break;

        case WEATHER_TYPHOON:
            weather_rule = &gFieldPlotTyphoonRules;
            break;

        case WEATHER_SNOWSTORM:
            weather_rule = &gFieldPlotSnowstormRules;
            break;
    }

    if (GetContentsStage() != FIELD_STAGE_EMPTY)
    {
        if (GetContentsStage() == FIELD_STAGE_SEEDED)
        {
            u32 roll = (rand() >> 3) & 0xFF;

            if (roll < weather_rule->seed_loss_weight)
                contents_stage = FIELD_STAGE_EMPTY;
        }
        else if (GetContentsType() == FIELD_PLOT_LUMBER)
        {
            u32 roll = (rand() >> 3) & 0xFF;

            if (roll < weather_rule->lumber_decay_weight)
                SetContents(FIELD_PLOT_DECAYED_LUMBER, FIELD_STAGE_OBJECT);
        }
    }
    else if (GetSoilState() == FIELD_SOIL_UNTILLED || GetSoilState() == FIELD_SOIL_SNOW_COVERED)
    {
        int roll = (rand() >> 3) & 0xFF;

        if (roll < weather_rule->bare_soil_weed_weight)
            SetContents(FIELD_PLOT_WEED, FIELD_STAGE_OBJECT);
        else if (roll < weather_rule->bare_soil_stone_weight + weather_rule->bare_soil_weed_weight)
            SetContents(FIELD_PLOT_STONE, FIELD_STAGE_OBJECT);
        else if (roll < weather_rule->bare_soil_branch_weight + weather_rule->bare_soil_stone_weight + weather_rule->bare_soil_weed_weight)
            SetContents(FIELD_PLOT_BRANCH, FIELD_STAGE_OBJECT);
    }
    else if (GetSoilState() == FIELD_SOIL_TILLED)
    {
        int roll = (rand() >> 3) & 0xFF;

        if (roll < weather_rule->tilled_soil_revert_weight)
            SetSoilState(FIELD_SOIL_UNTILLED);
        else if (roll < weather_rule->tilled_soil_weed_weight + weather_rule->tilled_soil_revert_weight)
            SetContents(FIELD_PLOT_WEED, FIELD_STAGE_OBJECT);
        else if (roll < weather_rule->tilled_soil_stone_weight + weather_rule->tilled_soil_weed_weight + weather_rule->tilled_soil_revert_weight)
            SetContents(FIELD_PLOT_STONE, FIELD_STAGE_OBJECT);
    }

    if (weather == WEATHER_SUNNY)
    {
        if (GetSoilState() == FIELD_SOIL_WATERED)
            SetSoilState(FIELD_SOIL_TILLED);
    }
    else
    {
        if (GetSoilState() == FIELD_SOIL_TILLED)
            SetSoilState(FIELD_SOIL_WATERED);
    }
}

void FieldPlot::OnSeasonChange(Season season)
{
    switch (season)
    {
        case SEASON_SPRING:
            SetSoilState(FIELD_SOIL_UNTILLED);

            if (GetContentsStage() != FIELD_STAGE_EMPTY)
            {
                switch (contents_type)
                {
                    case FIELD_PLOT_PASTURE_GRASS:
                        contents_stage = FIELD_STAGE_CUT_GRASS;
                        soil_state = FIELD_SOIL_TILLED;
                        growth_days = 0;
                        break;

                    case FIELD_PLOT_TURNIP:
                    case FIELD_PLOT_POTATO:
                    case FIELD_PLOT_CUCUMBER:
                    case FIELD_PLOT_STRAWBERRY:
                    case FIELD_PLOT_CABBAGE:
                    case FIELD_PLOT_TOMATO:
                    case FIELD_PLOT_CORN:
                    case FIELD_PLOT_ONION:
                    case FIELD_PLOT_PUMPKIN:
                    case FIELD_PLOT_PINEAPPLE:
                    case FIELD_PLOT_EGGPLANT:
                    case FIELD_PLOT_CARROT:
                    case FIELD_PLOT_SWEET_POTATO:
                    case FIELD_PLOT_SPINACH:
                    case FIELD_PLOT_GREEN_PEPPER:
                    case FIELD_PLOT_MOON_DROP:
                    case FIELD_PLOT_PINK_CAT:
                    case FIELD_PLOT_BLUE_MAGIC_GRASS:
                    case FIELD_PLOT_RED_MAGIC_GRASS:
                    case FIELD_PLOT_TOY_FLOWER:
                    case FIELD_PLOT_WEED:
                        contents_stage = FIELD_STAGE_EMPTY;
                        break;

                    case FIELD_PLOT_STONE:
                    case FIELD_PLOT_BRANCH:
                    case FIELD_PLOT_LUMBER:
                    case FIELD_PLOT_DECAYED_LUMBER:
                    case FIELD_PLOT_GOLDEN_LUMBER:
                    case FIELD_PLOT_STUMP_TOP_LEFT:
                    case FIELD_PLOT_STUMP_TOP_RIGHT:
                    case FIELD_PLOT_STUMP_BOTTOM_LEFT:
                    case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
                    case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
                    case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
                    case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
                    case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
                    case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
                    case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
                    case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
                    case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
                        break;
                }
            }

            if (soil_state == FIELD_SOIL_UNTILLED && contents_stage == FIELD_STAGE_EMPTY)
            {
                u32 roll = (rand() >> 3) & 0xFF;

                if (roll < 10)
                    SetContents(FIELD_PLOT_WEED, FIELD_STAGE_OBJECT);
            }

            break;

        case SEASON_SUMMER:
            if (GetContentsStage() != FIELD_STAGE_EMPTY)
            {
                switch (contents_type)
                {
                    case FIELD_PLOT_TURNIP:
                    case FIELD_PLOT_POTATO:
                    case FIELD_PLOT_CUCUMBER:
                    case FIELD_PLOT_STRAWBERRY:
                    case FIELD_PLOT_CABBAGE:
                    case FIELD_PLOT_MOON_DROP:
                    case FIELD_PLOT_TOY_FLOWER:
                        if (GetContentsStage() == FIELD_STAGE_SEEDED)
                            contents_stage = FIELD_STAGE_EMPTY;
                        else
                            contents_stage = FIELD_STAGE_WITHERED;

                        soil_state = FIELD_SOIL_TILLED;

                        break;

                    case FIELD_PLOT_TOMATO:
                    case FIELD_PLOT_CORN:
                    case FIELD_PLOT_ONION:
                    case FIELD_PLOT_PUMPKIN:
                    case FIELD_PLOT_PINEAPPLE:
                    case FIELD_PLOT_EGGPLANT:
                    case FIELD_PLOT_CARROT:
                    case FIELD_PLOT_SWEET_POTATO:
                    case FIELD_PLOT_SPINACH:
                    case FIELD_PLOT_GREEN_PEPPER:
                    case FIELD_PLOT_PINK_CAT:
                    case FIELD_PLOT_BLUE_MAGIC_GRASS:
                    case FIELD_PLOT_RED_MAGIC_GRASS:
                        contents_stage = FIELD_STAGE_EMPTY;
                        soil_state = FIELD_SOIL_TILLED;
                        break;

                    case FIELD_PLOT_PASTURE_GRASS:
                    case FIELD_PLOT_WEED:
                    case FIELD_PLOT_STONE:
                    case FIELD_PLOT_BRANCH:
                    case FIELD_PLOT_LUMBER:
                    case FIELD_PLOT_DECAYED_LUMBER:
                    case FIELD_PLOT_GOLDEN_LUMBER:
                    case FIELD_PLOT_STUMP_TOP_LEFT:
                    case FIELD_PLOT_STUMP_TOP_RIGHT:
                    case FIELD_PLOT_STUMP_BOTTOM_LEFT:
                    case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
                    case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
                    case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
                    case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
                    case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
                    case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
                    case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
                    case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
                    case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
                        break;
                }
            }

            break;

        case SEASON_FALL:
            if (GetContentsStage() != FIELD_STAGE_EMPTY)
            {
                switch (contents_type)
                {
                    case FIELD_PLOT_TOMATO:
                    case FIELD_PLOT_CORN:
                    case FIELD_PLOT_ONION:
                    case FIELD_PLOT_PUMPKIN:
                    case FIELD_PLOT_PINEAPPLE:
                    case FIELD_PLOT_PINK_CAT:
                        if (GetContentsStage() == FIELD_STAGE_SEEDED)
                            contents_stage = FIELD_STAGE_EMPTY;
                        else
                            contents_stage = FIELD_STAGE_WITHERED;

                        soil_state = FIELD_SOIL_TILLED;
                        break;

                    case FIELD_PLOT_TURNIP:
                    case FIELD_PLOT_POTATO:
                    case FIELD_PLOT_CUCUMBER:
                    case FIELD_PLOT_STRAWBERRY:
                    case FIELD_PLOT_CABBAGE:
                    case FIELD_PLOT_MOON_DROP:
                    case FIELD_PLOT_EGGPLANT:
                    case FIELD_PLOT_CARROT:
                    case FIELD_PLOT_SWEET_POTATO:
                    case FIELD_PLOT_SPINACH:
                    case FIELD_PLOT_GREEN_PEPPER:
                    case FIELD_PLOT_BLUE_MAGIC_GRASS:
                    case FIELD_PLOT_RED_MAGIC_GRASS:
                    case FIELD_PLOT_TOY_FLOWER:
                        contents_stage = FIELD_STAGE_EMPTY;
                        soil_state = FIELD_SOIL_TILLED;
                        break;

                    case FIELD_PLOT_PASTURE_GRASS:
                    case FIELD_PLOT_WEED:
                    case FIELD_PLOT_STONE:
                    case FIELD_PLOT_BRANCH:
                    case FIELD_PLOT_LUMBER:
                    case FIELD_PLOT_DECAYED_LUMBER:
                    case FIELD_PLOT_GOLDEN_LUMBER:
                    case FIELD_PLOT_STUMP_TOP_LEFT:
                    case FIELD_PLOT_STUMP_TOP_RIGHT:
                    case FIELD_PLOT_STUMP_BOTTOM_LEFT:
                    case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
                    case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
                    case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
                    case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
                    case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
                    case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
                    case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
                    case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
                    case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
                        break;
                }
            }

            break;

        case SEASON_WINTER:
            soil_state = FIELD_SOIL_SNOW_COVERED;

            if (GetContentsStage() != FIELD_STAGE_EMPTY)
            {
                switch (contents_type)
                {
                    case FIELD_PLOT_PASTURE_GRASS:
                        contents_stage = FIELD_STAGE_CUT_GRASS;
                        growth_days = 0;
                        break;

                        if (GetContentsStage() != FIELD_STAGE_SEEDED)
                        {
                            contents_stage = FIELD_STAGE_WITHERED;
                            soil_state = FIELD_SOIL_TILLED;
                        }
                        else
                        {
                            contents_stage = FIELD_STAGE_EMPTY;
                            soil_state = FIELD_SOIL_TILLED;
                        }

                        break;

                    case FIELD_PLOT_TURNIP:
                    case FIELD_PLOT_POTATO:
                    case FIELD_PLOT_CUCUMBER:
                    case FIELD_PLOT_STRAWBERRY:
                    case FIELD_PLOT_CABBAGE:
                    case FIELD_PLOT_MOON_DROP:
                    case FIELD_PLOT_TOMATO:
                    case FIELD_PLOT_CORN:
                    case FIELD_PLOT_ONION:
                    case FIELD_PLOT_PUMPKIN:
                    case FIELD_PLOT_PINEAPPLE:
                    case FIELD_PLOT_EGGPLANT:
                    case FIELD_PLOT_CARROT:
                    case FIELD_PLOT_SWEET_POTATO:
                    case FIELD_PLOT_SPINACH:
                    case FIELD_PLOT_GREEN_PEPPER:
                    case FIELD_PLOT_PINK_CAT:
                    case FIELD_PLOT_BLUE_MAGIC_GRASS:
                    case FIELD_PLOT_RED_MAGIC_GRASS:
                    case FIELD_PLOT_TOY_FLOWER:
                    case FIELD_PLOT_WEED:
                        contents_stage = FIELD_STAGE_EMPTY;
                        break;

                    case FIELD_PLOT_STONE:
                    case FIELD_PLOT_BRANCH:
                    case FIELD_PLOT_LUMBER:
                    case FIELD_PLOT_DECAYED_LUMBER:
                    case FIELD_PLOT_GOLDEN_LUMBER:
                    case FIELD_PLOT_STUMP_TOP_LEFT:
                    case FIELD_PLOT_STUMP_TOP_RIGHT:
                    case FIELD_PLOT_STUMP_BOTTOM_LEFT:
                    case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
                    case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
                    case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
                    case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
                    case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
                    case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
                    case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
                    case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
                    case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
                        break;
                }
            }

            break;
    }
}

u16 const * FieldPlot::GetGroundTiles() const
{
    u16 const soil = soil_state;
    switch (soil)
    {
        case FIELD_SOIL_UNTILLED:
            return gFieldPlotUntilledGroundTiles;

        case FIELD_SOIL_TILLED:
            return gFieldPlotTilledGroundTiles;

        case FIELD_SOIL_WATERED:
            return gFieldPlotWateredGroundTiles;

        case FIELD_SOIL_SNOW_COVERED:
            return nullptr;

        default:
            return nullptr;
    }
}

FieldPlotRenderData const * FieldPlot::GetOverlayTiles(FieldPlot const * below, FieldPlot const * above) const
{
    FieldPlotRenderData const * variants = gFieldPlotTypeDefinitions[GetContentsType()].render_variants;
    fu8 variant_index = UINT8_MAX;

    if (static_cast<int>(contents_stage) == FIELD_STAGE_EMPTY)
        return &gFieldPlotEmptyOverlayTiles;

    if (static_cast<int>(contents_stage) == FIELD_STAGE_SEEDED)
        return &gFieldPlotSeededOverlayTiles;

    if (GetContentsType() != FIELD_PLOT_PASTURE_GRASS)
    {
        switch (static_cast<int>(contents_stage))
        {
            case FIELD_STAGE_GROWING_1:
                variant_index = gFieldPlotTypeDefinitions[GetContentsType()].growing_1_variant_index;
                break;

            case FIELD_STAGE_GROWING_2:
                variant_index = gFieldPlotTypeDefinitions[GetContentsType()].growing_2_variant_index;
                break;

            case FIELD_STAGE_GROWING_3:
                variant_index = gFieldPlotTypeDefinitions[GetContentsType()].growing_3_variant_index;
                break;

            case FIELD_STAGE_MATURE:
                variant_index = gFieldPlotTypeDefinitions[GetContentsType()].mature_variant_index;
                break;

            case FIELD_STAGE_WITHERED:
                variant_index = gFieldPlotTypeDefinitions[GetContentsType()].withered_variant_index;
                break;

            case FIELD_STAGE_OBJECT:
                if (GetSoilState() != FIELD_SOIL_SNOW_COVERED)
                    variant_index = 0;
                else
                    variant_index = 1;

                break;
        }
    }
    else if (static_cast<int>(contents_stage) == FIELD_STAGE_CUT_GRASS)
    {
        variant_index = 0x0C;
    }
    else
    {
        switch (static_cast<int>(contents_stage))
        {
            case FIELD_STAGE_GROWING_2:
                variant_index = 0;
                break;

            case FIELD_STAGE_GROWING_3:
                variant_index = 4;
                break;

            case FIELD_STAGE_MATURE:
                variant_index = 8;
                break;
        }

        if ((below == nullptr ||
            below->GetContentsType() != FIELD_PLOT_PASTURE_GRASS ||
            static_cast<int>(below->contents_stage) == FIELD_STAGE_CUT_GRASS ||
            static_cast<int>(below->contents_stage) < static_cast<int>(contents_stage)))
        {
            if (!(above == nullptr ||
                above->GetContentsType() != FIELD_PLOT_PASTURE_GRASS ||
                static_cast<int>(above->contents_stage) == FIELD_STAGE_CUT_GRASS ||
                static_cast<int>(above->contents_stage) < static_cast<int>(contents_stage)))
            {
                variant_index = variant_index + 1;
            }
        }
        else
        {
            if (above == nullptr ||
                above->GetContentsType() != FIELD_PLOT_PASTURE_GRASS ||
                static_cast<int>(above->contents_stage) == FIELD_STAGE_CUT_GRASS ||
                static_cast<int>(above->contents_stage) < static_cast<int>(contents_stage))
            {
                variant_index = variant_index + 2;
            }
            else
            {
                variant_index = variant_index + 3;
            }
        }
    }

    return variants + variant_index;
}
