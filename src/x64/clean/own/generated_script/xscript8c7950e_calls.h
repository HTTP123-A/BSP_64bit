// xscript8c7950e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8c7950e_types.h"

namespace game::xscript8c7950e {
constexpr u32 kImport_OutputDebugStringA = 0xCE2274;   // import
constexpr u32 kImport_QueryPerformanceCounter = 0xCE2270;   // import
constexpr u32 kImport_QueryPerformanceFrequency = 0xCE2278;   // import
constexpr u32 kText_luaMW_MemoryStatus_failed = 0xD152F8;   // "luaMW_MemoryStatus failed:"
constexpr u32 kText_luaMW_Region_failed = 0xD15314;   // "luaMW_Region failed:"
constexpr u32 kText_luaMW_StartMeasure_failed = 0xD15284;   // "luaMW_StartMeasure failed:"
constexpr u32 kText_luaMW_StopMeasure_failed = 0xD152C4;   // "luaMW_StopMeasure failed:"
constexpr u32 kText_luaMW_TerminateExecution_failed = 0xD153A4;   // "luaMW_TerminateExecution failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
constexpr u32 kText_tickcount_d_realtime_f_ms_fps_f = 0xD152A0;   // "tickcount:%d realtime:%f ms fps:%f\n"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline u8& g_E1AE75 = global<u8>(0xE1AE75);
inline float& g_F876A4 = global<float>(0xF876A4);
inline u32& g_F887E0 = global<u32>(0xF887E0);
inline s32& g_F887E4 = global<s32>(0xF887E4);
inline float& g_F887E8 = global<float>(0xF887E8);
inline s32& g_F887EC = global<s32>(0xF887EC);
inline s32& g_F887F4 = global<s32>(0xF887F4);
inline u8& g_F887F8 = global<u8>(0xF887F8);
inline Ref<Object_9>& g_109CEFC = global<Ref<Object_9>>(0x109CEFC);
namespace exe {
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaObject_PushCString(Word self, Word a1) { return call<s32>(0xB66710, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {}); }
inline s32 Win32_GetUserGeographyRegion() { return call<s32>(0x439100, 0); }
}
}
