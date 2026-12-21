// xcontainersa435e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainersa435e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayouta435e0e {
namespace {
// A44840
// to polish: 6 places without a name
void LegacySboString_Clear(Object_25* self) {
    const u32 value_18 = self->field_18;
    auto* object = &self->field_4;
    auto* object2 = value_18 < 16u ? object : pointer<Object_26>(at<s32>(object, 0));
    const s32 value_14 = self->field_14;
    void* p = as<void>(&object2->items_0[value_14]);
    if (p) auto* object3 = value_18 < 16u ? object : pointer<Object_26>(at<s32>(object, 0));
    const u32 value_182 = self->field_18;
    auto* object4 = value_182 < 16u ? object : pointer<Object_26>(at<s32>(object, 0));
    if (object4) {
        auto* object5 = value_182 < 16u ? object : pointer<Object_26>(at<s32>(object, 0));
        if (object5 <= object4 && value_182 >= 16u) object = pointer<Object_26>(at<s32>(object, 0));
    }
    u32 local[2]{};
    exe::function_A44700(self, local, self, object4, self, p);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::function_A44840), "auto_shared_containers", "LegacySboString_Clear", GAME_MEMBER(LegacySboString_Clear)},
};
const bool installed = install(rows);
}  // namespace
}
