OUTPUT_ARCH(riscv)
ENTRY(_start)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 128M
}

SECTIONS
{
    . = ORIGIN(RAM);

    .text :
    {
        KEEP(*(.text.init))
        *(.text .text.*)
    } > RAM

    . = ALIGN(8);

    .rodata :
    {
        *(.rodata .rodata.*)
        *(.srodata .srodata.*)
    } > RAM

    . = ALIGN(8);

    .data :
    {
        *(.data .data.*)
    } > RAM

    . = ALIGN(8);

    .sdata :
    {
        __global_pointer$ = . + 0x800;
        *(.sdata .sdata.*)
    } > RAM

    .bss (NOLOAD) :
    {
        . = ALIGN(8);

        __bss_start = .;

        *(.sbss .sbss.*)
        *(.bss .bss.*)
        *(COMMON)

        . = ALIGN(8);

        __bss_end = .;
    } > RAM

    . = ALIGN(16);

    _end = .;
    _stack_top = ORIGIN(RAM) + LENGTH(RAM);
}
