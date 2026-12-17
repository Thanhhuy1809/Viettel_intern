#include <stdint.h>

#include "mydevice_driver.h"
#include "test_framework.h"
#include "uart_driver.h"

/*
 * TC01: Check reset register values.
 * This test must run before other tests write registers.
 */
static void test_reset_registers(void)
{
    int ok =
        mydevice_read_reg(MYDEVICE_REG_A) == 0U &&
        mydevice_read_reg(MYDEVICE_REG_B) == 0U &&
        mydevice_read_reg(MYDEVICE_REG_CTRL) == 0U &&
        mydevice_read_reg(MYDEVICE_REG_STATUS) == 0U &&
        mydevice_read_reg(MYDEVICE_REG_RESULT) == 0U;

    test_check("TC01 - Register reset values", ok);
}

/*
 * TC02: REG_A read/write.
 */
static void test_register_a(void)
{
    static const uint32_t patterns[] = {
        0x00000000U,
        0xFFFFFFFFU,
        0x12345678U,
        0xAAAAAAAAU
    };

    int ok = 1;

    for (unsigned int i = 0;
         i < sizeof(patterns) / sizeof(patterns[0]);
         i++) {

        mydevice_set_operand_a(patterns[i]);

        if (mydevice_get_operand_a() != patterns[i]) {
            ok = 0;
        }
    }

    test_check("TC02 - REG_A read/write", ok);
}

/*
 * TC03: REG_B read/write.
 */
static void test_register_b(void)
{
    static const uint32_t patterns[] = {
        0x00000000U,
        0xFFFFFFFFU,
        0x0BADF00DU,
        0x55555555U
    };

    int ok = 1;

    for (unsigned int i = 0;
         i < sizeof(patterns) / sizeof(patterns[0]);
         i++) {

        mydevice_set_operand_b(patterns[i]);

        if (mydevice_get_operand_b() != patterns[i]) {
            ok = 0;
        }
    }

    test_check("TC03 - REG_B read/write", ok);
}

/*
 * TC04: Write REG_CTRL without START.
 * Bit 0 is deliberately cleared.
 */
static void test_ctrl_without_start(void)
{
    const uint32_t value = 0xA5A5A5A4U;

    mydevice_write_reg(MYDEVICE_REG_CTRL, value);

    test_check(
        "TC04 - REG_CTRL write without START",
        mydevice_read_reg(MYDEVICE_REG_CTRL) == value
    );
}

/*
 * Helper for arithmetic tests.
 */
static void test_add_case(const char *name,
                          uint32_t a,
                          uint32_t b,
                          uint32_t expected)
{
    uint32_t result = 0U;

    int rc = mydevice_execute(a, b, &result);

    int ok =
        rc == 0 &&
        result == expected &&
        mydevice_is_done();

    if (!ok) {
        uart_puts("       A=");
        uart_put_hex32(a);

        uart_puts(" B=");
        uart_put_hex32(b);

        uart_puts(" Expected=");
        uart_put_hex32(expected);

        uart_puts(" Actual=");
        uart_put_hex32(result);

        uart_puts("\n");
    }

    test_check(name, ok);
}

/*
 * Group B: Arithmetic tests.
 */

static void test_addition_normal(void)
{
    test_add_case("TC05 - 19 + 23 = 42",
                  19U, 23U, 42U);
}

static void test_addition_zero(void)
{
    test_add_case("TC06 - 0 + 0 = 0",
                  0U, 0U, 0U);
}

static void test_addition_zero_positive(void)
{
    test_add_case("TC07 - 0 + 100 = 100",
                  0U, 100U, 100U);
}

static void test_addition_positive_zero(void)
{
    test_add_case("TC08 - 100 + 0 = 100",
                  100U, 0U, 100U);
}

static void test_addition_one(void)
{
    test_add_case("TC09 - 1 + 1 = 2",
                  1U, 1U, 2U);
}

static void test_addition_boundary(void)
{
    test_add_case("TC10 - 0x7FFFFFFF + 1",
                  0x7FFFFFFFU,
                  1U,
                  0x80000000U);
}

static void test_addition_overflow(void)
{
    test_add_case("TC11 - 0xFFFFFFFF + 1",
                  0xFFFFFFFFU,
                  1U,
                  0U);
}

