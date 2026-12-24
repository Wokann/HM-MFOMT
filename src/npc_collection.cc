#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/events.h"
#include "constants/family.h"
#include "constants/maps.h"
#include "config.h"
#include "npc_collection.hh"
#include "birthday_date.hh"
#include "character_names_empty.hh"

// Names and birthday records precede the implementation dependencies in ROM.
#include FOMT_TEXT_INCLUDE(npc_collection.cc)

#if defined(BUGFIX) || defined(REGION_JP)
CharacterNameEntry const gCharacterNameEntries[] = {
    { gText_CharacterName_Empty         ,  { 0                         }, { 0                                  } }, // ID 0
    { gText_CharacterName_Lillia        ,  { BIRTHDAY_LILLIA           }, { 0                                  } }, // ENTITY_LILLIA
    { gText_CharacterName_Rick          ,  { BIRTHDAY_RICK             }, { BIRTHDAY_RICK_ALTERNATE            } }, // ENTITY_RICK
    { gText_CharacterName_Popuri        ,  { BIRTHDAY_POPURI           }, { 0                                  } }, // ENTITY_POPURI
    { gText_CharacterName_Barley        ,  { BIRTHDAY_BARLEY           }, { 0                                  } }, // ENTITY_BARLEY
    { gText_CharacterName_May           ,  { BIRTHDAY_MAY              }, { 0                                  } }, // ENTITY_MAY
    { gText_CharacterName_Saibara       ,  { BIRTHDAY_SAIBARA          }, { 0                                  } }, // ENTITY_SAIBARA
    { gText_CharacterName_Gray          ,  { BIRTHDAY_GRAY             }, { BIRTHDAY_GRAY_ALTERNATE            } }, // ENTITY_GRAY
    { gText_CharacterName_Duke          ,  { BIRTHDAY_DUKE             }, { 0                                  } }, // ENTITY_DUKE
    { gText_CharacterName_Manna         ,  { BIRTHDAY_MANNA            }, { 0                                  } }, // ENTITY_MANNA
    { gText_CharacterName_Basil         ,  { BIRTHDAY_BASIL            }, { 0                                  } }, // ENTITY_BASIL
    { gText_CharacterName_Anna          ,  { BIRTHDAY_ANNA             }, { 0                                  } }, // ENTITY_ANNA
    { gText_CharacterName_Mary          ,  { BIRTHDAY_MARY             }, { 0                                  } }, // ENTITY_MARY
    { gText_CharacterName_Thomas        ,  { BIRTHDAY_THOMAS           }, { 0                                  } }, // ENTITY_THOMAS
    { gText_CharacterName_Harris        ,  { BIRTHDAY_HARRIS           }, { 0                                  } }, // ENTITY_HARRIS
    { gText_CharacterName_Ellen         ,  { BIRTHDAY_ELLEN            }, { 0                                  } }, // ENTITY_ELLEN
    { gText_CharacterName_Stu           ,  { BIRTHDAY_STU              }, { 0                                  } }, // ENTITY_STU
    { gText_CharacterName_Jeff          ,  { BIRTHDAY_JEFF             }, { 0                                  } }, // ENTITY_JEFF
    { gText_CharacterName_Sasha         ,  { BIRTHDAY_SASHA            }, { 0                                  } }, // ENTITY_SASHA
    { gText_CharacterName_Karen         ,  { BIRTHDAY_KAREN            }, { 0                                  } }, // ENTITY_KAREN
    { gText_CharacterName_Doctor        ,  { BIRTHDAY_DOCTOR           }, { BIRTHDAY_DOCTOR_ALTERNATE          } }, // ENTITY_DOCTOR
    { gText_CharacterName_Elli          ,  { BIRTHDAY_ELLI             }, { 0                                  } }, // ENTITY_ELLI
    { gText_CharacterName_Carter        ,  { BIRTHDAY_CARTER           }, { 0                                  } }, // ENTITY_CARTER
    { gText_CharacterName_Cliff         ,  { BIRTHDAY_CLIFF            }, { BIRTHDAY_CLIFF_ALTERNATE           } }, // ENTITY_CLIFF
    { gText_CharacterName_Doug          ,  { BIRTHDAY_DOUG             }, { 0                                  } }, // ENTITY_DOUG
    { gText_CharacterName_Ann           ,  { BIRTHDAY_ANN              }, { 0                                  } }, // ENTITY_ANN
    { gText_CharacterName_Kai           ,  { BIRTHDAY_KAI              }, { BIRTHDAY_KAI_ALTERNATE             } }, // ENTITY_KAI
    { gText_CharacterName_Gotz          ,  { BIRTHDAY_GOTZ             }, { 0                                  } }, // ENTITY_GOTZ
    { gText_CharacterName_Zack          ,  { BIRTHDAY_ZACK             }, { 0                                  } }, // ENTITY_ZACK
    { gText_CharacterName_Won           ,  { BIRTHDAY_WON              }, { BIRTHDAY_WON_ALTERNATE             } }, // ENTITY_WON
    { gText_CharacterName_Gourmet       ,  { BIRTHDAY_GOURMET          }, { BIRTHDAY_GOURMET_ALTERNATE         } }, // ENTITY_GOURMET
    { gText_CharacterName_HarvestGoddess,  { BIRTHDAY_HARVEST_GODDESS  }, { 0                                  } }, // ENTITY_HARVEST_GODDESS
    { gText_CharacterName_Kappa         ,  { BIRTHDAY_KAPPA            }, { BIRTHDAY_KAPPA_ALTERNATE           } }, // ENTITY_KAPPA
    { gText_CharacterName_Van           ,  { BIRTHDAY_VAN              }, { 0                                  } }, // ENTITY_VAN
    { gText_CharacterName_LouOrRuby     ,  { BIRTHDAY_LOU_OR_RUBY      }, { 0                                  } }, // ENTITY_LOU_OR_RUBY
    { gText_CharacterName_Empty         ,  { 0                         }, { 0                                  } }, // ENTITY_CHILD
    { gText_CharacterName_Staid         ,  { BIRTHDAY_STAID            }, { 0                                  } }, // ENTITY_STAID
    { gText_CharacterName_Nappy         ,  { BIRTHDAY_NAPPY            }, { 0                                  } }, // ENTITY_NAPPY
    { gText_CharacterName_Bold          ,  { BIRTHDAY_BOLD             }, { 0                                  } }, // ENTITY_BOLD
    { gText_CharacterName_Chef          ,  { BIRTHDAY_CHEF             }, { 0                                  } }, // ENTITY_CHEF
    { gText_CharacterName_Aqua          ,  { BIRTHDAY_AQUA             }, { 0                                  } }, // ENTITY_AQUA
    { gText_CharacterName_Hoggy         ,  { BIRTHDAY_HOGGY            }, { 0                                  } }, // ENTITY_HOGGY
    { gText_CharacterName_Timid         ,  { BIRTHDAY_TIMID            }, { 0                                  } }, // ENTITY_TIMID
};
#elif defined(REGION_US)
CharacterNameEntry const gCharacterNameEntries[] = {
    { gText_CharacterName_Empty         ,  { 0                         }, { 0                                  } }, // ID 0
    { gText_CharacterName_Lillia        ,  { BIRTHDAY_LILLIA           }, { 0                                  } }, // ENTITY_LILLIA
    { gText_CharacterName_Rick          ,  { BIRTHDAY_RICK             }, { 0                                  } }, // ENTITY_RICK
    { gText_CharacterName_Popuri        ,  { BIRTHDAY_POPURI           }, { BIRTHDAY_POPURI_ALTERNATE          } }, // ENTITY_POPURI
    { gText_CharacterName_Barley        ,  { BIRTHDAY_BARLEY           }, { 0                                  } }, // ENTITY_BARLEY
    { gText_CharacterName_May           ,  { BIRTHDAY_MAY              }, { 0                                  } }, // ENTITY_MAY
    { gText_CharacterName_Saibara       ,  { BIRTHDAY_SAIBARA          }, { 0                                  } }, // ENTITY_SAIBARA
    { gText_CharacterName_Gray          ,  { BIRTHDAY_GRAY             }, { 0                                  } }, // ENTITY_GRAY
    { gText_CharacterName_Duke          ,  { BIRTHDAY_DUKE             }, { 0                                  } }, // ENTITY_DUKE
    { gText_CharacterName_Manna         ,  { BIRTHDAY_MANNA            }, { 0                                  } }, // ENTITY_MANNA
    { gText_CharacterName_Basil         ,  { BIRTHDAY_BASIL            }, { 0                                  } }, // ENTITY_BASIL
    { gText_CharacterName_Anna          ,  { BIRTHDAY_ANNA             }, { 0                                  } }, // ENTITY_ANNA
    { gText_CharacterName_Mary          ,  { BIRTHDAY_MARY             }, { BIRTHDAY_MARY_ALTERNATE            } }, // ENTITY_MARY
    { gText_CharacterName_Thomas        ,  { BIRTHDAY_THOMAS           }, { 0                                  } }, // ENTITY_THOMAS
    { gText_CharacterName_Harris        ,  { BIRTHDAY_HARRIS           }, { 0                                  } }, // ENTITY_HARRIS
    { gText_CharacterName_Ellen         ,  { BIRTHDAY_ELLEN            }, { 0                                  } }, // ENTITY_ELLEN
    { gText_CharacterName_Stu           ,  { BIRTHDAY_STU              }, { 0                                  } }, // ENTITY_STU
    { gText_CharacterName_Jeff          ,  { BIRTHDAY_JEFF             }, { 0                                  } }, // ENTITY_JEFF
    { gText_CharacterName_Sasha         ,  { BIRTHDAY_SASHA            }, { 0                                  } }, // ENTITY_SASHA
    { gText_CharacterName_Karen         ,  { BIRTHDAY_KAREN            }, { BIRTHDAY_KAREN_ALTERNATE           } }, // ENTITY_KAREN
    { gText_CharacterName_Doctor        ,  { BIRTHDAY_DOCTOR           }, { 0                                  } }, // ENTITY_DOCTOR
    { gText_CharacterName_Elli          ,  { BIRTHDAY_ELLI             }, { BIRTHDAY_ELLI_ALTERNATE            } }, // ENTITY_ELLI
    { gText_CharacterName_Carter        ,  { BIRTHDAY_CARTER           }, { 0                                  } }, // ENTITY_CARTER
    { gText_CharacterName_Cliff         ,  { BIRTHDAY_CLIFF            }, { 0                                  } }, // ENTITY_CLIFF
    { gText_CharacterName_Doug          ,  { BIRTHDAY_DOUG             }, { 0                                  } }, // ENTITY_DOUG
    { gText_CharacterName_Ann           ,  { BIRTHDAY_ANN              }, { BIRTHDAY_ANN_ALTERNATE             } }, // ENTITY_ANN
    { gText_CharacterName_Kai           ,  { BIRTHDAY_KAI              }, { 0                                  } }, // ENTITY_KAI
    { gText_CharacterName_Gotz          ,  { BIRTHDAY_GOTZ             }, { 0                                  } }, // ENTITY_GOTZ
    { gText_CharacterName_Zack          ,  { BIRTHDAY_ZACK             }, { 0                                  } }, // ENTITY_ZACK
    { gText_CharacterName_Won           ,  { BIRTHDAY_WON              }, { 0                                  } }, // ENTITY_WON
    { gText_CharacterName_Gourmet       ,  { BIRTHDAY_GOURMET_US       }, { 0                                  } }, // ENTITY_GOURMET
    { gText_CharacterName_HarvestGoddess,  { BIRTHDAY_HARVEST_GODDESS  }, { BIRTHDAY_HARVEST_GODDESS_ALTERNATE } }, // ENTITY_HARVEST_GODDESS
    { gText_CharacterName_Kappa         ,  { BIRTHDAY_KAPPA_US         }, { 0                                  } }, // ENTITY_KAPPA
    { gText_CharacterName_Van           ,  { BIRTHDAY_VAN              }, { 0                                  } }, // ENTITY_VAN
    { gText_CharacterName_LouOrRuby     ,  { BIRTHDAY_LOU_OR_RUBY      }, { 0                                  } }, // ENTITY_LOU_OR_RUBY
    { gText_CharacterName_Empty         ,  { 0                         }, { 0                                  } }, // ENTITY_CHILD
    { gText_CharacterName_Staid         ,  { BIRTHDAY_STAID            }, { 0                                  } }, // ENTITY_STAID
    { gText_CharacterName_Nappy         ,  { BIRTHDAY_NAPPY            }, { 0                                  } }, // ENTITY_NAPPY
    { gText_CharacterName_Bold          ,  { BIRTHDAY_BOLD             }, { 0                                  } }, // ENTITY_BOLD
    { gText_CharacterName_Chef          ,  { BIRTHDAY_CHEF             }, { 0                                  } }, // ENTITY_CHEF
    { gText_CharacterName_Aqua          ,  { BIRTHDAY_AQUA             }, { 0                                  } }, // ENTITY_AQUA
    { gText_CharacterName_Hoggy         ,  { BIRTHDAY_HOGGY            }, { 0                                  } }, // ENTITY_HOGGY
    { gText_CharacterName_Timid         ,  { BIRTHDAY_TIMID            }, { 0                                  } }, // ENTITY_TIMID
};
#endif

