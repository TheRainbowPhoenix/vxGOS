# Apply the experimental boot-only profile to a disposable CI checkout.
from pathlib import Path
for name in ["vxGOS/vxgos/bootloader/boards/fxcp400/src/bios/malloc.c","vxGOS/vxgos/bootloader/boards/fxcp400/src/bios/free.c","vxGOS/vxgos/bootloader/src/main.c"]:
    p=Path(name)
    p.write_text("#define VXGOS_BAREMETAL 1\n"+p.read_text())
