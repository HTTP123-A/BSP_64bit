# space_linux.S - runtime/space.asm for the Linux boot: guest_space is the address 0x400000 itself. The program is linked at 0x70000000
# (boot.mk), so the range 0x400000..0x1270000 is free; runtime/rt.cpp load_image maps it (MAP_FIXED_NOREPLACE) before it copies the image.
    .globl guest_space
    .set guest_space, 0x400000
    .section .note.GNU-stack,"",@progbits
