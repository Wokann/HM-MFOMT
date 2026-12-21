#include "farm_degree.hh"

extern char const gFarmDegreeBadAlloc[] = "bad_alloc";
extern char const gCppRuntimeError_FarmDegree[] = "Error";

#include FOMT_TEXT_INCLUDE(farm_degree.cc)

char const * const gFarmDegreeLabels[] = {
    gText_FarmDegree_Shipment,
    gText_FarmDegree_Fishing,
    gText_FarmDegree_Animals,
    gText_FarmDegree_People,
    gText_FarmDegree_Cooking,
    gText_FarmDegree_Building,
    gText_FarmDegree_Tools,
    gText_FarmDegree_Letters,
    gText_FarmDegree_Events,
    gText_FarmDegree_Heroine,
    gText_FarmDegree_Total,
};