#include "game_state.hh"
#include "npc_schedule.hh"

#include <algorithm>
#include <stdlib.h>

static inline ActorLocation InitialNpcLocation()
{
    return ActorLocation(Location(MAP_NONE, 0, 0), FACING_DOWN);
}

NpcCollection::NpcCollection()
    : church_visit_count(0), church_visited_today(false), beach_cafe_orders(0), blacksmith_purchases(0),
      average_friendship_bonus_stage(0), has_child(false), zack_empty_shipping_bin_advice_cycle(0),
      wedding_date(),
      lillia(InitialNpcLocation()),
      rick(InitialNpcLocation()),
      popuri(InitialNpcLocation()),
      barley(InitialNpcLocation()),
      may(InitialNpcLocation()),
      saibara(InitialNpcLocation()),
      gray(InitialNpcLocation()),
      duke(InitialNpcLocation()),
      manna(InitialNpcLocation()),
      basil(InitialNpcLocation()),
      anna(InitialNpcLocation()),
      mary(InitialNpcLocation()),
      thomas(InitialNpcLocation()),
      harris(InitialNpcLocation()),
      ellen(InitialNpcLocation()),
      stu(InitialNpcLocation()),
      jeff(InitialNpcLocation()),
      sasha(InitialNpcLocation()),
      karen(InitialNpcLocation()),
      doctor(InitialNpcLocation()),
      elli(InitialNpcLocation()),
      carter(InitialNpcLocation()),
      cliff(InitialNpcLocation()),
      doug(InitialNpcLocation()),
      ann(InitialNpcLocation()),
      kai(InitialNpcLocation()),
      gotz(InitialNpcLocation()),
      zack(InitialNpcLocation()),
      won(InitialNpcLocation()),
      gourmet(InitialNpcLocation()),
      harvest_goddess(InitialNpcLocation()),
      kappa(InitialNpcLocation()),
      van(InitialNpcLocation()),
      lou(InitialNpcLocation()),
      staid(InitialNpcLocation()),
      nappy(InitialNpcLocation()),
      bold(InitialNpcLocation()),
      chef(InitialNpcLocation()),
      aqua(InitialNpcLocation()),
      hoggy(InitialNpcLocation()),
      timid(InitialNpcLocation())
{
    days_since_pregnancy_event = 0;
    npc_roster_tail_byte = 0;
    // The remaining state bits, child walking bit and object padding are not cleared.
}

