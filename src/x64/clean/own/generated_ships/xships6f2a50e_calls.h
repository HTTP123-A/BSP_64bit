// xships6f2a50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6f2a50e_types.h"

namespace game::xships6f2a50e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_HudWeaponGroupArray = game::exe::vtable::WeaponGroupUnitWatcher;   // table of functions
constexpr u32 kText_closetoship = game::exe::var::text::closetoship;   // "closetoship"
namespace exe {
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 ObserverHandle_Construct(Word self, Word a1) { return callVia<s32>(k3_00545F50, game::exe::fn::other::BSP_ObserverHandle_Construct_00545f50, self, {a1}); }
inline EntityPose* function_6AC220(Word self) { return callVia<EntityPose*>(k3_006AC220, game::exe::fn::ai::buildingPadOccupant, self); }
inline s32 BuildingPad_SetOccupant(Word self, Word a1) { return callVia<s32>(k3_006AC490, game::exe::fn::buildingPad::setOccupant, self, {a1}); }
inline s32 ScenePropertyBag_Clone(Word self) { return callVia<s32>(k3_008F41F0, game::exe::fn::scenePropertyBag::clone, self); }
}
}
