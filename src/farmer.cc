#include "constants/characters.h"
#include "constants/tools.h"
#include "farmer.hh"
#include "utility/algorithm.hh"

Farmer::Farmer(char const * player_name, GameDate const & birth_date)
    : name(player_name),
      birthday(birth_date),
      location(Location(2, 0, 0), 0),
      num_power_berries(0),
      has_mystic_berry(0),
      owns_shipping_basket(0),
      owns_dog_ball(0),
      stamina(BASE_STAMINA),
      fatigue_half_units(0),
      watering_can_water(0),
      step_count(0),
      kappa_gem_minutes(0),
      consecutive_zero_fatigue_days(0),
      deepest_mine_floor(0),
      mole_hit_count(0),
      days_since_first_rucksack_upgrade(0),
      outfit_color(OUTFIT_COLOR_BLUE),
      outfit_refresh_pending(false)
{
}

char const * Farmer::GetName() const
{
    return name;
}

char const * Farmer::GetNickname() const
{
    return nickname;
}

GameDate Farmer::GetBirthday() const
{
    return birthday;
}

EC unsigned int GetFarmerStamina(Farmer const & self)
{
    return self.stamina;
}

EC unsigned int GetFarmerFatigue(Farmer const & self)
{
    return self.fatigue_half_units / 2;
}

EC bool IsFarmerFatigueMaxed(Farmer const & self)
{
    return self.fatigue_half_units >= Farmer::MAX_FATIGUE_HALF_UNITS;
}

EC unsigned int GetFarmerMaxStamina(Farmer const & self)
{
    return self.num_power_berries * Farmer::STAMINA_PER_POWER_BERRY + Farmer::BASE_STAMINA;
}

EC unsigned int GetFarmerPowerBerryCount(Farmer const & self)
{
    return self.num_power_berries;
}

EC bool HasFarmerMysticBerry(Farmer const & self)
{
    return self.has_mystic_berry;
}

EC Farmer::ToolLevel const & GetFarmerToolLevel(Farmer const & self, unsigned int slot)
{
    return self.tool_levels[slot];
}

