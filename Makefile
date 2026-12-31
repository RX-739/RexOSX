CC = clang
LD = ld.lld

CFLAGS = -target x86_64-unknown-none -ffreestanding -fno-stack-protector -mno-red-zone

KERNEL_SRC = src/kernel.c
KERNEL_OBJ = kernel.o
KERNEL = kernel

ISO_ROOT = iso_root
ISO = RexOSX.iso

$(KERNEL_OBJ): $(KERNEL_SRC)
	$(CC) $(CFLAGS) -c $(KERNEL_SRC) -o $(KERNEL_OBJ)

$(KERNEL): $(KERNEL_OBJ)
	$(LD) -T linker.ld -o $(KERNEL) $(KERNEL_OBJ)

.PHONY: iso run clean

iso: $(KERNEL)
	cp $(KERNEL) $(ISO_ROOT)/boot/kernel
	rm -f $(ISO)
	xorriso -as mkisofs -b boot/limine-bios-cd.bin -no-emul-boot -boot-load-size 4 -boot-info-table $(ISO_ROOT) -o $(ISO)
	./limine/limine bios-install $(ISO)

run: iso
	qemu-system-x86_64 -cdrom $(ISO)
