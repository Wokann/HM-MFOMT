#include "actor.hh"

Actor::Actor(ActorLocation const & a_location)
{
    location = a_location;
}

ActorLocation Actor::GetLocation() const
{
    return location;
}

void Actor::SetLocation(ActorLocation const & a_location)
{
    location = a_location;
}
