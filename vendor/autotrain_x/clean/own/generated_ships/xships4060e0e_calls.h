// xships4060e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships4060e0e_types.h"

namespace game::xships4060e0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline Ref<Ref<Object_2>>& g_109EA00 = global<Ref<Ref<Object_2>>>(0x109EA00);
inline s32& g_109EA04 = global<s32>(0x109EA04);
inline s32& g_109EA08 = global<s32>(0x109EA08);
inline s32& g_109EA30 = global<s32>(0x109EA30);
inline Ref<Ref<Object_4>>& g_109EA34 = global<Ref<Ref<Object_4>>>(0x109EA34);
inline u32& g_109EA40 = global<u32>(0x109EA40);
namespace exe {
inline s32 DYN_Vector4_SetCapacity(Word eax_, Word esi_) { return callWith<s32>(0x40EE00, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {}); }
}
}
