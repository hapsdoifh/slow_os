
create qemu host:

qemu-system-riscv32 \
  -machine virt \
  -cpu rv32,c=false,mmu=true \
  -m 128M \
  -nographic \
  -bios none \
  -kernel <kernel>.elf

