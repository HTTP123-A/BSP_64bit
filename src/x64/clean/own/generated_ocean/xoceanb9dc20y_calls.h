// xoceanb9dc20y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xoceanb9dc20y_types.h"

namespace game::xoceanb9dc20y {
constexpr u32 kText_Invalid_Wave_Damp_texture_MIPLEVELS_NEED = game::exe::var::rdata::rdata_D6392C;   // "Invalid Wave Damp texture MIPLEVELS NEEDED : %s\n"
constexpr u32 kText_Invalid_Wave_Damp_texture_s = game::exe::var::rdata::rdata_D63960;   // "Invalid Wave Damp texture : %s\n"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_7>& g_F8D394 = global<Ref<Object_7>>(game::exe::var::mission::renderer);
namespace exe {
inline Object_13* LogicalTextureBase_GetNameAddress(Word self) { return callVia<Object_13*>(k3_00B33E40, game::exe::fn::render::BSP_LogicalTextureBase_GetNameAddress, self); }
inline u32 NativeTaggedB3_read_dword_14(Word self) { return callVia<u32>(k3_00B33E50, game::exe::fn::other::BSP_NativeTaggedB3_read_dword_14_00b33e50, self); }
inline s32 OceanByteVector_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::ocean::BSP_OceanByteVector_Resize, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
}
}
