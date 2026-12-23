all:
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32i -mabi=ilp32 -c boot.s -o out/boot.o
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32i -mabi=ilp32 -c main.c -o out/main.o
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32i -mabi=ilp32 -T linker.ld out/boot.o out/main.o -o out/kernel.elf
