// xships519240e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships519240e_types.h"

namespace game::xships519240e {
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kTable_ShipCamera = game::exe::var::rdata::rdata_CEC440;   // table of functions
constexpr u32 kTable_ShipCamera_ = game::exe::var::rdata::rdata_CEC424;   // table of functions
constexpr u32 kTable_ShipCamera__ = game::exe::var::rdata::rdata_CEC41C;   // table of functions
constexpr u32 kTable_ShipCamera___ = game::exe::var::rdata::rdata_CEC404;   // table of functions
namespace exe {
inline s32 CameraMover_DestructBase(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::camera::BSP_CameraMover_DestructBase, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline s32 CameraMover_ConstructBase(Word self) { return callVia<s32>(k3_00432750, game::exe::fn::camera::BSP_CameraMover_ConstructBase, self); }
}
}
