// xphysicsc431d0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc431d0_lc2_calls.h"

namespace game::xphysicsc431d0_lc2 {
namespace {
// C431D0
// to polish: 32 places without a name
void Dyn_LCPSolver2_SolveNormalRows(Object_1* object) {
    const s32 value = 0;
    float x_18{};
    Object_3* child_EA94{};
    float x_4{};
    float x{};
    float x_0{};
    float x2{};
    float x3{};
    float x4{};
    float x5{};
    float x_C{};
    float x6{};
    float x7{};
    float x8{};
    float x_8{};
    float x9{};
    float x10{};
    float x11{};
    float x12{};
    float x13{};
    float x_42{};
    float x14{};
    float x15{};
    float* p{};
    Object_5* child_EAB4{};
    float x16{};
    float x17{};
    float x18{};
    float x_14{};
    float* p2{};
    float x_C2{};
    float x19{};
    float x20{};
    float x21{};
    float x22{};
    float x_02{};
    Object_6* child_EAB8{};
    float x_10{};
    float x23{};
    float x24{};
    float x_102{};
    s32 value3{};
    float x_82{};
    float x25{};
    for (s32 i = 0; i < object->field_EAC4; ++i) {
        auto* child_EA7C = object->field_EA7C.get();
        const s32 value4 = s16(at<u16>(child_EA7C, i * 4));
        const s32 value5 = s16(at<u16>(child_EA7C, i * 4 + 2));
        s32 value6 = object->field_EA88.get()[i];
        const s32 value7 = object->field_EA80 + i * 192;
        const s32 value8 = object->field_EA84 + i * 192;
        if (value6 > 0) {
            const s32 value_EA6C = object->field_EA6C;
            Object_8* object4 = pointer<Object_8>(value4 * 48 + value_EA6C);
            Object_9* object5 = pointer<Object_9>(value5 * 48 + value_EA6C);
            Object_4* object3 = pointer<Object_4>(value8 + 28);
            s32 value9 = i * 16;
            Object_2* object2 = pointer<Object_2>(value7 + 20);
            const s32 value2 = value8 - value7;
            for (;;) {
                x22 = at<float>(object2, -16);
                x24 = at<float>(object2, -20);
                x4 = at<float>(object2, -12);
                x10 = at<float>(object2, -4);
                x17 = at<float>(object2, -8);
                x_02 = object2->field_0;
                x_82 = object2->field_8;
                x_4 = object2->field_4;
                x5 = object4->field_4 * x22 + object4->field_0 * x24 + object4->field_8 * x4;
                x_C = object2->field_C;
                x_14 = object2->field_14;
                x_10 = object2->field_10;
                x_18 = object2->field_18;
                x13 = object4->field_10 * x10 + object4->field_C * x17 + object4->field_14 * x_02;
                x8 = object5->field_4 * x_82 + x_4 * object5->field_0 + object5->field_8 * x_C;
                x2 = object5->field_10 * x_14 + object5->field_C * x_10 + object5->field_14 * x_18;
                x6 = at<float>(object->field_EA90, value9) - x5 - x13 - x8 - x2;
                child_EAB4 = object->field_EAB4.get();
                x3 = x6 * at<float>(object->field_EA8C, value9) + at<float>(child_EAB4, value9);
                if (0.0f > x3) x3 = 0.0f;
                p = as<float>(&child_EAB4->items_0[value9]);
                x18 = x3 - *p;
                *p = x3;
                x25 = at<float>(object3, -28);
                x12 = at<float>(object3, -24);
                x19 = at<float>(object3, -20);
                object4->field_0 += x25 * x18;
                object4->field_4 = x12 * x18 + object4->field_4;
                object4->field_8 = x19 * x18 + object4->field_8;
                x16 = at<float>(object3, -16);
                x21 = at<float>(object3, -12);
                x = at<float>(object2, value2);
                object4->field_C = x16 * x18 + object4->field_C;
                object4->field_10 += x21 * x18;
                object4->field_14 += x * x18;
                x23 = at<float>(object3, -4);
                x_0 = object3->field_0;
                x_42 = object3->field_4;
                object5->field_0 += x23 * x18;
                child_EA94 = object->field_EA94.get();
                object5->field_4 = x_0 * x18 + object5->field_4;
                object5->field_8 = x_42 * x18 + object5->field_8;
                x_8 = object3->field_8;
                x_C2 = object3->field_C;
                x_102 = object3->field_10;
                object5->field_C = x_8 * x18 + object5->field_C;
                object5->field_10 += x_C2 * x18;
                object5->field_14 += x18 * x_102;
                x14 = x22 * object4->field_1C + object4->field_18 * x24 + object4->field_20 * x4;
                x9 = object4->field_28 * x10 + object4->field_24 * x17 + object4->field_2C * x_02;
                x7 = object5->field_1C * x_82 + object5->field_18 * x_4 + object5->field_20 * x_C;
                x15 = object5->field_28 * x_14 + object5->field_24 * x_10 + object5->field_2C * x_18;
                child_EAB8 = object->field_EAB8.get();
                x11 = (at<float>(child_EA94, value9) - x14 - x9 - x7 - x15) * at<float>(object->field_EA8C, value9) + at<float>(child_EAB8, value9);
                if (0.0f > x11) x11 = 0.0f;
                p2 = as<float>(&child_EAB8->items_0[value9]);
                x20 = x11 - *p2;
                *p2 = x11;
                value9 += 4;
                object4->field_18 += x25 * x20;
                object4->field_1C = x12 * x20 + object4->field_1C;
                object4->field_20 += x19 * x20;
                object4->field_24 = x16 * x20 + object4->field_24;
                object4->field_28 = x21 * x20 + object4->field_28;
                object4->field_2C = x * x20 + object4->field_2C;
                object5->field_18 = x23 * x20 + object5->field_18;
                object5->field_1C += x_0 * x20;
                object5->field_20 = x_42 * x20 + object5->field_20;
                object5->field_24 = x_8 * x20 + object5->field_24;
                object5->field_28 += x_C2 * x20;
                object5->field_2C += x20 * x_102;
                object2 = advance(object2, 48);
                object3 = advance(object3, 48);
                value3 = value6 - 1;
                if (value6 == 1) break;
                value6 = value3;
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::Dyn_LCPSolver2_SolveNormalRows), "lanec_physics", "Dyn_LCPSolver2_SolveNormalRows", GAME_STDCALL(Dyn_LCPSolver2_SolveNormalRows)},
};
const bool installed = install(rows);
}  // namespace
}
