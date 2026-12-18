#pragma once
#if defined(_MSC_VER) && defined(_M_IX86)
#include "rr_draw_sort.h"
namespace render_sort {
struct GameMemory {
    template<class T> const T& get(Address a) const { return *reinterpret_cast<const T*>(a); }
};
inline void __fastcall sortKey32(Address* first, Address* end, int budget, Address) {
    sortEntries<false>(first,end,budget,GameMemory{});
}
inline void __fastcall sortMaterial32(Address* first, Address* end, int budget, Address) {
    sortEntries<true>(first,end,budget,GameMemory{});
}
#ifdef RR_DRAW_SORT_DISPATCH   // L 12/12: the DLL uses the stub in rr_clean.cpp (keeps xmm); this one is for the harness
// Define in the installing translation unit as the callable, unhooked old entry.
extern "C" void* rrPreviousDrawSort;
__declspec(naked) inline void __stdcall drawSort32(int,Address) {
    __asm {
        cmp dword ptr [esp+8],0xb51b00
        je key
        cmp dword ptr [esp+8],0xb51ab0
        je material
        jmp dword ptr [rrPreviousDrawSort]
    key:
        jmp sortKey32
    material:
        jmp sortMaterial32
    }
}
#endif
}
#endif