#if defined(REGION_JP)

char const * NpcCollection::GetCharacterName(u32 character_id) const
{
    bool valid = character_id <= 0x2A;
    if (!valid)
        return gText_CharacterName_Empty;
    switch (character_id) {
    case ENTITY_CHILD:
        return child.GetName();
    case 0:
    default:
        return gCharacterNameEntries[character_id].text;
    }
}

#elif defined(REGION_US)

char const * NpcCollection::GetCharacterName(u32 character_id) const
{
    bool valid = character_id <= 0x2A;
    if (!valid)
        return gText_CharacterName_Empty;
    switch (character_id) {
    case ENTITY_CHILD:
        return child.GetName();
    case 0:
    default:
        return gCharacterNameEntries[character_id].text;
    }
}

#endif

GameDate NpcCollection::GetCharacterBirthday(u32 character_id,
    GameDate const & player_birthday) const
{
    bool valid = character_id <= ENTITY_TIMID;
    if (!valid) {
        GameDate date;
        SetBirthdayDate(date, SEASON_SPRING, DAY_16 - 1);
        return date;
    }
    switch (character_id) {
    case ENTITY_RICK:
    case ENTITY_GRAY:
    case ENTITY_DOCTOR:
    case ENTITY_CLIFF:
    case ENTITY_KAI:
    case ENTITY_WON:
    case ENTITY_GOURMET:
    case ENTITY_KAPPA: {
        CharacterNameEntry const & entry = gCharacterNameEntries[character_id];
        GameDate birthday;
        SetBirthdayDate(birthday, entry.birthday_code.fields.season, entry.birthday_code.fields.day - 1);
        if (player_birthday.GetSeason() == birthday.GetSeason()
            && player_birthday.GetDay() + 1 == birthday.GetDay() + 1)
            birthday = BirthdayDateFromDisplayedDay(entry.alternate_birthday_code.fields.season, entry.alternate_birthday_code.fields.day);
        return birthday;
    }
    case ENTITY_CHILD:
        return child.GetBirthday();
    case 0:
    default: {
        CharacterNameEntry const & entry = gCharacterNameEntries[character_id];
        return BirthdayDateFromDisplayedDay(entry.birthday_code.fields.season, entry.birthday_code.fields.day);
    }
    }
}

