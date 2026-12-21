#include "constants/doors.h"
#include "map_patch_flags.hh"
#include "field_render_rect_descriptors.hh"


extern char const gMapPatchFlagsBadAlloc[] = "bad_alloc";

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

extern char const gEventStateBadAlloc[] = "bad_alloc";
