// xnetwork412010e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork412010e_types.h"

namespace game::xnetwork412010e {
constexpr u32 kTable_WeatherConfig = game::exe::var::rdata::rdata_CE4934;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_Color = game::exe::var::text::Color;   // "Color"
constexpr u32 kText_NumBeams = game::exe::var::text::NumBeams;   // "NumBeams"
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_Speed = game::exe::var::text::Speed;   // "Speed"
constexpr u32 kText_Tex00 = game::exe::var::text::Tex00;   // "Tex00"
constexpr u32 kText_Tex01 = game::exe::var::text::Tex01;   // "Tex01"
constexpr u32 kText_Tex02 = game::exe::var::text::Tex02;   // "Tex02"
constexpr u32 kText_Tex03 = game::exe::var::text::Tex03;   // "Tex03"
constexpr u32 kText_Tex04 = game::exe::var::text::Tex04;   // "Tex04"
constexpr u32 kText_Tex05 = game::exe::var::text::Tex05;   // "Tex05"
constexpr u32 kText_Tex06 = game::exe::var::text::Tex06;   // "Tex06"
constexpr u32 kText_Tex07 = game::exe::var::text::Tex07;   // "Tex07"
constexpr u32 kText_Tex08 = game::exe::var::text::Tex08;   // "Tex08"
constexpr u32 kText_Tex09 = game::exe::var::text::Tex09;   // "Tex09"
constexpr u32 kText_Tex10 = game::exe::var::text::Tex10;   // "Tex10"
constexpr u32 kText_Tex11 = game::exe::var::text::Tex11;   // "Tex11"
constexpr u32 kText_Tex12 = game::exe::var::text::Tex12;   // "Tex12"
constexpr u32 kText_Tex13 = game::exe::var::text::Tex13;   // "Tex13"
constexpr u32 kText_Tex14 = game::exe::var::text::Tex14;   // "Tex14"
constexpr u32 kText_Tex15 = game::exe::var::text::Tex15;   // "Tex15"
constexpr u32 kText_TextureFile = game::exe::var::text::TextureFile;   // "TextureFile"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_ingame_warning_shallowwater = game::exe::var::text::ingame_warning_shallowwater;   // "ingame.warning_shallowwater"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(game::exe::var::theGame);
inline u8& g_F88A0C = global<u8>(game::exe::var::data::sceneOption1);
inline Ref<Object_1>& g_F8B858 = global<Ref<Object_1>>(game::exe::var::data::data_F8B858);
inline Ref<Object_2>& g_F8B8CC = global<Ref<Object_2>>(game::exe::var::data::data_F8B8CC);
inline Ref<Object_4>& g_F8BADC = global<Ref<Object_4>>(game::exe::var::data::data_F8BADC);
inline Ref<Object_3>& g_F8BBA0 = global<Ref<Object_3>>(game::exe::var::data::data_F8BBA0);
namespace exe {
inline bool SpatialIndex_QuerySegment(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<bool>(k3_0098ADD0, game::exe::fn::hit::lineThroughTree, self, {a1, a2, a3, a4, a5}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline Object_17* STL_StringFloatMap_AllocateBlankNode() { return callVia<Object_17*>(k3_00443E20, game::exe::fn::other::STL_StringFloatMap_AllocateBlankNode_00443e20, 0); }
inline s32 HitRecord_Reset(Word self) { return callVia<s32>(k3_00470470, game::exe::fn::hit::reset, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline Object_30* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_30*>(k3_004773A0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_B, self, {a1}); }
inline s32 Color_LinearizeRgbGamma22(Word self) { return callVia<s32>(k3_004E5C00, game::exe::fn::render::BSP_Color_LinearizeRgbGamma22, self); }
inline s32 HudWarningScreen_PlayWarningSound(Word self, Word a1) { return callVia<s32>(k3_00682800, game::exe::fn::hud::BSP_HudWarningScreen_PlayWarningSound, self, {a1}); }
inline Ref<Object_23>* BulletClass_AcquireAndFinalise(Word self, Word edx_) { return callRegistersVia<Ref<Object_23>*>(k3_006EAFE0, game::exe::fn::shot::classOf, self, edx_); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
