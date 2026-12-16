// xshared4bfa40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4bfa40e_types.h"

namespace game::xshared4bfa40e {
constexpr u32 kTable_FrameJobOwner = 0xCE7520;   // table of functions
constexpr u32 kTable_FrameJobOwner_ = 0xCE7554;   // table of functions
constexpr u32 kTable_FrameJobOwner__ = 0xCE7550;   // table of functions
constexpr u32 kTable_MissionEntityLock = 0xCE7548;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_bL = 0xCE7608;   // "`bL"
inline s32& g_F878FC = global<s32>(0xF878FC);
inline s32& g_109CF08 = global<s32>(0x109CF08);
namespace exe {
inline s32 FrameJobPool_Construct(Word self, Word a1) { return callVia<s32>(k3_00BE3040, 0xBE3040, self, {a1}); }
inline s32 FrameJobPool_Destroy(Word self) { return callVia<s32>(k3_00BE30C0, 0xBE30C0, self); }
inline s32 Profiler_EndCounter(Word self, Word a1) { return call<s32>(0xBE3660, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 CG_scalar_deleting_dtor(Word self, Word a1) { return call<s32>(0x4BFB30, self, {a1}); }
inline s32 function_4C0FD0(Word self) { return callVia<s32>(k3_004C0FD0, 0x4C0FD0, self); }
inline Object_9* MissionEntityLock_Get(Word self) { return call<Object_9*>(0x4C1570, self); }
inline Profiler* Profiler_GetInstance(Word self) { return call<Profiler*>(0x4C1DD0, self); }
inline s32 function_4C1F70(Word self) { return call<s32>(0x4C1F70, self); }
inline s32 function_4C2140(Word self, Word a1) { return call<s32>(0x4C2140, self, {a1}); }
inline s32 PooledStringList_AllocateSentinel() { return call<s32>(0x4C3020, 0); }
}
}
