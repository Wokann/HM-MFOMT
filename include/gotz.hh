#ifndef GOTZ_HH
#define GOTZ_HH

struct Gotz
{
    enum Construction
    {
        CONSTRUCTION_NONE                       = 0,
        CONSTRUCTION_UPGRADE_FARMHOUSE          = 1,
        CONSTRUCTION_UPGRADE_COOP               = 2,
        CONSTRUCTION_UPGRADE_BARN               = 3,
        CONSTRUCTION_BUILD_TOWN_COTTAGE         = 4,
        CONSTRUCTION_WINDOW_WITH_SHUTTERS       = 5,
        CONSTRUCTION_WINDOW_WITHOUT_SHUTTERS    = 6,
        CONSTRUCTION_ROUND_WINDOW               = 7,
        CONSTRUCTION_RED_MAILBOX                = 8,
        CONSTRUCTION_BLUE_MAILBOX               = 9,
        CONSTRUCTION_STRANGE_MAILBOX            = 10,
        CONSTRUCTION_RED_DOGHOUSE               = 11,
        CONSTRUCTION_BLUE_DOGHOUSE              = 12,
        CONSTRUCTION_STRANGE_DOGHOUSE           = 13,
    };
};

#endif // GOTZ_HH
