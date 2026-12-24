#ifndef NPC_COLLECTION_HH
#define NPC_COLLECTION_HH

#include "constants/calendar.h"
#include "marriage_candidate.hh"
#include "child.hh"
#include "gotz.hh"
#include "harvest_sprite.hh"
#include "npc_locations.hh"
#include "saibara.hh"
#include "time_of_day_types.hh"
#include "van.hh"

// Eight saved preset positions, distinct from each character's own location.
struct NpcCollectionLocations
{
    NpcCollectionLocations();
    NpcCollectionLocations(NpcCollectionLocations const & other);

    /* +00 */ ActorLocation south_town_chicken_1;
    /* +08 */ ActorLocation south_town_chicken_2;
    /* +10 */ ActorLocation south_town_chicken_3;
    /* +18 */ ActorLocation south_town_cow_1;
    /* +20 */ ActorLocation south_town_cow_2;
    /* +28 */ ActorLocation south_town_cow_3;
    /* +30 */ ActorLocation hannah;
    /* +38 */ ActorLocation inn_second_floor;
};

inline NpcCollectionLocations::NpcCollectionLocations()
{
    InitializeSouthTownChickenLocation(&south_town_chicken_1, SOUTH_TOWN_ANIMAL_SLOT_1);
    InitializeSouthTownChickenLocation(&south_town_chicken_2, SOUTH_TOWN_ANIMAL_SLOT_2);
    InitializeSouthTownChickenLocation(&south_town_chicken_3, SOUTH_TOWN_ANIMAL_SLOT_3);
    InitializeSouthTownCowLocation(&south_town_cow_1, SOUTH_TOWN_ANIMAL_SLOT_1);
    InitializeSouthTownCowLocation(&south_town_cow_2, SOUTH_TOWN_ANIMAL_SLOT_2);
    InitializeSouthTownCowLocation(&south_town_cow_3, SOUTH_TOWN_ANIMAL_SLOT_3);
    InitializeHannahLocation(&hannah);
    InitializeInnSecondFloorNpcLocation(&inn_second_floor);
}

// Preserve the eight distinct saved location records, in physical order.
inline NpcCollectionLocations::NpcCollectionLocations(NpcCollectionLocations const & other)
    : south_town_chicken_1(other.south_town_chicken_1),
      south_town_chicken_2(other.south_town_chicken_2),
      south_town_chicken_3(other.south_town_chicken_3),
      south_town_cow_1(other.south_town_cow_1),
      south_town_cow_2(other.south_town_cow_2),
      south_town_cow_3(other.south_town_cow_3),
      hannah(other.hannah),
      inn_second_floor(other.inn_second_floor)
{
}

// The wedding-date readers use the same year encoding as GameCalendar and
// the zero-based packed date. The native setter copies one aligned word;
// the final two bytes are padding, not a verified clock or another field.
struct ALIGN(4) WeddingDate
{
    u8 encoded_year;
    GameDate date;

    WeddingDate() : encoded_year(0), date(SEASON_SPRING, 0) {}

    WeddingDate(EncodedGameYear const & stored_year, GameDate const & packed_date)
        : encoded_year(stored_year.encoded), date(packed_date) {}

    u32 GetYear() const { return EncodedGameYear(encoded_year).GetYear(); }
};

// Saved at GameStateSaveImage +0x1CE4. The character-ID resolver independently
// verifies these named members; construction order follows physical storage.
struct GameStateSaveImage;
struct GameStateClock;
struct GameEventState;
struct Farmer;
struct Farm;

struct NpcCollection
{
    // Seven saved assignments are copied as one value, including empty slots.
    struct WorkTargets {
        HarvestSpriteWorkTarget values[HARVEST_SPRITE_COUNT];
    };

    NpcCollection();
    NpcCollection(NpcCollection const & other);

    // The child's name comes from the save. Invalid IDs share the empty string.
    char const * GetCharacterName(u32 character_id) const;
    GameDate GetCharacterBirthday(u32 character_id, GameDate const & player_birthday) const;
    ActorLocation GetNpcLocation(u32 character_id) const;

