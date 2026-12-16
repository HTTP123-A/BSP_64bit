// xscript959120e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript959120e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript959120e {
namespace {
// 959120
// to polish: 3 places without a name
void function_959120(float* to, float* to2, Object_1* object) {
    auto* string = as<String>(advance(object, 8));
    auto* string2 = as<String>(to + 2);
    for (; to != to2; to += 5) {
        *to = object->field_0;
        at<float>(string2, -4) = object->field_4;
        string2->assign(*string);
        at<s32>(string2, 8) = object->field_10;
        string2 = advance(string2, 20);
    }
}

// 959190
s32 function_959190(s32 arg1, s32 arg2, s32 arg3) {
    exe::copy_backward_14(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 - value * 20;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_959120), "auto_script", "function_959120", GAME_CDECL(function_959120)},
    {EXE_ROW(fn::script::function_959190), "auto_script", "function_959190", GAME_CDECL(function_959190)},
};
extern "C" const x32::Fn k3a_00959120 = GAME_CDECL(function_959120); extern "C" void k3_00959120(x32::Cpu& c) { k3a_00959120(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
