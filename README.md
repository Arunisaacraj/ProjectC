# Project C: Loading Files and Executing Programs

This project extends the supplied Project B bootloader and kernel with a
directory-based file reader, program loading, a terminate call, and a user
shell with `type` and `exec` commands.

## Files

- `bootload.asm`, `kernel.asm`, and `kernel.c`: bootloader and kernel.
- `userlib.asm` and `shell.c`: user syscall wrapper and shell.
- `tstpr1.c`, `tstpr2.c`, and `message.txt`: assignment test files.
- `loadFile.c`: host-side utility to add or replace files in `diskc.img`.
- `compileOS.sh`: builds the boot and user binaries and updates the image.

The supplied Project B disk image is included as `diskc.img` and is used as
the clean image base. Build from the Linux Mint guest in Oracle VirtualBox,
not on the host machine. From the project directory in the guest, run:

```sh
sh compileOS.sh
```

The script requires the course toolchain (`bcc`, `as86`, `ld86`, and `nasm`),
plus `gcc`. On Linux Mint, the compiler tools are commonly available from the
`dev86` and `nasm` packages. It writes the resulting boot image to `diskc.img`.

## Verify in the course simulator

Open `diskc.img` in the course simulator. The kernel should start the shell.
Try:

```text
SHELL> type messag
SHELL> exec tstpr1
SHELL> exec tstpr2
```

The first command prints `message.txt`; `tstpr1` prints a message and hangs,
while `tstpr2` prints a message, terminates, and returns to the shell.

The OS was not compiled, booted, emulated, or run in the local environment.
