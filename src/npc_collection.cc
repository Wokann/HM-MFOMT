#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_collection.hh"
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

extern char const gNpcCollectionBadAlloc[] = "bad_alloc";
