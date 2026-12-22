#ifndef WORLD_AMBIENT_ENTITY_FACTORY_HH
#define WORLD_AMBIENT_ENTITY_FACTORY_HH

#include "prelude.h"

struct AEntity;
struct GameObject;
struct WorldAmbientSavedRecords;

EXTERN_C
// World slot 84 borrows the ambient records from the save image.
AEntity * CreateWorldAmbientEntity(GameObject * world, WorldAmbientSavedRecords * records);
EXTERN_C_END

#endif // WORLD_AMBIENT_ENTITY_FACTORY_HH
