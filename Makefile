all:
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32izicsr -mabi=ilp32 -g -o0 -c boot.s -o out/boot.o
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32izicsr -mabi=ilp32 -g -o0 -c trap.s -o out/trap.o
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32izicsr -mabi=ilp32 -g -o0 -c main.c -o out/main.o
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32izicsr -mabi=ilp32 -g -T linker.ld out/boot.o out/trap.o out/main.o -o out/kernel.elf
