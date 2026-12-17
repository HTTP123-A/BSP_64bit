// xscript8c7950e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8c7950e_types.h"

namespace game::xscript8c7950e {
constexpr u32 kImport_OutputDebugStringA = game::exe::var::import::kernel32_OutputDebugStringA;   // import
constexpr u32 kImport_QueryPerformanceCounter = game::exe::var::import::kernel32_QueryPerformanceCounter;   // import
constexpr u32 kImport_QueryPerformanceFrequency = game::exe::var::import::kernel32_QueryPerformanceFrequency;   // import
constexpr u32 kText_luaMW_MemoryStatus_failed = game::exe::var::text::luaMW_MemoryStatus_failed;   // "luaMW_MemoryStatus failed:"
constexpr u32 kText_luaMW_Region_failed = game::exe::var::text::luaMW_Region_failed;   // "luaMW_Region failed:"
constexpr u32 kText_luaMW_StartMeasure_failed = game::exe::var::text::luaMW_StartMeasure_failed;   // "luaMW_StartMeasure failed:"
constexpr u32 kText_luaMW_StopMeasure_failed = game::exe::var::text::luaMW_StopMeasure_failed;   // "luaMW_StopMeasure failed:"
constexpr u32 kText_luaMW_TerminateExecution_failed = game::exe::var::text::luaMW_TerminateExecution_failed;   // "luaMW_TerminateExecution failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
constexpr u32 kText_tickcount_d_realtime_f_ms_fps_f = game::exe::var::rdata::rdata_D152A0;   // "tickcount:%d realtime:%f ms fps:%f\n"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline u8& g_E1AE75 = global<u8>(game::exe::var::menu::quitAnswerValue);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline u32& g_F887E0 = global<u32>(game::exe::var::data::data_F887E0);
inline s32& g_F887E4 = global<s32>(game::exe::var::data::data_F887E4);
inline float& g_F887E8 = global<float>(game::exe::var::data::data_F887E8);
inline s32& g_F887EC = global<s32>(game::exe::var::data::data_F887EC);
inline s32& g_F887F4 = global<s32>(game::exe::var::data::data_F887F4);
inline u8& g_F887F8 = global<u8>(game::exe::var::data::data_F887F8);
inline Ref<Object_9>& g_109CEFC = global<Ref<Object_9>>(game::exe::var::data::data_109CEFC);
namespace exe {
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaObject_PushCString(Word self, Word a1) { return callVia<s32>(k3_00B66710, game::exe::fn::script::BSP_LuaObject_PushCString, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {}); }
inline s32 Win32_GetUserGeographyRegion() { return callVia<s32>(k3_00439100, game::exe::fn::win32::getUserGeographyRegion, 0); }
}
}
