#ifndef FARM_DEGREE_HH
#define FARM_DEGREE_HH

#include "prelude.h"

struct GameStateSaveImage;

enum FarmDegreeCategory {
    FARM_DEGREE_SHIPMENT,
    FARM_DEGREE_FISHING,
    FARM_DEGREE_ANIMALS,
    FARM_DEGREE_PEOPLE,
    FARM_DEGREE_COOKING,
    FARM_DEGREE_BUILDING,
    FARM_DEGREE_TOOLS,
    FARM_DEGREE_LETTERS,
    FARM_DEGREE_EVENTS,
    FARM_DEGREE_HEROINE,
    FARM_DEGREE_TOTAL,
};

struct FarmDegree {
    explicit FarmDegree(GameStateSaveImage const * image);

    GameStateSaveImage const * game;
    // The original allocation is 44 bytes. Only the save image pointer is accessed.
    u8 unused_04[40];
};

extern "C" {
u32 GetFarmDegreeScore(FarmDegree const * degree, u32 category);
char const * GetFarmDegreeLabel(FarmDegree const * degree, u32 category);
}

extern char const gText_FarmDegree_Shipment[];
extern char const gText_FarmDegree_Fishing[];
extern char const gText_FarmDegree_Animals[];
extern char const gText_FarmDegree_People[];
extern char const gText_FarmDegree_Cooking[];
extern char const gText_FarmDegree_Building[];
extern char const gText_FarmDegree_Tools[];
extern char const gText_FarmDegree_Letters[];
extern char const gText_FarmDegree_Events[];
extern char const gText_FarmDegree_Heroine[];
extern char const gText_FarmDegree_Total[];

extern char const * const gFarmDegreeLabels[];

#endif // FARM_DEGREE_HH
