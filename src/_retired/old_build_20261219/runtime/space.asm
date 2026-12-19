; space.asm - keeps 0x400000..0x1270000 free for the guest image: boot.exe is linked at 0x3F0000 and .text$00 is sorted to the front of .text, the first section,
; so these addresses belong to boot.exe itself and no heap or stack of Windows can ever lie there. (An uninitialized section of its own is placed last by the linker.)
guestsp segment align(4096) read execute alias(".text$00") 'CODE'
public guest_space
guest_space db 0E80000h dup(0)
guestsp ends
end
