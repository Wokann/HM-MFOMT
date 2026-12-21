    .section .rodata
    .balign 4
.ifdef REGION_JP
    .word gText_Carpenter_Lumber
    .incbin "baserom_jp.gba", 0x10856C, 0x10857C - 0x10856C
    .word gText_Carpenter_GoldenLumber
    .incbin "baserom_jp.gba", 0x108580, 0x108590 - 0x108580
    .word gText_Carpenter_HouseExtension
    .incbin "baserom_jp.gba", 0x108594, 0x1085A0 - 0x108594
    .word gText_Carpenter_HouseExtensionFirstCost
    .word gText_Carpenter_HouseExtension
    .incbin "baserom_jp.gba", 0x1085A8, 0x1085B4 - 0x1085A8
    .word gText_Carpenter_HouseExtensionSecondCost
    .word gText_Carpenter_AddBathtub
    .incbin "baserom_jp.gba", 0x1085BC, 0x1085C8 - 0x1085BC
    .word gText_Carpenter_BathtubCost
    .word gText_Carpenter_ExpandChickenCoop
    .incbin "baserom_jp.gba", 0x1085D0, 0x1085DC - 0x1085D0
    .word gText_Carpenter_ChickenCoopCost
    .word gText_Carpenter_ExpandBarn
    .incbin "baserom_jp.gba", 0x1085E4, 0x1085F0 - 0x1085E4
    .word gText_Carpenter_BarnCost
    .word gText_Carpenter_BuildVacationHouse
    .incbin "baserom_jp.gba", 0x1085F8, 0x108604 - 0x1085F8
    .word gText_SceneCarpenterShop1_13
    .word gText_Carpenter_RemodelWindow
    .incbin "baserom_jp.gba", 0x10860C, 0x108618 - 0x10860C
    .word gText_Carpenter_Rebuild
    .word gText_Carpenter_RemodelDoghouse
    .incbin "baserom_jp.gba", 0x108620, 0x10862C - 0x108620
    .word gText_Carpenter_Rebuild
    .word gText_Carpenter_RemodelMailbox
    .incbin "baserom_jp.gba", 0x108634, 0x108640 - 0x108634
    .word gText_Carpenter_Rebuild
    .word gText_Carpenter_SquareWindowWithShutters
    .incbin "baserom_jp.gba", 0x108648, 0x108654 - 0x108648
    .word gText_Carpenter_WindowCost
    .word gText_Carpenter_SquareWindowWithoutShutters
    .incbin "baserom_jp.gba", 0x10865C, 0x108668 - 0x10865C
    .word gText_Carpenter_WindowCost
    .word gText_Carpenter_RoundWindow
    .incbin "baserom_jp.gba", 0x108670, 0x10867C - 0x108670
    .word gText_Carpenter_WindowCost
    .word gText_Carpenter_RedDoghouse
    .incbin "baserom_jp.gba", 0x108684, 0x108690 - 0x108684
    .word gText_Carpenter_DoghouseCost
    .word gText_Carpenter_BlueDoghouse
    .incbin "baserom_jp.gba", 0x108698, 0x1086A4 - 0x108698
    .word gText_Carpenter_DoghouseCost
    .word gText_Carpenter_StrangeDoghouse
    .incbin "baserom_jp.gba", 0x1086AC, 0x1086B8 - 0x1086AC
    .word gText_Carpenter_DoghouseCost
    .word gText_Carpenter_RedMailbox
    .incbin "baserom_jp.gba", 0x1086C0, 0x1086CC - 0x1086C0
    .word gText_Carpenter_MailboxCost
    .word gText_Carpenter_BlueMailbox
    .incbin "baserom_jp.gba", 0x1086D4, 0x1086E0 - 0x1086D4
    .word gText_Carpenter_MailboxCost
    .word gText_Carpenter_StrangeMailbox
    .incbin "baserom_jp.gba", 0x1086E8, 0x1086F4 - 0x1086E8
    .word gText_Carpenter_MailboxCost
