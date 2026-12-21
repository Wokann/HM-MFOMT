    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x10DE6C, 0x10FD18 - 0x10DE6C
    .global gFarmHouseBathroomDoorOpenPatch
gFarmHouseBathroomDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x10FD18, 0x10FD30 - 0x10FD18
    .global gFarmHouseBathroomDoorClosedPatch
gFarmHouseBathroomDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x10FD30, 0x10FF40 - 0x10FD30
    .global gAjaWineryMannaRoomDoorClosedPatch
gAjaWineryMannaRoomDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x10FF40, 0x10FF58 - 0x10FF40
    .global gAjaWineryMannaRoomDoorOpenPatch
gAjaWineryMannaRoomDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x10FF58, 0x10FF70 - 0x10FF58
    .global gInnBackRoomDoorClosedPatch
gInnBackRoomDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x10FF70, 0x10FF88 - 0x10FF70
    .global gInnBackRoomDoorOpenPatch
gInnBackRoomDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x10FF88, 0x10FFA0 - 0x10FF88
    .global gInnDougRoomDoorClosedPatch
gInnDougRoomDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x10FFA0, 0x10FFB8 - 0x10FFA0
    .global gInnDougRoomDoorOpenPatch
gInnDougRoomDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x10FFB8, 0x10FFD0 - 0x10FFB8
    .global gInnAnnRoomDoorClosedPatch
gInnAnnRoomDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x10FFD0, 0x10FFE8 - 0x10FFD0
    .global gInnAnnRoomDoorOpenPatch
gInnAnnRoomDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x10FFE8, 0x110000 - 0x10FFE8
    .global gInn2FEastDoorClosedPatch
gInn2FEastDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x110000, 0x110018 - 0x110000
    .global gInn2FEastDoorOpenPatch
gInn2FEastDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x110018, 0x110030 - 0x110018
    .global gInn2FWestDoorClosedPatch
gInn2FWestDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x110030, 0x110048 - 0x110030
    .global gInn2FWestDoorOpenPatch
gInn2FWestDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x110048, 0x110060 - 0x110048
    .global gClinicElliRoomDoorClosedPatch
gClinicElliRoomDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x110060, 0x110078 - 0x110060
    .global gClinicElliRoomDoorOpenPatch
gClinicElliRoomDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x110078, 0x110090 - 0x110078
    .global gClinicDoctorRoomDoorClosedPatch
gClinicDoctorRoomDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x110090, 0x1100A8 - 0x110090
    .global gClinicDoctorRoomDoorOpenPatch
gClinicDoctorRoomDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x1100A8, 0x1100C0 - 0x1100A8
    .global gChurchBackDoorClosedPatch
gChurchBackDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x1100C0, 0x1100D8 - 0x1100C0
    .global gChurchBackDoorOpenPatch
gChurchBackDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x1100D8, 0x1100F0 - 0x1100D8
    .global gChurchConfessionalDoorClosedPatch
gChurchConfessionalDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x1100F0, 0x110108 - 0x1100F0
    .global gChurchConfessionalDoorOpenPatch
gChurchConfessionalDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x110108, 0x110120 - 0x110108
    .global gSaibaraPrivateRoomDoorClosedPatch
gSaibaraPrivateRoomDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x110120, 0x110138 - 0x110120
    .global gSaibaraPrivateRoomDoorOpenPatch
gSaibaraPrivateRoomDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x110138, 0x110150 - 0x110138
    .global gSupermarketBackRoomDoorClosedPatch
gSupermarketBackRoomDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x110150, 0x110168 - 0x110150
    .global gSupermarketBackRoomDoorOpenPatch
gSupermarketBackRoomDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x110168, 0x110180 - 0x110168
    .global gHotSpringEntranceDoorClosedPatch
gHotSpringEntranceDoorClosedPatch:
    .incbin "baserom_jp.gba", 0x110180, 0x110198 - 0x110180
    .global gHotSpringEntranceDoorOpenPatch
gHotSpringEntranceDoorOpenPatch:
    .incbin "baserom_jp.gba", 0x110198, 0x1101B0 - 0x110198
    .global gHotSpringEntranceDoorWinterClosedPatch
gHotSpringEntranceDoorWinterClosedPatch:
    .incbin "baserom_jp.gba", 0x1101B0, 0x1101C8 - 0x1101B0
    .global gHotSpringEntranceDoorWinterOpenPatch
gHotSpringEntranceDoorWinterOpenPatch:
    .incbin "baserom_jp.gba", 0x1101C8, 0x1106D4 - 0x1101C8
