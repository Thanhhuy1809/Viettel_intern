#ifndef MMIO_H
#define MMIO_H

#include <stdint.h>
#include <stddef.h>

static inline uint32_t mmio_read32(uintptr_t address)
{
    uint32_t value;

    __asm__ volatile ("fence iorw, iorw" ::: "memory");

    value = *(volatile uint32_t *)address;

    __asm__ volatile ("fence iorw, iorw" ::: "memory");

    return value;
}

static inline void mmio_write32(uintptr_t address, uint32_t value)
{
    __asm__ volatile ("fence iorw, iorw" ::: "memory");

    *(volatile uint32_t *)address = value;

    __asm__ volatile ("fence iorw, iorw" ::: "memory");
}

#endif
