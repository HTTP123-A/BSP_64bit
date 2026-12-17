// xscript5fd360e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript5fd360e_types.h"

namespace game::xscript5fd360e {
constexpr u32 kText_Nem_sikerult_vegrehajtani_a_s_lua_paranc = game::exe::var::text::Nem_sikerult_vegrehajtani_a_s_lua_paranc_CF3E78;   // "Nem sikerult vegrehajtani a: %s lua parancsot az ingame pausemenuben."
constexpr u32 kText_s_lua_parancs_vegrehajtva_az_ingame_paus = game::exe::var::text::s_lua_parancs_vegrehajtva_az_ingame_paus;   // "%s lua parancs vegrehajtva az ingame pausemenuben."
inline Ref<Object_1>& g_E188A8 = global<Ref<Object_1>>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
}
}