Npc const * NpcCollection::GetNpc(u32 character_id) const
{
    switch (character_id) {
    default: return nullptr;
    case ENTITY_CHILD: return GetChild();
    case ENTITY_LILLIA: return &lillia;
    case ENTITY_RICK: return &rick;
    case ENTITY_POPURI: return &popuri;
    case ENTITY_BARLEY: return &barley;
    case ENTITY_MAY: return &may;
    case ENTITY_SAIBARA: return &saibara;
    case ENTITY_GRAY: return &gray;
    case ENTITY_DUKE: return &duke;
    case ENTITY_MANNA: return &manna;
    case ENTITY_BASIL: return &basil;
    case ENTITY_ANNA: return &anna;
    case ENTITY_MARY: return &mary;
    case ENTITY_THOMAS: return &thomas;
    case ENTITY_HARRIS: return &harris;
    case ENTITY_ELLEN: return &ellen;
    case ENTITY_STU: return &stu;
    case ENTITY_JEFF: return &jeff;
    case ENTITY_SASHA: return &sasha;
    case ENTITY_KAREN: return &karen;
    case ENTITY_DOCTOR: return &doctor;
    case ENTITY_ELLI: return &elli;
    case ENTITY_CARTER: return &carter;
    case ENTITY_CLIFF: return &cliff;
    case ENTITY_DOUG: return &doug;
    case ENTITY_ANN: return &ann;
    case ENTITY_KAI: return &kai;
    case ENTITY_GOTZ: return &gotz;
    case ENTITY_ZACK: return &zack;
    case ENTITY_WON: return &won;
    case ENTITY_GOURMET: return &gourmet;
    case ENTITY_HARVEST_GODDESS: return &harvest_goddess;
    case ENTITY_KAPPA: return &kappa;
    case ENTITY_VAN: return &van;
    case ENTITY_LOU_OR_RUBY: return &lou;
    case ENTITY_STAID: return &staid;
    case ENTITY_NAPPY: return &nappy;
    case ENTITY_BOLD: return &bold;
    case ENTITY_CHEF: return &chef;
    case ENTITY_AQUA: return &aqua;
    case ENTITY_HOGGY: return &hoggy;
    case ENTITY_TIMID: return &timid;
    }
}

MarriageCandidate const * NpcCollection::GetMarriageCandidate(u32 character_id) const
{
    switch (character_id) {
    default: return nullptr;
    case ENTITY_RICK: return &rick;
    case ENTITY_GRAY: return &gray;
    case ENTITY_DOCTOR: return &doctor;
    case ENTITY_CLIFF: return &cliff;
    case ENTITY_KAI: return &kai;
    case ENTITY_WON: return &won;
    case ENTITY_GOURMET: return &gourmet;
    case ENTITY_KAPPA: return &kappa;
    }
}

HarvestSprite const * NpcCollection::GetHarvestSpriteByCharacterId(u32 character_id) const
{
    switch (character_id) {
    default: return nullptr;
    case ENTITY_STAID: return &staid;
    case ENTITY_NAPPY: return &nappy;
    case ENTITY_BOLD: return &bold;
    case ENTITY_CHEF: return &chef;
    case ENTITY_AQUA: return &aqua;
    case ENTITY_HOGGY: return &hoggy;
    case ENTITY_TIMID: return &timid;
    }
}

HarvestSprite const * NpcCollection::GetHarvestSpriteByIndex(u32 index) const
{
    switch (index) {
    default: return nullptr;
    case HARVEST_SPRITE_STAID: return &staid;
    case HARVEST_SPRITE_NAPPY: return &nappy;
    case HARVEST_SPRITE_BOLD: return &bold;
    case HARVEST_SPRITE_CHEF: return &chef;
    case HARVEST_SPRITE_AQUA: return &aqua;
    case HARVEST_SPRITE_HOGGY: return &hoggy;
    case HARVEST_SPRITE_TIMID: return &timid;
    }
}

Child const * NpcCollection::GetChild() const
{
    return has_child ? &child : nullptr;
}

u32 NpcCollection::GetZackEmptyShippingBinAdviceCycle() const
{
    return zack_empty_shipping_bin_advice_cycle;
}

void NpcCollection::SetZackEmptyShippingBinAdviceCycle(u32 value)
{
    zack_empty_shipping_bin_advice_cycle = value;
}

ActorLocation NpcCollection::GetNpcLocation(u32 character_id) const
{
    Npc const * npc = GetNpc(character_id);

    if (npc != nullptr)
        return npc->GetLocation();

    return ActorLocation(Location(MAP_FARM, 0, 0), 0);
}

u32 NpcCollection::GetPartnerCharacterId() const
{
    if (rick.GetPlayerEventCount() > PLAYER_ROMANCE_YELLOW_HEART) return ENTITY_RICK;
    if (gray.GetPlayerEventCount() > PLAYER_ROMANCE_YELLOW_HEART) return ENTITY_GRAY;
    if (doctor.GetPlayerEventCount() > PLAYER_ROMANCE_YELLOW_HEART) return ENTITY_DOCTOR;
    if (cliff.GetPlayerEventCount() > PLAYER_ROMANCE_YELLOW_HEART) return ENTITY_CLIFF;
    if (kai.GetPlayerEventCount() > PLAYER_ROMANCE_YELLOW_HEART) return ENTITY_KAI;
    if (won.GetPlayerEventCount() > PLAYER_ROMANCE_YELLOW_HEART) return ENTITY_WON;
    if (gourmet.GetPlayerEventCount() > PLAYER_ROMANCE_YELLOW_HEART) return ENTITY_GOURMET;
    if (kappa.GetPlayerEventCount() > PLAYER_ROMANCE_YELLOW_HEART) return ENTITY_KAPPA;
    return 0;
}

