// xships4ac990e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships4ac990e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships4ac990e {
namespace {
// 4AC990
// to polish: 2 places without a name
void ShipPartClass_Destruct(ShipPartClass* self) {
    self->field_0 = kTable_ShipPartClass;
    auto* child_58 = self->field_58.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_58) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_58, 4)}) == 0) callVirtual(child_58, 0);
        self->field_58.address = 0;
    }
    auto* child_54 = self->field_54.get();
    if (child_54) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_54, 4)}) == 0) callVirtual(child_54, 0);
        self->field_54.address = 0;
    }
    exe::NamedClassBase_Destroy(self);
}

// 4ACA30
s32 ShipPartClass_CreateInstance(ShipPartClass* self) {
    auto* new_ = exe::operator_new(400);
    std::memset(new_, 0, 400u);
    if (!new_) return 0;
    return exe::ShipPart_Construct(new_, self);
}

// 4AD2A0
void function_4AD2A0() {
    u32 value = 0u;
    Object_5* object_5{};
    Object_5* object_52{};
    for (;;) {
        object_5 = g_E187DC.get();
        object_52 = g_E187E0.get();
        if (!object_5 || value >= u32(s32(addressOf(object_52) - addressOf(object_5)) >> 2)) break;
        auto* child_0 = advance(&object_5->items_0[0], s32(value << 2))->get();
        if (child_0) {
            callVirtual(child_0, 0, {1});
            object_52 = g_E187E0.get();
            object_5 = g_E187DC.get();
        }
        checked::checkIterator(object_5 && value < u32(s32(addressOf(object_52) - addressOf(object_5)) >> 2));
        advance(&object_5->items_0[0], s32(value << 2))->address = 0;
        ++value;
    }
    checked::checkIteratorRange(addressOf(object_5), addressOf(object_52));
    auto* object_53 = object_52;
    checked::checkIteratorRange(addressOf(object_5), addressOf(object_53));
    if (object_5 == object_52) return;
    const s32 value2 = s32(addressOf(object_53) - addressOf(object_52)) >> 2;
    const s32 value3 = value2 * 4;
    auto* object = advance(object_5, value3);
    if (value2 > 0) exe::memmove_s(object_5, value3, object_52, value3);
    g_E187E0.address = addressOf(object);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ShipPartClass_Destruct), "auto_ships", "ShipPartClass_Destruct", GAME_MEMBER(ShipPartClass_Destruct)},
    {EXE_ROW(fn::ships::ShipPartClass_CreateInstance), "auto_ships", "ShipPartClass_CreateInstance", GAME_MEMBER(ShipPartClass_CreateInstance)},
    {EXE_ROW(fn::ships::fn_4AD2A0), "auto_ships", "function_4AD2A0", GAME_STDCALL(function_4AD2A0)},
};
extern "C" const x32::Fn k3a_004AD2A0 = GAME_STDCALL(function_4AD2A0); extern "C" void k3_004AD2A0(x32::Cpu& c) { k3a_004AD2A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
