// xsharedbe2c50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbe2c50e_types.h"

namespace game::xsharedbe2c50e {
constexpr u32 kFunction_FrameJobPool_ThreadEntry = 0xBE2BA0;
constexpr u32 kImport_CloseHandle = 0xCE225C;   // import
constexpr u32 kImport_GetCurrentThreadId = 0xCE223C;   // import
constexpr u32 kImport_InterlockedIncrement = 0xCE221C;   // import
constexpr u32 kImport_SetThreadPriority = 0xCE22A0;   // import
constexpr u32 kImport_WaitForMultipleObjects = 0xCE21FC;   // import
constexpr u32 kTable_DebugFeatureOwner = 0xD68B94;   // table of functions
constexpr u32 kTable_FrameJobPool = 0xD68638;   // table of functions
constexpr u32 kTable_FrameJobPool_ = 0xD68650;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_cRoot = 0xD68BBC;   // "cRoot"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_CE2238 = global<s32>(0xCE2238);
inline s32& g_109DB70 = global<s32>(0x109DB70);
inline s32& g_109DB74 = global<s32>(0x109DB74);
inline u8& g_109DB80 = global<u8>(0x109DB80);
namespace exe {
inline Object_6* Event_Create(Word self) { return callVia<Object_6*>(k3_00BD1970, 0xBD1970, self); }
inline s32 RandomThreads_RegisterCurrent() { return call<s32>(0xBD2FE0, 0); }
inline s32 RandomThreads_UnregisterCurrent() { return callVia<s32>(k3_00BD3050, 0xBD3050, 0); }
inline s32 FrameJobPool_CreateWorkers(Word self, Word a1) { return call<s32>(0xBE2C70, self, {a1}); }
inline s32 FrameJobPool_StopWorkers(Word self) { return callVia<s32>(k3_00BE2DA0, 0xBE2DA0, self); }
inline s32 FrameJobPool_ReadProcessorEnvironment() { return callVia<s32>(k3_00BE4800, 0xBE4800, 0); }
inline Object_3* operator_new(Word a1) { return call<Object_3*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_12* TypeId_GetCounterSingleton(Word self) { return callVia<Object_12*>(k3_006FAC20, 0x6FAC20, self); }
}
}
