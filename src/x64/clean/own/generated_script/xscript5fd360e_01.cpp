// xscript5fd360e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript5fd360e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript5fd360e {
namespace {
// 5FD360
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_5FD360(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_HudPauseScreen_RunLuaCommand;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = esi;
    word14 = edi;
    edi = arg1;
    { const u32 result = u32(edi); zero = result == 0; }
    esi = arg2;
    word4 = 0;
    if (zero) goto at5FD3DF;
    { const u32 result = u32(esi); zero = result == 0; }
    eax = esi;
    if (!zero) goto at5FD396;
    eax = game::exe::var::data::data_E19684;
at5FD396:
    ecx = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(ecx + 0x1A08);
    ecx = memory<u32>(edx + 4);
    word18 = 2;
    word1C = 0;
    word20 = 0;
    word24 = eax;
    enter(c, entry - 0x24, game::exe::fn::script::BSP_LuaMachine_RunString, game::exe::fn::script::BSP_HudPauseScreen_RunLuaCommand + 0x51);  // LuaMachine_RunString
    { const u32 result = u32(eax); zero = result == 0; }
    eax = esi;
    if (zero) goto at5FD3C8;
    if (esi != 0) goto at5FD3C0;
    eax = game::exe::var::data::data_E19684;
at5FD3C0:
    word18 = eax;
    word1C = game::exe::var::text::Nem_sikerult_vegrehajtani_a_s_lua_paranc_CF3E78;
    goto at5FD3D7;
at5FD3C8:
    if (esi != 0) goto at5FD3D1;
    eax = game::exe::var::data::data_E19684;
at5FD3D1:
    word18 = eax;
    word1C = game::exe::var::text::s_lua_parancs_vegrehajtva_az_ingame_paus;  // "%s lua parancs vegrehajtva az ingame pausemenuben."
at5FD3D7:
    enter(c, entry - 0x1C, game::exe::fn::planes::complain, game::exe::fn::script::BSP_HudPauseScreen_RunLuaCommand + 0x7C);
at5FD3DF:
    { const u32 result = u32(esi); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at5FD3FE;
    word18 = 1;
    edi += 1;
    word1C = edi;
    word20 = esi;
    enter(c, entry - 0x20, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_HudPauseScreen_RunLuaCommand + 0x97);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_HudPauseScreen_RunLuaCommand + 0x9E);  // SizedStoragePool_ReturnBlock
at5FD3FE:
    ecx = wordC;
    edi = word14;
    memory<u32>(x32::g_fs) = ecx;
    esi = word10;
    c.esp = entry + 0xC; return;
}

// 6057E0
float ResponseCurve_Evaluate(ResponseCurve* self, float x1) {
    const s32 value = !(0.0f > x1) ? x1 > 0.0f : -1;
    const float x = float(value);
    if (!(x1 > 0.0f)) x1 = -0.0f - x1;
    const float interpolateClamped = exe::Math_InterpolateClamped(self->field_0, 0, self->field_4, 1.0f, x1);
    const float x2 = interpolateClamped * x;
    const float x_8 = self->field_8;
    return x2 * (1.0f - x_8) + interpolateClamped * x2 * x_8;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_HudPauseScreen_RunLuaCommand), "auto_script", "HudPauseScreen_RunLuaCommand", enter_5FD360},
    {EXE_ROW(fn::script::BSP_ResponseCurve_Evaluate), "auto_script", "ResponseCurve_Evaluate", GAME_MEMBER(ResponseCurve_Evaluate)},
};
extern "C" const x32::Fn k3a_005FD360 = enter_5FD360; extern "C" void k3_005FD360(x32::Cpu& c) { k3a_005FD360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006057E0 = GAME_MEMBER(ResponseCurve_Evaluate); extern "C" void k3_006057E0(x32::Cpu& c) { k3a_006057E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
