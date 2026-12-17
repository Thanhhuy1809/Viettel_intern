.section .text.init
.globl _start
.type _start, @function

_start:
    /* Initialize global pointer */
    .option push
    .option norelax
    la gp, __global_pointer$
    .option pop

    /* Initialize stack */
    la sp, _stack_top

    /* Clear BSS section */
    la t0, __bss_start
    la t1, __bss_end

clear_bss:
    bgeu t0, t1, bss_done
    sb zero, 0(t0)
    addi t0, t0, 1
    j clear_bss

bss_done:
    /* Call C main */
    call main

firmware_halt:
    wfi
    j firmware_halt

.size _start, .-_start
