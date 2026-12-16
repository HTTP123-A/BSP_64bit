// xships4e5980e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4e5980e_types.h"

namespace game::xships4e5980e {
constexpr u32 kTable_LandingPoint = 0xCE90E0;   // table of functions
constexpr u32 kTable_LandingPoint_ = 0xCE90C4;   // table of functions
constexpr u32 kTable_LandingPoint__ = 0xCE90BC;   // table of functions
constexpr u32 kTable_LandingPoint___ = 0xCE90B8;   // table of functions
constexpr u32 kTable_NavPoint = 0xCE8550;   // table of functions
constexpr u32 kTable_NavPoint_ = 0xCE852C;   // table of functions
constexpr u32 kTable_NavPoint__ = 0xCE8528;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kText_LandingPoint = 0xCE9238;   // "LandingPoint"
constexpr u32 kText_fN = 0xCE8534;   // " fN"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_4E7A10() { return call<s32>(0x4E7A10, 0); }
inline s32 SceneUnit_RegisterLaunchStock(Word self, Word ebx_) { return callWith<s32>(0x4E96D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandingPoint_Destruct(Word self) { return call<s32>(0x6ACB40, self); }
inline s32 AirOps_RegisterPartyPlaneStock(Word self) { return callVia<s32>(k3_006BCF40, 0x6BCF40, self); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, 0x928630, self, {a1, a2}); }
}
}
