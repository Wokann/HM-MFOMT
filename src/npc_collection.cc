#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_collection.hh"
#include "birthday_date.hh"
#include "character_names_empty.hh"

// Names and birthday records precede the implementation dependencies in ROM.
#include FOMT_TEXT_INCLUDE(npc_collection.cc)

CharacterNameEntry const gCharacterNameEntries[] = {
    { gText_CharacterName_Empty         ,  { 0                         }, { 0                                  } }, // ID 0
    { gText_CharacterName_Lillia        ,  { BIRTHDAY_LILLIA           }, { 0                                  } }, // ENTITY_LILLIA
#if defined(REGION_JP)
    { gText_CharacterName_Rick          ,  { BIRTHDAY_RICK             }, { BIRTHDAY_RICK_ALTERNATE            } }, // ENTITY_RICK
    { gText_CharacterName_Popuri        ,  { BIRTHDAY_POPURI           }, { 0                                  } }, // ENTITY_POPURI
#elif defined(REGION_US)
    { gText_CharacterName_Rick          ,  { BIRTHDAY_RICK             }, { 0                                  } }, // ENTITY_RICK
    { gText_CharacterName_Popuri        ,  { BIRTHDAY_POPURI           }, { BIRTHDAY_POPURI_ALTERNATE          } }, // ENTITY_POPURI
#endif
    { gText_CharacterName_Barley        ,  { BIRTHDAY_BARLEY           }, { 0                                  } }, // ENTITY_BARLEY
    { gText_CharacterName_May           ,  { BIRTHDAY_MAY              }, { 0                                  } }, // ENTITY_MAY
    { gText_CharacterName_Saibara       ,  { BIRTHDAY_SAIBARA          }, { 0                                  } }, // ENTITY_SAIBARA
#if defined(REGION_JP)
    { gText_CharacterName_Gray          ,  { BIRTHDAY_GRAY             }, { BIRTHDAY_GRAY_ALTERNATE            } }, // ENTITY_GRAY
#elif defined(REGION_US)
    { gText_CharacterName_Gray          ,  { BIRTHDAY_GRAY             }, { 0                                  } }, // ENTITY_GRAY
#endif
    { gText_CharacterName_Duke          ,  { BIRTHDAY_DUKE             }, { 0                                  } }, // ENTITY_DUKE
    { gText_CharacterName_Manna         ,  { BIRTHDAY_MANNA            }, { 0                                  } }, // ENTITY_MANNA
    { gText_CharacterName_Basil         ,  { BIRTHDAY_BASIL            }, { 0                                  } }, // ENTITY_BASIL
    { gText_CharacterName_Anna          ,  { BIRTHDAY_ANNA             }, { 0                                  } }, // ENTITY_ANNA
#if defined(REGION_JP)
    { gText_CharacterName_Mary          ,  { BIRTHDAY_MARY             }, { 0                                  } }, // ENTITY_MARY
#elif defined(REGION_US)
    { gText_CharacterName_Mary          ,  { BIRTHDAY_MARY             }, { BIRTHDAY_MARY_ALTERNATE            } }, // ENTITY_MARY
#endif
    { gText_CharacterName_Thomas        ,  { BIRTHDAY_THOMAS           }, { 0                                  } }, // ENTITY_THOMAS
    { gText_CharacterName_Harris        ,  { BIRTHDAY_HARRIS           }, { 0                                  } }, // ENTITY_HARRIS
    { gText_CharacterName_Ellen         ,  { BIRTHDAY_ELLEN            }, { 0                                  } }, // ENTITY_ELLEN
    { gText_CharacterName_Stu           ,  { BIRTHDAY_STU              }, { 0                                  } }, // ENTITY_STU
    { gText_CharacterName_Jeff          ,  { BIRTHDAY_JEFF             }, { 0                                  } }, // ENTITY_JEFF
    { gText_CharacterName_Sasha         ,  { BIRTHDAY_SASHA            }, { 0                                  } }, // ENTITY_SASHA
#if defined(REGION_JP)
    { gText_CharacterName_Karen         ,  { BIRTHDAY_KAREN            }, { 0                                  } }, // ENTITY_KAREN
    { gText_CharacterName_Doctor        ,  { BIRTHDAY_DOCTOR           }, { BIRTHDAY_DOCTOR_ALTERNATE          } }, // ENTITY_DOCTOR
    { gText_CharacterName_Elli          ,  { BIRTHDAY_ELLI             }, { 0                                  } }, // ENTITY_ELLI
#elif defined(REGION_US)
    { gText_CharacterName_Karen         ,  { BIRTHDAY_KAREN            }, { BIRTHDAY_KAREN_ALTERNATE           } }, // ENTITY_KAREN
    { gText_CharacterName_Doctor        ,  { BIRTHDAY_DOCTOR           }, { 0                                  } }, // ENTITY_DOCTOR
    { gText_CharacterName_Elli          ,  { BIRTHDAY_ELLI             }, { BIRTHDAY_ELLI_ALTERNATE            } }, // ENTITY_ELLI
#endif
    { gText_CharacterName_Carter        ,  { BIRTHDAY_CARTER           }, { 0                                  } }, // ENTITY_CARTER
#if defined(REGION_JP)
    { gText_CharacterName_Cliff         ,  { BIRTHDAY_CLIFF            }, { BIRTHDAY_CLIFF_ALTERNATE           } }, // ENTITY_CLIFF
#elif defined(REGION_US)
    { gText_CharacterName_Cliff         ,  { BIRTHDAY_CLIFF            }, { 0                                  } }, // ENTITY_CLIFF
#endif
    { gText_CharacterName_Doug          ,  { BIRTHDAY_DOUG             }, { 0                                  } }, // ENTITY_DOUG
#if defined(REGION_JP)
    { gText_CharacterName_Ann           ,  { BIRTHDAY_ANN              }, { 0                                  } }, // ENTITY_ANN
    { gText_CharacterName_Kai           ,  { BIRTHDAY_KAI              }, { BIRTHDAY_KAI_ALTERNATE             } }, // ENTITY_KAI
#elif defined(REGION_US)
    { gText_CharacterName_Ann           ,  { BIRTHDAY_ANN              }, { BIRTHDAY_ANN_ALTERNATE             } }, // ENTITY_ANN
    { gText_CharacterName_Kai           ,  { BIRTHDAY_KAI              }, { 0                                  } }, // ENTITY_KAI
#endif
    { gText_CharacterName_Gotz          ,  { BIRTHDAY_GOTZ             }, { 0                                  } }, // ENTITY_GOTZ
    { gText_CharacterName_Zack          ,  { BIRTHDAY_ZACK             }, { 0                                  } }, // ENTITY_ZACK
#if defined(REGION_JP)
    { gText_CharacterName_Won           ,  { BIRTHDAY_WON              }, { BIRTHDAY_WON_ALTERNATE             } }, // ENTITY_WON
    { gText_CharacterName_Gourmet       ,  { BIRTHDAY_GOURMET          }, { BIRTHDAY_GOURMET_ALTERNATE         } }, // ENTITY_GOURMET
    { gText_CharacterName_HarvestGoddess,  { BIRTHDAY_HARVEST_GODDESS  }, { 0                                  } }, // ENTITY_HARVEST_GODDESS
    { gText_CharacterName_Kappa         ,  { BIRTHDAY_KAPPA            }, { BIRTHDAY_KAPPA_ALTERNATE           } }, // ENTITY_KAPPA
#elif defined(REGION_US)
    { gText_CharacterName_Won           ,  { BIRTHDAY_WON              }, { 0                                  } }, // ENTITY_WON
    { gText_CharacterName_Gourmet       ,  { SPECIALDAY_GOURMET        }, { 0                                  } }, // ENTITY_GOURMET
    { gText_CharacterName_HarvestGoddess,  { BIRTHDAY_HARVEST_GODDESS  }, { BIRTHDAY_HARVEST_GODDESS_ALTERNATE } }, // ENTITY_HARVEST_GODDESS
    { gText_CharacterName_Kappa         ,  { SPECIALDAY_KAPPA          }, { 0                                  } }, // ENTITY_KAPPA
#endif
    { gText_CharacterName_Van           ,  { SPECIALDAY_VAN            }, { 0                                  } }, // ENTITY_VAN
    { gText_CharacterName_LouOrRuby     ,  { SPECIALDAY_LOU_OR_RUBY    }, { 0                                  } }, // ENTITY_LOU_OR_RUBY
    { gText_CharacterName_Empty         ,  { 0                         }, { 0                                  } }, // ENTITY_CHILD
    { gText_CharacterName_Staid         ,  { BIRTHDAY_STAID            }, { 0                                  } }, // ENTITY_STAID
    { gText_CharacterName_Nappy         ,  { BIRTHDAY_NAPPY            }, { 0                                  } }, // ENTITY_NAPPY
    { gText_CharacterName_Bold          ,  { BIRTHDAY_BOLD             }, { 0                                  } }, // ENTITY_BOLD
    { gText_CharacterName_Chef          ,  { BIRTHDAY_CHEF             }, { 0                                  } }, // ENTITY_CHEF
    { gText_CharacterName_Aqua          ,  { BIRTHDAY_AQUA             }, { 0                                  } }, // ENTITY_AQUA
    { gText_CharacterName_Hoggy         ,  { BIRTHDAY_HOGGY            }, { 0                                  } }, // ENTITY_HOGGY
    { gText_CharacterName_Timid         ,  { BIRTHDAY_TIMID            }, { 0                                  } }, // ENTITY_TIMID
};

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
      unk_02_2(0), has_child(false), unk_03_2(0),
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
    spouse_continues_family_work = 0;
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

