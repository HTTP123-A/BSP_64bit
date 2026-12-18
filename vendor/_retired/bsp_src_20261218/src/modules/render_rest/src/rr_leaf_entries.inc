static_assert(sizeof(Rr32Site) == 48);
extern "C" __declspec(naked) void __stdcall rr32_leaf_b17320() {
    __asm {
        mov eax, dword ptr [ecx + 104h]
        ret
    }
}

extern "C" __declspec(naked) void __stdcall rr32_leaf_b17390() {
    __asm {
        lea eax, [ecx + 80h]
        ret
    }
}

extern "C" __declspec(naked) void __stdcall rr32_leaf_b200b0() {
    __asm {
        mov eax, dword ptr [ecx + 1b48h]
        ret
    }
}

extern "C" __declspec(naked) void __stdcall rr32_leaf_b6dc50() {
    __asm {
        lea eax, [ecx + 164h]
        ret
    }
}

extern "C" __declspec(naked) void __stdcall rr32_leaf_b75e50() {
    __asm {
        mov eax, dword ptr ds:[010900fch]
        ret
    }
}

extern "C" __declspec(naked) void __stdcall rr32_leaf_404550(unsigned, unsigned, unsigned) {
    __asm {
        ret 12
    }
}

extern "C" __declspec(naked) void __stdcall rr32_leaf_b1fe50() {
    __asm {
        mov al, byte ptr [ecx + 19ach]
        ret
    }
}
