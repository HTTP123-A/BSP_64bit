// by hand: fix_network, 15.12.2026; the judge: proven
#include "reference_pointer_range_release_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::shared_reference_pointer_range_release {
namespace {
// 4CC760
void ReferencePointerRange_Release(ReferencePointerRange* self, ReferencePointerRange* referencePointerRange, u32, u32) {
    if (self != referencePointerRange) {
        const s32 global_CE2220 = g_CE2220;
        do {
            auto* child_0 = self->field_0.get();
            if (child_0) {
                if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
                self->field_0.address = 0;
            }
            self = advance(self, 4);
        } while (self != referencePointerRange);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ReferencePointerRange_Release), "shared_reference_pointer_range_release", "ReferencePointerRange_Release", GAME_REGISTERS(ReferencePointerRange_Release)},
};
extern "C" const x32::Fn k3a_004CC760 = GAME_REGISTERS(ReferencePointerRange_Release); extern "C" void k3_004CC760(x32::Cpu& c) { k3a_004CC760(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
