// xmixedbf3a80r_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmixedbf3a80r_types.h"

namespace game::xmixedbf3a80r {
constexpr u32 kImport_FileTimeToSystemTime = game::exe::var::import::kernel32_FileTimeToSystemTime;   // import
constexpr u32 kImport_GetFileAttributesExA = game::exe::var::import::kernel32_GetFileAttributesExA;   // import
constexpr u32 kImport_GetLastError = game::exe::var::import::kernel32_GetLastError;   // import
constexpr u32 kText_cPhysicalDirectoryX86_GetFileDate_GetFil = game::exe::var::text::cPhysicalDirectoryX86_GetFileDate_GetFil;   // "cPhysicalDirectoryX86::GetFileDate: GetFileAttributesEx failed on %s with %d"
inline Ref<Object_4>& g_109CEEC = global<Ref<Object_4>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
}
}
