#include "sheep.hh"
#include "cow.hh"

Sheep::Sheep(Sheep const & other)
    : BarnAnimal(other), days_until_product(other.days_until_product)
{
}

Cow::Cow(Cow const & other)
    : BarnAnimal(other), milked(other.milked)
{
}

Livestock::Livestock(Livestock const & other)
    : Animal(other), days_fed(other.days_fed), fed(other.fed),
      unhappy(other.unhappy), sick(other.sick), life_state(other.life_state),
      days_unhappy(other.days_unhappy), days_sick(other.days_sick),
      current_outdoor_minutes(other.current_outdoor_minutes),
      total_outdoor_minutes(other.total_outdoor_minutes)
{
}
