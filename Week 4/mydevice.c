#include "qemu/osdep.h"
#include "hw/misc/mydevice.h"
#include "qemu/log.h"
#include "qemu/module.h"

/*
 * Read callback:
 * CPU reads a register through MMIO.
 */
static uint64_t mydevice_read(void *opaque,
                              hwaddr addr,
                              unsigned int size)
{
    MyDeviceState *s = opaque;

    if (size != 4) {
        qemu_log_mask(LOG_GUEST_ERROR,
                      "mydevice: invalid read size %u\n", size);
        return 0;
    }

    switch (addr) {
    case MYDEVICE_REG_A:
        return s->reg_a;

    case MYDEVICE_REG_B:
        return s->reg_b;

    case MYDEVICE_REG_CTRL:
        return s->reg_ctrl;

    case MYDEVICE_REG_STATUS:
        return s->reg_status;

    case MYDEVICE_REG_RESULT:
        return s->reg_result;

    default:
        qemu_log_mask(LOG_GUEST_ERROR,
                      "mydevice: invalid read offset 0x%" HWADDR_PRIx "\n",
                      addr);
        return 0;
    }
}

/*
 * Write callback:
 * CPU writes a register through MMIO.
 */
static void mydevice_write(void *opaque,
                           hwaddr addr,
                           uint64_t value,
                           unsigned int size)
{
    MyDeviceState *s = opaque;

    if (size != 4) {
        qemu_log_mask(LOG_GUEST_ERROR,
                      "mydevice: invalid write size %u\n", size);
        return;
    }

    switch (addr) {
    case MYDEVICE_REG_A:
        s->reg_a = (uint32_t)value;
        break;

    case MYDEVICE_REG_B:
        s->reg_b = (uint32_t)value;
        break;

    case MYDEVICE_REG_CTRL:
        s->reg_ctrl = (uint32_t)value;

        if (value & MYDEVICE_CTRL_START) {
            s->reg_status = 0;
            s->reg_result = s->reg_a + s->reg_b;
            s->reg_status |= MYDEVICE_STATUS_DONE;

            qemu_log_mask(LOG_TRACE,
                          "mydevice: %u + %u = %u\n",
                          s->reg_a, s->reg_b, s->reg_result);
        }
        break;

    case MYDEVICE_REG_STATUS:
    case MYDEVICE_REG_RESULT:
        qemu_log_mask(LOG_GUEST_ERROR,
                      "mydevice: register 0x%" HWADDR_PRIx
                      " is read-only\n", addr);
        break;

    default:
        qemu_log_mask(LOG_GUEST_ERROR,
                      "mydevice: invalid write offset 0x%" HWADDR_PRIx "\n",
                      addr);
        break;
    }
}

/* MMIO operation definition */
static const MemoryRegionOps mydevice_ops = {
    .read = mydevice_read,
    .write = mydevice_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid = {
        .min_access_size = 4,
        .max_access_size = 4,
    },
    .impl = {
        .min_access_size = 4,
        .max_access_size = 4,
    },
};

/* Reset device registers */
static void mydevice_reset(DeviceState *dev)
{
    MyDeviceState *s = MYDEVICE(dev);

    s->reg_a = 0;
    s->reg_b = 0;
    s->reg_ctrl = 0;
    s->reg_status = 0;
    s->reg_result = 0;
}

/* Initialize device */
static void mydevice_init(Object *obj)
{
    MyDeviceState *s = MYDEVICE(obj);

    memory_region_init_io(&s->mmio,
                          obj,
                          &mydevice_ops,
                          s,
                          TYPE_MYDEVICE,
                          MYDEVICE_MMIO_SIZE);

    sysbus_init_mmio(SYS_BUS_DEVICE(obj), &s->mmio);
}

/* QEMU device class */
static void mydevice_class_init(ObjectClass *klass, const void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);

    device_class_set_legacy_reset(dc, mydevice_reset);
}

/* Register device type */
static const TypeInfo mydevice_info = {
    .name = TYPE_MYDEVICE,
    .parent = TYPE_SYS_BUS_DEVICE,
    .instance_size = sizeof(MyDeviceState),
    .instance_init = mydevice_init,
    .class_init = mydevice_class_init,
};

static void mydevice_register_types(void)
{
    type_register_static(&mydevice_info);
}

type_init(mydevice_register_types)
