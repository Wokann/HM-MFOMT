#ifndef GOTZ_HH
#define GOTZ_HH

#include "npc.hh"

// Character 27 resolves to NPC-group +0x290, save-image +0x1F74.
struct Gotz : public Npc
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

    Gotz(ActorLocation const & location);
    u32 GetConstruction() const;
    bool IsConstructionComplete() const;
    bool IsConstructionOrderedToday() const;
    void OrderConstruction(u32 type);
    void FinishConstruction();
    void DayUpdate();
    void UpdateConstructionWorksite();

    /* +14 */ u32 construction : 4;
    /* +14 */ u8 days_remaining : 3;
    /* +14 */ bool ordered_today : 1;
    /* +15 */ bool at_construction_worksite : 1;
};


#endif // GOTZ_HH
