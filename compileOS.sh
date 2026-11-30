#!/bin/sh
set -eu

for tool in bcc as86 ld86 nasm gcc; do
        if ! command -v "$tool" >/dev/null 2>&1; then
                echo "Required tool not found: $tool" >&2
                exit 1
        fi
done

if [ ! -f diskc.img ]; then
        echo "diskc.img is missing; place the supplied base image here first." >&2
        exit 1
fi

nasm -f bin -o bootload bootload.asm
bcc -ansi -c -o kernel_c.o kernel.c
as86 -o kernel_asm.o kernel.asm
ld86 -d -o kernel kernel_c.o kernel_asm.o

as86 -o userlib.o userlib.asm
bcc -ansi -c -o shell.o shell.c
ld86 -d -o shell shell.o userlib.o

bcc -ansi -c -o tstpr1.o tstpr1.c
ld86 -d -o tstpr1 tstpr1.o userlib.o
bcc -ansi -c -o tstpr2.o tstpr2.c
ld86 -d -o tstpr2 tstpr2.o userlib.o

kernel_size=$(wc -c < kernel)
if [ "$kernel_size" -gt 5120 ]; then
        echo "Kernel is too large for the bootloader's 10-sector load." >&2
        exit 1
fi

dd if=bootload of=diskc.img bs=512 count=1 conv=notrunc status=none
gcc -Wall -Wextra -o loadFile loadFile.c
./loadFile kernel
./loadFile shell
./loadFile tstpr1
./loadFile tstpr2
./loadFile message.txt

echo "Built diskc.img. Open it in the course simulator to test."
