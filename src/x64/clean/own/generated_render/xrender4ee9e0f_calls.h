// xrender4ee9e0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender4ee9e0f_types.h"

namespace game::xrender4ee9e0f {
constexpr u32 kText_LUT = game::exe::var::text::LUT;   // "LUT_"
constexpr u32 kText_a_UW_Coral_Sand_Delta = game::exe::var::text::a_UW_Coral_Sand_Delta;   // "a_UW_Coral_Sand_Delta"
constexpr u32 kText_a_UW_Coral_Sand_Slope = game::exe::var::text::a_UW_Coral_Sand_Slope;   // "a_UW_Coral_Sand_Slope"
constexpr u32 kText_ab_UW_Sand_Rock_Delta = game::exe::var::text::ab_UW_Sand_Rock_Delta;   // "ab_UW_Sand_Rock_Delta"
constexpr u32 kText_ab_UW_Sand_Rock_Slope = game::exe::var::text::ab_UW_Sand_Rock_Slope;   // "ab_UW_Sand_Rock_Slope"
constexpr u32 kText_b_SHORE_Sand_Rock_Delta = game::exe::var::text::b_SHORE_Sand_Rock_Delta;   // "b_SHORE_Sand_Rock_Delta"
constexpr u32 kText_c0_width = game::exe::var::text::c0_width;   // "c0_width"
constexpr u32 kText_c0c1_delta = game::exe::var::text::c0c1_delta;   // "c0c1_delta"
constexpr u32 kText_c1_width = game::exe::var::text::c1_width;   // "c1_width"
constexpr u32 kText_c1c2_delta = game::exe::var::text::c1c2_delta;   // "c1c2_delta"
constexpr u32 kText_c2_width = game::exe::var::text::c2_width;   // "c2_width"
constexpr u32 kText_c_GROUND_Grass_Dirt_Delta = game::exe::var::text::c_GROUND_Grass_Dirt_Delta;   // "c_GROUND_Grass_Dirt_Delta"
constexpr u32 kText_c_GROUND_Grass_Dirt_Slope = game::exe::var::text::c_GROUND_Grass_Dirt_Slope;   // "c_GROUND_Grass_Dirt_Slope"
constexpr u32 kText_cb_GROUND_Dirt_Rock_Delta = game::exe::var::text::cb_GROUND_Dirt_Rock_Delta;   // "cb_GROUND_Dirt_Rock_Delta"
constexpr u32 kText_cb_GROUND_Dirt_Rock_Slope = game::exe::var::text::cb_GROUND_Dirt_Rock_Slope;   // "cb_GROUND_Dirt_Rock_Slope"
constexpr u32 kText_coral_subtypes = game::exe::var::text::coral_subtypes;   // "coral_subtypes"
constexpr u32 kText_d0_width = game::exe::var::text::d0_width;   // "d0_width"
constexpr u32 kText_d0d1_delta = game::exe::var::text::d0d1_delta;   // "d0d1_delta"
constexpr u32 kText_d1_width = game::exe::var::text::d1_width;   // "d1_width"
constexpr u32 kText_d1d2_delta = game::exe::var::text::d1d2_delta;   // "d1d2_delta"
constexpr u32 kText_d2_width = game::exe::var::text::d2_width;   // "d2_width"
constexpr u32 kText_d_Dirt_Height = game::exe::var::text::d_Dirt_Height;   // "d_Dirt_Height"
constexpr u32 kText_d_Shore_Height = game::exe::var::text::d_Shore_Height;   // "d_Shore_Height"
constexpr u32 kText_dirt_subtypes = game::exe::var::text::dirt_subtypes;   // "dirt_subtypes"
constexpr u32 kText_e_MaskUV_Scale = game::exe::var::text::e_MaskUV_Scale;   // "e_MaskUV_Scale"
constexpr u32 kText_e_TerrSlope_Scale = game::exe::var::text::e_TerrSlope_Scale;   // "e_TerrSlope_Scale"
constexpr u32 kText_e_UV_Scale = game::exe::var::text::e_UV_Scale;   // "e_UV_Scale"
constexpr u32 kText_eb_UW_TerrSlope_Scale = game::exe::var::text::eb_UW_TerrSlope_Scale;   // "eb_UW_TerrSlope_Scale"
constexpr u32 kText_eb_UW_UV_Scale = game::exe::var::text::eb_UW_UV_Scale;   // "eb_UW_UV_Scale"
constexpr u32 kText_f_NmPower_Coral = game::exe::var::text::f_NmPower_Coral;   // "f_NmPower_Coral"
constexpr u32 kText_f_NmPower_Dirt = game::exe::var::text::f_NmPower_Dirt;   // "f_NmPower_Dirt"
constexpr u32 kText_f_NmPower_Grass = game::exe::var::text::f_NmPower_Grass;   // "f_NmPower_Grass"
constexpr u32 kText_f_NmPower_Rock = game::exe::var::text::f_NmPower_Rock;   // "f_NmPower_Rock"
constexpr u32 kText_f_NmPower_Sand = game::exe::var::text::f_NmPower_Sand;   // "f_NmPower_Sand"
constexpr u32 kText_g0_width = game::exe::var::text::g0_width;   // "g0_width"
constexpr u32 kText_g0g1_delta = game::exe::var::text::g0g1_delta;   // "g0g1_delta"
constexpr u32 kText_g1_width = game::exe::var::text::g1_width;   // "g1_width"
constexpr u32 kText_g1g2_delta = game::exe::var::text::g1g2_delta;   // "g1g2_delta"
constexpr u32 kText_g2_width = game::exe::var::text::g2_width;   // "g2_width"
constexpr u32 kText_g_DiffAtlas = game::exe::var::text::g_DiffAtlas;   // "g_DiffAtlas"
constexpr u32 kText_g_MaskTexture = game::exe::var::text::g_MaskTexture;   // "g_MaskTexture"
constexpr u32 kText_g_NoiseTexture = game::exe::var::text::g_NoiseTexture;   // "g_NoiseTexture"
constexpr u32 kText_g_NormAtlas = game::exe::var::text::g_NormAtlas;   // "g_NormAtlas"
constexpr u32 kText_g_StaticShadowTexture = game::exe::var::text::g_StaticShadowTexture;   // "g_StaticShadowTexture"
constexpr u32 kText_ga_StaticShadowShotOffsetX = game::exe::var::text::ga_StaticShadowShotOffsetX;   // "ga_StaticShadowShotOffsetX"
constexpr u32 kText_ga_StaticShadowShotOffsetZ = game::exe::var::text::ga_StaticShadowShotOffsetZ;   // "ga_StaticShadowShotOffsetZ"
constexpr u32 kText_ga_StaticShadowShotSize = game::exe::var::text::ga_StaticShadowShotSize;   // "ga_StaticShadowShotSize"
constexpr u32 kText_grass_subtypes = game::exe::var::text::grass_subtypes;   // "grass_subtypes"
constexpr u32 kText_h_UW_Color0 = game::exe::var::text::h_UW_Color0;   // "h_UW_Color0"
constexpr u32 kText_h_UW_Color1 = game::exe::var::text::h_UW_Color1;   // "h_UW_Color1"
constexpr u32 kText_h_UW_Color2 = game::exe::var::text::h_UW_Color2;   // "h_UW_Color2"
constexpr u32 kText_i_GROUND_subtypes = game::exe::var::text::i_GROUND_subtypes;   // "i_GROUND_subtypes"
constexpr u32 kText_i_SHORE_subtypes = game::exe::var::text::i_SHORE_subtypes;   // "i_SHORE_subtypes"
constexpr u32 kText_i_UW_subtypes = game::exe::var::text::i_UW_subtypes;   // "i_UW_subtypes"
constexpr u32 kText_r0_width = game::exe::var::text::r0_width;   // "r0_width"
constexpr u32 kText_r0r1_delta = game::exe::var::text::r0r1_delta;   // "r0r1_delta"
constexpr u32 kText_r1_width = game::exe::var::text::r1_width;   // "r1_width"
constexpr u32 kText_r1r2_delta = game::exe::var::text::r1r2_delta;   // "r1r2_delta"
constexpr u32 kText_r2_width = game::exe::var::text::r2_width;   // "r2_width"
constexpr u32 kText_rock_subtypes = game::exe::var::text::rock_subtypes;   // "rock_subtypes"
constexpr u32 kText_tga = game::exe::var::text::tga;   // ".tga"
constexpr u32 kText_x_Height_Noise_Divisor = game::exe::var::text::x_Height_Noise_Divisor;   // "x_Height_Noise_Divisor"
constexpr u32 kText_x_Height_Noise_Scaler = game::exe::var::text::x_Height_Noise_Scaler;   // "x_Height_Noise_Scaler"
constexpr u32 kText_x_Noise_UVmul = game::exe::var::text::x_Noise_UVmul;   // "x_Noise_UVmul"
constexpr u32 kText_x_Slope_Noise_Divisor = game::exe::var::text::x_Slope_Noise_Divisor;   // "x_Slope_Noise_Divisor"
constexpr u32 kText_x_Slope_Noise_Scaler = game::exe::var::text::x_Slope_Noise_Scaler;   // "x_Slope_Noise_Scaler"
inline float& g_E18808 = global<float>(game::exe::var::data::data_E18808);
inline float& g_E1880C = global<float>(game::exe::var::data::data_E1880C);
inline float& g_E18810 = global<float>(game::exe::var::data::data_E18810);
inline float& g_E18814 = global<float>(game::exe::var::data::data_E18814);
inline float& g_E18818 = global<float>(game::exe::var::data::data_E18818);
inline float& g_E1881C = global<float>(game::exe::var::data::data_E1881C);
inline float& g_E18820 = global<float>(game::exe::var::data::data_E18820);
inline float& g_E18824 = global<float>(game::exe::var::data::data_E18824);
inline float& g_E18828 = global<float>(game::exe::var::data::data_E18828);
inline float& g_E1882C = global<float>(game::exe::var::data::data_E1882C);
inline float& g_E18830 = global<float>(game::exe::var::data::data_E18830);
inline float& g_E18834 = global<float>(game::exe::var::data::data_E18834);
inline float& g_E18838 = global<float>(game::exe::var::data::data_E18838);
inline float& g_E1883C = global<float>(game::exe::var::data::data_E1883C);
inline float& g_E18840 = global<float>(game::exe::var::data::data_E18840);
inline float& g_E18844 = global<float>(game::exe::var::data::data_E18844);
inline float& g_E18848 = global<float>(game::exe::var::data::data_E18848);
inline float& g_E1884C = global<float>(game::exe::var::data::data_E1884C);
inline float& g_E18850 = global<float>(game::exe::var::data::data_E18850);
inline float& g_E18854 = global<float>(game::exe::var::data::data_E18854);
inline float& g_E1886C = global<float>(game::exe::var::data::data_E1886C);
inline float& g_E18870 = global<float>(game::exe::var::data::data_E18870);
inline float& g_E18874 = global<float>(game::exe::var::data::data_E18874);
inline float& g_E18878 = global<float>(game::exe::var::data::data_E18878);
inline float& g_E1887C = global<float>(game::exe::var::data::data_E1887C);
inline float& g_E18894 = global<float>(game::exe::var::data::data_E18894);
inline float& g_E18898 = global<float>(game::exe::var::data::data_E18898);
inline float& g_E1889C = global<float>(game::exe::var::data::data_E1889C);
inline float& g_E188A0 = global<float>(game::exe::var::data::data_E188A0);
inline float& g_E188A4 = global<float>(game::exe::var::data::data_E188A4);
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(game::exe::var::theGame);
inline float& g_E188E4 = global<float>(game::exe::var::data::data_E188E4);
inline float& g_E188E8 = global<float>(game::exe::var::data::data_E188E8);
inline float& g_E188EC = global<float>(game::exe::var::data::data_E188EC);
inline float& g_E188F0 = global<float>(game::exe::var::data::data_E188F0);
inline float& g_E188F4 = global<float>(game::exe::var::data::data_E188F4);
inline float& g_E188F8 = global<float>(game::exe::var::data::data_E188F8);
inline float& g_E188FC = global<float>(game::exe::var::data::data_E188FC);
inline float& g_E18900 = global<float>(game::exe::var::data::data_E18900);
inline float& g_E18904 = global<float>(game::exe::var::data::data_E18904);
inline float& g_E18908 = global<float>(game::exe::var::data::data_E18908);
inline float& g_E1890C = global<float>(game::exe::var::data::data_E1890C);
inline float& g_E18910 = global<float>(game::exe::var::data::data_E18910);
inline float& g_E18914 = global<float>(game::exe::var::data::data_E18914);
inline float& g_E18918 = global<float>(game::exe::var::data::data_E18918);
inline float& g_E1891C = global<float>(game::exe::var::ocean::shadowLook);
inline float& g_E18920 = global<float>(game::exe::var::data::data_E18920);
inline float& g_E18924 = global<float>(game::exe::var::data::data_E18924);
inline float& g_E18928 = global<float>(game::exe::var::data::data_E18928);
inline float& g_E1892C = global<float>(game::exe::var::data::data_E1892C);
inline float& g_E18938 = global<float>(game::exe::var::data::data_E18938);
inline float& g_E1893C = global<float>(game::exe::var::data::data_E1893C);
inline float& g_E18940 = global<float>(game::exe::var::data::data_E18940);
inline float& g_E18944 = global<float>(game::exe::var::data::data_E18944);
inline float& g_E18948 = global<float>(game::exe::var::data::data_E18948);
inline float& g_E1894C = global<float>(game::exe::var::data::data_E1894C);
inline float& g_E18950 = global<float>(game::exe::var::data::data_E18950);
inline float& g_E18954 = global<float>(game::exe::var::data::data_E18954);
inline float& g_E18958 = global<float>(game::exe::var::data::data_E18958);
inline float& g_E1895C = global<float>(game::exe::var::data::data_E1895C);
inline float& g_E18960 = global<float>(game::exe::var::data::data_E18960);
inline float& g_E18964 = global<float>(game::exe::var::data::data_E18964);
inline float& g_E18968 = global<float>(game::exe::var::data::data_E18968);
inline float& g_E18970 = global<float>(game::exe::var::data::data_E18970);
inline float& g_E18974 = global<float>(game::exe::var::data::data_E18974);
inline float& g_E18978 = global<float>(game::exe::var::data::data_E18978);
inline float& g_E18980 = global<float>(game::exe::var::data::data_E18980);
inline float& g_E18984 = global<float>(game::exe::var::data::data_E18984);
inline float& g_E18988 = global<float>(game::exe::var::data::data_E18988);
inline String& g_E18990 = global<String>(game::exe::var::data::data_E18990);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<s32>(k3_004772C0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_A, self, {a1}); }
inline Object_4* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_4*>(k3_004773A0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_B, self, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
