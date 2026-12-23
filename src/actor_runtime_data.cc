#include "constants/maps.h"
#include "actor_runtime_data.hh"

WildDogRuntimeData::WildDogRuntimeData()
    : Actor(ActorLocation(Location(MAP_NONE, 0, 0), 0))
{
    attack_stamina = WILD_DOG_MAX_ATTACK_STAMINA;
    behavior_state = WILD_DOG_STATE_INACTIVE;
}

extern "C" unsigned int GetWildDogAttackStamina(WildDogRuntimeData const & self)
{
    return self.attack_stamina;
}

extern "C" void ReduceWildDogAttackStamina(WildDogRuntimeData & self, int amount)
{
    int stamina = self.attack_stamina - amount;

    if (stamina < 0)
        stamina = 0;
    else if (stamina > WILD_DOG_MAX_ATTACK_STAMINA)
        stamina = WILD_DOG_MAX_ATTACK_STAMINA;

    self.attack_stamina = stamina;
}

extern "C" void SetWildDogInactiveState(WildDogRuntimeData & self, u32 const &)
{
    self.behavior_state = WILD_DOG_STATE_INACTIVE;
}

extern "C" void SetWildDogDepartureState(WildDogRuntimeData & self, WildDogDeparturePayload const & value)
{
    self.behavior_payload_word = value.raw;
    self.behavior_state = WILD_DOG_STATE_DEPARTURE;
}

extern "C" void SetWildDogChaseState(WildDogRuntimeData & self, WildDogChaseState const & value)
{
    self.chase = value;
    self.behavior_state = WILD_DOG_STATE_CHASE;
}

extern "C" void SetWildDogAttackState(WildDogRuntimeData & self, WildDogAttackPayload const & value)
{
    self.behavior_payload_word = value.raw;
    self.behavior_state = WILD_DOG_STATE_ATTACK;
}

extern "C" void SetWildDogReactionState(WildDogRuntimeData & self, AnimalReactionPayload const & value)
{
    self.behavior_payload_word = value.raw;
    self.behavior_state = WILD_DOG_STATE_REACTION;
}

extern "C" void ResetWildDogRuntimeState(WildDogRuntimeData & self)
{
    ActorLocation const location(Location(MAP_NONE, 0, 0), 0);
    u32 unused;

    self.SetLocation(location);
    SetWildDogInactiveState(self, unused);
    self.attack_stamina = WILD_DOG_MAX_ATTACK_STAMINA;
}