Bachelor const * NpcCollection::GetBachelor(u32 character_id) const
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
    case 0: return &staid;
    case 1: return &nappy;
    case 2: return &bold;
    case 3: return &chef;
    case 4: return &aqua;
    case 5: return &hoggy;
    case 6: return &timid;
    }
}

Child const * NpcCollection::GetChild() const
{
    return has_child ? &child : nullptr;
}

#if defined(REGION_JP)

u32 NpcCollection::GetUnk03_2() const
{
    return unk_03_2;
}

void NpcCollection::SetUnk03_2(u32 value)
{
    unk_03_2 = value;
}

ActorLocation NpcCollection::GetNpcLocation(u32 character_id) const
{
    Npc const * npc = GetNpc(character_id);

    if (npc != nullptr)
        return npc->GetLocation();

    return ActorLocation(Location(MAP_FARM, 0, 0), 0);
}

#elif defined(REGION_US)

u32 NpcCollection::GetUnk03_2() const
{
    return unk_03_2;
}

void NpcCollection::SetUnk03_2(u32 value)
{
    unk_03_2 = value;
}

ActorLocation NpcCollection::GetNpcLocation(u32 character_id) const
{
    Npc const * npc = GetNpc(character_id);

    if (npc != nullptr)
        return npc->GetLocation();

    return ActorLocation(Location(MAP_FARM, 0, 0), 0);
}

#endif

