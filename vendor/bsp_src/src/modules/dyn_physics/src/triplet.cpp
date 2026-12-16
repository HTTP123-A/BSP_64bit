#include "../../common/port_export.h"
#include <cstdint>

extern "C" BSP_PORT_EXPORT int BSP_PORT_CDECL dyn_cyclic_equal(
    const std::uint32_t* lhs, const std::uint32_t* rhs) {
    for (unsigned shift = 0; shift < 3; ++shift) {
        if (lhs[0] == rhs[shift] && lhs[1] == rhs[(shift + 1) % 3] &&
            lhs[2] == rhs[(shift + 2) % 3])
            return 1;
    }
    return 0;
}

#if defined(_M_IX86)
// Integer-only routine. Neither the adapter nor the core touches x87.
extern "C" { volatile long dyn_triplet_calls = 0; }
extern "C" __declspec(naked) void dyn_cyclic_equal_game32() {
    __asm {
        pushfd
        lock inc dword ptr [dyn_triplet_calls]
        popfd
        push edx
        push eax
        call dyn_cyclic_equal
        add esp, 8
        ret
    }
}
struct DynPhysicsSite {
    std::uint32_t va;
    void (*adapter)();
    unsigned patch_length;
};
extern "C" BSP_PORT_EXPORT const DynPhysicsSite dyn_physics_sites[] = {
    {::game::exe::fn::other::BSP_DynTriplet_CyclicEqual_00C39040, dyn_cyclic_equal_game32, 5}
};
#endif
