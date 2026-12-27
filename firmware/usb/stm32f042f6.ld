
/* STM32F042F6: 32 KB flash, 6 KB RAM */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 32K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 6K
}

SECTIONS
{
    .isr_vector :
    {
        KEEP(*(.isr_vector*))
    } > FLASH

    .text :
    {
        *(.text*)

    } > FLASH

    .rodata :
    {
        *(.rodata*)
    } > FLASH

    .data : ALIGN(4)
    {
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;

    } > RAM AT> FLASH

    .bss : ALIGN(4)
    {
        _sbss = .;
        *(.bss*)
        . = ALIGN(4);
        _ebss = .;

    } > RAM

    /*
     * Linker-generated ARM/Thumb glue, veneers and IFUNC (.iplt) tables. Never needed on a Thumb-only
     * Cortex-M0, so these should always be empty and never loaded onto the chip.
     */
    .unused_empty 0 :
    {
        *(.glue_7)
        *(.glue_7t)
        *(.vfp11_veneer)
        *(.v4_bx)
        *(.iplt)
        *(.igot.plt)
        *(.rel.iplt)
    }

    /* Build attributes (CPU, instruction set). Never loaded onto the chip. */
    .ARM.attributes  0 : { *(.ARM.attributes) }

    /* Compiler version notes. Never loaded onto the chip. */
    .comment         0 : { *(.comment) }

    /* Debug info (-g). Never loaded onto the chip. */
    .debug_abbrev    0 : { *(.debug_abbrev) }
    .debug_aranges   0 : { *(.debug_aranges) }
    .debug_frame     0 : { *(.debug_frame) }
    .debug_info      0 : { *(.debug_info) }
    .debug_line      0 : { *(.debug_line) }
    .debug_line_str  0 : { *(.debug_line_str) }
    .debug_loclists  0 : { *(.debug_loclists) }
    .debug_rnglists  0 : { *(.debug_rnglists) }
    .debug_str       0 : { *(.debug_str) }
}

/* Initial stack pointer at the end of RAM, grows down*/
_estack = ORIGIN(RAM) + LENGTH(RAM);

/* Initial data location in flash that will be copied to RAM */
_sidata = LOADADDR(.data);

/* Define the entry point as the Reset_Handler defined by the CMSIS F0 Device library */
ENTRY(Reset_Handler)

ASSERT(ADDR(.isr_vector) == ORIGIN(FLASH), "vector table must be at the start of flash")
ASSERT(SIZEOF(.isr_vector) == 0xC0, "vector table missing or wrong size")
ASSERT(SIZEOF(.unused_empty) == 0, "Unused_empty section should be empty")
ASSERT(_ebss + 1K <= _estack, "less than 1 KB of RAM left for the stack")
ASSERT(_sidata % 4 == 0, "_sidata must be 4-byte aligned for the startup copy loop")
