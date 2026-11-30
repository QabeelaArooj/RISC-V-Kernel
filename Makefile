
CC = riscv64-unknown-elf-gcc

CFLAGS = -march=rv64imac -mabi=lp64 \
         -mcmodel=medany -ffreestanding \
         -fno-builtin -nostdlib -nostartfiles \
         -O2 -Wall -Wextra -Iinclude

LDFLAGS = -T linker.ld -nostdlib \
          -Wl,--build-id=none

all: build/kernel.elf

build/kernel.elf: boot/start.S src/main.c src/console.c src/process/process.c src/memory/memory.c linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) \
	boot/start.S src/main.c src/console.c \
	src/process/process.c src/memory/memory.c \
	-o build/kernel.elf

run: build/kernel.elf
	"/c/Program Files/qemu/qemu-system-riscv64.exe" \
	-machine virt -nographic -bios default \
	-kernel build/kernel.elf

clean:
	rm -f build/kernel.elf
