// xshared7b6ea0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared7b6ea0e_types.h"

namespace game::xshared7b6ea0e {
constexpr u32 kTable_FiringGunRegistry = game::exe::var::rdata::rdata_D05A80;   // table of functions
constexpr u32 kTable_PlaneFlightController = game::exe::vtable::PlanesDynamics;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_F87294 = global<s32>(game::exe::var::data::data_F87294);
inline s32& g_F87440 = global<s32>(game::exe::var::data::data_F87440);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 ProjectileShot_SetAirMode(Word self, Word a1) { return callVia<s32>(k3_006E6410, game::exe::fn::other::BSP_ProjectileShot_SetAirMode, self, {a1}); }
inline s32 BotTaskRocket_Destruct(Word self) { return callVia<s32>(k3_007B7E10, game::exe::fn::weapons::BSP_BotTaskRocket_Destruct, self); }
inline s32 PodArray64_Reserve(Word self, Word a1) { return callVia<s32>(k3_007BD600, game::exe::fn::other::BSP_PodArray64_Reserve, self, {a1}); }
inline s32 STL_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_007CD3F0, game::exe::fn::other::STL_DestroyRange_007cd3f0, self, edx_, {a1, a2}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
