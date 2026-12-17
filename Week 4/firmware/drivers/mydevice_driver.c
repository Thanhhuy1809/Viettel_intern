#include "mydevice_driver.h"
#include "mmio.h"

uint32_t mydevice_read_reg(uint32_t offset)
{
    return mmio_read32(
        MYDEVICE_BASE + (uintptr_t)offset
    );
}

void mydevice_write_reg(uint32_t offset, uint32_t value)
{
    mmio_write32(
        MYDEVICE_BASE + (uintptr_t)offset,
        value
    );
}

/* Operand configuration */

void mydevice_set_operand_a(uint32_t value)
{
    mydevice_write_reg(MYDEVICE_REG_A, value);
}

void mydevice_set_operand_b(uint32_t value)
{
    mydevice_write_reg(MYDEVICE_REG_B, value);
}

uint32_t mydevice_get_operand_a(void)
{
    return mydevice_read_reg(MYDEVICE_REG_A);
}

uint32_t mydevice_get_operand_b(void)
{
    return mydevice_read_reg(MYDEVICE_REG_B);
}

/* Control */

void mydevice_start(void)
{
    mydevice_write_reg(
        MYDEVICE_REG_CTRL,
        MYDEVICE_CTRL_START
    );
}

uint32_t mydevice_get_status(void)
{
    return mydevice_read_reg(MYDEVICE_REG_STATUS);
}

int mydevice_is_done(void)
{
    return (
        mydevice_get_status() & MYDEVICE_STATUS_DONE
    ) != 0U;
}

int mydevice_wait_done(uint32_t timeout)
{
    while (timeout > 0U) {
        if (mydevice_is_done()) {
            return 0;
        }

        timeout--;
    }

    return -1;
}

/* Result */

uint32_t mydevice_get_result(void)
{
    return mydevice_read_reg(MYDEVICE_REG_RESULT);
}

/* Complete operation */

int mydevice_execute(uint32_t a,
                     uint32_t b,
                     uint32_t *result)
{
    if (result == (uint32_t *)0) {
        return -1;
    }

    mydevice_set_operand_a(a);
    mydevice_set_operand_b(b);

    mydevice_start();

    if (mydevice_wait_done(MYDEVICE_POLL_LIMIT) != 0) {
        return -2;
    }

    *result = mydevice_get_result();

    return 0;
}