u32 NpcCollection::GetPartnerCharacterId() const
{
    if (rick.GetPlayerEventCount() > 4) return ENTITY_RICK;
    if (gray.GetPlayerEventCount() > 4) return ENTITY_GRAY;
    if (doctor.GetPlayerEventCount() > 4) return ENTITY_DOCTOR;
    if (cliff.GetPlayerEventCount() > 4) return ENTITY_CLIFF;
    if (kai.GetPlayerEventCount() > 4) return ENTITY_KAI;
    if (won.GetPlayerEventCount() > 4) return ENTITY_WON;
    if (gourmet.GetPlayerEventCount() > 4) return ENTITY_GOURMET;
    if (kappa.GetPlayerEventCount() > 4) return ENTITY_KAPPA;
    return 0;
}

u32 NpcCollection::GetSpouseCharacterId() const
{
    if (rick.GetPlayerEventCount() > 5) return ENTITY_RICK;
    if (gray.GetPlayerEventCount() > 5) return ENTITY_GRAY;
    if (doctor.GetPlayerEventCount() > 5) return ENTITY_DOCTOR;
    if (cliff.GetPlayerEventCount() > 5) return ENTITY_CLIFF;
    if (kai.GetPlayerEventCount() > 5) return ENTITY_KAI;
    if (won.GetPlayerEventCount() > 5) return ENTITY_WON;
    if (gourmet.GetPlayerEventCount() > 5) return ENTITY_GOURMET;
    if (kappa.GetPlayerEventCount() > 5) return ENTITY_KAPPA;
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

ActorLocation const * NpcCollection::GetSouthTownNpcLocation1(u32 slot) const
{
    switch (slot) {
    case 0:
    default: return &locations.south_town_1_0;
    case 1: return &locations.south_town_1_1;
    case 2: return &locations.south_town_1_2;
    }
}

ActorLocation const * NpcCollection::GetSouthTownNpcLocation2(u32 slot) const
{
    switch (slot) {
    case 0:
    default: return &locations.south_town_2_0;
    case 1: return &locations.south_town_2_1;
    case 2: return &locations.south_town_2_2;
    }
}

ActorLocation const * NpcCollection::GetYodelRanchHouseNpcLocation() const
{
    return &locations.yodel_ranch_house;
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

Bachelor * NpcCollection::GetBachelor(u32 character_id)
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
    case 0: return &staid;
    case 1: return &nappy;
    case 2: return &bold;
    case 3: return &chef;
    case 4: return &aqua;
    case 5: return &hoggy;
    case 6: return &timid;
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

ActorLocation * NpcCollection::GetSouthTownNpcLocation1(u32 slot)
{
    switch (slot) {
    case 0:
    default: return &locations.south_town_1_0;
    case 1: return &locations.south_town_1_1;
    case 2: return &locations.south_town_1_2;
    }
}

ActorLocation * NpcCollection::GetSouthTownNpcLocation2(u32 slot)
{
    switch (slot) {
    case 0:
    default: return &locations.south_town_2_0;
    case 1: return &locations.south_town_2_1;
    case 2: return &locations.south_town_2_2;
    }
}

ActorLocation * NpcCollection::GetYodelRanchHouseNpcLocation()
{
    return &locations.yodel_ranch_house;
}

ActorLocation * NpcCollection::GetInnSecondFloorNpcLocation()
{
    return &locations.inn_second_floor;
}

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global DayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm\n"
    "    .type DayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm, %function\n"
    "    .thumb_func\n"
    "DayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x4c\n"
    "    adds r7, r0, #0\n"
    "    adds r6, r1, #0\n"
    "    mov sl, r2\n"
    "    str r3, [sp, #0x24]\n"
    "    ldrb r1, [r7]\n"
    "    movs r0, #0x41\n"
    "    rsbs r0, r0, #0\n"
    "    ands r0, r1\n"
    "    strb r0, [r7]\n"
    "    adds r0, r7, #0\n"
    "    bl GetSpouseCharacterId__C13NpcCollection\n"
    "    mov sb, r0\n"
    "    rsbs r0, r0, #0\n"
    "    mov r1, sb\n"
    "    orrs r0, r1\n"
    "    lsrs r0, r0, #0x1f\n"
    "    mov r8, r0\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x70\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    adds r4, #0x14\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    bl DayUpdate__8BachelorbUi\n"
    "    movs r2, #0x9e\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r7, r2\n"
    "    bl GetRivalEventCount__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bls .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_116\n"
    "    ldrb r0, [r6, #9]\n"
    "    lsls r0, r0, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #1\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_138\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_116:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x9c\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_138:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0xb0\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    adds r4, #0x14\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xd8\n"
    "    bl DayUpdate__7Saibara\n"
    "    adds r5, r7, #0\n"
    "    adds r5, #0xf0\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    bl DayUpdate__8BachelorbUi\n"
    "    movs r3, #0x84\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r7, r3\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r0, #0x8e\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r7, r0\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r1, #0x98\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r7, r1\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r2, #0xa2\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r7, r2\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r3, #0xac\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r7, r3\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r0, #0xb6\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r7, r0\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r1, #0xc0\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r7, r1\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r2, #0xca\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r7, r2\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r3, #0xd4\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r7, r3\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r0, #0xde\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r7, r0\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r1, #0xe8\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r7, r1\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r2, #0xf2\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r7, r2\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r3, #0xfc\n"
    "    lsls r3, r3, #1\n"
    "    adds r4, r7, r3\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    bl DayUpdate__8BachelorbUi\n"
    "    movs r0, #0x84\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r7, r0\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r1, #0x89\n"
    "    lsls r1, r1, #2\n"
    "    adds r4, r7, r1\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r2, #0x8e\n"
    "    lsls r2, r2, #2\n"
    "    adds r4, r7, r2\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    bl DayUpdate__8BachelorbUi\n"
    "    movs r3, #0x94\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r7, r3\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r0, #0x99\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r7, r0\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    str r5, [sp, #0x48]\n"
    "    mov r1, sb\n"
    "    cmp r1, #0x1a\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_728\n"
    "    ldrb r0, [r6, #9]\n"
    "    lsls r0, r0, #0x1e\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #1\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_754\n"
    "    movs r2, #0x9e\n"
    "    lsls r2, r2, #2\n"
    "    adds r4, r7, r2\n"
    "    adds r0, r4, #0\n"
    "    bl GetFriendship__C3Npc\n"
    "    adds r5, r0, #0\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    bl DayUpdate__8BachelorbUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetFriendship__C3Npc\n"
    "    cmp r0, r5\n"
    "    bls .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_754\n"
    "    adds r0, r4, #0\n"
    "    bl GetFriendship__C3Npc\n"
    "    adds r1, r0, #0\n"
    "    subs r1, r1, r5\n"
    "    adds r0, r4, #0\n"
    "    bl AddFriendship__3Npci\n"
    "    b .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_754\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_728:\n"
    "    movs r3, #0x9e\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r7, r3\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    bl DayUpdate__8BachelorbUi\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_754:\n"
    "    movs r1, #0xa4\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    bl DayUpdate__4Gotz\n"
    "    movs r2, #0xaa\n"
    "    lsls r2, r2, #2\n"
    "    adds r4, r7, r2\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r3, #0xaf\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r7, r3\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    bl DayUpdate__8BachelorbUi\n"
    "    movs r0, #0xb5\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r7, r0\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    bl DayUpdate__8BachelorbUi\n"
    "    movs r1, #0xbb\n"
    "    lsls r1, r1, #2\n"
    "    adds r4, r7, r1\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #2\n"
    "    adds r4, r7, r2\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r2, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    mov r1, r8\n"
    "    bl DayUpdate__8BachelorbUi\n"
    "    mov r0, sl\n"
    "    adds r0, #0x3b\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1b\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #2\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_928\n"
    "    movs r3, #0xc6\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r7, r3\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_928:\n"
    "    mov r0, sl\n"
    "    adds r0, #0x3c\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1d\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #2\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_966\n"
    "    movs r0, #0xcc\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r7, r0\n"
    "    bl rand\n"
    "    movs r1, #0x64\n"
    "    bl __modsi3\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__3NpcUi\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_966:\n"
    "    ldrb r0, [r7, #2]\n"
    "    lsls r0, r0, #0x1a\n"
    "    cmp r0, #0\n"
    "    bge .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_980\n"
    "    adds r0, r7, #4\n"
    "    bl DayUpdate__5Child\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_980:\n"
    "    movs r1, #0xd1\n"
    "    lsls r1, r1, #2\n"
    "    adds r4, r7, r1\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__13HarvestSprite\n"
    "    mov r0, sp\n"
    "    movs r1, #0\n"
    "    bl InitializeHarvestSpriteHutLocation__FP13ActorLocationUi\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    bl SetLocation__3NpcRC13ActorLocation\n"
    "    movs r6, #0\n"
    "    str r6, [sp, #8]\n"
    "    add r1, sp, #8\n"
    "    adds r0, r4, #0\n"
    "    bl method_0809E7C8__13HarvestSpritePCv\n"
    "    movs r2, #0x88\n"
    "    lsls r2, r2, #3\n"
    "    adds r5, r7, r2\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0\n"
    "    bl ClearHarvestSpriteWorkTarget__FP23HarvestSpriteWorkTargetUi\n"
    "    movs r3, #0xda\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r7, r3\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__13HarvestSprite\n"
    "    mov r0, sp\n"
    "    movs r1, #1\n"
    "    bl InitializeHarvestSpriteHutLocation__FP13ActorLocationUi\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    bl SetLocation__3NpcRC13ActorLocation\n"
    "    str r6, [sp, #0xc]\n"
    "    add r1, sp, #0xc\n"
    "    adds r0, r4, #0\n"
    "    bl method_0809E7C8__13HarvestSpritePCv\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #1\n"
    "    bl ClearHarvestSpriteWorkTarget__FP23HarvestSpriteWorkTargetUi\n"
    "    movs r0, #0xe3\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r7, r0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__13HarvestSprite\n"
    "    mov r0, sp\n"
    "    movs r1, #2\n"
    "    bl InitializeHarvestSpriteHutLocation__FP13ActorLocationUi\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    bl SetLocation__3NpcRC13ActorLocation\n"
    "    str r6, [sp, #0x10]\n"
    "    add r1, sp, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl method_0809E7C8__13HarvestSpritePCv\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #2\n"
    "    bl ClearHarvestSpriteWorkTarget__FP23HarvestSpriteWorkTargetUi\n"
    "    movs r1, #0xec\n"
    "    lsls r1, r1, #2\n"
    "    adds r4, r7, r1\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__13HarvestSprite\n"
    "    mov r0, sp\n"
    "    movs r1, #3\n"
    "    bl InitializeHarvestSpriteHutLocation__FP13ActorLocationUi\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    bl SetLocation__3NpcRC13ActorLocation\n"
    "    str r6, [sp, #0x14]\n"
    "    add r1, sp, #0x14\n"
    "    adds r0, r4, #0\n"
    "    bl method_0809E7C8__13HarvestSpritePCv\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #3\n"
    "    bl ClearHarvestSpriteWorkTarget__FP23HarvestSpriteWorkTargetUi\n"
    "    movs r2, #0xf5\n"
    "    lsls r2, r2, #2\n"
    "    adds r4, r7, r2\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__13HarvestSprite\n"
    "    mov r0, sp\n"
    "    movs r1, #4\n"
    "    bl InitializeHarvestSpriteHutLocation__FP13ActorLocationUi\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    bl SetLocation__3NpcRC13ActorLocation\n"
    "    str r6, [sp, #0x18]\n"
    "    add r1, sp, #0x18\n"
    "    adds r0, r4, #0\n"
    "    bl method_0809E7C8__13HarvestSpritePCv\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #4\n"
    "    bl ClearHarvestSpriteWorkTarget__FP23HarvestSpriteWorkTargetUi\n"
    "    movs r3, #0xfe\n"
    "    lsls r3, r3, #2\n"
    "    adds r4, r7, r3\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__13HarvestSprite\n"
    "    mov r0, sp\n"
    "    movs r1, #5\n"
    "    bl InitializeHarvestSpriteHutLocation__FP13ActorLocationUi\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    bl SetLocation__3NpcRC13ActorLocation\n"
    "    str r6, [sp, #0x1c]\n"
    "    add r1, sp, #0x1c\n"
    "    adds r0, r4, #0\n"
    "    bl method_0809E7C8__13HarvestSpritePCv\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #5\n"
    "    bl ClearHarvestSpriteWorkTarget__FP23HarvestSpriteWorkTargetUi\n"
    "    ldr r0, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord0\n"
    "    adds r4, r7, r0\n"
    "    adds r0, r4, #0\n"
    "    bl DayUpdate__13HarvestSprite\n"
    "    mov r0, sp\n"
    "    movs r1, #6\n"
    "    bl InitializeHarvestSpriteHutLocation__FP13ActorLocationUi\n"
    "    adds r0, r4, #0\n"
    "    mov r1, sp\n"
    "    bl SetLocation__3NpcRC13ActorLocation\n"
    "    str r6, [sp, #0x20]\n"
    "    add r1, sp, #0x20\n"
    "    adds r0, r4, #0\n"
    "    bl method_0809E7C8__13HarvestSpritePCv\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #6\n"
    "    bl ClearHarvestSpriteWorkTarget__FP23HarvestSpriteWorkTargetUi\n"
    "    mov r1, sl\n"
    "    ldrb r0, [r1, #0x1c]\n"
    "    lsls r0, r0, #0x19\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #2\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1396\n"
    "    ldrh r0, [r1, #0x1c]\n"
    "    lsls r0, r0, #0x17\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #2\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1396\n"
    "    ldrb r1, [r1, #0x1d]\n"
    "    lsls r0, r1, #0x1d\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #2\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1396\n"
    "    lsls r0, r1, #0x1b\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #2\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1396\n"
    "    lsls r0, r1, #0x19\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #2\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1396\n"
    "    mov r0, sl\n"
    "    adds r0, #0x4b\n"
    "    ldrb r0, [r0]\n"
    "    lsrs r0, r0, #6\n"
    "    cmp r0, #2\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1396\n"
    "    mov r0, sl\n"
    "    adds r0, #0x4e\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1a\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #2\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1396\n"
    "    mov r0, sl\n"
    "    adds r0, #0x51\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1c\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #2\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1412\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1396:\n"
    "    movs r2, #0x8f\n"
    "    lsls r2, r2, #3\n"
    "    adds r1, r7, r2\n"
    "    ldr r0, [r1]\n"
    "    cmp r0, #0x3c\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1412\n"
    "    adds r0, #1\n"
    "    str r0, [r1]\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1412:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x84\n"
    "    adds r0, r4, #0\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    mov sl, r4\n"
    "    adds r3, r7, #0\n"
    "    adds r3, #0x30\n"
    "    str r3, [sp, #0x28]\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x38\n"
    "    str r1, [sp, #0x2c]\n"
    "    adds r2, r7, #0\n"
    "    adds r2, #0x40\n"
    "    str r2, [sp, #0x30]\n"
    "    adds r3, #0x18\n"
    "    str r3, [sp, #0x34]\n"
    "    adds r1, #0x18\n"
    "    str r1, [sp, #0x38]\n"
    "    adds r2, #0x18\n"
    "    str r2, [sp, #0x3c]\n"
    "    adds r3, #0x18\n"
    "    str r3, [sp, #0x40]\n"
    "    adds r1, #0x18\n"
    "    str r1, [sp, #0x44]\n"
    "    cmp r0, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1622\n"
    "    mov r2, r8\n"
    "    cmp r2, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1478\n"
    "    mov r3, sb\n"
    "    cmp r3, #2\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1622\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1478:\n"
    "    ldr r1, [sp, #0x6c]\n"
    "    ldr r2, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord1\n"
    "    adds r0, r1, r2\n"
    "    bl CountChickens__C4Coop\n"
    "    adds r3, r7, #0\n"
    "    adds r3, #0x30\n"
    "    str r3, [sp, #0x28]\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x38\n"
    "    str r1, [sp, #0x2c]\n"
    "    adds r2, r7, #0\n"
    "    adds r2, #0x40\n"
    "    str r2, [sp, #0x30]\n"
    "    adds r3, #0x18\n"
    "    str r3, [sp, #0x34]\n"
    "    adds r1, #0x18\n"
    "    str r1, [sp, #0x38]\n"
    "    adds r2, #0x18\n"
    "    str r2, [sp, #0x3c]\n"
    "    adds r3, #0x18\n"
    "    str r3, [sp, #0x40]\n"
    "    adds r1, #0x18\n"
    "    str r1, [sp, #0x44]\n"
    "    cmp r0, #8\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1622\n"
    "    movs r6, #0\n"
    "    movs r5, #0\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1534:\n"
    "    ldr r2, [sp, #0x6c]\n"
    "    ldr r3, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord1\n"
    "    adds r0, r2, r3\n"
    "    adds r1, r5, #0\n"
    "    bl GetChicken__C4CoopUi\n"
    "    cmp r0, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1556\n"
    "    bl GetAffection__C6Animal\n"
    "    adds r6, r6, r0\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1556:\n"
    "    adds r5, #1\n"
    "    cmp r5, #7\n"
    "    bls .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1534\n"
    "    lsrs r6, r6, #3\n"
    "    mov r5, sl\n"
    "    ldr r4, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord2\n"
    "    b .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1598\n"
    "    movs r0, r0\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord0:\n"
    "    .word 0x41c\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord1:\n"
    "    .word 0x40c\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord2:\n"
    "    .word gRickLoveThresholds\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1584:\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord3\n"
    "    bl AddLove__8Bachelori\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E550__8Bachelor\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1598:\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1622\n"
    "    mov r0, sl\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    adds r0, r0, r4\n"
    "    ldrb r0, [r0]\n"
    "    cmp r6, r0\n"
    "    bhs .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1584\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1622:\n"
    "    movs r1, #0x8e\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1710\n"
    "    mov r2, r8\n"
    "    cmp r2, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1648\n"
    "    mov r3, sb\n"
    "    cmp r3, #0x17\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1710\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1648:\n"
    "    ldrb r0, [r7]\n"
    "    lsls r0, r0, #0x1a\n"
    "    lsrs r6, r0, #0x1a\n"
    "    movs r0, #0x8e\n"
    "    lsls r0, r0, #2\n"
    "    adds r5, r7, r0\n"
    "    ldr r4, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord4\n"
    "    b .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1686\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord3:\n"
    "    .word 0x9c4\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord4:\n"
    "    .word gCliffLoveThresholds\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1672:\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord5\n"
    "    bl AddLove__8Bachelori\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E550__8Bachelor\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1686:\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1710\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    adds r0, r0, r4\n"
    "    ldrb r0, [r0]\n"
    "    cmp r6, r0\n"
    "    bhs .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1672\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1710:\n"
    "    movs r1, #0x9e\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1798\n"
    "    mov r2, r8\n"
    "    cmp r2, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1736\n"
    "    mov r3, sb\n"
    "    cmp r3, #0x1a\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1798\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1736:\n"
    "    ldrh r0, [r7]\n"
    "    lsls r0, r0, #0x14\n"
    "    lsrs r6, r0, #0x1b\n"
    "    movs r0, #0x9e\n"
    "    lsls r0, r0, #2\n"
    "    adds r5, r7, r0\n"
    "    ldr r4, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord6\n"
    "    b .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1774\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord5:\n"
    "    .word 0x9c4\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord6:\n"
    "    .word gKaiLoveThresholds\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1760:\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord7\n"
    "    bl AddLove__8Bachelori\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E550__8Bachelor\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1774:\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1798\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    adds r0, r0, r4\n"
    "    ldrb r0, [r0]\n"
    "    cmp r6, r0\n"
    "    bhs .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1760\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1798:\n"
    "    movs r1, #0xfc\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1890\n"
    "    mov r2, r8\n"
    "    cmp r2, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1824\n"
    "    mov r3, sb\n"
    "    cmp r3, #0x14\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1890\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1824:\n"
    "    ldr r0, [sp, #0x24]\n"
    "    bl GetFarmerConsecutiveZeroFatigueDays\n"
    "    adds r6, r0, #0\n"
    "    movs r0, #0xfc\n"
    "    lsls r0, r0, #1\n"
    "    adds r5, r7, r0\n"
    "    ldr r4, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord8\n"
    "    b .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1866\n"
    "    movs r0, r0\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord7:\n"
    "    .word 0x9c4\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord8:\n"
    "    .word gDoctorLoveThresholds\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1852:\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord9\n"
    "    bl AddLove__8Bachelori\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E550__8Bachelor\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1866:\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1890\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    adds r0, r0, r4\n"
    "    ldrb r0, [r0]\n"
    "    cmp r6, r0\n"
    "    bhs .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1852\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1890:\n"
    "    ldr r0, [sp, #0x48]\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1970\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1912\n"
    "    mov r2, sb\n"
    "    cmp r2, #7\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1970\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1912:\n"
    "    ldr r0, [r7]\n"
    "    lsls r0, r0, #0xe\n"
    "    lsrs r6, r0, #0x1a\n"
    "    ldr r5, [sp, #0x48]\n"
    "    ldr r4, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord10\n"
    "    b .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1946\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord9:\n"
    "    .word 0x9c4\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord10:\n"
    "    .word gGrayLoveThresholds\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1932:\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord11\n"
    "    bl AddLove__8Bachelori\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E550__8Bachelor\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1946:\n"
    "    adds r0, r5, #0\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1970\n"
    "    ldr r0, [sp, #0x48]\n"
    "    bl method_0809E4BC__C8Bachelor\n"
    "    adds r0, r0, r4\n"
    "    ldrb r0, [r0]\n"
    "    cmp r6, r0\n"
    "    bhs .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1932\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1970:\n"
    "    ldrb r0, [r7, #2]\n"
    "    lsls r0, r0, #0x1b\n"
    "    lsrs r0, r0, #0x1d\n"
    "    cmp r0, #4\n"
    "    bls .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1982\n"
    "    b .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2276\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1982:\n"
    "    movs r6, #0\n"
    "    movs r4, #0\n"
    "    movs r5, #0\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1988:\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r5, #0\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2008\n"
    "    bl GetFriendship__C3Npc\n"
    "    adds r6, r6, r0\n"
    "    adds r4, #1\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2008:\n"
    "    adds r5, #1\n"
    "    cmp r5, #0x2a\n"
    "    bls .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_1988\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r4, #0\n"
    "    bl __udivsi3\n"
    "    adds r5, r0, #0\n"
    "    ldrb r0, [r7, #2]\n"
    "    lsls r0, r0, #0x1b\n"
    "    lsrs r1, r0, #0x1d\n"
    "    cmp r1, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2276\n"
    "    ldr r0, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord12\n"
    "    adds r0, r1, r0\n"
    "    b .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2270\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord11:\n"
    "    .word 0x9c4\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord12:\n"
    "    .word gUnk_BachelorLoveThresholds05\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2048:\n"
    "    mov r3, r8\n"
    "    cmp r3, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2060\n"
    "    mov r0, sb\n"
    "    cmp r0, #2\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2068\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2060:\n"
    "    mov r0, sl\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord13\n"
    "    bl AddLove__8Bachelori\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2068:\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2080\n"
    "    mov r2, sb\n"
    "    cmp r2, #0x17\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2092\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2080:\n"
    "    movs r3, #0x8e\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord13\n"
    "    bl AddLove__8Bachelori\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2092:\n"
    "    mov r0, r8\n"
    "    cmp r0, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2104\n"
    "    mov r1, sb\n"
    "    cmp r1, #0x14\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2116\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2104:\n"
    "    movs r2, #0xfc\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord13\n"
    "    bl AddLove__8Bachelori\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2116:\n"
    "    mov r3, r8\n"
    "    cmp r3, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2128\n"
    "    mov r0, sb\n"
    "    cmp r0, #0x1a\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2140\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2128:\n"
    "    movs r1, #0x9e\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord13\n"
    "    bl AddLove__8Bachelori\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2140:\n"
    "    mov r2, r8\n"
    "    cmp r2, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2152\n"
    "    mov r3, sb\n"
    "    cmp r3, #7\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2160\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2152:\n"
    "    ldr r0, [sp, #0x48]\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord13\n"
    "    bl AddLove__8Bachelori\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2160:\n"
    "    mov r0, r8\n"
    "    cmp r0, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2172\n"
    "    mov r1, sb\n"
    "    cmp r1, #0x20\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2184\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2172:\n"
    "    movs r2, #0xc0\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord13\n"
    "    bl AddLove__8Bachelori\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2184:\n"
    "    mov r3, r8\n"
    "    cmp r3, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2196\n"
    "    mov r0, sb\n"
    "    cmp r0, #0x1e\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2208\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2196:\n"
    "    movs r1, #0xb5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord13\n"
    "    bl AddLove__8Bachelori\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2208:\n"
    "    mov r2, r8\n"
    "    cmp r2, #0\n"
    "    beq .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2220\n"
    "    mov r3, sb\n"
    "    cmp r3, #0x1d\n"
    "    bne .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2232\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2220:\n"
    "    movs r1, #0xaf\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord13\n"
    "    bl AddLove__8Bachelori\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2232:\n"
    "    ldrb r2, [r7, #2]\n"
    "    lsls r0, r2, #0x1b\n"
    "    lsrs r0, r0, #0x1d\n"
    "    adds r0, #1\n"
    "    movs r1, #7\n"
    "    ands r0, r1\n"
    "    lsls r0, r0, #2\n"
    "    movs r3, #0x1d\n"
    "    rsbs r3, r3, #0\n"
    "    adds r1, r3, #0\n"
    "    ands r2, r1\n"
    "    orrs r2, r0\n"
    "    strb r2, [r7, #2]\n"
    "    lsls r2, r2, #0x1b\n"
    "    lsrs r2, r2, #0x1d\n"
    "    cmp r2, #4\n"
    "    bhi .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2276\n"
    "    ldr r0, .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord14\n"
    "    adds r0, r2, r0\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2270:\n"
    "    ldrb r0, [r0]\n"
    "    cmp r5, r0\n"
    "    bhs .LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2048\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm_2276:\n"
    "    mov r0, sp\n"
    "    movs r1, #0\n"
    "    bl InitializeSouthTownNpcLocation1__FP13ActorLocationUi\n"
    "    ldr r1, [sp, #0x28]\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    mov r0, sp\n"
    "    movs r1, #1\n"
    "    bl InitializeSouthTownNpcLocation1__FP13ActorLocationUi\n"
    "    ldr r1, [sp, #0x2c]\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    mov r0, sp\n"
    "    movs r1, #2\n"
    "    bl InitializeSouthTownNpcLocation1__FP13ActorLocationUi\n"
    "    ldr r1, [sp, #0x30]\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    mov r0, sp\n"
    "    movs r1, #0\n"
    "    bl InitializeSouthTownNpcLocation2__FP13ActorLocationUi\n"
    "    ldr r1, [sp, #0x34]\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    mov r0, sp\n"
    "    movs r1, #1\n"
    "    bl InitializeSouthTownNpcLocation2__FP13ActorLocationUi\n"
    "    ldr r1, [sp, #0x38]\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    mov r0, sp\n"
    "    movs r1, #2\n"
    "    bl InitializeSouthTownNpcLocation2__FP13ActorLocationUi\n"
    "    ldr r1, [sp, #0x3c]\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    mov r0, sp\n"
    "    bl InitializeYodelRanchHouseNpcLocation__FP13ActorLocation\n"
    "    ldr r1, [sp, #0x40]\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    mov r0, sp\n"
    "    bl InitializeInnSecondFloorNpcLocation__FP13ActorLocation\n"
    "    ldr r1, [sp, #0x44]\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    add sp, #0x4c\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord13:\n"
    "    .word 0x9c4\n"
    ".LDayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4FarmWord14:\n"
    "    .word gUnk_BachelorLoveThresholds05\n"
    "    .size DayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm, . - DayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm\n"
);

void NpcCollection::SetWeddingDate(WeddingDate const & date)
{
    wedding_date = date;
}

WeddingDate const & NpcCollection::GetWeddingDate() const
{
    return wedding_date;
}

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global ApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState\n"
    "    .type ApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState, %function\n"
    "    .thumb_func\n"
    "ApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState:\n"
    "    push {r4, r5, r6, lr}\n"
    "    adds r5, r0, #0\n"
    "    adds r6, r2, #0\n"
    "    ldrh r0, [r1]\n"
    "    lsls r0, r0, #0x16\n"
    "    lsrs r0, r0, #0x16\n"
    "    cmp r0, #0x2a\n"
    "    bls .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_18\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_18:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateWord0\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateWord0:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateTable32\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateTable32:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_204\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase36:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_204\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase40:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase44:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_204\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase48:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_204\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase52:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_204\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase56:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_204\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase60:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_204\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase64:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_204\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase68:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase72:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_442\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase76:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_442\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase80:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_480\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase84:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_486\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase88:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_492\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase92:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_522\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase96:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_522\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase100:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase104:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase108:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_552\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase112:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_552\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase116:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_582\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase120:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_582\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase124:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_582\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase128:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_600\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase132:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_600\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase136:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_600\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase140:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_600\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase144:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_630\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase148:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase152:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_712\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase156:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_730\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase160:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_730\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase164:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_730\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase168:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_730\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase172:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase176:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_748\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase180:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase184:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_756\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase188:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase192:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_790\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase196:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_804\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase200:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_804\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_204:\n"
    "    movs r4, #1\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_206:\n"
    "    movs r1, #1\n"
    "    cmp r4, #0x21\n"
    "    beq .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_236\n"
    "    cmp r4, #0x21\n"
    "    bhi .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_222\n"
    "    cmp r4, #0x20\n"
    "    beq .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_252\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_254\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_222:\n"
    "    cmp r4, #0x22\n"
    "    bne .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_254\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3c\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1d\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_244\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_236:\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #0x3b\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1b\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_244:\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #2\n"
    "    beq .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_254\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_276\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_252:\n"
    "    movs r1, #0\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_254:\n"
    "    cmp r1, #0\n"
    "    beq .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_276\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl GetNpc__13NpcCollectionUi\n"
    "    cmp r0, #0\n"
    "    beq .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_276\n"
    "    movs r1, #1\n"
    "    bl SubtractFriendship__3Npci\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_276:\n"
    "    subs r0, r4, #2\n"
    "    cmp r0, #0x1e\n"
    "    bhi .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateWord1\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateWord1:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateTable296\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateTable296:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_420\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase300:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase304:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase308:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase312:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase316:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_420\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase320:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase324:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase328:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase332:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase336:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase340:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase344:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase348:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase352:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase356:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase360:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase364:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase368:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_420\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase372:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase376:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase380:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_420\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase384:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase388:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase392:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_420\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase396:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase400:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase404:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_420\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase408:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_420\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase412:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateCase416:\n"
    "    .word .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_420\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_420:\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl GetBachelor__13NpcCollectionUi\n"
    "    movs r1, #0xc8\n"
    "    bl SubtractLove__8Bachelori\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_434:\n"
    "    adds r4, #1\n"
    "    cmp r4, #0x2a\n"
    "    bls .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_206\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_442:\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x70\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x84\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r4, #0\n"
    "    bl SubtractLove__8Bachelori\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0x9c\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_796\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_480:\n"
    "    movs r1, #0x89\n"
    "    lsls r1, r1, #2\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_794\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_486:\n"
    "    movs r1, #0xaa\n"
    "    lsls r1, r1, #2\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_794\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_492:\n"
    "    movs r1, #0xca\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xd4\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0x84\n"
    "    lsls r1, r1, #2\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_794\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_522:\n"
    "    movs r1, #0xde\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xe8\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xf2\n"
    "    lsls r1, r1, #1\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_794\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_552:\n"
    "    movs r0, #0xfc\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r5, r0\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r4, #0\n"
    "    bl SubtractLove__8Bachelori\n"
    "    movs r1, #0x84\n"
    "    lsls r1, r1, #2\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_794\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_582:\n"
    "    movs r1, #0x94\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0x99\n"
    "    lsls r1, r1, #2\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_794\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_600:\n"
    "    movs r1, #0x98\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xa2\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xac\n"
    "    lsls r1, r1, #1\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_794\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_630:\n"
    "    movs r1, #0xd1\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xda\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xe3\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xec\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xf5\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xfe\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    ldr r1, .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateWord2\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_794\n"
    "    movs r0, r0\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventStateWord2:\n"
    "    .word 0x41c\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_712:\n"
    "    movs r1, #0xb6\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xc0\n"
    "    lsls r1, r1, #1\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_794\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_730:\n"
    "    movs r1, #0x84\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r5, r1\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0x8e\n"
    "    lsls r1, r1, #1\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_794\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_748:\n"
    "    movs r0, #0x9e\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r5, r0\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_770\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_756:\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0xd8\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0xf0\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_770:\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r4, #0\n"
    "    bl SubtractLove__8Bachelori\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_790:\n"
    "    movs r1, #0xa4\n"
    "    lsls r1, r1, #2\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_794:\n"
    "    adds r0, r5, r1\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_796:\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    b .LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_804:\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0xb0\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    "    adds r0, r5, #0\n"
    "    adds r0, #0xc4\n"
    "    movs r1, #5\n"
    "    bl SubtractFriendship__3Npci\n"
    ".LApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState_824:\n"
    "    pop {r4, r5, r6}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    movs r0, r0\n"
    "    .size ApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState, . - ApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState\n"
);
