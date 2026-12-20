/* Test-only HH3 trampoline for the *unchanged* vxGOS fxcp400 raw image.
 * No Casio OS hooks: entering the original bootloader is the point of this test.
 * The ROM-free nativetest firmware supplies the HH3 entry ABI and serial QMP.
 */
#include <stdint.h>
#include <stddef.h>

#define IMAGE_P1 ((uintptr_t)0x8ce00000u)
#define IMAGE_P2 ((volatile uint8_t *)0xace00000u)
#define MAX_IMAGE 0x80000u
#define SCIF_TX (*(volatile uint8_t *)0xa441000cu)

extern const uint8_t vxgos_image_begin[], vxgos_image_end[];
static void putc_serial(char c) {
    if(c=='\n') SCIF_TX='\r';
    SCIF_TX=(uint8_t)c;
}
static void puts_serial(const char *s) {
    while(*s) putc_serial(*s++);
}
static void puthex(uint32_t n) {
    for(int k=28;k>=0;k-=4) putc_serial("0123456789abcdef"[(n>>k)&15]);
}

/* The synthetic firmware calls this exact HH3 signature. */
__attribute__((section(".text.entry")))
int entry(int argc, char **argv, char **envp) {
    (void)argc; (void)argv; (void)envp;
    const size_t size=(size_t)(vxgos_image_end-vxgos_image_begin);
    puts_serial("VXGOS: WRAPPER_READY size=");
    puthex((uint32_t)size); puts_serial("\n");
    if(size<32u||size>MAX_IMAGE) {
        puts_serial("VXGOS: BAD_IMAGE_SIZE\n");
        return 2;
    }
    /* P2 writes bypass cache; jump via P1 once the complete image is copied. */
    for(size_t i=0;i<size;i++) IMAGE_P2[i]=vxgos_image_begin[i];
    __asm__ volatile ("synco" ::: "memory");
    puts_serial("VXGOS: JUMP_IMAGE addr=");
    puthex((uint32_t)IMAGE_P1); puts_serial("\n");
    int (*const boot)(void)=(int (*)(void))IMAGE_P1;
    int result=boot();
    puts_serial("VXGOS: IMAGE_RETURN value=");
    puthex((uint32_t)result); puts_serial("\n");
    return result;
}
