#include "constants/doors.h"
#include <bitset>
#include "map_patch_flags.hh"
#include "field_render_rect_descriptors.hh"


MapDoorPatch const gMapDoorPatches[MapPatchFlags::DOOR_COUNT] = {
    /* DOOR_AJA_WINERY_MANNA_ROOM */ {
        &gAjaWineryMannaRoomDoorClosedPatch,
        &gAjaWineryMannaRoomDoorOpenPatch, 0x15, 0x0C,
    },
    /* DOOR_INN_BACK_ROOM */ {
        &gInnBackRoomDoorClosedPatch,
        &gInnBackRoomDoorOpenPatch, 0x0A, 0x02,
    },
    /* DOOR_INN_DOUG_ROOM */ {
        &gInnDougRoomDoorClosedPatch,
        &gInnDougRoomDoorOpenPatch, 0x24, 0x1B,
    },
    /* DOOR_INN_ANN_ROOM */ {
        &gInnAnnRoomDoorClosedPatch,
        &gInnAnnRoomDoorOpenPatch, 0x15, 0x1B,
    },
    /* DOOR_INN_2F_EAST */ {
        &gInn2FEastDoorClosedPatch,
        &gInn2FEastDoorOpenPatch, 0x21, 0x19,
    },
    /* DOOR_INN_2F_WEST */ {
        &gInn2FWestDoorClosedPatch,
        &gInn2FWestDoorOpenPatch, 0x0B, 0x19,
    },
    /* DOOR_CLINIC_ELLI_ROOM */ {
        &gClinicElliRoomDoorClosedPatch,
        &gClinicElliRoomDoorOpenPatch, 0x1F, 0x10,
    },
    /* DOOR_CLINIC_DOCTOR_ROOM */ {
        &gClinicDoctorRoomDoorClosedPatch,
        &gClinicDoctorRoomDoorOpenPatch, 0x05, 0x10,
    },
    /* DOOR_SAIBARA_PRIVATE_ROOM */ {
        &gSaibaraPrivateRoomDoorClosedPatch,
        &gSaibaraPrivateRoomDoorOpenPatch, 0x15, 0x0E,
    },
    /* DOOR_SUPERMARKET_BACK_ROOM */ {
        &gSupermarketBackRoomDoorClosedPatch,
        &gSupermarketBackRoomDoorOpenPatch, 0x0B, 0x02,
    },
    /* DOOR_CHURCH_BACK */ {
        &gChurchBackDoorClosedPatch,
        &gChurchBackDoorOpenPatch, 0x25, 0x02,
    },
    /* DOOR_CHURCH_CONFESSIONAL */ {
        &gChurchConfessionalDoorClosedPatch,
        &gChurchConfessionalDoorOpenPatch, 0x06, 0x02,
    },
    /* DOOR_FARMHOUSE_BATHROOM */ {
        &gFarmHouseBathroomDoorClosedPatch,
        &gFarmHouseBathroomDoorOpenPatch, 0x01, 0x02,
    },
    /* DOOR_HOT_SPRING_ENTRANCE */ {
        &gHotSpringEntranceDoorClosedPatch,
        &gHotSpringEntranceDoorOpenPatch, 0x69, 0x3E,
    },
};


MapPatchFlags::MapPatchFlags()
{
}

static inline bool IsDoorOpen(MapPatchFlags const & flags, u32 index)
{
    return index < MapPatchFlags::DOOR_COUNT && flags.value.test(index);
}

bool MapPatchFlags::IsClear(u32 index) const
{
    return !IsDoorOpen(*this, index);
}

EC FieldRenderPatchPlacement SelectMapDoorPatch(MapPatchFlags const & flags, u32 index, bool winter)
{
    bool open = IsDoorOpen(flags, index);

    if (open) {
        if (index == DOOR_HOT_SPRING_ENTRANCE && winter) {
            return FieldRenderPatchPlacement(
                &gHotSpringEntranceDoorWinterOpenPatch,
                gMapDoorPatches[index].tile_x, gMapDoorPatches[index].tile_y);
        }
        return FieldRenderPatchPlacement(gMapDoorPatches[index].open_patch,
            gMapDoorPatches[index].tile_x, gMapDoorPatches[index].tile_y);
    }
    if (index == DOOR_HOT_SPRING_ENTRANCE && winter) {
        return FieldRenderPatchPlacement(
            &gHotSpringEntranceDoorWinterClosedPatch,
            gMapDoorPatches[index].tile_x, gMapDoorPatches[index].tile_y);
    }
    return FieldRenderPatchPlacement(gMapDoorPatches[index].closed_patch,
        gMapDoorPatches[index].tile_x, gMapDoorPatches[index].tile_y);
}

void MapPatchFlags::Set(u32 index)
{
    if (index < MapPatchFlags::DOOR_COUNT)
        value.set(index);
}

void MapPatchFlags::Clear(u32 index)
{
    if (index < MapPatchFlags::DOOR_COUNT)
        value.reset(index);
}

void MapPatchFlags::ClearAll()
{
    value.reset();
}

extern char const gEventStateBadAlloc[] = "bad_alloc";
