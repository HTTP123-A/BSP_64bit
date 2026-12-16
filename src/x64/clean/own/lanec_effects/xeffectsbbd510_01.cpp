// xeffectsbbd510_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbbd510_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsbbd510 {
namespace {
// BBD510
void CloudManager_EnsureInstanceLighting(CloudManager* self) {
    for (s32 i = 0; i < self->field_1C; ++i) exe::CloudInstance_EnsureLighting(self->field_18.get()[i]);
}

// BBD880
// to polish: 3 places without a name
bool PointerVector_RemoveSwapLast(PointerVector* self, s32* to) {
    auto* child_0 = self->field_0.get();
    const s32 value_4 = self->field_4;
    const u32 value = addressOf(advance(child_0, value_4 * 4));
    s32 value2{};
    if (addressOf(child_0) >= value) {
        value2 = -1;
    }
    else {
        const s32 to2 = *to;
        auto* object = child_0;
        while (object->items_0[0] != to2) {
            object = advance(object, 4);
            if (addressOf(object) >= value) return false;
        }
        value2 = s32(addressOf(object) - addressOf(child_0)) >> 2;
        if (value2 != -1) {
            if (value2 != value_4 - 1) at<s32>(child_0, value2 * 4) = at<s32>(child_0, value_4 * 4 + -4);
            --self->field_4;
        }
    }
    return value2 != -1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::CloudManager_EnsureInstanceLighting), "lanec_effects", "CloudManager_EnsureInstanceLighting", GAME_MEMBER(CloudManager_EnsureInstanceLighting)},
    {EXE_ROW(fn::other::BSP_PointerVector_RemoveSwapLast), "lanec_effects", "PointerVector_RemoveSwapLast", GAME_MEMBER(PointerVector_RemoveSwapLast)},
};
extern "C" const x32::Fn k3a_00BBD880 = GAME_MEMBER(PointerVector_RemoveSwapLast); extern "C" void k3_00BBD880(x32::Cpu& c) { k3a_00BBD880(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