u32 NpcCollection::GetSpouseCharacterId() const
{
    if (rick.GetPlayerEventCount() > PLAYER_ROMANCE_PROPOSAL) return ENTITY_RICK;
    if (gray.GetPlayerEventCount() > PLAYER_ROMANCE_PROPOSAL) return ENTITY_GRAY;
    if (doctor.GetPlayerEventCount() > PLAYER_ROMANCE_PROPOSAL) return ENTITY_DOCTOR;
    if (cliff.GetPlayerEventCount() > PLAYER_ROMANCE_PROPOSAL) return ENTITY_CLIFF;
    if (kai.GetPlayerEventCount() > PLAYER_ROMANCE_PROPOSAL) return ENTITY_KAI;
    if (won.GetPlayerEventCount() > PLAYER_ROMANCE_PROPOSAL) return ENTITY_WON;
    if (gourmet.GetPlayerEventCount() > PLAYER_ROMANCE_PROPOSAL) return ENTITY_GOURMET;
    if (kappa.GetPlayerEventCount() > PLAYER_ROMANCE_PROPOSAL) return ENTITY_KAPPA;
    return 0;
}

bool NpcCollection::IsMarried() const
{
    return GetSpouseCharacterId() != 0;
}

bool NpcCollection::HasRequiredVillagerFriendship() const
{
    bool result = true;

    for (u32 id = ENTITY_LILLIA; id <= ENTITY_TIMID; id++)
    {
        switch (id)
        {
        case ENTITY_CLIFF:
        case ENTITY_KAI:
        case ENTITY_GOURMET:
        case ENTITY_KAPPA:
        case ENTITY_CHILD:
            break;
        default:
            Npc const * npc = GetNpc(id);

            if (npc != nullptr && npc->GetFriendship() < 250)
                result = false;
            break;
        }
    }

    return result;
}

u32 NpcCollection::GetChurchVisitCount() const
{
    return church_visit_count;
}

u32 NpcCollection::GetBeachCafeOrders() const
{
    return beach_cafe_orders;
}

u32 NpcCollection::GetBlacksmithPurchases() const
{
    return blacksmith_purchases;
}

ActorLocation const * NpcCollection::GetSouthTownChickenLocation(u32 slot) const
{
    switch (slot) {
    case SOUTH_TOWN_ANIMAL_SLOT_1:
    default: return &locations.south_town_chicken_1;
    case SOUTH_TOWN_ANIMAL_SLOT_2: return &locations.south_town_chicken_2;
    case SOUTH_TOWN_ANIMAL_SLOT_3: return &locations.south_town_chicken_3;
    }
}

ActorLocation const * NpcCollection::GetSouthTownCowLocation(u32 slot) const
{
    switch (slot) {
    case SOUTH_TOWN_ANIMAL_SLOT_1:
    default: return &locations.south_town_cow_1;
    case SOUTH_TOWN_ANIMAL_SLOT_2: return &locations.south_town_cow_2;
    case SOUTH_TOWN_ANIMAL_SLOT_3: return &locations.south_town_cow_3;
    }
}

ActorLocation const * NpcCollection::GetHannahLocation() const
{
    return &locations.hannah;
}

ActorLocation const * NpcCollection::GetInnSecondFloorNpcLocation() const
{
    return &locations.inn_second_floor;
}

void NpcCollection::CreateChild(GameDate const & date)
{
    if (!has_child) {
        has_child = true;
        child = Child(date, ActorLocation(Location(MAP_FARMHOUSE, 100, 100), FACING_DOWN));
    }
}

Npc * NpcCollection::GetNpc(u32 character_id)
{
    switch (character_id) {
    default: return nullptr;
    case ENTITY_CHILD: return GetChild();
    case ENTITY_LILLIA: return &lillia;
    case ENTITY_RICK: return &rick;
    case ENTITY_POPURI: return &popuri;
    case ENTITY_BARLEY: return &barley;
    case ENTITY_MAY: return &may;
    case ENTITY_SAIBARA: return &saibara;
    case ENTITY_GRAY: return &gray;
    case ENTITY_DUKE: return &duke;
    case ENTITY_MANNA: return &manna;
    case ENTITY_BASIL: return &basil;
    case ENTITY_ANNA: return &anna;
    case ENTITY_MARY: return &mary;
    case ENTITY_THOMAS: return &thomas;
    case ENTITY_HARRIS: return &harris;
    case ENTITY_ELLEN: return &ellen;
    case ENTITY_STU: return &stu;
    case ENTITY_JEFF: return &jeff;
    case ENTITY_SASHA: return &sasha;
    case ENTITY_KAREN: return &karen;
    case ENTITY_DOCTOR: return &doctor;
    case ENTITY_ELLI: return &elli;
    case ENTITY_CARTER: return &carter;
    case ENTITY_CLIFF: return &cliff;
    case ENTITY_DOUG: return &doug;
    case ENTITY_ANN: return &ann;
    case ENTITY_KAI: return &kai;
    case ENTITY_GOTZ: return &gotz;
    case ENTITY_ZACK: return &zack;
    case ENTITY_WON: return &won;
    case ENTITY_GOURMET: return &gourmet;
    case ENTITY_HARVEST_GODDESS: return &harvest_goddess;
    case ENTITY_KAPPA: return &kappa;
    case ENTITY_VAN: return &van;
    case ENTITY_LOU_OR_RUBY: return &lou;
    case ENTITY_STAID: return &staid;
    case ENTITY_NAPPY: return &nappy;
    case ENTITY_BOLD: return &bold;
    case ENTITY_CHEF: return &chef;
    case ENTITY_AQUA: return &aqua;
    case ENTITY_HOGGY: return &hoggy;
    case ENTITY_TIMID: return &timid;
    }
}

MarriageCandidate * NpcCollection::GetMarriageCandidate(u32 character_id)
{
    switch (character_id) {
    default: return nullptr;
    case ENTITY_RICK: return &rick;
    case ENTITY_GRAY: return &gray;
    case ENTITY_DOCTOR: return &doctor;
    case ENTITY_CLIFF: return &cliff;
    case ENTITY_KAI: return &kai;
    case ENTITY_WON: return &won;
    case ENTITY_GOURMET: return &gourmet;
    case ENTITY_KAPPA: return &kappa;
    }
}

HarvestSprite * NpcCollection::GetHarvestSpriteByCharacterId(u32 character_id)
{
    switch (character_id) {
    default: return nullptr;
    case ENTITY_STAID: return &staid;
    case ENTITY_NAPPY: return &nappy;
    case ENTITY_BOLD: return &bold;
    case ENTITY_CHEF: return &chef;
    case ENTITY_AQUA: return &aqua;
    case ENTITY_HOGGY: return &hoggy;
    case ENTITY_TIMID: return &timid;
    }
}

