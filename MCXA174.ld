/*
 * MCXA174VLH linker script for the LED bring-up example.
 * Flash: user flash only, 0x0..0x3DFFF (248K). 0x3E000..0x3FFFF is
 * CMPA — never place code/data there and never erase/program it.
 * SRAM: main 48K at 0x20000000 (SRAMX0/X1 8K each unused here).
 */
ENTRY(Reset_Handler)

_estack = 0x2000C000;   /* top of main SRAM (48K) */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 0x3E000  /* 248K user flash */
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 0xC000   /* 48K */
}

SECTIONS
{
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    .text :
    {
        . = ALIGN(4);
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    .ARM.extab : { *(.ARM.extab*) } > FLASH
    .ARM.exidx : { *(.ARM.exidx*) } > FLASH

    _sidata = LOADADDR(.data);
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM AT> FLASH

    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > SRAM

    /DISCARD/ : { *(.note*) *(.comment*) }
}
