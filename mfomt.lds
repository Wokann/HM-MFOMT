OUTPUT_ARCH(arm)
ENTRY(_start)

MEMORY
{
    EWRAM (w!x) : ORIGIN = 0x02000000, LENGTH = 256K
    IWRAM (w!x) : ORIGIN = 0x03000000, LENGTH = 32K
    ROM   (rx)  : ORIGIN = 0x08000000, LENGTH = 32M
}

SECTIONS
{
    .text :
    {
        asm/rom1.o(.text);
    } > ROM

    .rodata :
    {
        asm/rom2.o(.rodata);
        src/item.o(.rodata);
        asm/after_items.o(.rodata);
        data/scripts/script_table.o(.rodata);
        asm/rom3.o(.rodata);
        src/reference_guide.o(.rodata);
        asm/after_guides.o(.rodata);
        data/scripts/scripts.o(.rodata);
        asm/rom4.o(.rodata);
    } > ROM
}
