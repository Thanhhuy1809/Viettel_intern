#ifndef HW_MISC_MYDEVICE_H
#define HW_MISC_MYDEVICE_H

#include "hw/core/sysbus.h"
#include "qom/object.h"

/* QOM device type */
#define TYPE_MYDEVICE "mydevice"

OBJECT_DECLARE_SIMPLE_TYPE(MyDeviceState, MYDEVICE)

/* MMIO register offsets */
#define MYDEVICE_REG_A       0x00
#define MYDEVICE_REG_B       0x04
#define MYDEVICE_REG_CTRL    0x08
#define MYDEVICE_REG_STATUS  0x0C
#define MYDEVICE_REG_RESULT  0x10

/* Control and status bits */
#define MYDEVICE_CTRL_START  (1U << 0)
#define MYDEVICE_STATUS_DONE (1U << 0)

/* MMIO region size */
#define MYDEVICE_MMIO_SIZE   0x1000

struct MyDeviceState {
    SysBusDevice parent_obj;

    MemoryRegion mmio;

    uint32_t reg_a;
    uint32_t reg_b;
    uint32_t reg_ctrl;
    uint32_t reg_status;
    uint32_t reg_result;
};

#endif
