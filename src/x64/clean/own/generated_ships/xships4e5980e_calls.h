// xships4e5980e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4e5980e_types.h"

namespace game::xships4e5980e {
constexpr u32 kTable_LandingPoint = game::exe::var::rdata::rdata_CE90E0;   // table of functions
constexpr u32 kTable_LandingPoint_ = game::exe::var::rdata::rdata_CE90C4;   // table of functions
constexpr u32 kTable_LandingPoint__ = game::exe::var::rdata::rdata_CE90BC;   // table of functions
constexpr u32 kTable_LandingPoint___ = game::exe::var::rdata::rdata_CE90B8;   // table of functions
constexpr u32 kTable_NavPoint = game::exe::vtable::NavPoint;   // table of functions
constexpr u32 kTable_NavPoint_ = game::exe::vtable::NavPoint2;   // table of functions
constexpr u32 kTable_NavPoint__ = game::exe::vtable::NavPoint3;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
constexpr u32 kText_LandingPoint = game::exe::var::text::LandingPoint;   // "LandingPoint"
constexpr u32 kText_fN = game::exe::vtable::TextFN;   // " fN"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_4E7A10() { return callVia<s32>(k3_004E7A10, game::exe::fn::other::fn_4E7A10, 0); }
inline s32 SceneUnit_RegisterLaunchStock(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_SceneUnit_RegisterLaunchStock, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandingPoint_Destruct(Word self) { return callVia<s32>(k3_006ACB40, game::exe::fn::planes::BSP_LandingPoint_Destruct, self); }
inline s32 AirOps_RegisterPartyPlaneStock(Word self) { return callVia<s32>(k3_006BCF40, game::exe::fn::planes::BSP_AirOps_RegisterPartyPlaneStock, self); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, game::exe::fn::units::constructEntity, self, {a1, a2}); }
}
}
