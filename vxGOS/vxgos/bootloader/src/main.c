#include <stdint.h>
#include <stddef.h>
#include <string.h>

#include "bootloader/command.h"
#include "bootloader/console.h"
#include "bootloader/display.h"
#include "bootloader/bios.h"

//---
// Public
//---

/* bootloader_main() : bootloader high-level entry */
int bootloader_main(
    uintptr_t   image_base_addr,
    size_t      image_size,
    uintptr_t   kernel_image_base_addr,
    size_t      kernel_image_size
) {
    char buffer[128];
    int ret;

    //TODO : check special key pressed, if not simply boot the kernel

#ifdef VXGOS_BAREMETAL
    for (const char *s = "VXGOS: BOOTLOADER_C\n"; *s; ++s)
        *(volatile uint8_t *)0xa441000c = *s;
#endif
    if (console_open() != 0)
        _bios_panic();
    console_write(
        "vxGOS bootloader entry\n"
        "\n"
        "[+] primary bootloader info:\n"
        "    - image base  : %p\n"
        "    - image size  : %do\n"
        "    - kernel base : %p\n"
        "    - kernel size : %do\n"
        ,
        image_base_addr,
        image_size,
        kernel_image_base_addr,
        kernel_image_size
    );

#ifndef VXGOS_BAREMETAL
    ret = 0;
    while (1) {
        if (ret == 0) {
            console_write(">");
        } else {
            console_write("[%d]>", ret);
        }
        if (console_read(buffer, 128) == 0) {
            ret = 0;
            continue;
        }
        if (buffer[0] == 'b' && buffer[1] == '\0')
            break;
        if (strcmp("boot", buffer) == 0)
            break;
        ret = command_exec(buffer);
    }

#else
    for (const char *s = "VXGOS: CONSOLE_READY\n"; *s; ++s)
        *(volatile uint8_t *)0xa441000c = *s;
#endif
    console_write("booting kernel...\n");
#ifdef VXGOS_BAREMETAL
    for (const char *s = "VXGOS: KERNEL_HANDOFF\n"; *s; ++s)
        *(volatile uint8_t *)0xa441000c = *s;
#endif
    ret = ((int(*)(uintptr_t,size_t))kernel_image_base_addr)(
        kernel_image_base_addr,
        kernel_image_size
    );
    console_write("%p\n", ret);
    console_write("waiting manual reset...");
    while(1) {
        __asm__ volatile ("sleep");
    }
}
