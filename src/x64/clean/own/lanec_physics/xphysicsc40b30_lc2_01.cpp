// xphysicsc40b30_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc40b30_lc2_calls.h"

namespace game::xphysicsc40b30_lc2 {
namespace {
// C40B30
// to polish: 24 places without a name, block left with break
void DynSap_UpdateKeysMoveLeft(DynSap* self, Object_2* axisArrays, s32 axis) {
    Ref<Object_3>* p{};
    do {
        const s32 value = axis * 3;
        auto* child_4 = as<Object_5>(axisArrays->items_4[value].get());
        p = &axisArrays->items_4[value];
        const s32 value2 = at<u16>(self, axis * 2 + 32);
        at<float>(child_4, value2 * 8) = self->items_4[axis];
        auto* p2 = as<u32>(child_4 + value2);
        const u32 p22 = *p2;
        *p2 = ((~s32(p22 >> 31) + 1) | 0x80000000u) ^ p22;
        auto* p3 = as<float>(&(*p)->items_0[self->items_26[axis]]);
        *p3 = at<float>(self, axis * 4 + 16);
        const u32 p32 = bitsOf(*p3);
        *p3 = floatOf(((~s32(p32 >> 31) + 1) | 0x80000000u) ^ p32);
        const s32 value3 = at<u16>(self, axis * 2 + 32);
        auto* object = as<Object_6>(&(*p)->items_0[value3]);
        const u32 value_4 = object->field_4;
        const u32 value4 = value_4 & 1;
        const u32 value_0 = object->field_0;
        Object_7* object2 = pointer<Object_7>(value_4 & 0xFFFFFFFEu);
        if (value3 != 0) {
            s32 value5 = value3;
            bool leave = false;
            s32 value6{};
            for (;;) {
                auto* p4 = (*p).get();
                auto* object3 = as<Object_8>(&p4->items_0[value5]);
                if (u32(at<s32>(p4, value5 * 8 + -8)) <= value_0) {
                    leave = true;
                    break;
                }
                object3->field_0 = at<s32>(object3, -8);
                object3->field_4 = at<s32>(object3, -4);
                const u32 value_42 = (*p)->items_0[value5].field_4;
                Object_9* object4 = pointer<Object_9>(value_42 & 0xFFFFFFFEu);
                if (!(value_42 & 1)) {
                    const s32 value7 = u16(object4->items_26[axis] + 1);
                    object4->items_26[axis] = u16(value7);
                }
                else {
                    const s32 value8 = u16(at<u16>(object4, axis * 2 + 32) + 1);
                    at<u16>(object4, axis * 2 + 32) = u16(value8);
                }
                value6 = value5 - 1;
                if (value5 == 1) break;
                value5 = value6;
            }
            if (!leave) {
                if (value6 == value3) break;
            }
            else {
                value6 = value5;
                if (value6 == value3) break;
            }
            object2->items_20[axis] = u16(value6);
            const s32 value9 = value6 * 8;
            at<s32>(&(*p)->items_0, value9 + 4) = value4 | addressOf(object2);
            at<s32>(&(*p)->items_0, value9) = value_0;
        }
    } while (false);
    const s32 value_26 = self->items_26[axis];
    auto* object5 = &(*p)->items_0[value_26];
    const u32 value_43 = object5->field_4;
    const u32 value10 = value_43 & 1;
    const u32 value_02 = object5->field_0;
    Object_10* object6 = pointer<Object_10>(value_43 & 0xFFFFFFFEu);
    if (value_26 != 0) {
        s32 value11 = value_26;
        bool leave2{};
        s32 value12{};
        for (;;) {
            auto* p5 = (*p).get();
            auto* object7 = &p5->items_0[value11];
            leave2 = false;
            if (u32(at<s32>(p5, value11 * 8 + -8)) <= value_02) break;
            object7->field_0 = at<s32>(object7, -8);
            object7->field_4 = at<s32>(object7, -4);
            const u32 value_44 = (*p)->items_0[value11].field_4;
            Object_11* object8 = pointer<Object_11>(value_44 & 0xFFFFFFFEu);
            if (!(value_44 & 1)) {
                const s32 value13 = u16(object8->items_26[axis] + 1);
                object8->items_26[axis] = u16(value13);
            }
            else {
                const s32 value14 = u16(at<u16>(object8, axis * 2 + 32) + 1);
                at<u16>(object8, axis * 2 + 32) = u16(value14);
            }
            value12 = value11 - 1;
            if (value11 == 1) {
                leave2 = true;
                break;
            }
            value11 = value12;
        }
        if (!leave2) value12 = value11;
        if (value12 != value_26) {
            object6->items_26[axis] = u16(value12);
            const s32 value15 = value12 * 8;
            at<s32>(&(*p)->items_0, value15 + 4) = value10 | addressOf(object6);
            at<s32>(&(*p)->items_0, value15) = value_02;
        }
    }
}

// ---- functions whose arguments come in registers
void enter_C40B30(Cpu& c) { enterPrivate(c, 0, [&] { return DynSap_UpdateKeysMoveLeft(incoming<DynSap*>(c.ecx), incoming<Object_2*>(c.edx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynSap_UpdateKeysMoveLeft_00C40B30), "lanec_physics", "DynSap_UpdateKeysMoveLeft", enter_C40B30},
};
const bool installed = install(rows);
}  // namespace
}
