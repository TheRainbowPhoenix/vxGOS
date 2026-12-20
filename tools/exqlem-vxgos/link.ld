OUTPUT_ARCH(sh)
ENTRY(entry)
PHDRS { app PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x8cc80000;
  .text : { KEEP(*(.text.entry)) *(.text*) *(.rodata*) } :app
  . = ALIGN(4);
  .data : { *(.data*) } :app
  . = ALIGN(4);
  .bss (NOLOAD) : { *(.bss*) *(COMMON) . = ALIGN(4); } :app
  ASSERT(. <= 0x8ce00000, "vxGOS HH3 wrapper overlaps relocated image at 0x8ce00000")
  /DISCARD/ : { *(.comment*) *(.note*) *(.eh_frame*) }
}