static void test_addition_maximum(void)
{
    test_add_case("TC12 - MAX + MAX",
                  0xFFFFFFFFU,
                  0xFFFFFFFFU,
                  0xFFFFFFFEU);
}

/*
 * TC13: Check DONE after START.
 */
static void test_start_done(void)
{
    mydevice_set_operand_a(30U);
    mydevice_set_operand_b(20U);

    mydevice_start();

    int ok =
        mydevice_is_done() &&
        mydevice_get_result() == 50U;

    test_check("TC13 - START triggers DONE", ok);
}

/*
 * TC14: Multiple operations in sequence.
 */
static void test_consecutive_operations(void)
{
    const uint32_t input_a[] = { 1U, 10U, 100U };
    const uint32_t input_b[] = { 2U, 20U, 200U };
    const uint32_t expected[] = { 3U, 30U, 300U };

    int ok = 1;

    for (unsigned int i = 0; i < 3U; i++) {
        uint32_t result = 0U;

        if (mydevice_execute(
                input_a[i],
                input_b[i],
                &result) != 0 ||
            result != expected[i]) {
            ok = 0;
        }
    }

    test_check("TC14 - Consecutive operations", ok);
}

/*
 * TC15: Update operands and verify new result.
 */
static void test_operand_update(void)
{
    uint32_t first = 0U;
    uint32_t second = 0U;

    int rc1 = mydevice_execute(3U, 4U, &first);
    int rc2 = mydevice_execute(10U, 20U, &second);

    int ok =
        rc1 == 0 &&
        rc2 == 0 &&
        first == 7U &&
        second == 30U &&
        mydevice_get_result() == 30U;

    test_check("TC15 - Operand update", ok);
}

/*
 * TC16: STATUS and RESULT are read-only.
 * QEMU is expected to print guest-error messages.
 */
static void test_read_only_registers(void)
{
    uint32_t result = 0U;

    mydevice_execute(9U, 11U, &result);

    uint32_t old_status = mydevice_get_status();
    uint32_t old_result = mydevice_get_result();

    mydevice_write_reg(
        MYDEVICE_REG_STATUS,
        0xA5A5A5A5U
    );

    mydevice_write_reg(
        MYDEVICE_REG_RESULT,
        0x5A5A5A5AU
    );

    int ok =
        mydevice_get_status() == old_status &&
        mydevice_get_result() == old_result;

    test_check("TC16 - STATUS/RESULT read-only", ok);
}

/*
 * TC17: Invalid register offset read.
 * Offset 0x14 is inside the device's 0x1000-byte region,
 * but it is not a defined register.
 * Device model returns zero and logs guest-error.
 */
static void test_invalid_offset_read(void)
{
    uint32_t value = mydevice_read_reg(0x14U);

    test_check("TC17 - Invalid register read", value == 0U);
}

/*
 * TC18: Invalid register offset write.
 * Device model ignores the write and logs guest-error.
 */
static void test_invalid_offset_write(void)
{
    mydevice_write_reg(0x14U, 0x12345678U);

    uint32_t value = mydevice_read_reg(0x14U);

    test_check("TC18 - Invalid register write", value == 0U);
}

/*
 * Run all MyDevice tests.
 */
void run_mydevice_tests(void)
{
    uart_puts("\n[GROUP A] REGISTER TESTS\n");

    test_reset_registers();
    test_register_a();
    test_register_b();
    test_ctrl_without_start();

    uart_puts("\n[GROUP B] ARITHMETIC TESTS\n");

    test_addition_normal();
    test_addition_zero();
    test_addition_zero_positive();
    test_addition_positive_zero();
    test_addition_one();
    test_addition_boundary();
    test_addition_overflow();
    test_addition_maximum();

    uart_puts("\n[GROUP C] CONTROL TESTS\n");

    test_start_done();
    test_consecutive_operations();
    test_operand_update();

    uart_puts("\n[GROUP D] ACCESS PERMISSION TESTS\n");

    test_read_only_registers();

    uart_puts("\n[GROUP E] INVALID ACCESS TESTS\n");

    test_invalid_offset_read();
    test_invalid_offset_write();
}
