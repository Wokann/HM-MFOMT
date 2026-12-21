#include "scene_reference_page.hh"

extern char const gReferencePageBadAlloc[] = "bad_alloc";

// The native list reads 32-bit IDs and stores their low halfwords.
u32 const gReferencePageInitialEntryIds[] = {
        0x00000002,
        0x000000BD,
        0x00000003,
        0x00000004,
        0x00000005,
        0x00000006,
        0x00000007,
        0x00000008,
    };

// The native selector chooses one of two rows. Its stride is 9 bytes
// in JP and 12 bytes overseas; each row includes its own terminator.
#include FOMT_TEXT_INCLUDE(scene_reference_page.cc)
