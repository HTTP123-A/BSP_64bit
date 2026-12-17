// xshared4bfa40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4bfa40e_types.h"

namespace game::xshared4bfa40e {
constexpr u32 kTable_FrameJobOwner = game::exe::var::rdata::rdata_CE7520;   // table of functions
constexpr u32 kTable_FrameJobOwner_ = game::exe::var::rdata::rdata_CE7554;   // table of functions
constexpr u32 kTable_FrameJobOwner__ = game::exe::var::rdata::rdata_CE7550;   // table of functions
constexpr u32 kTable_MissionEntityLock = game::exe::var::rdata::rdata_CE7548;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_bL = game::exe::var::text::bL;   // "`bL"
inline s32& g_F878FC = global<s32>(game::exe::var::missionEntityLock::at);
inline s32& g_109CF08 = global<s32>(game::exe::var::data::data_109CF08);
namespace exe {
inline s32 FrameJobPool_Construct(Word self, Word a1) { return callVia<s32>(k3_00BE3040, game::exe::fn::app::BSP_FrameJobPool_Construct, self, {a1}); }
inline s32 FrameJobPool_Destroy(Word self) { return callVia<s32>(k3_00BE30C0, game::exe::fn::app::BSP_FrameJobPool_Destroy, self); }
inline s32 Profiler_EndCounter(Word self, Word a1) { return callVia<s32>(k3_00BE3660, game::exe::fn::other::BSP_Profiler_EndCounter, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 CG_scalar_deleting_dtor(Word self, Word a1) { return callVia<s32>(k3_004BFB30, game::exe::fn::other::CG_scalar_deleting_dtor_004bfb30, self, {a1}); }
inline s32 function_4C0FD0(Word self) { return callVia<s32>(k3_004C0FD0, game::exe::fn::network::fn_4C0FD0, self); }
inline Object_9* MissionEntityLock_Get(Word self) { return callVia<Object_9*>(k3_004C1570, game::exe::fn::unitLife::unitsLock, self); }
inline Profiler* Profiler_GetInstance(Word self) { return callVia<Profiler*>(k3_004C1DD0, game::exe::fn::other::BSP_Profiler_GetInstance, self); }
inline s32 function_4C1F70(Word self) { return callVia<s32>(k3_004C1F70, game::exe::fn::other::fn_4C1F70, self); }
inline s32 function_4C2140(Word self, Word a1) { return callVia<s32>(k3_004C2140, game::exe::fn::other::fn_4C2140, self, {a1}); }
inline s32 PooledStringList_AllocateSentinel() { return callVia<s32>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
}
}
