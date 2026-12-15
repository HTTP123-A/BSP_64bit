// xoceanb9dc20y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xoceanb9dc20y_types.h"

namespace game::xoceanb9dc20y {
constexpr u32 kText_Invalid_Wave_Damp_texture_MIPLEVELS_NEED = 0xD6392C;   // "Invalid Wave Damp texture MIPLEVELS NEEDED : %s\n"
constexpr u32 kText_Invalid_Wave_Damp_texture_s = 0xD63960;   // "Invalid Wave Damp texture : %s\n"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_7>& g_F8D394 = global<Ref<Object_7>>(0xF8D394);
namespace exe {
inline Object_13* LogicalTextureBase_GetNameAddress(Word self) { return call<Object_13*>(0xB33E40, self); }
inline u32 NativeTaggedB3_read_dword_14(Word self) { return call<u32>(0xB33E50, self); }
inline s32 OceanByteVector_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(0xB9DF80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
}
}
