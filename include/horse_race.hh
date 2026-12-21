#ifndef HORSE_RACE_HH
#define HORSE_RACE_HH

#include "prelude.h"

// The race generator, name renderer and race updater share these native tables.
struct AnimalFestivalRandomRangePair
{
    u32 first_minimum;
    u32 first_maximum;
    u32 second_minimum;
    u32 second_maximum;
};

extern AnimalFestivalRandomRangePair const gAnimalFestivalRandomRangePairs[];

enum
{
    ANIMAL_FESTIVAL_LIVESTOCK_CONTESTANT_NAME_COUNT = 40,
    ANIMAL_FESTIVAL_LIVESTOCK_CONTESTANT_NAME_WIDTH = 13,
};

// Direct-indexed fixed-width rows, not a pointer table.
extern char const gText_AnimalFestival_LivestockContestantNames[ANIMAL_FESTIVAL_LIVESTOCK_CONTESTANT_NAME_COUNT][ANIMAL_FESTIVAL_LIVESTOCK_CONTESTANT_NAME_WIDTH];

// Four boost probabilities per contestant, selected by position and gap.
extern u8 const gHorseRaceContestantBoostProbabilities[][4];
extern char const gText_HorseRace_BuyTicketDeclined[];
#if defined(REGION_US)
extern char const gText_HorseRace_DeclineBet[];
extern char const gText_HorseRace_AcceptBet[];
#endif
extern char const gText_HorseRace_Yes[];
extern char const gText_HorseRace_No[];
extern char const gText_HorseRace_ComeAgain[];
extern char const gText_HorseRace_TakeYourTime[];
extern char const gText_HorseRace_TicketPurchaseConfirmation[];
extern char const gText_HorseRace_TicketPurchaseApproval[];
extern char const gText_HorseRace_TicketPurchaseApproval_2[];
extern char const gText_HorseRace_ChangeMind[];
extern char const gText_HorseRace_ExplanationQuestion[];
extern char const gText_HorseRace_ExplanationBasics[];
extern char const gText_HorseRace_ExplanationGreenStamina[];
extern char const gText_HorseRace_ExplanationYellowStamina[];
extern char const gText_HorseRace_ExplanationRedStamina[];
extern char const gText_HorseRace_ExplanationStaminaRecovery[];
extern char const gText_HorseRace_ExplanationUnderstoodQuestion[];
extern char const gText_HorseRace_ExplanationUnderstood[];
extern char const gText_HorseRace_ExplanationRepeat[];
extern char const gText_HorseRace_StartRace[];
extern char const gText_HorseRace_RaceStartAnnouncement[];
extern char const gText_HorseRace_RaceResults[];
extern char const gText_HorseRace_RacePayouts[];
extern char const gText_HorseRace_MedalExchangeExplanation[];
// This ticket-rendering path reads one encoded glyph value at a time rather
// than a normal NUL-terminated text byte stream.
extern u16 const gHorseRaceTicketCharacterCodes[];
extern char const gText_HorseRace_TicketPurchaseTitle[];
extern char const gText_HorseRace_TicketPurchaseConfirm[];
extern char const gText_HorseRace_TicketPurchaseMedalsToWin[];
extern char const gText_HorseRace_TicketControls_DPadUpDown[];
extern char const gText_HorseRace_TicketControls_SelectHorse[];
extern char const gText_HorseRace_TicketControls_DPadLeftRight[];
extern char const gText_HorseRace_TicketControls_ChangeQuantity[];
extern char const gText_HorseRace_TicketControls_LRButtons[];
extern char const gText_HorseRace_TicketControls_ChangeQuantityByTen[];
extern char const gText_HorseRace_TicketControls_ChangeQuantityByTen_2[];
extern char const gText_HorseRace_TicketControls_MoveCursorToConfirm[];
extern char const gText_HorseRace_TicketControls_Buy[];
extern char const gText_HorseRace_TicketControls_Cancel[];

extern char const * const gHorseRaceTicketControls[];

#endif // HORSE_RACE_HH
