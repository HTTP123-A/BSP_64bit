// xships6f9ca0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6f9ca0e_types.h"

namespace game::xships6f9ca0e {
constexpr u32 kTable_ConvexHullArrays2 = 0xCFB6A0;   // table of functions
constexpr u32 kText_cargoEntity = 0xCFB9E8;   // "cargoEntity"
constexpr u32 kText_cargoRelPos = 0xCFB9DC;   // "cargoRelPos"
constexpr u32 kText_curFloor = 0xCFB9D0;   // "curFloor"
constexpr u32 kText_state = 0xCE7324;   // "state"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, 0x410630, self); }
inline s32 SaveReader_ReadObserverRef(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006CF0A0, 0x6CF0A0, self, edx_, {a1, a2}); }
inline s32 BombProjectile_CommitStepPose(Word self) { return callVia<s32>(k3_006E1010, 0x6E1010, self); }
inline s32 BombProjectile_PlaceStepPose(Word self, Word a1) { return call<s32>(0x6E1060, self, {a1}); }
inline s32 BulletClass_ResolveLinkedClass(Word self, Word ebx_) { return callWith<s32>(0x6E97F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
