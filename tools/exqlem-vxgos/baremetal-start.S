.section .text.entry,"ax"
.global _start
_start:
    mov.l stack,r15
    mov.l status,r0
    ldc r0,sr
    mov.l image,r0
    jmp @r0
    nop
.balign 4
stack: .long 0x8cfc0000
status: .long 0x400000f0
image: .long 0x8ce00000
.section .image,"ax"
.incbin ".vxsdk/fxcp400/vxgos.img"