HarvestSprite * NpcCollection::GetHarvestSpriteByIndex(u32 index)
{
    switch (index) {
    default: return nullptr;
    case HARVEST_SPRITE_STAID: return &staid;
    case HARVEST_SPRITE_NAPPY: return &nappy;
    case HARVEST_SPRITE_BOLD: return &bold;
    case HARVEST_SPRITE_CHEF: return &chef;
    case HARVEST_SPRITE_AQUA: return &aqua;
    case HARVEST_SPRITE_HOGGY: return &hoggy;
    case HARVEST_SPRITE_TIMID: return &timid;
    }
}

Child * NpcCollection::GetChild()
{
    return has_child ? &child : nullptr;
}

void NpcCollection::RecordChurchVisit()
{
    if (!church_visited_today) {
        church_visit_count = std::min(church_visit_count + 1, 50u);
        church_visited_today = true;
    }
}

void NpcCollection::AddBeachCafeOrders(u32 count)
{
    beach_cafe_orders = std::min(beach_cafe_orders + count, 25u);
}

void NpcCollection::AddBlacksmithPurchases(u32 count)
{
    blacksmith_purchases = std::min(blacksmith_purchases + count, 55u);
}

ActorLocation * NpcCollection::GetSouthTownChickenLocation(u32 slot)
{
    switch (slot) {
    case SOUTH_TOWN_ANIMAL_SLOT_1:
    default: return &locations.south_town_chicken_1;
    case SOUTH_TOWN_ANIMAL_SLOT_2: return &locations.south_town_chicken_2;
    case SOUTH_TOWN_ANIMAL_SLOT_3: return &locations.south_town_chicken_3;
    }
}

ActorLocation * NpcCollection::GetSouthTownCowLocation(u32 slot)
{
    switch (slot) {
    case SOUTH_TOWN_ANIMAL_SLOT_1:
    default: return &locations.south_town_cow_1;
    case SOUTH_TOWN_ANIMAL_SLOT_2: return &locations.south_town_cow_2;
    case SOUTH_TOWN_ANIMAL_SLOT_3: return &locations.south_town_cow_3;
    }
}

ActorLocation * NpcCollection::GetHannahLocation()
{
    return &locations.hannah;
}

ActorLocation * NpcCollection::GetInnSecondFloorNpcLocation()
{
    return &locations.inn_second_floor;
}

static inline void ResetHarvestSpriteForDay(HarvestSprite & sprite, u32 slot)
{
    sprite.DayUpdate();
    ActorLocation location;
    InitializeHarvestSpriteHutLocation(&location, slot);
    sprite.SetLocation(location);
    // Preserve the native zero-initialized opaque argument to the state setter.
    u32 hut_state_data = 0;
    sprite.SetAtHutState(&hut_state_data);
}

