// xscript958910e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript958910e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript958910e {
namespace {
// 958910
// to polish: 7 places without a name
float* copy_backward_14(Object_1* object, Object_1* object2, float* to) {
    if (object != object2) {
        auto* string = as<String>(to + 2);
        auto* string2 = as<String>(advance(object2, 8));
        for (;;) {
            auto* object3 = advance(object2, -20);
            to += -5;
            string2 = advance(string2, -20);
            *to = at<float>(object2, -20);
            string = advance(string, -20);
            at<float>(string, -4) = at<float>(string2, -4);
            string->assign(*string2);
            at<s32>(string, 8) = at<s32>(string2, 8);
            if (object3 == object) break;
            object2 = object3;
        }
    }
    return to;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::copy_backward_14_00958910), "auto_script", "copy_backward_14", GAME_CDECL(copy_backward_14)},
};
extern "C" const x32::Fn k3a_00958910 = GAME_CDECL(copy_backward_14); extern "C" void k3_00958910(x32::Cpu& c) { k3a_00958910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
