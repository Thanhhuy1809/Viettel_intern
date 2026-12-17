#ifndef MYDEVICE_DRIVER_H
#define MYDEVICE_DRIVER_H

#include <stdint.h>
#include <stddef.h>

#define MYDEVICE_BASE          0x10020000UL

#define MYDEVICE_REG_A         0x00U
#define MYDEVICE_REG_B         0x04U
#define MYDEVICE_REG_CTRL      0x08U
#define MYDEVICE_REG_STATUS    0x0CU
#define MYDEVICE_REG_RESULT    0x10U

#define MYDEVICE_CTRL_START    (1U << 0)
#define MYDEVICE_STATUS_DONE   (1U << 0)

#define MYDEVICE_POLL_LIMIT    100000U

/* Low-level register access */
uint32_t mydevice_read_reg(uint32_t offset);
void mydevice_write_reg(uint32_t offset, uint32_t value);

/* Operand configuration */
void mydevice_set_operand_a(uint32_t value);
void mydevice_set_operand_b(uint32_t value);

uint32_t mydevice_get_operand_a(void);
uint32_t mydevice_get_operand_b(void);

/* Control */
void mydevice_start(void);
uint32_t mydevice_get_status(void);
int mydevice_is_done(void);
int mydevice_wait_done(uint32_t timeout);

/* Result */
uint32_t mydevice_get_result(void);

/* Complete addition operation */
int mydevice_execute(uint32_t a,
                     uint32_t b,
                     uint32_t *result);

#endif
