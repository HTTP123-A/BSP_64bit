// xships6f9ca0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6f9ca0e_types.h"

namespace game::xships6f9ca0e {
constexpr u32 kTable_ConvexHullArrays2 = game::exe::vtable::Side;   // table of functions
constexpr u32 kText_cargoEntity = game::exe::var::text::cargoEntity;   // "cargoEntity"
constexpr u32 kText_cargoRelPos = game::exe::var::text::cargoRelPos;   // "cargoRelPos"
constexpr u32 kText_curFloor = game::exe::var::text::curFloor;   // "curFloor"
constexpr u32 kText_state = game::exe::var::text::state;   // "state"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, game::exe::fn::files::BSP_ArchiveReaderRef_Destroy, self); }
inline s32 SaveReader_ReadObserverRef(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006CF0A0, game::exe::fn::other::BSP_SaveReader_ReadObserverRef, self, edx_, {a1, a2}); }
inline s32 BombProjectile_CommitStepPose(Word self) { return callVia<s32>(k3_006E1010, game::exe::fn::weapons::BSP_BombProjectile_CommitStepPose, self); }
inline s32 BombProjectile_PlaceStepPose(Word self, Word a1) { return callVia<s32>(k3_006E1060, game::exe::fn::weapons::BSP_BombProjectile_PlaceStepPose, self, {a1}); }
inline s32 BulletClass_ResolveLinkedClass(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::weapons::BSP_BulletClass_ResolveLinkedClass, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