Tool Farmer::GetUpgradedTool(Tool tool) const
{
    Tool result(tool);

    switch (result.GetId())
    {
        case ITEM_TOOL_SICKLE_IRON:
            switch (GetToolUpgradeLevel(tool_levels[Farmer::TOOL_SLOT_SICKLE]))
            {
                case Farmer::ToolLevel::LEVEL_COPPER:
                    return Tool(ITEM_TOOL_SICKLE_COPPER);
                case Farmer::ToolLevel::LEVEL_SILVER:
                    return Tool(ITEM_TOOL_SICKLE_SILVER);
                case Farmer::ToolLevel::LEVEL_GOLD:
                    return Tool(ITEM_TOOL_SICKLE_GOLD);
                case Farmer::ToolLevel::LEVEL_MYSTRILE:
                    return Tool(ITEM_TOOL_SICKLE_MYSTRILE);
                case Farmer::ToolLevel::LEVEL_MYTHIC:
                    return Tool(ITEM_TOOL_SICKLE_MYTHIC);
            }

            break;

        case ITEM_TOOL_HOE_IRON:
            switch (GetToolUpgradeLevel(tool_levels[Farmer::TOOL_SLOT_HOE]))
            {
                case Farmer::ToolLevel::LEVEL_COPPER:
                    return Tool(ITEM_TOOL_HOE_COPPER);
                case Farmer::ToolLevel::LEVEL_SILVER:
                    return Tool(ITEM_TOOL_HOE_SILVER);
                case Farmer::ToolLevel::LEVEL_GOLD:
                    return Tool(ITEM_TOOL_HOE_GOLD);
                case Farmer::ToolLevel::LEVEL_MYSTRILE:
                    return Tool(ITEM_TOOL_HOE_MYSTRILE);
                case Farmer::ToolLevel::LEVEL_MYTHIC:
                    return Tool(ITEM_TOOL_HOE_MYTHIC);
            }

            break;

        case ITEM_TOOL_AXE_IRON:
            switch (GetToolUpgradeLevel(tool_levels[Farmer::TOOL_SLOT_AXE]))
            {
                case Farmer::ToolLevel::LEVEL_COPPER:
                    return Tool(ITEM_TOOL_AXE_COPPER);
                case Farmer::ToolLevel::LEVEL_SILVER:
                    return Tool(ITEM_TOOL_AXE_SILVER);
                case Farmer::ToolLevel::LEVEL_GOLD:
                    return Tool(ITEM_TOOL_AXE_GOLD);
                case Farmer::ToolLevel::LEVEL_MYSTRILE:
                    return Tool(ITEM_TOOL_AXE_MYSTRILE);
                case Farmer::ToolLevel::LEVEL_MYTHIC:
                    return Tool(ITEM_TOOL_AXE_MYTHIC);
            }

            break;

        case ITEM_TOOL_HAMMER_IRON:
            switch (GetToolUpgradeLevel(tool_levels[Farmer::TOOL_SLOT_HAMMER]))
            {
                case Farmer::ToolLevel::LEVEL_COPPER:
                    return Tool(ITEM_TOOL_HAMMER_COPPER);
                case Farmer::ToolLevel::LEVEL_SILVER:
                    return Tool(ITEM_TOOL_HAMMER_SILVER);
                case Farmer::ToolLevel::LEVEL_GOLD:
                    return Tool(ITEM_TOOL_HAMMER_GOLD);
                case Farmer::ToolLevel::LEVEL_MYSTRILE:
                    return Tool(ITEM_TOOL_HAMMER_MYSTRILE);
                case Farmer::ToolLevel::LEVEL_MYTHIC:
                    return Tool(ITEM_TOOL_HAMMER_MYTHIC);
            }

            break;

        case ITEM_TOOL_WATERING_CAN_IRON:
            switch (GetToolUpgradeLevel(tool_levels[Farmer::TOOL_SLOT_WATERING_CAN]))
            {
                case Farmer::ToolLevel::LEVEL_COPPER:
                    return Tool(ITEM_TOOL_WATERING_CAN_COPPER);
                case Farmer::ToolLevel::LEVEL_SILVER:
                    return Tool(ITEM_TOOL_WATERING_CAN_SILVER);
                case Farmer::ToolLevel::LEVEL_GOLD:
                    return Tool(ITEM_TOOL_WATERING_CAN_GOLD);
                case Farmer::ToolLevel::LEVEL_MYSTRILE:
                    return Tool(ITEM_TOOL_WATERING_CAN_MYSTRILE);
                case Farmer::ToolLevel::LEVEL_MYTHIC:
                    return Tool(ITEM_TOOL_WATERING_CAN_MYTHIC);
            }

            break;

        case ITEM_TOOL_FISHING_ROD_IRON:
            switch (GetToolUpgradeLevel(tool_levels[Farmer::TOOL_SLOT_FISHING_ROD]))
            {
                case Farmer::ToolLevel::LEVEL_COPPER:
                    return Tool(ITEM_TOOL_FISHING_ROD_COPPER);
                case Farmer::ToolLevel::LEVEL_SILVER:
                    return Tool(ITEM_TOOL_FISHING_ROD_SILVER);
                case Farmer::ToolLevel::LEVEL_GOLD:
                    return Tool(ITEM_TOOL_FISHING_ROD_GOLD);
                case Farmer::ToolLevel::LEVEL_MYSTRILE:
                    return Tool(ITEM_TOOL_FISHING_ROD_MYSTRILE);
                case Farmer::ToolLevel::LEVEL_MYTHIC:
                    return Tool(ITEM_TOOL_FISHING_ROD_MYTHIC);
            }

            break;
    }

    return result;
}

ActorLocation Farmer::GetLocation() const
{
    return location;
}

bool Farmer::HasShippingBasket() const
{
    return owns_shipping_basket;
}

bool Farmer::HasDogBall() const
{
    return owns_dog_ball;
}

EC unsigned int GetWateringCanWater(Farmer const & self)
{
    return self.watering_can_water;
}

u32 Farmer::GetStepCount() const
{
    return step_count;
}

EC unsigned int GetFarmerConsecutiveZeroFatigueDays(Farmer const & self)
{
    return self.consecutive_zero_fatigue_days;
}

EC unsigned int GetDeepestMineFloor(Farmer const & self)
{
    return self.deepest_mine_floor;
}

EC unsigned int GetFarmerMoleHitCount(Farmer const & self)
{
    return self.mole_hit_count;
}

EC unsigned int GetDaysSinceFirstRucksackUpgrade(Farmer const & self)
{
    return self.days_since_first_rucksack_upgrade;
}

