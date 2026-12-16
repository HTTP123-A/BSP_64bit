// xphysicsc437d0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc437d0_lc2_calls.h"

namespace game::xphysicsc437d0_lc2 {
namespace {
// C437D0
// to polish: 17 places without a name
void Dyn_LCPSolver2_ApplyWarmStart(Dyn* self) {
    const s32 value = 0;
    float x{};
    float x2{};
    float x3{};
    Vec3* p{};
    Vec3* p2{};
    float x4{};
    float x5{};
    Vec3* p3{};
    Object_3* object{};
    float x6{};
    float x7{};
    Vec3* p4{};
    s32 value3{};
    float x8{};
    float x9{};
    float x10{};
    Vec3* p5{};
    Vec3* p6{};
    float x11{};
    Vec3* p7{};
    float x12{};
    float x13{};
    Vec3* p8{};
    float x14{};
    float x15{};
    float x16{};
    float x17{};
    float x18{};
    for (s32 i = 0; i < self->field_EAC4; ++i) {
        auto* child_EA7C = self->field_EA7C.get();
        const s32 value4 = s16(at<u16>(child_EA7C, i * 4));
        const s32 value5 = s16(at<u16>(child_EA7C, i * 4 + 2));
        s32 value6 = self->field_EA88.get()[i];
        const s32 value7 = self->field_EA84 + i * 192;
        if (value6 > 0) {
            const s32 value8 = value4 * 48;
            const s32 value9 = value5 * 48;
            s32 value2 = i * 16;
            Object_3* object2 = pointer<Object_3>(value7 + 20);
            for (;;) {
                x5 = at<float>(self->field_EAB4, value2);
                p4 = pointer<Vec3>(self->field_EA6C + value8);
                x8 = at<float>(self->field_EAB8, value2);
                x14 = at<float>(object2, -16) * x5;
                x11 = at<float>(object2, -12) * x5;
                p4->x = p4->x + at<float>(object2, -20) * x5;
                p4->y += x14;
                p4->z = x11 + p4->z;
                p6 = pointer<Vec3>(value8 + self->field_EA6C + 12);
                x17 = at<float>(object2, -4) * x5;
                x2 = object2->field_0 * x5;
                p6->x = p6->x + at<float>(object2, -8) * x5;
                p6->y = x17 + p6->y;
                p6->z += x2;
                p8 = pointer<Vec3>(self->field_EA6C + value9);
                x4 = object2->field_8 * x5;
                x6 = object2->field_C * x5;
                p8->x = p8->x + object2->field_4 * x5;
                p8->y = x4 + p8->y;
                p8->z += x6;
                p = pointer<Vec3>(value9 + self->field_EA6C + 12);
                x7 = object2->field_14 * x5;
                x10 = x5 * object2->field_18;
                p->x = p->x + object2->field_10 * x5;
                p->y += x7;
                p->z += x10;
                p2 = pointer<Vec3>(value8 + self->field_EA6C + 24);
                x9 = at<float>(object2, -16) * x8;
                x13 = at<float>(object2, -12) * x8;
                p2->x = at<float>(object2, -20) * x8 + p2->x;
                p2->y += x9;
                p2->z += x13;
                p3 = pointer<Vec3>(value8 + self->field_EA6C + 36);
                x12 = at<float>(object2, -4) * x8;
                x16 = object2->field_0 * x8;
                p3->x = p3->x + at<float>(object2, -8) * x8;
                p3->y += x12;
                p3->z += x16;
                p5 = pointer<Vec3>(value9 + self->field_EA6C + 24);
                x15 = object2->field_8 * x8;
                x = object2->field_C * x8;
                p5->x = p5->x + object2->field_4 * x8;
                p5->y += x15;
                p5->z += x;
                p7 = pointer<Vec3>(value9 + self->field_EA6C + 36);
                x18 = object2->field_14 * x8;
                x3 = x8 * object2->field_18;
                value2 += 4;
                object = advance(object2, 48);
                value3 = value6 - 1;
                p7->x = p7->x + object2->field_10 * x8;
                p7->y = x18 + p7->y;
                p7->z += x3;
                if (value6 == 1) break;
                object2 = object;
                value6 = value3;
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::Dyn_LCPSolver2_ApplyWarmStart), "lanec_physics", "Dyn_LCPSolver2_ApplyWarmStart", GAME_MEMBER(Dyn_LCPSolver2_ApplyWarmStart)},
};
const bool installed = install(rows);
}  // namespace
}
