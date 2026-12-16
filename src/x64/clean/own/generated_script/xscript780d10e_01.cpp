// xscript780d10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript780d10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript780d10e {
namespace {
// 780D10
s32 TMPL_LuaVariantPair_CopyConstruct(s32 value, s32 arg1) {
    exe::lua_key_copy(value, arg1);
    exe::variant_copy_construct(value + 16, arg1 + 16);
    return value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::TMPL_LuaVariantPair_CopyConstruct_00780d10), "auto_script", "TMPL_LuaVariantPair_CopyConstruct", GAME_MEMBER(TMPL_LuaVariantPair_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00780D10 = GAME_MEMBER(TMPL_LuaVariantPair_CopyConstruct); extern "C" void k3_00780D10(x32::Cpu& c) { k3a_00780D10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
