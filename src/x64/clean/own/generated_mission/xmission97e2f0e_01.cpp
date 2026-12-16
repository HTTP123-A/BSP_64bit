// xmission97e2f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission97e2f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission97e2f0e {
namespace {
// 97E2F0
void function_97E2F0(s32 value, Object_1* object) {
    u32 local[2]{};
    if (object->field_1D == 0) {
        for (;;) {
            exe::function_97E2F0(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::function_492A00(object2, local, object2, *child_4, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

// 97EE80
void function_97EE80(s32 value, Object_3* object) {
    if (object->field_21 == 0) {
        for (;;) {
            exe::function_97EE80(value, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::function_979F90(&object->field_C);
            exe::free(object);
            if (child_0->field_21 != 0) break;
            object = child_0;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::fn_97E2F0), "auto_mission", "function_97E2F0", GAME_MEMBER(function_97E2F0)},
    {EXE_ROW(fn::mission::fn_97EE80), "auto_mission", "function_97EE80", GAME_MEMBER(function_97EE80)},
};
extern "C" const x32::Fn k3a_0097E2F0 = GAME_MEMBER(function_97E2F0); extern "C" void k3_0097E2F0(x32::Cpu& c) { k3a_0097E2F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0097EE80 = GAME_MEMBER(function_97EE80); extern "C" void k3_0097EE80(x32::Cpu& c) { k3a_0097EE80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
