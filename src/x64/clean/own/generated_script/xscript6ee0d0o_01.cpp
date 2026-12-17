// xscript6ee0d0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6ee0d0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript6ee0d0o {
namespace {
// 6EE0D0
// to be polished: plain form, because: plain form asked for
void enter_6EE0D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_LuaVariantPair_Construct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    eax = arg1;
    word14 = esi;
    esi = ecx;
    word18 = eax;
    word10 = esi;
    enter(c, entry - 0x18, game::exe::fn::script::lua_key_copy_00884ef0, game::exe::fn::script::BSP_LuaVariantPair_Construct + 0x27);  // lua_key_copy_00884ef0
    ecx = arg2;
    word18 = ecx;
    ecx = esi + 0x10;
    word4 = 0;
    enter(c, entry - 0x18, game::exe::fn::other::variant_copy_construct_00886da0, game::exe::fn::script::BSP_LuaVariantPair_Construct + 0x3C);  // variant_copy_construct_00886da0
    ecx = wordC;
    eax = esi;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_LuaVariantPair_Construct), "auto_script", "LuaVariantPair_Construct", enter_6EE0D0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006EE0D0 = &::game::xscript6ee0d0o::enter_6EE0D0; extern "C" void k3_006EE0D0(x32::Cpu& c) { k3a_006EE0D0(c); }   // K3 direct target (batch 6: adapter of this module)
