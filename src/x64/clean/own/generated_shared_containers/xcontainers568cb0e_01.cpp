// xcontainers568cb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers568cb0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout568cb0e {
namespace {
// 56B0F0
// to polish: 3 places without a name
Object_23* WideString_Reallocate(Object_22* self, u32 arg1, s32 arg2) {
    u32 value = arg1 | 7;
    if (value <= 0x7FFFFFFEu) {
        const u32 value_18 = self->field_18;
        const u32 value2 = value_18 >> 1;
        if (highProductUnsigned(0xAAAAAAABu, value) >> 1 < value2 && value_18 <= u32(0x7ffffffe - s32(value2))) value = value2 + value_18;
    }
    else {
        value = arg1;
    }
    auto* result = exe::function_567EE0(value + 1);
    if (arg2 != 0) {
        auto* object = self->field_18 < 8u ? &self->field_4 : pointer<Object_23>(at<s32>(&self->field_4, 0));
        exe::function_BF672C(result, value * 2 + 2, object, arg2 * 2);
    }
    if (self->field_18 >= 8u) exe::free(at<s32>(&self->field_4, 0));
    auto* object2 = &self->field_4;
    object2->items_0[0] = 0;
    at<s32>(object2, 0) = addressOf(result);
    self->field_18 = value;
    self->field_14 = arg2;
    if (value < 8u) result = object2;
    result->items_0[arg2] = 0;
    return result;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::text::growWide), "auto_shared_containers", "WideString_Reallocate", GAME_MEMBER(WideString_Reallocate)},
};
extern "C" const x32::Fn k3a_0056B0F0 = GAME_MEMBER(WideString_Reallocate); extern "C" void k3_0056B0F0(x32::Cpu& c) { k3a_0056B0F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
