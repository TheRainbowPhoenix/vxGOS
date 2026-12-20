.section .rodata.vxgos,"a"
.balign 4
.global vxgos_image_begin
vxgos_image_begin:
    .incbin ".vxsdk/fxcp400/vxgos.img"
.global vxgos_image_end
vxgos_image_end:
.balign 4