.else
    .incbin "baserom_us.gba", 0x10DB1C, 0x10F9C8 - 0x10DB1C
    .global gFarmHouseBathroomDoorOpenPatch
gFarmHouseBathroomDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10F9C8, 0x10F9E0 - 0x10F9C8
    .global gFarmHouseBathroomDoorClosedPatch
gFarmHouseBathroomDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10F9E0, 0x10FBF0 - 0x10F9E0
    .global gAjaWineryMannaRoomDoorClosedPatch
gAjaWineryMannaRoomDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FBF0, 0x10FC08 - 0x10FBF0
    .global gAjaWineryMannaRoomDoorOpenPatch
gAjaWineryMannaRoomDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FC08, 0x10FC20 - 0x10FC08
    .global gInnBackRoomDoorClosedPatch
gInnBackRoomDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FC20, 0x10FC38 - 0x10FC20
    .global gInnBackRoomDoorOpenPatch
gInnBackRoomDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FC38, 0x10FC50 - 0x10FC38
    .global gInnDougRoomDoorClosedPatch
gInnDougRoomDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FC50, 0x10FC68 - 0x10FC50
    .global gInnDougRoomDoorOpenPatch
gInnDougRoomDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FC68, 0x10FC80 - 0x10FC68
    .global gInnAnnRoomDoorClosedPatch
gInnAnnRoomDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FC80, 0x10FC98 - 0x10FC80
    .global gInnAnnRoomDoorOpenPatch
gInnAnnRoomDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FC98, 0x10FCB0 - 0x10FC98
    .global gInn2FEastDoorClosedPatch
gInn2FEastDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FCB0, 0x10FCC8 - 0x10FCB0
    .global gInn2FEastDoorOpenPatch
gInn2FEastDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FCC8, 0x10FCE0 - 0x10FCC8
    .global gInn2FWestDoorClosedPatch
gInn2FWestDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FCE0, 0x10FCF8 - 0x10FCE0
    .global gInn2FWestDoorOpenPatch
gInn2FWestDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FCF8, 0x10FD10 - 0x10FCF8
    .global gClinicElliRoomDoorClosedPatch
gClinicElliRoomDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FD10, 0x10FD28 - 0x10FD10
    .global gClinicElliRoomDoorOpenPatch
gClinicElliRoomDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FD28, 0x10FD40 - 0x10FD28
    .global gClinicDoctorRoomDoorClosedPatch
gClinicDoctorRoomDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FD40, 0x10FD58 - 0x10FD40
    .global gClinicDoctorRoomDoorOpenPatch
gClinicDoctorRoomDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FD58, 0x10FD70 - 0x10FD58
    .global gChurchBackDoorClosedPatch
gChurchBackDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FD70, 0x10FD88 - 0x10FD70
    .global gChurchBackDoorOpenPatch
gChurchBackDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FD88, 0x10FDA0 - 0x10FD88
    .global gChurchConfessionalDoorClosedPatch
gChurchConfessionalDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FDA0, 0x10FDB8 - 0x10FDA0
    .global gChurchConfessionalDoorOpenPatch
gChurchConfessionalDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FDB8, 0x10FDD0 - 0x10FDB8
    .global gSaibaraPrivateRoomDoorClosedPatch
gSaibaraPrivateRoomDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FDD0, 0x10FDE8 - 0x10FDD0
    .global gSaibaraPrivateRoomDoorOpenPatch
gSaibaraPrivateRoomDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FDE8, 0x10FE00 - 0x10FDE8
    .global gSupermarketBackRoomDoorClosedPatch
gSupermarketBackRoomDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FE00, 0x10FE18 - 0x10FE00
    .global gSupermarketBackRoomDoorOpenPatch
gSupermarketBackRoomDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FE18, 0x10FE30 - 0x10FE18
    .global gHotSpringEntranceDoorClosedPatch
gHotSpringEntranceDoorClosedPatch:
    .incbin "baserom_us.gba", 0x10FE30, 0x10FE48 - 0x10FE30
    .global gHotSpringEntranceDoorOpenPatch
gHotSpringEntranceDoorOpenPatch:
    .incbin "baserom_us.gba", 0x10FE48, 0x10FE60 - 0x10FE48
    .global gHotSpringEntranceDoorWinterClosedPatch
gHotSpringEntranceDoorWinterClosedPatch:
    .incbin "baserom_us.gba", 0x10FE60, 0x10FE78 - 0x10FE60
    .global gHotSpringEntranceDoorWinterOpenPatch
gHotSpringEntranceDoorWinterOpenPatch:
    .incbin "baserom_us.gba", 0x10FE78, 0x110384 - 0x10FE78
.endif
