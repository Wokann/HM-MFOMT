#ifndef FARMER_TYPES_HH
#define FARMER_TYPES_HH

#include "prelude.h"

#include "utility/fixed_str.hh"
#include "calendar_types.hh" // GameDate
#include "actor.hh"
#include "item.hh"
#include "held_item.hh"
#include "rucksack_types.hh"

struct Farmer
{
    // The save stores the hoe before the sickle. Script tool kinds start with the sickle.
    enum ToolSlot
    {
        TOOL_SLOT_HOE,
        TOOL_SLOT_SICKLE,
        TOOL_SLOT_AXE,
        TOOL_SLOT_HAMMER,
        TOOL_SLOT_WATERING_CAN,
        TOOL_SLOT_FISHING_ROD,
        TOOL_SLOT_COUNT,
    };

    struct ToolLevel
    {
        enum
        {
            LEVEL_IRON,
            LEVEL_COPPER,
            LEVEL_SILVER,
            LEVEL_GOLD,
            LEVEL_MYSTRILE,
            LEVEL_MYTHIC,
        };

        ToolLevel();

        u32 experience : 16;
        u32 level : 3;
        u32 pending_level : 3;
    };

    enum
    {
        BASE_STAMINA = 150,
        STAMINA_PER_POWER_BERRY = 10,
        MAX_FATIGUE_HALF_UNITS = 200,
        MAX_ZERO_FATIGUE_DAYS = 127,
        KAPPA_GEM_RECOVERY_MINUTES = 5,

        MAX_PEDOMETER_STEPS = 1000000000,
        MAX_MOLE_HITS = 1000000000,
        MAX_WATERING_CAN_WATER = 255,
        MAX_TOOL_EXPERIENCE = 65535,
        RUCKSACK_RESTOCK_DAYS = 7,
    };

    Farmer(char const * player_name, GameDate const & birth_date);
    Farmer(Farmer const & other);

    char const * GetName() const;
    ActorLocation GetLocation() const;
    char const * GetNickname() const;
    GameDate GetBirthday() const;
    Tool GetUpgradedTool(Tool tool) const;
    bool HasShippingBasket() const;
    bool HasDogBall() const;
    void MarkShippingBasketOwned();
    void MarkDogBallOwned();
    void ClearDogBallOwnership();
    u32 GetStepCount() const;
    void RecordPedometerStep();
    // The limit is twelve encoded bytes, not twelve Unicode characters.
    void SetNickname(char const * value);

    FixedStr<12> name;
    FixedStr<12> nickname;
    GameDate birthday;
    ActorLocation location;
    ToolLevel tool_levels[TOOL_SLOT_COUNT];
    u32 num_power_berries : 4;
    bool has_mystic_berry : 1;
    bool owns_shipping_basket : 1;
    bool owns_dog_ball : 1;
    u32 stamina : 8;
    u32 fatigue_half_units : 8;
    u32 watering_can_water : 8;
    u32 step_count : 30;
    u32 kappa_gem_minutes : 3;
    u32 consecutive_zero_fatigue_days : 7; // Raw fatigue is zero at the daily update.
    u32 deepest_mine_floor : 8;
    u32 mole_hit_count : 30;
    u32 days_since_first_rucksack_upgrade : 3; // The supermarket restocks at seven.
    u32 outfit_color : 3;
    bool outfit_refresh_pending : 1;
    HeldItem held_item;
    ToolStack held_tool;
    Rucksack rucksack;
};



/* Farmer methods */
EC unsigned int GetFarmerStamina(Farmer const & self);
EC unsigned int GetFarmerFatigue(Farmer const & self);
EC bool IsFarmerFatigueMaxed(Farmer const & self);
EC unsigned int GetFarmerMaxStamina(Farmer const & self);
EC unsigned int GetFarmerPowerBerryCount(Farmer const & self);
EC bool HasFarmerMysticBerry(Farmer const & self);
EC Farmer::ToolLevel const & GetFarmerToolLevel(Farmer const & self, unsigned int slot);
EC unsigned int GetWateringCanWater(Farmer const & self);
EC unsigned int GetFarmerConsecutiveZeroFatigueDays(Farmer const & self);
EC unsigned int GetDeepestMineFloor(Farmer const & self);
EC unsigned int GetFarmerMoleHitCount(Farmer const & self);
EC unsigned int GetDaysSinceFirstRucksackUpgrade(Farmer const & self);
EC unsigned int GetFarmerOutfitColor(Farmer const & self);
EC bool IsFarmerOutfitRefreshPending(Farmer const & self);
EC void AdjustFarmerStamina(Farmer & self, int increase);
EC void ReduceFarmerStamina(Farmer & self, int decrease);
EC void RestoreFarmerStamina(Farmer & self);
EC void AdjustFarmerFatigue(Farmer & self, int delta);
EC void ReduceFarmerFatigue(Farmer & self, int decrease);
EC void ClearFarmerFatigue(Farmer & self);
EC void MarkFarmerMysticBerryObtained(Farmer & self);
EC void AddFarmerPowerBerry(Farmer & self);
EC Farmer::ToolLevel & GetMutableFarmerToolLevel(Farmer & self, int slot);
EC void SetFarmerLocation(Farmer & self, ActorLocation const & location);
EC unsigned int CycleFarmerItemBackward(Farmer & self);
EC unsigned int CycleFarmerItemForward(Farmer & self);
EC unsigned int CycleFarmerToolBackward(Farmer & self);
EC unsigned int CycleFarmerToolForward(Farmer & self);
EC void SetWateringCanWater(Farmer & self, unsigned int amount);
EC void ConsumeWateringCanWater(Farmer & self, int amount);
EC bool AdvanceKappaGemRecoveryTimer(Farmer & self);
EC void UpdateFarmerDailyCounters(Farmer & self);
EC bool UpdateDeepestMineFloor(Farmer & self, unsigned int floor);
EC void RecordFarmerMoleHit(Farmer & self);
EC void SetFarmerOutfitColor(Farmer & self, unsigned int color);
EC void ClearFarmerOutfitRefresh(Farmer & self);

/* Farmer::ToolLevel methods */
EC unsigned int GetToolUpgradeExperience(Farmer::ToolLevel const & self);
EC unsigned int GetToolUpgradeLevel(Farmer::ToolLevel const & self);
EC bool HasPendingToolUpgrade(Farmer::ToolLevel const & self);
EC void AddToolUpgradeExperience(Farmer::ToolLevel & self, int amount);
EC void SetPendingToolUpgradeLevel(Farmer::ToolLevel & self, unsigned int level);
EC void ApplyPendingToolUpgrade(Farmer::ToolLevel & self);

#endif // FARMER_TYPES_HH