EC unsigned int GetFarmerOutfitColor(Farmer const & self)
{
    return self.outfit_color;
}

EC bool IsFarmerOutfitRefreshPending(Farmer const & self)
{
    return self.outfit_refresh_pending;
}

void Farmer::SetNickname(char const * value)
{
    nickname = FixedStr<12>(value);
}

EC void AdjustFarmerStamina(Farmer & self, int increase)
{
    if ((int)self.stamina + increase > 0)
    {
        self.stamina = Min<u32 const &>(self.stamina + increase, GetFarmerMaxStamina(self));
    }
    else
    {
        self.stamina = 0;
    }
}

EC void ReduceFarmerStamina(Farmer & self, int decrease)
{
    return AdjustFarmerStamina(self, -decrease);
}

EC void RestoreFarmerStamina(Farmer & self)
{
    self.stamina = GetFarmerMaxStamina(self);
}

EC void AdjustFarmerFatigue(Farmer & self, int delta)
{
    if (delta > 0)
    {
        if (!self.has_mystic_berry)
        {
            delta = delta * 2;
        }

        self.fatigue_half_units = (fu8)Min<u32 const &>(self.fatigue_half_units + delta,
            Farmer::MAX_FATIGUE_HALF_UNITS);
    }
    else if (delta < 0)
    {
        delta = delta * 2;

        self.fatigue_half_units = self.fatigue_half_units > -delta ? self.fatigue_half_units - (-delta) : 0;
    }
}

EC void ReduceFarmerFatigue(Farmer & self, int decrease)
{
    return AdjustFarmerFatigue(self, -decrease);
}

EC void ClearFarmerFatigue(Farmer & self)
{
    self.fatigue_half_units = 0;
}

EC void MarkFarmerMysticBerryObtained(Farmer & self)
{
    self.has_mystic_berry = true;
}

EC void AddFarmerPowerBerry(Farmer & self)
{
    if (self.num_power_berries < 10)
    {
        self.num_power_berries++;
        AdjustFarmerStamina(self, 10);
    }
}

EC Farmer::ToolLevel & GetMutableFarmerToolLevel(Farmer & self, int slot)
{
    return self.tool_levels[slot];
}

EC void SetFarmerLocation(Farmer & self, ActorLocation const & location)
{
    self.location = location;
}

EC unsigned int CycleFarmerItemBackward(Farmer & self)
{
    if (self.rucksack.HasNoItems())
        return 0;

    RucksackItem item;

    if (!IsHeldItemEmpty(&self.held_item))
    {
        switch (self.held_item.GetKind())
        {
            default:
                return 0;

            case HELD_ITEM_KIND_FOOD:
            case HELD_ITEM_KIND_ARTICLE:
                item = MakeRucksackItemFromHeldItem(&self.held_item);
                ClearHeldItem(&self.held_item);
                break;
        }
    }

    unsigned int num_cycles = 0;

    do
    {
        item = self.rucksack.CycleItemBack(item);
        num_cycles++;
    } while (item.IsEmpty());

    SetHeldItemFromRucksack(&self.held_item, item);

    return num_cycles;
}

EC unsigned int CycleFarmerItemForward(Farmer & self)
{
    if (self.rucksack.HasNoItems())
        return 0;

    RucksackItem item;

    if (!IsHeldItemEmpty(&self.held_item))
    {
        switch (self.held_item.GetKind())
        {
            default:
                return 0;

            case HELD_ITEM_KIND_FOOD:
            case HELD_ITEM_KIND_ARTICLE:
                item = MakeRucksackItemFromHeldItem(&self.held_item);
                ClearHeldItem(&self.held_item);
                break;
        }
    }

    unsigned int num_cycles = 0;

    do
    {
        item = self.rucksack.CycleItemFront(item);
        num_cycles++;
    } while (item.IsEmpty());

    SetHeldItemFromRucksack(&self.held_item, item);

    return num_cycles;
}

EC unsigned int CycleFarmerToolBackward(Farmer & self)
{
    if (self.rucksack.HasNoTools())
        return 0;

    unsigned int num_cycles = 0;

    do
    {
        self.held_tool = self.rucksack.CycleToolBack(self.held_tool);
        num_cycles++;
    } while (self.held_tool.IsEmpty());

    return num_cycles;
}

