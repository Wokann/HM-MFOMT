#ifndef NPC_LOCATIONS_HH
#define NPC_LOCATIONS_HH

#include "actor.hh"

// Each animal group uses a separate set of three saved positions.
enum SouthTownAnimalSlot {
    SOUTH_TOWN_ANIMAL_SLOT_1,
    SOUTH_TOWN_ANIMAL_SLOT_2,
    SOUTH_TOWN_ANIMAL_SLOT_3,
};

ActorLocation * InitializeSouthTownChickenLocation(ActorLocation * location, u32 slot);
ActorLocation * InitializeSouthTownCowLocation(ActorLocation * location, u32 slot);
ActorLocation * InitializeHannahLocation(ActorLocation * location);
ActorLocation * InitializeInnSecondFloorNpcLocation(ActorLocation * location);


#endif // NPC_LOCATIONS_HH
