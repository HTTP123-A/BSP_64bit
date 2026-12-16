// xphysicsc37c40_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc37c40_lc2_calls.h"

namespace game::xphysicsc37c40_lc2 {
namespace {
// C37C40
// to polish: 8 places without a name
void Dyn_LCPSolver2_WriteBackVelocities(Object_1* object) {
    if (object->field_EAC0 > 1) {
        auto* object2 = &object->field_C;
        s32 value = 48;
        s32 value2 = 1;
        for (;;) {
            auto* child_EA6C = object->field_EA6C.get();
            auto* child_0 = object2->field_0.get();
            auto* child_4 = child_0->field_4.get();
            auto* p = as<Vec3>(advance(child_EA6C, value));
            ++value2;
            object2 = advance(object2, 4);
            child_4->field_0 = at<float>(child_EA6C, value) + child_4->field_0;
            child_4->field_4 = p->y + child_4->field_4;
            child_4->field_8 = p->z + child_4->field_8;
            auto* p2 = as<Vec3>(advance(object->field_EA6C.get(), value + 12));
            auto* child_42 = child_0->field_4.get();
            auto* p3 = &child_42->field_C;
            p3->x = child_42->field_C.x + p2->x;
            p3->y = p2->y + p3->y;
            p3->z = p2->z + p3->z;
            child_0->field_58 = -1;
            auto* child_EA6C2 = object->field_EA6C.get();
            Object_6* object3 = pointer<Object_6>(at<s32>(object2, -4));
            auto* child_43 = object3->field_4.get();
            auto* p4 = as<Vec3>(&child_43->field_20);
            auto* p5 = as<Vec3>(advance(child_EA6C2, value + 24));
            p4->x = child_43->field_20 + at<float>(child_EA6C2, value + 24);
            p4->y = p5->y + p4->y;
            p4->z = p5->z + p4->z;
            auto* child_EA6C3 = object->field_EA6C.get();
            auto* p6 = as<Vec3>(&child_EA6C3->items_24[value]);
            auto* child_44 = object3->field_4.get();
            auto* p7 = &child_44->field_2C;
            const s32 value3 = value + 48;
            p7->x = at<float>(child_EA6C3, value + 36) + child_44->field_2C.x;
            p7->y = p6->y + p7->y;
            p7->z = p6->z + p7->z;
            if (value2 >= object->field_EAC0) break;
            value = value3;
        }
    }
}

// ---- functions whose arguments come in registers
void enter_C37C40(Cpu& c) { enterPrivate(c, 0, [&] { return Dyn_LCPSolver2_WriteBackVelocities(incoming<Object_1*>(c.edx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::Dyn_LCPSolver2_WriteBackVelocities), "lanec_physics", "Dyn_LCPSolver2_WriteBackVelocities", enter_C37C40},
};
const bool installed = install(rows);
}  // namespace
}
