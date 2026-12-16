// xships6f2a50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6f2a50e_types.h"

namespace game::xships6f2a50e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_HudWeaponGroupArray = 0xCEDDA0;   // table of functions
constexpr u32 kText_closetoship = 0xCFB630;   // "closetoship"
namespace exe {
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 ObserverHandle_Construct(Word self, Word a1) { return call<s32>(0x545F50, self, {a1}); }
inline EntityPose* function_6AC220(Word self) { return callVia<EntityPose*>(k3_006AC220, 0x6AC220, self); }
inline s32 BuildingPad_SetOccupant(Word self, Word a1) { return callVia<s32>(k3_006AC490, 0x6AC490, self, {a1}); }
inline s32 ScenePropertyBag_Clone(Word self) { return call<s32>(0x8F41F0, self); }
}
}
