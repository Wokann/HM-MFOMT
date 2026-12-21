#include "horse_race.hh"

extern char const gHorseRaceBadAlloc[] = "bad_alloc";

extern AnimalFestivalRandomRangePair const gAnimalFestivalRandomRangePairs[] = {
    { 0  , 250, 0, 250 },
    { 0  , 90 , 0, 250 },
    { 150, 250, 0, 250 },
    { 100, 149, 0, 250 },
    { 0  , 70 , 0, 250 },
    { 100, 250, 0, 250 },
    { 0  , 250, 0, 250 },
};

extern char const gHorseRaceNamesBadAlloc[] = "bad_alloc";

// Text and tables follow their original read-only order.
#include FOMT_TEXT_INCLUDE(horse_race_1.cc)

extern u8 const gHorseRaceContestantBoostProbabilities[][4] = {
    { 70 , 80 , 40 , 90  },
    { 30 , 20 , 40 , 40  },
    { 20 , 20 , 20 , 20  },
    { 100, 100, 100, 100 },
    { 30 , 40 , 40 , 40  },
    { 0  , 100, 0  , 0   },
    { 70 , 90 , 90 , 70  },
    { 20 , 30 , 30 , 50  },
    { 10 , 50 , 70 , 20  },
    { 40 , 70 , 50 , 50  },
    { 30 , 60 , 40 , 70  },
    { 40 , 50 , 30 , 30  },
    { 100, 0  , 0  , 0   },
    { 60 , 70 , 60 , 70  },
    { 10 , 40 , 20 , 20  },
    { 0  , 60 , 60 , 0   },
    { 20 , 30 , 50 , 30  },
    { 40 , 0  , 30 , 40  },
    { 0  , 50 , 0  , 50  },
    { 0  , 0  , 0  , 0   },
    { 50 , 50 , 50 , 50  },
    { 60 , 50 , 40 , 50  },
    { 10 , 20 , 30 , 40  },
    { 40 , 20 , 40 , 30  },
    { 0  , 30 , 10 , 20  },
    { 0  , 0  , 100, 0   },
    { 30 , 20 , 0  , 90  },
    { 0  , 0  , 0  , 100 },
    { 50 , 20 , 60 , 10  },
    { 10 , 30 , 20 , 50  },
    { 20 , 40 , 20 , 40  },
    { 30 , 30 , 40 , 20  },
    { 90 , 0  , 0  , 60  },
    { 70 , 20 , 40 , 30  },
    { 30 , 50 , 40 , 20  },
    { 50 , 0  , 50 , 0   },
    { 20 , 70 , 40 , 30  },
    { 20 , 10 , 40 , 50  },
    { 30 , 40 , 40 , 20  },
    { 60 , 10 , 40 , 80  },
};

#include FOMT_TEXT_INCLUDE(horse_race_2.cc)

char const * const gHorseRaceTicketControls[] = {
    gText_HorseRace_TicketControls_DPadUpDown,
    gText_HorseRace_TicketControls_SelectHorse,
    gText_HorseRace_TicketControls_DPadLeftRight,
    gText_HorseRace_TicketControls_ChangeQuantity,
    gText_HorseRace_TicketControls_LRButtons,
    gText_HorseRace_TicketControls_ChangeQuantityByTen,
    gText_HorseRace_TicketControls_ChangeQuantityByTen_2,
    gText_HorseRace_TicketControls_MoveCursorToConfirm,
    gText_HorseRace_TicketControls_Buy,
    gText_HorseRace_TicketControls_Cancel,
    nullptr,
};
