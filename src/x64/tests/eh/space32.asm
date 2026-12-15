; keeps 400000h..1280000h inside the host program (first bytes of its .text), like runtime/space.asm does for boot.exe
.386
.model flat
guestsp segment para alias(".text$00") 'CODE'
public _guest_space
_guest_space db 0E80000h dup(0)
guestsp ends
end
