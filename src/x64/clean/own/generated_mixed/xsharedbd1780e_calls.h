// xsharedbd1780e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbd1780e_types.h"

namespace game::xsharedbd1780e {
constexpr u32 kImport_CloseHandle = game::exe::var::imports::closeHandle;   // import
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_GetCurrentThreadId = game::exe::var::import::kernel32_GetCurrentThreadId;   // import
constexpr u32 kImport_GetLastError = game::exe::var::import::kernel32_GetLastError;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kImport_ResetEvent = game::exe::var::import::kernel32_ResetEvent;   // import
constexpr u32 kImport_SetEvent = game::exe::var::import::kernel32_SetEvent;   // import
constexpr u32 kImport_WaitForSingleObject = game::exe::var::import::kernel32_WaitForSingleObject;   // import
constexpr u32 kTable_Event = game::exe::var::rdata::rdata_D68208;   // table of functions
constexpr u32 kTable_Event_ = game::exe::var::rdata::rdata_D6821C;   // table of functions
inline Ref<Object_4>& g_1090AC0 = global<Ref<Object_4>>(game::exe::var::data::data_1090AC0);
inline s32& g_1090AC4 = global<s32>(game::exe::var::data::data_1090AC4);
inline s32* const table_1090AC4 = &global<s32>(game::exe::var::data::data_1090AC4);
inline s32& g_1090AC8 = global<s32>(game::exe::var::data::data_1090AC8);
inline s32& g_1090ACC = global<s32>(game::exe::var::data::data_1090ACC);
inline s32& g_1090AD0 = global<s32>(game::exe::var::data::data_1090AD0);
inline s32& g_1090AD4 = global<s32>(game::exe::var::data::data_1090AD4);
inline s32& g_1090AD8 = global<s32>(game::exe::var::data::data_1090AD8);
inline s32& g_1090ADC = global<s32>(game::exe::var::data::data_1090ADC);
inline s32& g_1090AE0 = global<s32>(game::exe::var::data::data_1090AE0);
inline s32& g_1090AE4 = global<s32>(game::exe::var::data::data_1090AE4);
inline s32& g_1090AE8 = global<s32>(game::exe::var::data::data_1090AE8);
inline s32& g_1090AEC = global<s32>(game::exe::var::data::data_1090AEC);
namespace exe {
inline s32 RandomState_NextU32(Word self) { return callVia<s32>(k3_00BA2C20, game::exe::fn::ocean::random, self); }
inline s32 GameAllocator_AllocateBlock(Word self, Word a1) { return callVia<s32>(k3_00BD11F0, game::exe::fn::other::BSP_GameAllocator_AllocateBlock, self, {a1}); }
inline s32 GameAllocator_ReturnBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD1620, game::exe::fn::other::BSP_GameAllocator_ReturnBlock, self, {a1, a2}); }
inline GameAllocator* GameAllocator_GetSingleton(Word self) { return callVia<GameAllocator*>(k3_00BD1680, game::exe::fn::app::BSP_GameAllocator_GetSingleton, self); }
inline Object_4* CriticalSection_Create() { return callVia<Object_4*>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline RandomState* RandomThreads_GetState(Word self) { return callVia<RandomState*>(k3_00BD2ED0, game::exe::fn::other::BSP_RandomThreads_GetState, self); }
inline s32 RandomState_Seed(Word self, Word a1) { return callVia<s32>(k3_00BF0CF0, game::exe::fn::other::BSP_RandomState_Seed, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
