#include "horse_race_medal_exchange.hh"

char const gText_HorseRace_PrizeExchangePrompt[] =
    "Changed your mind?";

char const gText_HorseRace_PrizeExchangeYes[] =
    "Yes";

char const gText_HorseRace_PrizeExchangeNo[] =
    "No";

char const gText_HorseRace_PrizeExchangeComeAgain[] =
    "\p"
    "Come again any time.{Press}";

char const gText_HorseRace_PrizeExchangeTakeYourTime[] =
    "\p"
    "Take your time now.{Press}";

char const gText_HorseRace_PrizeSelectionConfirmation[] =
    "So, \xFF?";

char const gText_HorseRace_PrizeExchangeLeaveConfirmation[] =
    "\p"
    "Changed your mind?{Press}";

char const gText_HorseRace_PrizeExchangeInsufficientMedals[] =
    "\p"
    "Not enough medals...{Press}";

// The native renderer reads this preloaded glyph-code sequence directly.
u16 const gHorseRacePrizeExchangeCharacterCodes[] = {
    "0123456789 xGYour medals",
};
