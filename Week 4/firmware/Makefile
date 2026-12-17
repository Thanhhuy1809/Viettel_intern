CROSS_COMPILE ?= riscv64-unknown-elf-

CC      = $(CROSS_COMPILE)gcc
OBJDUMP = $(CROSS_COMPILE)objdump
SIZE    = $(CROSS_COMPILE)size

TARGET = build/mmio_test.elf

CFLAGS = -march=rv64imac \
         -mabi=lp64 \
         -mcmodel=medany \
         -mno-relax \
         -ffreestanding \
         -fno-builtin \
         -fno-stack-protector \
         -O0 \
         -g \
         -Wall \
         -Wextra

LDFLAGS = -nostdlib \
          -nostartfiles \
          -static \
          -Wl,--build-id=none \
          -Wl,-Map=build/mmio_test.map \
          -T linker/linker.ld

INCLUDES = -Iinclude

SOURCES = startup/start.S \
          main.c \
          drivers/uart_driver.c \
          drivers/mydevice_driver.c \
          tests/test_framework.c \
          tests/test_mydevice.c

all: $(TARGET)

$(TARGET): $(SOURCES) linker/linker.ld
	mkdir -p build
	$(CC) $(CFLAGS) $(INCLUDES) $(SOURCES) $(LDFLAGS) -o $(TARGET)
	$(SIZE) $(TARGET)

disasm: $(TARGET)
	$(OBJDUMP) -d $(TARGET) > build/mmio_test.dis

clean:
	rm -f build/*.elf build/*.map build/*.dis

.PHONY: all clean disasm
