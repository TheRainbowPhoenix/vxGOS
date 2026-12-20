# vxGOS fxcp400 early-boot test in ExQlem

The existing vxSDK toolchain creates **vxgos.img**, a custom
*position-independent/relocatable raw firmware image*. It is **not** an HH3.
The original vxGOS fxcp400 bootstrap expects to be called after a custom
Casio-firmware image-loader has copied the blob into executable RAM.

To test its existing SH4 bootloader and kernel instructions, this repository
adds a **test-only standalone HH3 trampoline**. HollyHock 3 builds it
around the *unchanged* raw `vxgos.img`. The reusable headless stub
from `TheRainbowPhoenix/pythonextra-nativetest` provides the HH3 ABI.
The trampoline copies the original blob via SH4 P2 to `0x8ce00000`,
prints `VXGOS: JUMP_IMAGE` over ExQlem's SCIF serial device, and
calls the original bootloader entry via P1 at `0x8ce00000`.

This does not turn vxGOS into a normal HH3 app, bypass its custom-firmware
requirements, or assert that the kernel boots. The runner captures
`serial.log`, actual QMP framebuffer snapshots, CPU registers, and a
`vxgos-analysis.json` classification. The initial CI asserts only
that the native trampoline reaches its handoff and reports firmware
faults explicitly; the original bootloader/kernel remains unmodified.

**Known expected limitation:** fxcp400 `_bios_malloc()` in vxGOS
checks for Casio OS version `02.01.7002.0000` and jumps to an absolute
ROM allocator address `0x800d0ad8`. The ROM-free stub reports a synthetic
version and does not provide that ROM function. If execution stops at
console initialization, that is a known OS-dependency problem, not
evidence of an ExQlem CPU instruction defect.

Run:
1. Build `.vxsdk/fxcp400/vxgos.img` via the existing `yatis/vxgos` toolchain.
2. Run `tools/exqlem-vxgos/check_image.py` against the generated image.
3. Compile `tools/exqlem-vxgos/{entry.c,image.S}` with the HollyHock 3
   `sh4a_nofpueb-elf-gcc` and `link.ld` into `VxGOS.hh3`.
4. Pack/run via `pythonextra-nativetest/tools/run_hh3.py` in
   `ghcr.io/therainbowphoenix/exqlem:latest`.

This compatibility harness is for investigation; do not flash the HH3
wrapper or compare its synthetic OS behavior to a stock Casio firmware.
