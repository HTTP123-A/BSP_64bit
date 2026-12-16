#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h51fa50_types.h"

namespace game::h51fa50 {
constexpr u32 kText_AI_Debug_Render = 0xCECBD8;   // "AI Debug Render ("
constexpr u32 kText_Alt = 0xCECA50;   // "Alt: "
constexpr u32 kText_Back = 0xCE92C0;   // "Back"
constexpr u32 kText_Change_Party = 0xCECC10;   // "Change Party ("
constexpr u32 kText_Console = 0xCECB10;   // "Console      ("
constexpr u32 kText_Ctrl = 0xCECA58;   // "Ctrl: "
constexpr u32 kText_DamageDebug = 0xCECB9C;   // "DamageDebug ("
constexpr u32 kText_DebugFeature = 0xCECC00;   // "DebugFeature ("
constexpr u32 kText_DebugRecon = 0xCECA9C;   // "DebugRecon"
constexpr u32 kText_Don_t_update_particles = 0xCECB20;   // "Don't update particles ("
constexpr u32 kText_Dump_Memory = 0xCECC48;   // "Dump Memory"
constexpr u32 kText_Execute = 0xCECA78;   // "Execute"
constexpr u32 kText_Function = 0xCECA6C;   // "Function: "
constexpr u32 kText_Hide_particles = 0xCECB3C;   // "Hide particles   ("
constexpr u32 kText_Invincible = 0xCECBAC;   // "Invincible: "
constexpr u32 kText_Log_rendernodes = 0xCECC28;   // "Log rendernodes ("
constexpr u32 kText_NA = 0xCECBC4;   // "NA"
constexpr u32 kText_NONE = 0xCECC20;   // "NONE"
constexpr u32 kText_NewPerfMeter = 0xCECAE0;   // "NewPerfMeter ("
constexpr u32 kText_Next_Mission_Phase = 0xCECAB8;   // "Next Mission Phase"
constexpr u32 kText_No_DebugFeatures = 0xCECBEC;   // "No DebugFeatures"
constexpr u32 kText_OceanUpdate = 0xCECB60;   // "OceanUpdate  ("
constexpr u32 kText_Off = 0xCECC3C;   // "Off)"
constexpr u32 kText_Off_ = 0xCECA68;   // "Off"
constexpr u32 kText_On = 0xCECC44;   // "On)"
constexpr u32 kText_On_ = 0xCE5430;   // "On"
constexpr u32 kText_PerfAnalyzer = 0xCECB00;   // "PerfAnalyzer ("
constexpr u32 kText_PerfMeter = 0xCECAF0;   // "PerfMeter    ("
constexpr u32 kText_PostEffect = 0xCECBC8;   // "PostEffect ("
constexpr u32 kText_Quit = 0xCECA80;   // "Quit"
constexpr u32 kText_QuitScene = 0xCECA88;   // "QuitScene"
constexpr u32 kText_Save = 0xCECA94;   // "Save"
constexpr u32 kText_ScriptCheats = 0xCECAA8;   // "ScriptCheats"
constexpr u32 kText_ScriptWatchRefresh = 0xCECACC;   // "ScriptWatchRefresh"
constexpr u32 kText_Shadow = 0xCECB80;   // "Shadow ("
constexpr u32 kText_Shift = 0xCECA60;   // "Shift: "
constexpr u32 kText_ShowBoundings = 0xCECB8C;   // "ShowBoundings ("
constexpr u32 kText_ShowFoliage = 0xCECB50;   // "ShowFoliage  ("
constexpr u32 kText_ShowOcean = 0xCECB70;   // "ShowOcean    ("
constexpr u32 kText_no = 0xCECBBC;   // "no"
constexpr u32 kText_yes = 0xCECBC0;   // "yes"
inline u8& g_E08658 = global<u8>(0xE08658);
inline u8& g_E130B4 = global<u8>(0xE130B4);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline Ref<Object_9>& g_E188D8 = global<Ref<Object_9>>(0xE188D8);
namespace exe {
inline bool function_B0CF20() { return call<bool>(0xB0CF20, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 DebugFeatureOwner_GetProfileCount(Word self) { return call<s32>(0xBE8200, self); }
inline Object_8* DebugFeatureOwner_CopySelectedProfileName(Word self, Word a1) { return callVia<Object_8*>(k3_00BE8CA0, 0xBE8CA0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_12* NativeString_FromInt(Word self, Word a1) { return call<Object_12*>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline DebugFeatureOwner* DebugFeatureOwner_GetSingleton(Word self) { return call<DebugFeatureOwner*>(0x51F460, self); }
inline Object_5* DebugRenderFlags_GetSingleton(Word self) { return call<Object_5*>(0x51F520, self); }
inline Object_10* Singleton00E19AAC_GetOrCreate(Word self) { return call<Object_10*>(0x51F5E0, self); }
inline Object_11* ModelEffectOptions_GetSingleton(Word self) { return call<Object_11*>(0x51F6B0, self); }
inline s32 DebugTextList_SetLines(Word self, Word a1, Word a2) { return call<s32>(0x544540, self, {a1, a2}); }
inline s32 function_923080(Word self) { return call<s32>(0x923080, self); }
}
}