.else
    .word gText_Carpenter_Lumber
    .incbin "baserom_us.gba", 0x1083CC, 0x1083DC - 0x1083CC
    .word gText_Carpenter_GoldenLumber
    .incbin "baserom_us.gba", 0x1083E0, 0x1083F0 - 0x1083E0
    .word gText_Carpenter_HouseExtension
    .incbin "baserom_us.gba", 0x1083F4, 0x108400 - 0x1083F4
    .word gText_Carpenter_HouseExtensionFirstCost
    .word gText_Carpenter_HouseExtension
    .incbin "baserom_us.gba", 0x108408, 0x108414 - 0x108408
    .word gText_Carpenter_HouseExtensionSecondCost
    .word gText_Carpenter_AddBathtub
    .incbin "baserom_us.gba", 0x10841C, 0x108428 - 0x10841C
    .word gText_Carpenter_BathtubCost
    .word gText_Carpenter_ExpandChickenCoop
    .incbin "baserom_us.gba", 0x108430, 0x10843C - 0x108430
    .word gText_SceneCarpenterShop_ChickenCoopDescription
    .word gText_Carpenter_ExpandBarn
    .incbin "baserom_us.gba", 0x108444, 0x108450 - 0x108444
    .word gText_Carpenter_BarnCost
    .word gText_Carpenter_BuildVacationHouse
    .incbin "baserom_us.gba", 0x108458, 0x108464 - 0x108458
    .word gText_Carpenter_VacationHouseCost
    .word gText_Carpenter_RemodelWindow
    .incbin "baserom_us.gba", 0x10846C, 0x108478 - 0x10846C
    .word gText_Carpenter_Rebuild
    .word gText_Carpenter_RemodelDoghouse
    .incbin "baserom_us.gba", 0x108480, 0x10848C - 0x108480
    .word gText_Carpenter_Rebuild
    .word gText_Carpenter_RemodelMailbox
    .incbin "baserom_us.gba", 0x108494, 0x1084A0 - 0x108494
    .word gText_Carpenter_Rebuild
    .word gText_Carpenter_SquareWindowWithShutters
    .incbin "baserom_us.gba", 0x1084A8, 0x1084B4 - 0x1084A8
    .word gText_Carpenter_WindowCost
    .word gText_Carpenter_SquareWindowWithoutShutters
    .incbin "baserom_us.gba", 0x1084BC, 0x1084C8 - 0x1084BC
    .word gText_Carpenter_WindowCost
    .word gText_Carpenter_RoundWindow
    .incbin "baserom_us.gba", 0x1084D0, 0x1084DC - 0x1084D0
    .word gText_Carpenter_WindowCost
    .word gText_Carpenter_RedDoghouse
    .incbin "baserom_us.gba", 0x1084E4, 0x1084F0 - 0x1084E4
    .word gText_Carpenter_DoghouseCost
    .word gText_Carpenter_BlueDoghouse
    .incbin "baserom_us.gba", 0x1084F8, 0x108504 - 0x1084F8
    .word gText_Carpenter_DoghouseCost
    .word gText_Carpenter_StrangeDoghouse
    .incbin "baserom_us.gba", 0x10850C, 0x108518 - 0x10850C
    .word gText_Carpenter_DoghouseCost
    .word gText_Carpenter_RedMailbox
    .incbin "baserom_us.gba", 0x108520, 0x10852C - 0x108520
    .word gText_Carpenter_MailboxCost
    .word gText_Carpenter_BlueMailbox
    .incbin "baserom_us.gba", 0x108534, 0x108540 - 0x108534
    .word gText_Carpenter_MailboxCost
    .word gText_Carpenter_StrangeMailbox
    .incbin "baserom_us.gba", 0x108548, 0x108554 - 0x108548
    .word gText_Carpenter_MailboxCost
.endif
