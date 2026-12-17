// xsharedbe2c50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbe2c50e_types.h"

namespace game::xsharedbe2c50e {
constexpr u32 kFunction_FrameJobPool_ThreadEntry = game::exe::fn::app::BSP_FrameJobPool_ThreadEntry;
constexpr u32 kImport_CloseHandle = game::exe::var::imports::closeHandle;   // import
constexpr u32 kImport_GetCurrentThreadId = game::exe::var::import::kernel32_GetCurrentThreadId;   // import
constexpr u32 kImport_InterlockedIncrement = game::exe::var::imports::interlockedIncrement;   // import
constexpr u32 kImport_SetThreadPriority = game::exe::var::import::kernel32_SetThreadPriority;   // import
constexpr u32 kImport_WaitForMultipleObjects = game::exe::var::import::kernel32_WaitForMultipleObjects;   // import
constexpr u32 kTable_DebugFeatureOwner = game::exe::var::rdata::rdata_D68B94;   // table of functions
constexpr u32 kTable_FrameJobPool = game::exe::var::rdata::rdata_D68638;   // table of functions
constexpr u32 kTable_FrameJobPool_ = game::exe::var::rdata::rdata_D68650;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_cRoot = game::exe::var::text::cRoot;   // "cRoot"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_CE2238 = global<s32>(game::exe::var::import::kernel32_CreateThread);
inline s32& g_109DB70 = global<s32>(game::exe::var::data::data_109DB70);
inline s32& g_109DB74 = global<s32>(game::exe::var::data::data_109DB74);
inline u8& g_109DB80 = global<u8>(game::exe::var::data::data_109DB80);
namespace exe {
inline Object_6* Event_Create(Word self) { return callVia<Object_6*>(k3_00BD1970, game::exe::fn::other::BSP_Event_Create, self); }
inline s32 RandomThreads_RegisterCurrent() { return callVia<s32>(k3_00BD2FE0, game::exe::fn::shared::threadBegins, 0); }
inline s32 RandomThreads_UnregisterCurrent() { return callVia<s32>(k3_00BD3050, game::exe::fn::shared::threadEnds, 0); }
inline s32 FrameJobPool_CreateWorkers(Word self, Word a1) { return callVia<s32>(k3_00BE2C70, game::exe::fn::app::BSP_FrameJobPool_CreateWorkers, self, {a1}); }
inline s32 FrameJobPool_StopWorkers(Word self) { return callVia<s32>(k3_00BE2DA0, game::exe::fn::app::BSP_FrameJobPool_StopWorkers, self); }
inline s32 FrameJobPool_ReadProcessorEnvironment() { return callVia<s32>(k3_00BE4800, game::exe::fn::app::BSP_FrameJobPool_ReadProcessorEnvironment, 0); }
inline Object_3* operator_new(Word a1) { return call<Object_3*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_12* TypeId_GetCounterSingleton(Word self) { return callVia<Object_12*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
