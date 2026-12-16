// xphysicsc55a60_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc55a60_lc2_calls.h"

namespace game::xphysicsc55a60_lc2 {
namespace {
// C55A60
// to polish: 28 places without a name
Object_2* Dyn_SAPBroadPhaseManager_vslot0(SAPBroadPhaseManager_Dyn* self, DynSap* dynSap, s32 arg2, s32 arg3) {
    Object_2* child_68{};
    if (u8(arg3) == 0) {
        if (!self->field_68) {
            auto* malloc = exe::malloc(68000);
            auto* object = as<Object_4>(&malloc->field_40);
            s32 value = 999;
            s32 value2{};
            for (;;) {
                object->field_0.address = addressOf(&object->field_4);
                object = advance(object, 68);
                value2 = value - 1;
                if (value == 1) break;
                value = value2;
            }
            malloc->field_1099C = value2;
            const u32 value_64 = self->field_64;
            self->field_68.address = addressOf(malloc);
            if (self->field_60 == value_64) {
                const u32 value3 = value_64 * 2 + 2;
                self->field_64 = value3;
                auto* new_ = exe::operator_new(value3 * 4);
                auto* p = new_;
                for (u32 i = 0u; i < self->field_60; ++i) {
                    if (p) p[i] = self->field_5C.get()[i];
                }
                auto* child_5C = self->field_5C.get();
                if (child_5C) exe::free(child_5C);
                self->field_5C.address = addressOf(new_);
            }
            auto* p2 = as<Ref<Object_2>>(self->field_5C.get() + s32(self->field_60));
            if (p2) (*p2).address = addressOf(malloc);
            ++self->field_60;
        }
        child_68 = self->field_68.get();
        auto* child_40 = child_68->field_40.get();
        ++self->field_B0.field_44;
        self->field_68.address = addressOf(child_40);
        child_68->field_40.address = addressOf(&self->field_B0);
        child_68->field_3C.address = self->field_B0.field_3C.address;
        self->field_B0.field_3C->field_40.address = addressOf(child_68);
        self->field_B0.field_3C.address = addressOf(child_68);
    }
    else {
        if (!self->field_B0.field_54) {
            auto* malloc2 = exe::malloc(68000);
            auto* object2 = as<Object_5>(&malloc2->field_40);
            s32 value4 = 999;
            s32 value5{};
            for (;;) {
                object2->field_0.address = addressOf(&object2->field_4);
                object2 = advance(object2, 68);
                value5 = value4 - 1;
                if (value4 == 1) break;
                value4 = value5;
            }
            malloc2->field_1099C = value5;
            const u32 value_50 = self->field_B0.field_50;
            self->field_B0.field_54.address = addressOf(malloc2);
            if (self->field_B0.field_4C == value_50) {
                const u32 value6 = value_50 * 2 + 2;
                self->field_B0.field_50 = value6;
                auto* new_2 = exe::operator_new(value6 * 4);
                auto* p3 = new_2;
                for (u32 j = 0u; j < self->field_B0.field_4C; ++j) {
                    if (p3) p3[j] = self->field_B0.field_48.get()[j];
                }
                auto* child_48 = self->field_B0.field_48.get();
                if (child_48) exe::free(child_48);
                self->field_B0.field_48.address = addressOf(new_2);
            }
            auto* p4 = as<Ref<Object_2>>(self->field_B0.field_48.get() + s32(self->field_B0.field_4C));
            if (p4) (*p4).address = addressOf(malloc2);
            ++self->field_B0.field_4C;
        }
        child_68 = self->field_B0.field_54.get();
        auto* child_402 = child_68->field_40.get();
        ++at<s32>(&self->field_B0, 224);
        self->field_B0.field_54.address = addressOf(child_402);
        child_68->field_40.address = addressOf(advance(&self->field_B0, 156));
        child_68->field_3C.address = at<s32>(&self->field_B0, 216);
        at<s32>(pointer<u8>(at<s32>(&self->field_B0, 216)), 64) = addressOf(child_68);
        at<s32>(&self->field_B0, 216) = addressOf(child_68);
    }
    if (child_68) exe::DynSap_InitializeEndpoint(dynSap, u8(arg3), child_68, arg2);
    const u32 value7 = at<s32>(&self->field_B0, 236);
    if (at<s32>(&self->field_B0, 232) == s32(value7)) {
        const u32 value8 = value7 * 2 + 2;
        at<s32>(&self->field_B0, 236) = value8;
        auto* new_3 = exe::operator_new(value8 * 4);
        auto* p5 = new_3;
        for (u32 k = 0u; k < u32(at<s32>(&self->field_B0, 232)); ++k) {
            if (p5) p5[k] = at<s32>(pointer<u8>(at<s32>(&self->field_B0, 228)), s32(k) * 4);
        }
        s32* p6 = pointer<s32>(at<s32>(&self->field_B0, 228));
        if (p6) exe::free(p6);
        at<s32>(&self->field_B0, 228) = addressOf(new_3);
    }
    Ref<Object_2>* p7 = pointer<Ref<Object_2>>(at<s32>(&self->field_B0, 228) + at<s32>(&self->field_B0, 232) * 4);
    if (p7) (*p7).address = addressOf(child_68);
    ++at<s32>(&self->field_B0, 232);
    return child_68;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::Dyn_SAPBroadPhaseManager_vslot0), "lanec_physics", "Dyn_SAPBroadPhaseManager_vslot0", GAME_MEMBER(Dyn_SAPBroadPhaseManager_vslot0)},
};
const bool installed = install(rows);
}  // namespace
}
