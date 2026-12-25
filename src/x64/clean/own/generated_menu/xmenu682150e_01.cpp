// xmenu682150e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu682150e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu682150e {
namespace {
// 6821C0
Unknown* Unknown_VtCF7184_Construct(Unknown* self) {
    Object_7 local{};
    local.unknown_8.address = addressOf(self);
    exe::FrontEndScreen_Construct(self);
    auto* object = &self->field_30;
    self->vtable = kText_h;
    exe::function_BF7CD1(object, 4, 4, kFunction_PointerSlot_ConstructNull, kFunction_RefCountedPointerSlot_Destroy);
    exe::function_BF7CD1(&self->field_40, 4, 4, kFunction_PointerSlot_ConstructNull_, kFunction_RefCountedPointerSlot_Destroy_);
    auto* object2 = as<Object_5>(self->items_28);
    self->field_50 = 0;
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_74 = 0;
    local.field_4.address = addressOf(pointer<s32>(game::exe::var::data::data_E08CC4));
    auto* p = pointer<s32>(game::exe::var::data::data_E08CC4);
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    for (;;) {
        at<float>(object, -40) = 0.0f;
        object2->field_0 = 0;
        const s32 p2 = *p;
        if (p2 == 0) {
            auto* child_0 = object->field_0.get();
            if (child_0) {
                letGo(child_0);
                object->field_0.address = 0;
            }
            object->field_0.address = 0;
        }
        else {
            string.construct(pointer<char>(p2));
            auto* acquireByName = exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, &string);
            auto* acquireByName2 = (*acquireByName).get();
            auto* child_02 = object->field_0.get();
            if (child_02 != acquireByName2) {
                object->field_0.address = addressOf(acquireByName2);
                hold(acquireByName2);
                if (child_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_02->field_4}) == 0) callVirtual(child_02, 0);
            }
            auto* child_03 = local.field_0.get();
            if (child_03) {
                letGo(child_03);
                local.field_0.address = 0;
            }
            string.destroy();
        }
        object2 = advance(object2, 1);
        p = local.field_4.get() + 1;
        object = advance(object, 4);
        local.field_4.address = addressOf(p);
        if (s32(addressOf(p)) >= s32(game::exe::var::data::data_E08CD4)) return self;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::Unknown_VtCF7184_Construct_006821c0), "auto_menu", "Unknown_VtCF7184_Construct", GAME_MEMBER(Unknown_VtCF7184_Construct)},
};
extern "C" const x32::Fn k3a_006821C0 = GAME_MEMBER(Unknown_VtCF7184_Construct); extern "C" void k3_006821C0(x32::Cpu& c) { k3a_006821C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