    Npc const * GetNpc(u32 character_id) const;
    Npc * GetNpc(u32 character_id);
    MarriageCandidate const * GetMarriageCandidate(u32 character_id) const;
    MarriageCandidate * GetMarriageCandidate(u32 character_id);
    HarvestSprite const * GetHarvestSpriteByCharacterId(u32 character_id) const;
    HarvestSprite * GetHarvestSpriteByCharacterId(u32 character_id);
    HarvestSprite * GetHarvestSpriteByIndex(u32 index);
    HarvestSprite const * GetHarvestSpriteByIndex(u32 index) const;

    // Zero means no matching candidate for either lookup.
    u32 GetPartnerCharacterId() const;
    u32 GetSpouseCharacterId() const;
    bool IsMarried() const;
    WeddingDate const & GetWeddingDate() const;
    void SetWeddingDate(WeddingDate const & date);

    Child * GetChild();
    Child const * GetChild() const;
    void CreateChild(GameDate const & date);

    // Require 250 friendship except for Cliff, Kai, Gourmet, Kappa and the child.
    bool HasRequiredVillagerFriendship() const;
    void ApplyDroppedItemFriendshipPenalty(Location const & location, GameEventState const & events);

    u32 GetZackEmptyShippingBinAdviceCycle() const;
    void SetZackEmptyShippingBinAdviceCycle(u32 value);

    u32 GetChurchVisitCount() const;
    void RecordChurchVisit();
    u32 GetBeachCafeOrders() const;
    void AddBeachCafeOrders(u32 count);
    u32 GetBlacksmithPurchases() const;
    void AddBlacksmithPurchases(u32 count);

    // South-town slots 1 and 2 select their entries; all other values use 0.
    ActorLocation const * GetSouthTownChickenLocation(u32 slot) const;
    ActorLocation * GetSouthTownChickenLocation(u32 slot);
    ActorLocation const * GetSouthTownCowLocation(u32 slot) const;
    ActorLocation * GetSouthTownCowLocation(u32 slot);
    ActorLocation const * GetHannahLocation() const;
    ActorLocation * GetHannahLocation();
    ActorLocation const * GetInnSecondFloorNpcLocation() const;
    ActorLocation * GetInnSecondFloorNpcLocation();

    void InitializeSchedules(GameStateSaveImage const & state);
    void DayUpdate(GameStateClock const & clock, GameEventState const & events,
        Farmer const & farmer, Farm const & farm);

    /* +000 */ u32 church_visit_count : 6;
    /* +000 */ bool church_visited_today : 1;
    /* +000 */ u32 beach_cafe_orders : 5;
    /* +001 */ u32 blacksmith_purchases : 6;
    /* +002 */ u32 average_friendship_bonus_stage : 3;
    /* +002 */ bool has_child : 1;
    /* +002 */ u32 zack_empty_shipping_bin_advice_cycle : 3;
    /* +003 */ u32 : 7;
    /* +004 */ Child child;
    /* +02C */ WeddingDate wedding_date;
    /* +030 */ NpcCollectionLocations locations;
    /* +070 */ Npc lillia;
    /* +084 */ MarriageCandidate rick;
    /* +09C */ Npc popuri;
    /* +0B0 */ Npc barley;
    /* +0C4 */ Npc may;
    /* +0D8 */ Saibara saibara;
    /* +0F0 */ MarriageCandidate gray;
    /* +108 */ Npc duke;
    /* +11C */ Npc manna;
    /* +130 */ Npc basil;
    /* +144 */ Npc anna;
    /* +158 */ Npc mary;
    /* +16C */ Npc thomas;
    /* +180 */ Npc harris;
    /* +194 */ Npc ellen;
    /* +1A8 */ Npc stu;
    /* +1BC */ Npc jeff;
    /* +1D0 */ Npc sasha;
    /* +1E4 */ Npc karen;
    /* +1F8 */ MarriageCandidate doctor;
    /* +210 */ Npc elli;
    /* +224 */ Npc carter;
    /* +238 */ MarriageCandidate cliff;
    /* +250 */ Npc doug;
    /* +264 */ Npc ann;
    /* +278 */ MarriageCandidate kai;
    /* +290 */ Gotz gotz;
    /* +2A8 */ Npc zack;
    /* +2BC */ MarriageCandidate won;
    /* +2D4 */ MarriageCandidate gourmet;
    /* +2EC */ Npc harvest_goddess;
    /* +300 */ MarriageCandidate kappa;
    /* +318 */ Van van;
    /* +330 */ Npc lou;
    /* +344 */ HarvestSprite staid;
    /* +368 */ HarvestSprite nappy;
    /* +38C */ HarvestSprite bold;
    /* +3B0 */ HarvestSprite chef;
    /* +3D4 */ HarvestSprite aqua;
    /* +3F8 */ HarvestSprite hoggy;
    /* +41C */ HarvestSprite timid;
    /* +440 */ WorkTargets work_targets;
    /* +478 */ u32 days_since_pregnancy_event;
    /* +47C */ u8 npc_roster_tail_byte;
};

