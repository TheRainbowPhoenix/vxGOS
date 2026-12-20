OUTPUT_ARCH(sh)
ENTRY(_start)
PHDRS { start PT_LOAD FLAGS(5); image PT_LOAD FLAGS(7); }
SECTIONS {
 . = 0x8cc80000;
 .text : { *(.text.entry) } :start
 . = 0x8ce00000;
 .image : { *(.image) } :image
 ASSERT(. <= 0x8ce80000, "image too large")
 /DISCARD/ : { *(.comment*) *(.note*) }
}
