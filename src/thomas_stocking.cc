#include "thomas_stocking.hh"

EXTERN_C

// SelectThomasStockingGift tests each weight inclusively and subtracts
// rejected weights from the same eight-bit roll.
u8 const gThomasStockingGiftSelectionWeights[5] ALIGN(1) = {
    125,
    43,
    43,
    43,
    1,
};

EXTERN_C_END
