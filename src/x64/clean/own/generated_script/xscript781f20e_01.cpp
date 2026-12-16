// xscript781f20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript781f20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript781f20e {
namespace {
// 781F20
Object_1* function_781F20(Object_1* self, Object_1* source) {
    if (self != source) {
        auto* child_4 = self->field_4.get();
        u32 local[2]{};
        exe::function_6EE960(self, local, self, *child_4, self, child_4);
        exe::function_781890(self, source);
    }
    return self;
}

// 78E450
s32 movcam_description(BSP* self) {
    if (self->field_384 == 2) return kText_MovieCameraDeck;
    return kText_MovieCameraOuter;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_781F20), "auto_script", "function_781F20", GAME_MEMBER(function_781F20)},
    {EXE_ROW(fn::script::movcam_description), "auto_script", "movcam_description", GAME_MEMBER(movcam_description)},
};
extern "C" const x32::Fn k3a_00781F20 = GAME_MEMBER(function_781F20); extern "C" void k3_00781F20(x32::Cpu& c) { k3a_00781F20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
