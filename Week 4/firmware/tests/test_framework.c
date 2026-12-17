#include "test_framework.h"
#include "uart_driver.h"

static unsigned int total_tests;
static unsigned int passed_tests;
static unsigned int failed_tests;

void test_begin(const char *title)
{
    total_tests = 0;
    passed_tests = 0;
    failed_tests = 0;

    uart_puts("\n");
    uart_puts("========================================\n");
    uart_puts(title);
    uart_puts("\n");
    uart_puts("========================================\n");
}

void test_check(const char *name, int passed)
{
    total_tests++;

    if (passed) {
        passed_tests++;
        uart_puts("[PASS] ");
    } else {
        failed_tests++;
        uart_puts("[FAIL] ");
    }

    uart_puts(name);
    uart_puts("\n");
}

int test_summary(void)
{
    uart_puts("\n========================================\n");
    uart_puts("         VERIFICATION SUMMARY\n");
    uart_puts("========================================\n");

    uart_puts("Total tests : ");
    uart_put_dec(total_tests);
    uart_puts("\n");

    uart_puts("Passed      : ");
    uart_put_dec(passed_tests);
    uart_puts("\n");

    uart_puts("Failed      : ");
    uart_put_dec(failed_tests);
    uart_puts("\n");

    if (failed_tests == 0U) {
        uart_puts("\nALL MYDEVICE TESTS PASSED!\n");
    } else {
        uart_puts("\nMYDEVICE TESTS FAILED!\n");
    }

    uart_puts("========================================\n");

    return (int)failed_tests;
}
