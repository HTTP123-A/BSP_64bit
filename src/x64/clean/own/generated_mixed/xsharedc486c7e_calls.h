// xsharedc486c7e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedc486c7e_types.h"

namespace game::xsharedc486c7e {
constexpr u32 kFunction_CDEB70 = 0xCDEB70;
constexpr u32 kFunction_CDF2C0 = 0xCDF2C0;
constexpr u32 kFunction_CG_command_type_dtor = 0xCDC6A0;
constexpr u32 kFunction_GameSettings_DestroyStatic = 0xCDEEC0;
constexpr u32 kFunction_GameSettings_ShutdownAntialias = 0xCDEE80;
constexpr u32 kFunction_GameSettings_ShutdownResolutions = 0xCDEE40;
constexpr u32 kFunction_PropertyRecordPool_AtExit = 0xCD9260;
constexpr u32 kImport_InitializeCriticalSection = 0xCE220C;   // import
constexpr u32 kTable_CommandClass = 0xCFB3A4;   // table of functions
constexpr u32 kText_MAux = 0xCFD880;   // "MAux"
inline s32& g_E08EF8 = global<s32>(0xE08EF8);
inline s32& g_E08EFC = global<s32>(0xE08EFC);
inline s32& g_E19A68 = global<s32>(0xE19A68);
inline u8& g_E19B51 = global<u8>(0xE19B51);
inline s32& g_E19B64 = global<s32>(0xE19B64);
inline s32& g_E19B68 = global<s32>(0xE19B68);
inline Ref<TypeId>& g_E19B6C = global<Ref<TypeId>>(0xE19B6C);
inline s32& g_E19B70 = global<s32>(0xE19B70);
inline s32& g_F8769C = global<s32>(0xF8769C);
inline s32& g_F876C4 = global<s32>(0xF876C4);
inline s32& g_F876C8 = global<s32>(0xF876C8);
inline s32& g_F876F8 = global<s32>(0xF876F8);
inline s32& g_F876FC = global<s32>(0xF876FC);
inline s32& g_F8772C = global<s32>(0xF8772C);
inline s32& g_F87730 = global<s32>(0xF87730);
inline s32& g_F87760 = global<s32>(0xF87760);
inline s32& g_F87764 = global<s32>(0xF87764);
inline s32& g_F87794 = global<s32>(0xF87794);
inline s32& g_F87798 = global<s32>(0xF87798);
inline s32& g_F877C8 = global<s32>(0xF877C8);
inline s32& g_F877CC = global<s32>(0xF877CC);
inline s32& g_F877FC = global<s32>(0xF877FC);
inline s32& g_F87800 = global<s32>(0xF87800);
inline s32& g_F87830 = global<s32>(0xF87830);
inline s32& g_F87834 = global<s32>(0xF87834);
inline s32& g_F87864 = global<s32>(0xF87864);
inline s32& g_F87868 = global<s32>(0xF87868);
inline s32& g_F87898 = global<s32>(0xF87898);
inline s32& g_F8789C = global<s32>(0xF8789C);
inline float& g_F878F0 = global<float>(0xF878F0);
inline float& g_F878F4 = global<float>(0xF878F4);
inline float& g_F878F8 = global<float>(0xF878F8);
inline Ref<Object_9>& g_F89998 = global<Ref<Object_9>>(0xF89998);
inline s32& g_F8999C = global<s32>(0xF8999C);
inline s32& g_1090210 = global<s32>(0x1090210);
inline Ref<TypeId>& g_1090214 = global<Ref<TypeId>>(0x1090214);
namespace exe {
inline s32 InitializeSceneResource(Word self) { return callVia<s32>(k3_00B869C0, 0xB869C0, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline float Math_AbsFloat(Word a1) { return callFloat(0x401170, 0, {a1}); }
inline s32 EnumNodePool_Construct14h(Word self) { return call<s32>(0x411050, self); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline s32 CommandList_Append(Word self, Word a1) { return call<s32>(0x6F7D40, self, {a1}); }
inline Object_7* TypeId_GetCounterSingleton(Word self) { return callVia<Object_7*>(k3_006FAC20, 0x6FAC20, self); }
inline s32 GameSettings_Construct(Word self) { return callVia<s32>(k3_008D7710, 0x8D7710, self); }
inline Object_9* function_8FDFD0() { return call<Object_9*>(0x8FDFD0, 0); }
}
}
