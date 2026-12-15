// xmixedbf3a80r_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmixedbf3a80r_types.h"

namespace game::xmixedbf3a80r {
constexpr u32 kImport_FileTimeToSystemTime = 0xCE211C;   // import
constexpr u32 kImport_GetFileAttributesExA = 0xCE2118;   // import
constexpr u32 kImport_GetLastError = 0xCE2258;   // import
constexpr u32 kText_cPhysicalDirectoryX86_GetFileDate_GetFil = 0xD68E70;   // "cPhysicalDirectoryX86::GetFileDate: GetFileAttributesEx failed on %s with %d"
inline Ref<Object_4>& g_109CEEC = global<Ref<Object_4>>(0x109CEEC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
}
}
