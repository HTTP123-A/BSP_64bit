// xweapons90c5d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons90c5d0e_types.h"

namespace game::xweapons90c5d0e {
constexpr u32 kImport_CreateDirectoryA = game::exe::var::imports::createDirectory;   // import
constexpr u32 kImport_GetLastError = game::exe::var::import::kernel32_GetLastError;   // import
constexpr u32 kImport_SHGetSpecialFolderPathA = game::exe::var::imports::specialFolder;   // import
constexpr u32 kText_Battlestations_Midway_save = game::exe::var::text::Battlestations_Midway_save;   // "\Battlestations-Midway\save"
namespace exe {
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 GlobalConfig_GetSingleton(Word self) { return callVia<s32>(k3_00432650, game::exe::fn::score::settings, self); }
inline float* function_90E740(Word self, Word a1) { return callVia<float*>(k3_0090E740, game::exe::fn::score::ofKind, self, {a1}); }
}
}