void NpcCollection::DayUpdate(GameStateClock const & clock, GameEventState const & events,
    Farmer const & farmer, Farm const & farm)
{
    church_visited_today = false;
    u32 spouse = GetSpouseCharacterId();
    bool married = spouse != 0;
    lillia.DayUpdate(rand() % 100);
    rick.DayUpdate(married, rand() % 100);
    if (kai.GetRivalEventCount() <= RIVAL_ROMANCE_EVENT_4 || clock.calendar.date.season == SEASON_SUMMER)
        popuri.DayUpdate(rand() % 100);
    barley.DayUpdate(rand() % 100);
    may.DayUpdate(rand() % 100);
    saibara.DayUpdate();
    gray.DayUpdate(married, rand() % 100);
    duke.DayUpdate(rand() % 100);
    manna.DayUpdate(rand() % 100);
    basil.DayUpdate(rand() % 100);
    anna.DayUpdate(rand() % 100);
    mary.DayUpdate(rand() % 100);
    thomas.DayUpdate(rand() % 100);
    harris.DayUpdate(rand() % 100);
    ellen.DayUpdate(rand() % 100);
    stu.DayUpdate(rand() % 100);
    jeff.DayUpdate(rand() % 100);
    sasha.DayUpdate(rand() % 100);
    karen.DayUpdate(rand() % 100);
    doctor.DayUpdate(married, rand() % 100);
    elli.DayUpdate(rand() % 100);
    carter.DayUpdate(rand() % 100);
    cliff.DayUpdate(married, rand() % 100);
    doug.DayUpdate(rand() % 100);
    ann.DayUpdate(rand() % 100);
    if (spouse != ENTITY_KAI) {
        if (clock.calendar.date.season == SEASON_SUMMER) {
            // Preserve the original second addition when Kai's friendship increases.
            u32 old_friendship = kai.GetFriendship();
            kai.DayUpdate(married, rand() % 100);
            if (kai.GetFriendship() > old_friendship)
                kai.AddFriendship(kai.GetFriendship() - old_friendship);
        }
    } else {
        kai.DayUpdate(married, rand() % 100);
    }
    gotz.DayUpdate();
    zack.DayUpdate(rand() % 100);
    won.DayUpdate(married, rand() % 100);
    gourmet.DayUpdate(married, rand() % 100);
    harvest_goddess.DayUpdate(rand() % 100);
    kappa.DayUpdate(married, rand() % 100);
    if (events.van_introduction_event_state == 2)
        van.Npc::DayUpdate(rand() % 100);
    if (events.lou_or_ruby_introduction_event_state == 2)
        lou.DayUpdate(rand() % 100);
    if (has_child)
        child.DayUpdate();

    ResetHarvestSpriteForDay(staid, HARVEST_SPRITE_STAID);
    ClearHarvestSpriteWorkTarget(work_targets.values, HARVEST_SPRITE_STAID);
    ResetHarvestSpriteForDay(nappy, HARVEST_SPRITE_NAPPY);
    ClearHarvestSpriteWorkTarget(work_targets.values, HARVEST_SPRITE_NAPPY);
    ResetHarvestSpriteForDay(bold, HARVEST_SPRITE_BOLD);
    ClearHarvestSpriteWorkTarget(work_targets.values, HARVEST_SPRITE_BOLD);
    ResetHarvestSpriteForDay(chef, HARVEST_SPRITE_CHEF);
    ClearHarvestSpriteWorkTarget(work_targets.values, HARVEST_SPRITE_CHEF);
    ResetHarvestSpriteForDay(aqua, HARVEST_SPRITE_AQUA);
    ClearHarvestSpriteWorkTarget(work_targets.values, HARVEST_SPRITE_AQUA);
    ResetHarvestSpriteForDay(hoggy, HARVEST_SPRITE_HOGGY);
    ClearHarvestSpriteWorkTarget(work_targets.values, HARVEST_SPRITE_HOGGY);
    ResetHarvestSpriteForDay(timid, HARVEST_SPRITE_TIMID);
    ClearHarvestSpriteWorkTarget(work_targets.values, HARVEST_SPRITE_TIMID);

    if (events.kai_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
        || events.cliff_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
        || events.doctor_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
        || events.rick_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
        || events.gray_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
        || events.kappa_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
        || events.won_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
        || events.gourmet_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED) {
        // The native check is equality, not a clamp for larger saved values.
        if (days_since_pregnancy_event != PREGNANCY_DAYS_CHILDBIRTH_EVENT_START)
            ++days_since_pregnancy_event;
    }

    if (rick.GetLoveBonusStage() < LOVE_BONUS_STAGE_COUNT && (!married || spouse == ENTITY_RICK)) {
        if (farm.coop.CountChickens() == Coop::MAX_CAPACITY) {
            u32 affection = 0;
            for (u32 slot = 0; slot < Coop::MAX_CAPACITY; ++slot) {
                Chicken const * chicken = farm.coop.GetChicken(slot);
                if (chicken != nullptr)
                    affection += chicken->GetAffection();
            }
            affection /= Coop::MAX_CAPACITY;
            while (rick.GetLoveBonusStage() < LOVE_BONUS_STAGE_COUNT
                && affection >= gLoveBonusThresholdsAverageChickenAffection[rick.GetLoveBonusStage()]) {
                rick.AddLove(LOVE_BONUS_PER_STAGE);
                rick.AdvanceLoveBonusStage();
            }
        }
    }
    if (cliff.GetLoveBonusStage() < LOVE_BONUS_STAGE_COUNT && (!married || spouse == ENTITY_CLIFF)) {
        u32 value = church_visit_count;
        while (cliff.GetLoveBonusStage() < LOVE_BONUS_STAGE_COUNT
            && value >= gLoveBonusThresholdsChurchVisits[cliff.GetLoveBonusStage()]) {
            cliff.AddLove(LOVE_BONUS_PER_STAGE);
            cliff.AdvanceLoveBonusStage();
        }
    }
    if (kai.GetLoveBonusStage() < LOVE_BONUS_STAGE_COUNT && (!married || spouse == ENTITY_KAI)) {
        u32 value = beach_cafe_orders;
        while (kai.GetLoveBonusStage() < LOVE_BONUS_STAGE_COUNT
            && value >= gLoveBonusThresholdsBeachCafeOrders[kai.GetLoveBonusStage()]) {
            kai.AddLove(LOVE_BONUS_PER_STAGE);
            kai.AdvanceLoveBonusStage();
        }
    }
    if (doctor.GetLoveBonusStage() < LOVE_BONUS_STAGE_COUNT && (!married || spouse == ENTITY_DOCTOR)) {
        u32 value = GetFarmerConsecutiveZeroFatigueDays(farmer);
        while (doctor.GetLoveBonusStage() < LOVE_BONUS_STAGE_COUNT
            && value >= gLoveBonusThresholdsConsecutiveZeroFatigueDays[doctor.GetLoveBonusStage()]) {
            doctor.AddLove(LOVE_BONUS_PER_STAGE);
            doctor.AdvanceLoveBonusStage();
        }
    }
    if (gray.GetLoveBonusStage() < LOVE_BONUS_STAGE_COUNT && (!married || spouse == ENTITY_GRAY)) {
        u32 value = blacksmith_purchases;
        while (gray.GetLoveBonusStage() < LOVE_BONUS_STAGE_COUNT
            && value >= gLoveBonusThresholdsBlacksmithPurchases[gray.GetLoveBonusStage()]) {
            gray.AddLove(LOVE_BONUS_PER_STAGE);
            gray.AdvanceLoveBonusStage();
        }
    }

    if (average_friendship_bonus_stage < LOVE_BONUS_STAGE_COUNT) {
        u32 friendship = 0;
        u32 count = 0;
        for (u32 id = 0; id <= ENTITY_TIMID; ++id) {
            Npc * npc = GetNpc(id);
            if (npc != nullptr) {
                friendship += npc->GetFriendship();
                ++count;
            }
        }
        u32 average = friendship / count;
        while (average_friendship_bonus_stage < LOVE_BONUS_STAGE_COUNT
            && average >= gLoveBonusThresholdsAverageFriendship[average_friendship_bonus_stage]) {
            if (!married || spouse == ENTITY_RICK) rick.AddLove(LOVE_BONUS_PER_STAGE);
            if (!married || spouse == ENTITY_CLIFF) cliff.AddLove(LOVE_BONUS_PER_STAGE);
            if (!married || spouse == ENTITY_DOCTOR) doctor.AddLove(LOVE_BONUS_PER_STAGE);
            if (!married || spouse == ENTITY_KAI) kai.AddLove(LOVE_BONUS_PER_STAGE);
            if (!married || spouse == ENTITY_GRAY) gray.AddLove(LOVE_BONUS_PER_STAGE);
            if (!married || spouse == ENTITY_KAPPA) kappa.AddLove(LOVE_BONUS_PER_STAGE);
            if (!married || spouse == ENTITY_GOURMET) gourmet.AddLove(LOVE_BONUS_PER_STAGE);
            if (!married || spouse == ENTITY_WON) won.AddLove(LOVE_BONUS_PER_STAGE);
            ++average_friendship_bonus_stage;
        }
    }
    ActorLocation location;
    InitializeSouthTownChickenLocation(&location, SOUTH_TOWN_ANIMAL_SLOT_1);
    locations.south_town_chicken_1 = location;
    InitializeSouthTownChickenLocation(&location, SOUTH_TOWN_ANIMAL_SLOT_2);
    locations.south_town_chicken_2 = location;
    InitializeSouthTownChickenLocation(&location, SOUTH_TOWN_ANIMAL_SLOT_3);
    locations.south_town_chicken_3 = location;
    InitializeSouthTownCowLocation(&location, SOUTH_TOWN_ANIMAL_SLOT_1);
    locations.south_town_cow_1 = location;
    InitializeSouthTownCowLocation(&location, SOUTH_TOWN_ANIMAL_SLOT_2);
    locations.south_town_cow_2 = location;
    InitializeSouthTownCowLocation(&location, SOUTH_TOWN_ANIMAL_SLOT_3);
    locations.south_town_cow_3 = location;
    InitializeHannahLocation(&location);
    locations.hannah = location;
    InitializeInnSecondFloorNpcLocation(&location);
    locations.inn_second_floor = location;
}

