#include "constants/doors.h"
#include <bitset>
#include "map_patch_flags.hh"
#include "field_render_rect_descriptors.hh"
#include "generated/maps/doors.h"


MapDoorPatch const gMapDoorPatches[MapPatchFlags::DOOR_COUNT] = {
    /* DOOR_AJA_WINERY_MANNA_ROOM */ {
        &gAjaWineryMannaRoomDoorClosedPatch,
        &gAjaWineryMannaRoomDoorOpenPatch, DOOR_AJA_WINERY_MANNA_ROOM_ORIGIN,
    },
    /* DOOR_INN_BACK_ROOM */ {
        &gInnBackRoomDoorClosedPatch,
        &gInnBackRoomDoorOpenPatch, DOOR_INN_BACK_ROOM_ORIGIN,
    },
    /* DOOR_INN_DOUG_ROOM */ {
        &gInnDougRoomDoorClosedPatch,
        &gInnDougRoomDoorOpenPatch, DOOR_INN_DOUG_ROOM_ORIGIN,
    },
    /* DOOR_INN_ANN_ROOM */ {
        &gInnAnnRoomDoorClosedPatch,
        &gInnAnnRoomDoorOpenPatch, DOOR_INN_ANN_ROOM_ORIGIN,
    },
    /* DOOR_INN_2F_EAST */ {
        &gInn2FEastDoorClosedPatch,
        &gInn2FEastDoorOpenPatch, DOOR_INN_2F_EAST_ORIGIN,
    },
    /* DOOR_INN_2F_WEST */ {
        &gInn2FWestDoorClosedPatch,
        &gInn2FWestDoorOpenPatch, DOOR_INN_2F_WEST_ORIGIN,
    },
    /* DOOR_CLINIC_ELLI_ROOM */ {
        &gClinicElliRoomDoorClosedPatch,
        &gClinicElliRoomDoorOpenPatch, DOOR_CLINIC_ELLI_ROOM_ORIGIN,
    },
    /* DOOR_CLINIC_DOCTOR_ROOM */ {
        &gClinicDoctorRoomDoorClosedPatch,
        &gClinicDoctorRoomDoorOpenPatch, DOOR_CLINIC_DOCTOR_ROOM_ORIGIN,
    },
    /* DOOR_SAIBARA_PRIVATE_ROOM */ {
        &gSaibaraPrivateRoomDoorClosedPatch,
        &gSaibaraPrivateRoomDoorOpenPatch, DOOR_SAIBARA_PRIVATE_ROOM_ORIGIN,
    },
    /* DOOR_SUPERMARKET_BACK_ROOM */ {
        &gSupermarketBackRoomDoorClosedPatch,
        &gSupermarketBackRoomDoorOpenPatch, DOOR_SUPERMARKET_BACK_ROOM_ORIGIN,
    },
    /* DOOR_CHURCH_BACK */ {
        &gChurchBackDoorClosedPatch,
        &gChurchBackDoorOpenPatch, DOOR_CHURCH_BACK_ORIGIN,
    },
    /* DOOR_CHURCH_CONFESSIONAL */ {
        &gChurchConfessionalDoorClosedPatch,
        &gChurchConfessionalDoorOpenPatch, DOOR_CHURCH_CONFESSIONAL_ORIGIN,
    },
    /* DOOR_FARMHOUSE_BATHROOM */ {
        &gFarmHouseBathroomDoorClosedPatch,
        &gFarmHouseBathroomDoorOpenPatch, DOOR_FARMHOUSE_BATHROOM_ORIGIN,
    },
    /* DOOR_HOT_SPRING_ENTRANCE */ {
        &gHotSpringEntranceDoorClosedPatch,
        &gHotSpringEntranceDoorOpenPatch, DOOR_HOT_SPRING_ENTRANCE_ORIGIN,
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
