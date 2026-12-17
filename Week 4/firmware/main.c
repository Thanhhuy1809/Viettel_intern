#include "uart_driver.h"
#include "test_framework.h"

void run_mydevice_tests(void);

int main(void)
{
    test_begin("CUSTOM MMIO DEVICE VERIFICATION - INTERN B");

    run_mydevice_tests();

    test_summary();

    uart_puts("\nFirmware execution completed.\n");

    while (1) {
        __asm__ volatile ("wfi");
    }

    return 0;
}