void NpcCollection::SetWeddingDate(WeddingDate const & date)
{
    wedding_date = date;
}

WeddingDate const & NpcCollection::GetWeddingDate() const
{
    return wedding_date;
}

void NpcCollection::ApplyDroppedItemFriendshipPenalty(Location const & location, GameEventState const & events)
{
    switch (location.GetMap()) {
    case MAP_MOTHERS_HILL_MIDDLE:
    case MAP_MINERAL_BEACH:
    case MAP_FOREST:
    case MAP_BEHIND_CHURCH:
    case MAP_NORTH_SIDE_TOWN:
    case MAP_ROSE_SQUARE:
    case MAP_SOUTH_SIDE_TOWN:
    case MAP_MOTHERS_HILL_SUMMIT:
        for (u32 id = ENTITY_LILLIA; id <= ENTITY_TIMID; ++id) {
            bool present = true;
            switch (id) {
            case ENTITY_LOU_OR_RUBY:
                if (events.lou_or_ruby_introduction_event_state != 2)
                    present = false;
                break;
            case ENTITY_VAN:
                if (events.van_introduction_event_state != 2)
                    present = false;
                break;
            case ENTITY_KAPPA:
                present = false;
                break;
            }
            if (present) {
                Npc * npc = GetNpc(id);
                if (npc != nullptr)
                    npc->SubtractFriendship(1);
            }
            switch (id) {
            case ENTITY_RICK:
            case ENTITY_GRAY:
            case ENTITY_DOCTOR:
            case ENTITY_CLIFF:
            case ENTITY_KAI:
            case ENTITY_WON:
            case ENTITY_GOURMET:
            case ENTITY_KAPPA:
                GetMarriageCandidate(id)->SubtractLove(200);
                break;
            }
        }
        break;
    case MAP_POULTRY_FARM_HOUSE_1F:
    case MAP_POULTRY_FARM_HOUSE_2F:
        lillia.SubtractFriendship(5);
        rick.SubtractFriendship(5);
        rick.SubtractLove(500);
        popuri.SubtractFriendship(5);
        break;
    case MAP_CHURCH:
        carter.SubtractFriendship(5);
        break;
    case MAP_ZACK_HOUSE:
        zack.SubtractFriendship(5);
        break;
    case MAP_ELLEN_HOUSE:
        ellen.SubtractFriendship(5);
        stu.SubtractFriendship(5);
        elli.SubtractFriendship(5);
        break;
    case MAP_SUPERMARKET:
    case MAP_SUPERMARKET_BACK_ROOM:
        jeff.SubtractFriendship(5);
        sasha.SubtractFriendship(5);
        karen.SubtractFriendship(5);
        break;
    case MAP_MINERAL_CLINIC_1F:
    case MAP_MINERAL_CLINIC_2F:
        doctor.SubtractFriendship(5);
        doctor.SubtractLove(500);
        elli.SubtractFriendship(5);
        break;
    case MAP_INN_1F:
    case MAP_INN_BACK_ROOM:
    case MAP_INN_2F:
        doug.SubtractFriendship(5);
        ann.SubtractFriendship(5);
        break;
    case MAP_LIBRARY_1F:
    case MAP_LIBRARY_2F:
    case MAP_BASIL_HOUSE_1F:
    case MAP_BASIL_HOUSE_2F:
        basil.SubtractFriendship(5);
        anna.SubtractFriendship(5);
        mary.SubtractFriendship(5);
        break;
    case MAP_HARVEST_SPRITES_HUT:
        staid.SubtractFriendship(5);
        nappy.SubtractFriendship(5);
        bold.SubtractFriendship(5);
        chef.SubtractFriendship(5);
        aqua.SubtractFriendship(5);
        hoggy.SubtractFriendship(5);
        timid.SubtractFriendship(5);
        break;
    case MAP_MAYOR_HOUSE:
        thomas.SubtractFriendship(5);
        harris.SubtractFriendship(5);
        break;
    case MAP_AJA_WINERY_1F:
    case MAP_AJA_WINERY_2F:
    case MAP_AJA_WINERY_STORAGE_1F:
    case MAP_AJA_WINERY_STORAGE_B1F:
        duke.SubtractFriendship(5);
        manna.SubtractFriendship(5);
        break;
    case MAP_KAI_RESTAURANT:
        kai.SubtractFriendship(5);
        kai.SubtractLove(500);
        break;
    case MAP_BLACKSMITH:
        saibara.SubtractFriendship(5);
        gray.SubtractFriendship(5);
        gray.SubtractLove(500);
        break;
    case MAP_GOTZ_HOUSE:
        gotz.SubtractFriendship(5);
        break;
    case MAP_YODEL_RANCH_HOUSE_1F:
    case MAP_YODEL_RANCH_HOUSE_2F:
        barley.SubtractFriendship(5);
        may.SubtractFriendship(5);
        break;
    }
}
