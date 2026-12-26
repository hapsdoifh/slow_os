
create qemu host:

    qemu-system-riscv32 \
      -machine virt \
      -cpu rv32,c=false,mmu=true \
      -m 128M \
      -nographic \
      -bios none \
      -kernel out/kernel.elf \
      -d int -D out/qemu.log

objdump decomp:

    qemu-system-riscv32 -bios none -machine virt -machine dumpdtb=virt.dtb -cpu rv32 -m 128M

decomp device tree:
    
    qemu-system-riscv32 -machine virt -machine dumpdtb=virt.dtb
    dtc -I dtb -O dts -o virt.dts virt.dtb
    
    then grep vert.dts for "serial" or "uart" or "periph" whichever needed
    compatible ns16550a

ld script:
    
    . means current offset
    ; only after assigment operations 
    can put __stack_start = .;
    make sure to align(N) normally N=4, 8 ,16 etc

GDB with QEMU:

    add: -s -S (-s for opening built in gdb stub, -S for freezing CPU)
    riscv32-unknown-elf-gdb kernel.elf
    (gdb) target remote :1234
    
    instructions:
        si (instrucitons)
        n (after reaching C env)
        b _start, b main
        c (continue)

Timer interrupts:
    
    several places:
    1 - MIE bit of MSTATUS : global enable
    2 - MIE register 
        MTIE (m timer interrupt enable) bit of MIE (m interrupt enable) : for enabling timer interrupt
    3 - MIP register
        MTIP bit of MIP : check if interrupt pending

    to clear interrupt just write new MTIMECMP which clears MTIP
