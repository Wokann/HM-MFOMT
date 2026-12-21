    .section .rodata
    .balign 4
.ifdef REGION_JP
    .word gText_HorseRace_TicketDPadUpDown
    .word gText_HorseRace_TicketSelectHorse
    .word gText_HorseRace_TicketDPadLeftRight
    .word gText_HorseRace_TicketChangeQuantity
    .word gText_HorseRace_TicketLRButtons
    .word gText_HorseRace_TicketChangeQuantityByTen
    .word gText_HorseRace_TicketChangeQuantityByTen_2
    .word gText_HorseRace_TicketMoveCursorToConfirm
    .word gText_HorseRace_TicketBuy
    .word gText_HorseRace_TicketCancel
    .incbin "baserom_jp.gba", 0x103C10, 0x103C20 - 0x103C10
.else
    .word gText_HorseRace_TicketDPadUpDown
    .word gText_HorseRace_TicketSelectHorse
    .word gText_HorseRace_TicketDPadLeftRight
    .word gText_HorseRace_TicketChangeQuantity
    .word gText_HorseRace_TicketLRButtons
    .word gText_HorseRace_TicketChangeQuantityByTen
    .word gText_HorseRace_TicketChangeQuantityByTen_2
    .word gText_HorseRace_TicketMoveCursorToConfirm
    .word gText_HorseRace_TicketBuy
    .word gText_HorseRace_TicketCancel
    .incbin "baserom_us.gba", 0x103C44, 0x103C54 - 0x103C44
.endif
