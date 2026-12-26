ROOT_DIR := $(dir $(realpath $(firstword $(MAKEFILE_LIST))))..
#copied from google no clue how this works, .. at the end to bring back from build to root

all:
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32izicsr -mabi=ilp32 -g -o0 -c $(ROOT_DIR)/src/boot.s -o out/boot.o && \
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32izicsr -mabi=ilp32 -g -o0 -c $(ROOT_DIR)/src/trap.s -o out/trap.o && \
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32izicsr -mabi=ilp32 -g -o0 -c $(ROOT_DIR)/src/main.c -o out/main.o && \
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32izicsr -mabi=ilp32 -g -o0 -c $(ROOT_DIR)/src/uart.c -o out/uart.o 
	riscv64-unknown-elf-gcc -ffreestanding -nostdlib -march=rv32izicsr -mabi=ilp32 -g -T linker.ld out/boot.o out/trap.o \
		out/main.o out/uart.o -o out/kernel.elf
