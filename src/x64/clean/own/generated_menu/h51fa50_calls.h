#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h51fa50_types.h"

namespace game::h51fa50 {
constexpr u32 kText_AI_Debug_Render = game::exe::var::text::AI_Debug_Render;   // "AI Debug Render ("
constexpr u32 kText_Alt = game::exe::var::text::Alt;   // "Alt: "
constexpr u32 kText_Back = game::exe::var::text::Back;   // "Back"
constexpr u32 kText_Change_Party = game::exe::var::text::Change_Party;   // "Change Party ("
constexpr u32 kText_Console = game::exe::var::text::Console;   // "Console      ("
constexpr u32 kText_Ctrl = game::exe::var::text::Ctrl;   // "Ctrl: "
constexpr u32 kText_DamageDebug = game::exe::var::text::DamageDebug;   // "DamageDebug ("
constexpr u32 kText_DebugFeature = game::exe::var::text::DebugFeature;   // "DebugFeature ("
constexpr u32 kText_DebugRecon = game::exe::var::text::DebugRecon;   // "DebugRecon"
constexpr u32 kText_Don_t_update_particles = game::exe::var::text::Don_t_update_particles;   // "Don't update particles ("
constexpr u32 kText_Dump_Memory = game::exe::var::text::Dump_Memory;   // "Dump Memory"
constexpr u32 kText_Execute = game::exe::var::text::Execute;   // "Execute"
constexpr u32 kText_Function = game::exe::var::text::Function;   // "Function: "
constexpr u32 kText_Hide_particles = game::exe::var::text::Hide_particles;   // "Hide particles   ("
constexpr u32 kText_Invincible = game::exe::var::text::Invincible;   // "Invincible: "
constexpr u32 kText_Log_rendernodes = game::exe::var::text::Log_rendernodes;   // "Log rendernodes ("
constexpr u32 kText_NA = game::exe::var::text::NA;   // "NA"
constexpr u32 kText_NONE = game::exe::var::text::NONE;   // "NONE"
constexpr u32 kText_NewPerfMeter = game::exe::var::text::NewPerfMeter;   // "NewPerfMeter ("
constexpr u32 kText_Next_Mission_Phase = game::exe::var::text::Next_Mission_Phase;   // "Next Mission Phase"
constexpr u32 kText_No_DebugFeatures = game::exe::var::text::No_DebugFeatures;   // "No DebugFeatures"
constexpr u32 kText_OceanUpdate = game::exe::var::text::OceanUpdate;   // "OceanUpdate  ("
constexpr u32 kText_Off = game::exe::var::text::Off;   // "Off)"
constexpr u32 kText_Off_ = game::exe::var::text::Off_CECA68;   // "Off"
constexpr u32 kText_On = game::exe::var::text::On;   // "On)"
constexpr u32 kText_On_ = game::exe::var::text::On_CE5430;   // "On"
constexpr u32 kText_PerfAnalyzer = game::exe::var::text::PerfAnalyzer;   // "PerfAnalyzer ("
constexpr u32 kText_PerfMeter = game::exe::var::text::PerfMeter;   // "PerfMeter    ("
constexpr u32 kText_PostEffect = game::exe::var::text::PostEffect;   // "PostEffect ("
constexpr u32 kText_Quit = game::exe::var::text::Quit;   // "Quit"
constexpr u32 kText_QuitScene = game::exe::var::text::QuitScene;   // "QuitScene"
constexpr u32 kText_Save = game::exe::var::text::Save;   // "Save"
constexpr u32 kText_ScriptCheats = game::exe::var::text::ScriptCheats;   // "ScriptCheats"
constexpr u32 kText_ScriptWatchRefresh = game::exe::var::text::ScriptWatchRefresh;   // "ScriptWatchRefresh"
constexpr u32 kText_Shadow = game::exe::var::text::Shadow;   // "Shadow ("
constexpr u32 kText_Shift = game::exe::var::text::Shift;   // "Shift: "
constexpr u32 kText_ShowBoundings = game::exe::var::text::ShowBoundings;   // "ShowBoundings ("
constexpr u32 kText_ShowFoliage = game::exe::var::text::ShowFoliage;   // "ShowFoliage  ("
constexpr u32 kText_ShowOcean = game::exe::var::text::ShowOcean;   // "ShowOcean    ("
constexpr u32 kText_no = game::exe::var::text::no;   // "no"
constexpr u32 kText_yes = game::exe::var::text::yes;   // "yes"
inline u8& g_E08658 = global<u8>(game::exe::var::data::data_E08658);
inline u8& g_E130B4 = global<u8>(game::exe::var::hotSea::seaMoves);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline Ref<Object_9>& g_E188D8 = global<Ref<Object_9>>(game::exe::var::playerObject);
namespace exe {
inline bool function_B0CF20() { return call<bool>(game::exe::fn::other::fn_B0CF20, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 DebugFeatureOwner_GetProfileCount(Word self) { return call<s32>(game::exe::fn::other::BSP_DebugFeatureOwner_GetProfileCount, self); }
inline Object_8* DebugFeatureOwner_CopySelectedProfileName(Word self, Word a1) { return callVia<Object_8*>(k3_00BE8CA0, game::exe::fn::other::BSP_DebugFeatureOwner_CopySelectedProfileName, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_12* NativeString_FromInt(Word self, Word a1) { return callVia<Object_12*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline DebugFeatureOwner* DebugFeatureOwner_GetSingleton(Word self) { return callVia<DebugFeatureOwner*>(k3_0051F460, game::exe::fn::app::BSP_DebugFeatureOwner_GetSingleton, self); }
inline Object_5* DebugRenderFlags_GetSingleton(Word self) { return callVia<Object_5*>(k3_0051F520, game::exe::fn::hotScene::makeDebugOptions, self); }
inline Object_10* Singleton00E19AAC_GetOrCreate(Word self) { return callVia<Object_10*>(k3_0051F5E0, game::exe::fn::app::BSP_Singleton00E19AAC_GetOrCreate, self); }
inline Object_11* ModelEffectOptions_GetSingleton(Word self) { return callVia<Object_11*>(k3_0051F6B0, game::exe::fn::effects::modelOptions, self); }
inline s32 DebugTextList_SetLines(Word self, Word a1, Word a2) { return callVia<s32>(k3_00544540, game::exe::fn::hud::BSP_DebugTextList_SetLines, self, {a1, a2}); }
inline s32 function_923080(Word self) { return callVia<s32>(k3_00923080, game::exe::fn::menu::fn_923080, self); }
}
}
