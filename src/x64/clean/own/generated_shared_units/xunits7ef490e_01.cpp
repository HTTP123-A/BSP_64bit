// xunits7ef490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xunits7ef490e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout7ef490e {
namespace {
// 7F81C0
// to polish: 4 places without a name
void NoseArt_SetSelection(NoseArt* self, Object_2* object) {
    auto* object2 = &self->field_104;
    s32 value = 0;
    for (;;) {
        const s32 value2 = at<s32>(object, value * 4);
        if (at<s32>(object2, -36) != value2) {
            at<s32>(object2, -36) = value2;
            auto* child_0 = object2->field_0.get();
            if (child_0) {
                letGo(child_0);
                object2->field_0.address = 0;
            }
        }
        ++value;
        object2 = advance(object2, 4);
        if (value >= 3) return;
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_NoseArt_SetSelection), "auto_shared_units", "NoseArt_SetSelection", GAME_MEMBER(NoseArt_SetSelection)},
};
extern "C" const x32::Fn k3a_007F81C0 = GAME_MEMBER(NoseArt_SetSelection); extern "C" void k3_007F81C0(x32::Cpu& c) { k3a_007F81C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