EC unsigned int CycleFarmerToolForward(Farmer & self)
{
    if (self.rucksack.HasNoTools())
        return 0;

    unsigned int num_cycles = 0;

    do
    {
        self.held_tool = self.rucksack.CycleToolFront(self.held_tool);
        num_cycles++;
    } while (self.held_tool.IsEmpty());

    return num_cycles;
}

void Farmer::MarkShippingBasketOwned()
{
    owns_shipping_basket = true;
}

void Farmer::MarkDogBallOwned()
{
    owns_dog_ball = true;
}

void Farmer::ClearDogBallOwnership()
{
    owns_dog_ball = false;
}

EC void SetWateringCanWater(Farmer & self, unsigned int amount)
{
    self.watering_can_water = amount;
}

EC void ConsumeWateringCanWater(Farmer & self, int amount)
{
    int remaining = self.watering_can_water - amount;

    if (remaining < 0)
        remaining = 0;
    else if (remaining >= Farmer::MAX_WATERING_CAN_WATER)
        remaining = Farmer::MAX_WATERING_CAN_WATER;

    self.watering_can_water = remaining;
}

void Farmer::RecordPedometerStep()
{
    if (step_count < MAX_PEDOMETER_STEPS)
    {
        bool has_pedometer =
            (!held_tool.IsEmpty() && held_tool.GetTool().GetId() == ITEM_TOOL_PEDOMETER)
            || rucksack.GetFirstSlotWithTool(ITEM_TOOL_PEDOMETER) != RUCKSACK_SLOT_NOT_FOUND;

        if (has_pedometer)
        {
            step_count++;
        }
    }
}

EC bool AdvanceKappaGemRecoveryTimer(Farmer & self)
{
    bool const recovery_due = (++self.kappa_gem_minutes >= Farmer::KAPPA_GEM_RECOVERY_MINUTES);

    if (recovery_due)
        self.kappa_gem_minutes = 0;

    return recovery_due;
}

EC void UpdateFarmerDailyCounters(Farmer & self)
{
    if (self.fatigue_half_units == 0)
    {
        if (self.consecutive_zero_fatigue_days < Farmer::MAX_ZERO_FATIGUE_DAYS)
        {
            self.consecutive_zero_fatigue_days++;
        }
    }
    else
    {
        self.consecutive_zero_fatigue_days = 0;
    }

    if (self.days_since_first_rucksack_upgrade < Farmer::RUCKSACK_RESTOCK_DAYS)
    {
        if (self.rucksack.GetUpgradeLevel() != RUCKSACK_UPGRADE_SMALL)
        {
            self.days_since_first_rucksack_upgrade++;
        }
    }
}

EC bool UpdateDeepestMineFloor(Farmer & self, unsigned int floor)
{
    if (self.deepest_mine_floor < floor)
    {
        self.deepest_mine_floor = floor;
        return true;
    }

    return false;
}

EC void RecordFarmerMoleHit(Farmer & self)
{
    if (self.mole_hit_count < Farmer::MAX_MOLE_HITS)
    {
        self.mole_hit_count++;
    }
}

EC void SetFarmerOutfitColor(Farmer & self, unsigned int color)
{
    if (color <= OUTFIT_COLOR_RED && self.outfit_color != color)
    {
        self.outfit_color = color;
        self.outfit_refresh_pending = true;
    }
}

EC void ClearFarmerOutfitRefresh(Farmer & self)
{
    self.outfit_refresh_pending = false;
}

Farmer::ToolLevel::ToolLevel()
    : experience(0), level(LEVEL_IRON), pending_level(level)
{
}

EC unsigned int GetToolUpgradeExperience(Farmer::ToolLevel const & self)
{
    return self.experience;
}

EC unsigned int GetToolUpgradeLevel(Farmer::ToolLevel const & self)
{
    return self.level;
}

EC bool HasPendingToolUpgrade(Farmer::ToolLevel const & self)
{
    return self.pending_level != self.level;
}

EC void AddToolUpgradeExperience(Farmer::ToolLevel & self, int amount)
{
    self.experience = Min<u32 const &>(self.experience + amount, Farmer::MAX_TOOL_EXPERIENCE);
}

EC void SetPendingToolUpgradeLevel(Farmer::ToolLevel & self, unsigned int level)
{
    if (self.level != level)
    {
        self.pending_level = level;
    }
}

EC void ApplyPendingToolUpgrade(Farmer::ToolLevel & self)
{
    self.level = self.pending_level;
}
