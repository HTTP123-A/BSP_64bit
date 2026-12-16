// xsound7de760e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound7de760e_types.h"

namespace game::xsound7de760e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_EffectSound = 0xD0DA18;   // table of functions
constexpr u32 kText_Category = 0xCFD924;   // "Category"
constexpr u32 kText_Normal = 0xCECD20;   // "Normal"
constexpr u32 kText_Persistent = 0xD0D42C;   // "Persistent"
constexpr u32 kText_PitchRnd = 0xD0D988;   // "PitchRnd"
constexpr u32 kText_Sample = 0xD0D994;   // "Sample"
constexpr u32 kText_SampleTable = 0xD0D99C;   // "SampleTable"
constexpr u32 kText_SoundType = 0xD0D97C;   // "SoundType"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(0xF8BBE8);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, 0xA7ACF0, self, {a1}); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, 0xA7B0A0, self, {a1}); }
inline Object_9* SoundSample_GetOptions(Word self) { return call<Object_9*>(0xA81860, self); }
inline bool SoundSample_HasResourceWord08_Provisional(Word self) { return callVia<bool>(k3_00A818D0, 0xA818D0, self); }
inline s32 SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return call<s32>(0xA83FD0, self, {a1, a2}); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline char* LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<char*>(0xB685C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 EffectSoundSamples_Resize(Word self, Word a1) { return call<s32>(0x5B8FA0, self, {a1}); }
inline s32 EffectSoundSamples_AppendRetained(Word self, Word a1) { return callVia<s32>(k3_005B9AF0, 0x5B9AF0, self, {a1}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, 0x868BF0, self, {a1}); }
inline s32 EffectComponent_Destruct(Word self) { return callVia<s32>(k3_0086B7E0, 0x86B7E0, self); }
}
}
