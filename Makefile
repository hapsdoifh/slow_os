CC = riscv64-unknown-elf-gcc

CFLAGS = -march=rv32i_zicsr -mabi=ilp32 -nostdlib -g -Og

LDFLAGS = -T linker.ld

QEMU = qemu-system-riscv32
QEMU_FLAGS = -machine virt -m 512M -bios none -nographic

SRCS = boot.s main.c
TARGET = slow_os.elf

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $(TARGET) -lgcc

run: $(TARGET)
	$(QEMU) $(QEMU_FLAGS) -kernel $(TARGET)

clean:
	rm -f $(TARGET)
