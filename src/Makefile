myos.iso: myos.bin
	grub-mkrescue -o myos.iso isodir
myos.bin: boot.o kernel.o linker.ld
	i686-elf-gcc -T linker.ld -o myos.bin -ffreestanding -O2 -nostdlib boot.o kernel.o -lgcc
	cp myos.bin isodir/boot/myos.bin
boot.o: boot.s
	i686-elf-as boot.s -o boot.o
kernel.o: kernel_main.c
	i686-elf-gcc -c kernel_main.c -o kernel.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
clean:
	rm *.o *.bin *.iso
