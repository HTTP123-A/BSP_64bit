// xplanes43bbf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes43bbf0e_types.h"

namespace game::xplanes43bbf0e {
constexpr u32 kTable_WeatherConfig = 0xCE4934;   // table of functions
constexpr u32 kText_BaseAmplitudes = 0xCE4800;   // "BaseAmplitudes"
constexpr u32 kText_CameraHimbilimbi = 0xCE481C;   // "CameraHimbilimbi"
constexpr u32 kText_DayTime = 0xCE4904;   // "DayTime"
constexpr u32 kText_EveningEnd = 0xCE48B8;   // "EveningEnd"
constexpr u32 kText_EveningStart = 0xCE48C4;   // "EveningStart"
constexpr u32 kText_FireMaxModifier = 0xCE4898;   // "FireMaxModifier"
constexpr u32 kText_FireSmokeModifierDuration = 0xCE4868;   // "FireSmokeModifierDuration"
constexpr u32 kText_Frequencies = 0xCE4810;   // "Frequencies"
constexpr u32 kText_Globals = 0xCE490C;   // "Globals"
constexpr u32 kText_HighNoonMaxVisionRange = 0xCE4850;   // "HighNoonMaxVisionRange"
constexpr u32 kText_MorningEnd = 0xCE48D4;   // "MorningEnd"
constexpr u32 kText_MorningStart = 0xCE48E0;   // "MorningStart"
constexpr u32 kText_NightVisibility = 0xCE48A8;   // "NightVisibility"
constexpr u32 kText_Scripts_datatables_Globals_lua = 0xCE4914;   // "Scripts\datatables\Globals.lua"
constexpr u32 kText_SmokeMaxModifier = 0xCE4884;   // "SmokeMaxModifier"
constexpr u32 kText_StartDayTimeDefault = 0xCE48F0;   // "StartDayTimeDefault"
constexpr u32 kText_ViewModeAmpMultipliers = 0xCE47E8;   // "ViewModeAmpMultipliers"
constexpr u32 kText_WeatherAmpMultipliers = 0xCE47D0;   // "WeatherAmpMultipliers"
constexpr u32 kText_WeatherReconModifiers = 0xCE4838;   // "WeatherReconModifiers"
constexpr u32 kText_default = 0xCE4830;   // "default"
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(0xE188A8);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
inline Ref<ObjectHandle>& g_109CED4 = global<Ref<ObjectHandle>>(0x109CED4);
inline s32& g_109CED8 = global<s32>(0x109CED8);
inline s32& g_109CEDC = global<s32>(0x109CEDC);
namespace exe {
inline s32 Renderer_SetClipPlane(Word self, Word a1, Word a2) { return call<s32>(0xB23E50, self, {a1, a2}); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return call<s32>(0xB24460, self, {a1, a2}); }
inline s32 FUN(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B24510, 0xB24510, self, {a1, a2, a3}); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, 0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline s32 PlaneSet_SetCount(Word self, Word a1) { return call<s32>(0xB65070, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline LuaObject* LuaObject_Assign(Word self, Word a1) { return call<LuaObject*>(0xB67690, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 Camera_GetViewMatrix(Word self) { return call<s32>(0xB6FCB0, self); }
inline s32 Camera_GetProjectionMatrix(Word self) { return callVia<s32>(k3_00B6FCF0, 0xB6FCF0, self); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x444B10, self, {a1, a2, a3, a4, a5}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, 0x444BE0, self, {a1}); }
inline s32 WeatherConfig_ApplyCameraShake(Word self, Word ebx_, Word a1) { return callWith<s32>(0x445790, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
}
}
