// xphysicsc42ed0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc42ed0_lc2_calls.h"

namespace game::xphysicsc42ed0_lc2 {
namespace {
// C42ED0
// to polish: 21 places without a name
void Dyn_LCPSolver2_SolveFrictionRows(Object_1* object) {
    const s32 value = 0;
    const s32 value2 = 0;
    float x{};
    float x2{};
    float x3{};
    float x4{};
    float x5{};
    float x6{};
    float x7{};
    float x8{};
    float x9{};
    float x10{};
    float x11{};
    float x12{};
    float x13{};
    float x14{};
    float x15{};
    float x16{};
    Object_2* child_EABC{};
    float x17{};
    float x18{};
    float x19{};
    float x20{};
    float x21{};
    s32 value4{};
    for (s32 i = 0; i < object->field_EAC4; ++i) {
        auto* child_EA98 = object->field_EA98.get();
        const s32 value5 = s16(at<u16>(child_EA98, i * 4));
        const s32 value6 = s16(at<u16>(child_EA98, i * 4 + 2));
        s32 value7 = object->field_EAA4.get()[i];
        const s32 value8 = object->field_EA9C + i * 192;
        const s32 value9 = object->field_EAA0 + i * 192;
        const s32 value_EA6C = object->field_EA6C;
        if (value7 > 0) {
            Object_4* object2 = pointer<Object_4>(value5 * 48 + value_EA6C);
            Object_5* object3 = pointer<Object_5>(value6 * 48 + value_EA6C);
            Object_6* object4 = pointer<Object_6>(value9 + 28);
            const s32 value10 = value9 - value8;
            Object_7* object5 = pointer<Object_7>(value8 + 20);
            s32 value3 = i * 16;
            for (;;) {
                x13 = at<float>(object5, -12) * object2->field_8;
                x14 = at<float>(object5, -16) * object2->field_4 + at<float>(object5, -20) * object2->field_0 + x13;
                x10 = object2->field_14 * object5->field_0;
                x12 = at<float>(object5, -4) * object2->field_10 + at<float>(object5, -8) * object2->field_C + x10;
                x6 = object5->field_C * object3->field_8;
                x9 = object5->field_8 * object3->field_4 + object5->field_4 * object3->field_0 + x6;
                x2 = object5->field_18 * object3->field_14;
                x8 = object5->field_14 * object3->field_10 + object5->field_10 * object3->field_C + x2;
                x15 = at<float>(object->field_EABC, value3);
                x18 = (at<float>(object->field_EAAC, value3) - x14 - x12 - x9 - x8) * at<float>(object->field_EAA8, value3) + x15;
                x17 = at<float>(object->field_EAB4, value3) * object->field_EAB0.get()[i];
                x11 = -x17;
                if (x11 > x18) {
                    x17 = x11;
                }
                else if (!(x18 > x17)) x17 = x18;
                child_EABC = object->field_EABC.get();
                x3 = x17 - at<float>(child_EABC, value3);
                at<float>(child_EABC, value3) = x17;
                x16 = at<float>(object4, -24) * x3;
                x21 = at<float>(object4, -20) * x3;
                object2->field_0 = at<float>(object4, -28) * x3 + object2->field_0;
                object2->field_4 += x16;
                object2->field_8 = x21 + object2->field_8;
                x19 = at<float>(object4, -12) * x3;
                x4 = at<float>(object5, value10) * x3;
                object2->field_C = object2->field_C + at<float>(object4, -16) * x3;
                object2->field_10 += x19;
                object2->field_14 += x4;
                x20 = object4->field_0 * x3;
                x5 = object4->field_4 * x3;
                object3->field_0 = at<float>(object4, -4) * x3 + object3->field_0;
                object3->field_4 += x20;
                object3->field_8 = x5 + object3->field_8;
                x = object4->field_C * x3;
                x7 = x3 * object4->field_10;
                object3->field_C = object3->field_C + object4->field_8 * x3;
                object3->field_10 += x;
                value3 += 4;
                object5 = advance(object5, 48);
                object4 = advance(object4, 48);
                value4 = value7 - 1;
                object3->field_14 += x7;
                if (value7 == 1) break;
                value7 = value4;
            }
        }
    }
}

// ---- functions whose arguments come in registers
void enter_C42ED0(Cpu& c) { enterPrivate(c, 0, [&] { return Dyn_LCPSolver2_SolveFrictionRows(incoming<Object_1*>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::Dyn_LCPSolver2_SolveFrictionRows), "lanec_physics", "Dyn_LCPSolver2_SolveFrictionRows", enter_C42ED0},
};
const bool installed = install(rows);
}  // namespace
}