// ROM birthday bytes use season in bits 0-1 and a one-based day in bits 2-6.
// The two bytes after the alternate date are natural record alignment.
// Table dates store days 1-30; GameDate stores days 0-29. The encoded
// member allows the shared birthday constants to initialize ROM data.
union PACKED CharacterBirthdayDate {
    u8 encoded;
    struct PACKED {
        Season season : 2;
        u8 day : 5;
    } fields;
};

struct CharacterNameEntry
{
    char const * text;
    CharacterBirthdayDate birthday_code;
    CharacterBirthdayDate alternate_birthday_code;
};

extern char const gText_CharacterName_Lillia[];
extern char const gText_CharacterName_Rick[];
extern char const gText_CharacterName_Popuri[];
extern char const gText_CharacterName_Barley[];
extern char const gText_CharacterName_May[];
extern char const gText_CharacterName_Saibara[];
extern char const gText_CharacterName_Gray[];
extern char const gText_CharacterName_Duke[];
extern char const gText_CharacterName_Manna[];
extern char const gText_CharacterName_Basil[];
extern char const gText_CharacterName_Anna[];
extern char const gText_CharacterName_Mary[];
extern char const gText_CharacterName_Thomas[];
extern char const gText_CharacterName_Harris[];
extern char const gText_CharacterName_Ellen[];
extern char const gText_CharacterName_Stu[];
extern char const gText_CharacterName_Jeff[];
extern char const gText_CharacterName_Sasha[];
extern char const gText_CharacterName_Karen[];
extern char const gText_CharacterName_Doctor[];
extern char const gText_CharacterName_Elli[];
extern char const gText_CharacterName_Carter[];
extern char const gText_CharacterName_Cliff[];
extern char const gText_CharacterName_Doug[];
extern char const gText_CharacterName_Ann[];
extern char const gText_CharacterName_Kai[];
extern char const gText_CharacterName_Gotz[];
extern char const gText_CharacterName_Zack[];
extern char const gText_CharacterName_Won[];
extern char const gText_CharacterName_Gourmet[];
extern char const gText_CharacterName_HarvestGoddess[];
extern char const gText_CharacterName_Kappa[];
extern char const gText_CharacterName_Van[];
extern char const gText_CharacterName_LouOrRuby[];
extern char const gText_CharacterName_Staid[];
extern char const gText_CharacterName_Nappy[];
extern char const gText_CharacterName_Bold[];
extern char const gText_CharacterName_Chef[];
extern char const gText_CharacterName_Aqua[];
extern char const gText_CharacterName_Hoggy[];
extern char const gText_CharacterName_Timid[];
extern CharacterNameEntry const gCharacterNameEntries[];

#endif // NPC_COLLECTION_HH
