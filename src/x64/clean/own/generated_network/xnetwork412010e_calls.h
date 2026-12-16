// xnetwork412010e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork412010e_types.h"

namespace game::xnetwork412010e {
constexpr u32 kTable_WeatherConfig = 0xCE4934;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_Color = 0xCE93F8;   // "Color"
constexpr u32 kText_NumBeams = 0xCE941C;   // "NumBeams"
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_Speed = 0xCE69A4;   // "Speed"
constexpr u32 kText_Tex00 = 0xCE93F0;   // "Tex00"
constexpr u32 kText_Tex01 = 0xCE93E8;   // "Tex01"
constexpr u32 kText_Tex02 = 0xCE93E0;   // "Tex02"
constexpr u32 kText_Tex03 = 0xCE93D8;   // "Tex03"
constexpr u32 kText_Tex04 = 0xCE93D0;   // "Tex04"
constexpr u32 kText_Tex05 = 0xCE93C8;   // "Tex05"
constexpr u32 kText_Tex06 = 0xCE93C0;   // "Tex06"
constexpr u32 kText_Tex07 = 0xCE93B8;   // "Tex07"
constexpr u32 kText_Tex08 = 0xCE93B0;   // "Tex08"
constexpr u32 kText_Tex09 = 0xCE93A8;   // "Tex09"
constexpr u32 kText_Tex10 = 0xCE93A0;   // "Tex10"
constexpr u32 kText_Tex11 = 0xCE9398;   // "Tex11"
constexpr u32 kText_Tex12 = 0xCE9390;   // "Tex12"
constexpr u32 kText_Tex13 = 0xCE9388;   // "Tex13"
constexpr u32 kText_Tex14 = 0xCE9380;   // "Tex14"
constexpr u32 kText_Tex15 = 0xCE9378;   // "Tex15"
constexpr u32 kText_TextureFile = 0xCE9400;   // "TextureFile"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_ingame_warning_shallowwater = 0xCF7260;   // "ingame.warning_shallowwater"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(0xE188A8);
inline u8& g_F88A0C = global<u8>(0xF88A0C);
inline Ref<Object_1>& g_F8B858 = global<Ref<Object_1>>(0xF8B858);
inline Ref<Object_2>& g_F8B8CC = global<Ref<Object_2>>(0xF8B8CC);
inline Ref<Object_4>& g_F8BADC = global<Ref<Object_4>>(0xF8BADC);
inline Ref<Object_3>& g_F8BBA0 = global<Ref<Object_3>>(0xF8BBA0);
namespace exe {
inline bool SpatialIndex_QuerySegment(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<bool>(0x98ADD0, self, {a1, a2, a3, a4, a5}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
inline Object_17* STL_StringFloatMap_AllocateBlankNode() { return call<Object_17*>(0x443E20, 0); }
inline s32 HitRecord_Reset(Word self) { return call<s32>(0x470470, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline Object_30* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_30*>(k3_004773A0, 0x4773A0, self, {a1}); }
inline s32 Color_LinearizeRgbGamma22(Word self) { return callVia<s32>(k3_004E5C00, 0x4E5C00, self); }
inline s32 HudWarningScreen_PlayWarningSound(Word self, Word a1) { return callVia<s32>(k3_00682800, 0x682800, self, {a1}); }
inline Ref<Object_23>* BulletClass_AcquireAndFinalise(Word self, Word edx_) { return callRegisters<Ref<Object_23>*>(0x6EAFE0, self, edx_); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
