// xrender4ee9e0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender4ee9e0f_types.h"

namespace game::xrender4ee9e0f {
constexpr u32 kText_LUT = 0xCE9C14;   // "LUT_"
constexpr u32 kText_a_UW_Coral_Sand_Delta = 0xCE9FC0;   // "a_UW_Coral_Sand_Delta"
constexpr u32 kText_a_UW_Coral_Sand_Slope = 0xCE9FF0;   // "a_UW_Coral_Sand_Slope"
constexpr u32 kText_ab_UW_Sand_Rock_Delta = 0xCE9FA8;   // "ab_UW_Sand_Rock_Delta"
constexpr u32 kText_ab_UW_Sand_Rock_Slope = 0xCE9FD8;   // "ab_UW_Sand_Rock_Slope"
constexpr u32 kText_b_SHORE_Sand_Rock_Delta = 0xCE9F58;   // "b_SHORE_Sand_Rock_Delta"
constexpr u32 kText_c0_width = 0xCE9D98;   // "c0_width"
constexpr u32 kText_c0c1_delta = 0xCE9D8C;   // "c0c1_delta"
constexpr u32 kText_c1_width = 0xCE9D80;   // "c1_width"
constexpr u32 kText_c1c2_delta = 0xCE9D74;   // "c1c2_delta"
constexpr u32 kText_c2_width = 0xCE9D68;   // "c2_width"
constexpr u32 kText_c_GROUND_Grass_Dirt_Delta = 0xCE9F3C;   // "c_GROUND_Grass_Dirt_Delta"
constexpr u32 kText_c_GROUND_Grass_Dirt_Slope = 0xCE9F8C;   // "c_GROUND_Grass_Dirt_Slope"
constexpr u32 kText_cb_GROUND_Dirt_Rock_Delta = 0xCE9F20;   // "cb_GROUND_Dirt_Rock_Delta"
constexpr u32 kText_cb_GROUND_Dirt_Rock_Slope = 0xCE9F70;   // "cb_GROUND_Dirt_Rock_Slope"
constexpr u32 kText_coral_subtypes = 0xCE9DA4;   // "coral_subtypes"
constexpr u32 kText_d0_width = 0xCE9C8C;   // "d0_width"
constexpr u32 kText_d0d1_delta = 0xCE9C80;   // "d0d1_delta"
constexpr u32 kText_d1_width = 0xCE9C74;   // "d1_width"
constexpr u32 kText_d1d2_delta = 0xCE9C68;   // "d1d2_delta"
constexpr u32 kText_d2_width = 0xCE9C5C;   // "d2_width"
constexpr u32 kText_d_Dirt_Height = 0xCE9F00;   // "d_Dirt_Height"
constexpr u32 kText_d_Shore_Height = 0xCE9F10;   // "d_Shore_Height"
constexpr u32 kText_dirt_subtypes = 0xCE9C98;   // "dirt_subtypes"
constexpr u32 kText_e_MaskUV_Scale = 0xCE9ED0;   // "e_MaskUV_Scale"
constexpr u32 kText_e_TerrSlope_Scale = 0xCE9EEC;   // "e_TerrSlope_Scale"
constexpr u32 kText_e_UV_Scale = 0xCE9EE0;   // "e_UV_Scale"
constexpr u32 kText_eb_UW_TerrSlope_Scale = 0xCE9EB8;   // "eb_UW_TerrSlope_Scale"
constexpr u32 kText_eb_UW_UV_Scale = 0xCE9EA8;   // "eb_UW_UV_Scale"
constexpr u32 kText_f_NmPower_Coral = 0xCE9E28;   // "f_NmPower_Coral"
constexpr u32 kText_f_NmPower_Dirt = 0xCE9DF8;   // "f_NmPower_Dirt"
constexpr u32 kText_f_NmPower_Grass = 0xCE9E08;   // "f_NmPower_Grass"
constexpr u32 kText_f_NmPower_Rock = 0xCE9DE8;   // "f_NmPower_Rock"
constexpr u32 kText_f_NmPower_Sand = 0xCE9E18;   // "f_NmPower_Sand"
constexpr u32 kText_g0_width = 0xCE9CD8;   // "g0_width"
constexpr u32 kText_g0g1_delta = 0xCE9CCC;   // "g0g1_delta"
constexpr u32 kText_g1_width = 0xCE9CC0;   // "g1_width"
constexpr u32 kText_g1g2_delta = 0xCE9CB4;   // "g1g2_delta"
constexpr u32 kText_g2_width = 0xCE9CA8;   // "g2_width"
constexpr u32 kText_g_DiffAtlas = 0xCE9C50;   // "g_DiffAtlas"
constexpr u32 kText_g_MaskTexture = 0xCE9C34;   // "g_MaskTexture"
constexpr u32 kText_g_NoiseTexture = 0xCE9C24;   // "g_NoiseTexture"
constexpr u32 kText_g_NormAtlas = 0xCE9C44;   // "g_NormAtlas"
constexpr u32 kText_g_StaticShadowTexture = 0xCE597C;   // "g_StaticShadowTexture"
constexpr u32 kText_ga_StaticShadowShotOffsetX = 0xCE5940;   // "ga_StaticShadowShotOffsetX"
constexpr u32 kText_ga_StaticShadowShotOffsetZ = 0xCE58FC;   // "ga_StaticShadowShotOffsetZ"
constexpr u32 kText_ga_StaticShadowShotSize = 0xCE58BC;   // "ga_StaticShadowShotSize"
constexpr u32 kText_grass_subtypes = 0xCE9CE4;   // "grass_subtypes"
constexpr u32 kText_h_UW_Color0 = 0xCE9DDC;   // "h_UW_Color0"
constexpr u32 kText_h_UW_Color1 = 0xCE9DD0;   // "h_UW_Color1"
constexpr u32 kText_h_UW_Color2 = 0xCE9DC4;   // "h_UW_Color2"
constexpr u32 kText_i_GROUND_subtypes = 0xCE9CF4;   // "i_GROUND_subtypes"
constexpr u32 kText_i_SHORE_subtypes = 0xCE9D08;   // "i_SHORE_subtypes"
constexpr u32 kText_i_UW_subtypes = 0xCE9DB4;   // "i_UW_subtypes"
constexpr u32 kText_r0_width = 0xCE9D4C;   // "r0_width"
constexpr u32 kText_r0r1_delta = 0xCE9D40;   // "r0r1_delta"
constexpr u32 kText_r1_width = 0xCE9D34;   // "r1_width"
constexpr u32 kText_r1r2_delta = 0xCE9D28;   // "r1r2_delta"
constexpr u32 kText_r2_width = 0xCE9D1C;   // "r2_width"
constexpr u32 kText_rock_subtypes = 0xCE9D58;   // "rock_subtypes"
constexpr u32 kText_tga = 0xCE9C1C;   // ".tga"
constexpr u32 kText_x_Height_Noise_Divisor = 0xCE9E50;   // "x_Height_Noise_Divisor"
constexpr u32 kText_x_Height_Noise_Scaler = 0xCE9E38;   // "x_Height_Noise_Scaler"
constexpr u32 kText_x_Noise_UVmul = 0xCE9E68;   // "x_Noise_UVmul"
constexpr u32 kText_x_Slope_Noise_Divisor = 0xCE9E90;   // "x_Slope_Noise_Divisor"
constexpr u32 kText_x_Slope_Noise_Scaler = 0xCE9E78;   // "x_Slope_Noise_Scaler"
inline float& g_E18808 = global<float>(0xE18808);
inline float& g_E1880C = global<float>(0xE1880C);
inline float& g_E18810 = global<float>(0xE18810);
inline float& g_E18814 = global<float>(0xE18814);
inline float& g_E18818 = global<float>(0xE18818);
inline float& g_E1881C = global<float>(0xE1881C);
inline float& g_E18820 = global<float>(0xE18820);
inline float& g_E18824 = global<float>(0xE18824);
inline float& g_E18828 = global<float>(0xE18828);
inline float& g_E1882C = global<float>(0xE1882C);
inline float& g_E18830 = global<float>(0xE18830);
inline float& g_E18834 = global<float>(0xE18834);
inline float& g_E18838 = global<float>(0xE18838);
inline float& g_E1883C = global<float>(0xE1883C);
inline float& g_E18840 = global<float>(0xE18840);
inline float& g_E18844 = global<float>(0xE18844);
inline float& g_E18848 = global<float>(0xE18848);
inline float& g_E1884C = global<float>(0xE1884C);
inline float& g_E18850 = global<float>(0xE18850);
inline float& g_E18854 = global<float>(0xE18854);
inline float& g_E1886C = global<float>(0xE1886C);
inline float& g_E18870 = global<float>(0xE18870);
inline float& g_E18874 = global<float>(0xE18874);
inline float& g_E18878 = global<float>(0xE18878);
inline float& g_E1887C = global<float>(0xE1887C);
inline float& g_E18894 = global<float>(0xE18894);
inline float& g_E18898 = global<float>(0xE18898);
inline float& g_E1889C = global<float>(0xE1889C);
inline float& g_E188A0 = global<float>(0xE188A0);
inline float& g_E188A4 = global<float>(0xE188A4);
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(0xE188A8);
inline float& g_E188E4 = global<float>(0xE188E4);
inline float& g_E188E8 = global<float>(0xE188E8);
inline float& g_E188EC = global<float>(0xE188EC);
inline float& g_E188F0 = global<float>(0xE188F0);
inline float& g_E188F4 = global<float>(0xE188F4);
inline float& g_E188F8 = global<float>(0xE188F8);
inline float& g_E188FC = global<float>(0xE188FC);
inline float& g_E18900 = global<float>(0xE18900);
inline float& g_E18904 = global<float>(0xE18904);
inline float& g_E18908 = global<float>(0xE18908);
inline float& g_E1890C = global<float>(0xE1890C);
inline float& g_E18910 = global<float>(0xE18910);
inline float& g_E18914 = global<float>(0xE18914);
inline float& g_E18918 = global<float>(0xE18918);
inline float& g_E1891C = global<float>(0xE1891C);
inline float& g_E18920 = global<float>(0xE18920);
inline float& g_E18924 = global<float>(0xE18924);
inline float& g_E18928 = global<float>(0xE18928);
inline float& g_E1892C = global<float>(0xE1892C);
inline float& g_E18938 = global<float>(0xE18938);
inline float& g_E1893C = global<float>(0xE1893C);
inline float& g_E18940 = global<float>(0xE18940);
inline float& g_E18944 = global<float>(0xE18944);
inline float& g_E18948 = global<float>(0xE18948);
inline float& g_E1894C = global<float>(0xE1894C);
inline float& g_E18950 = global<float>(0xE18950);
inline float& g_E18954 = global<float>(0xE18954);
inline float& g_E18958 = global<float>(0xE18958);
inline float& g_E1895C = global<float>(0xE1895C);
inline float& g_E18960 = global<float>(0xE18960);
inline float& g_E18964 = global<float>(0xE18964);
inline float& g_E18968 = global<float>(0xE18968);
inline float& g_E18970 = global<float>(0xE18970);
inline float& g_E18974 = global<float>(0xE18974);
inline float& g_E18978 = global<float>(0xE18978);
inline float& g_E18980 = global<float>(0xE18980);
inline float& g_E18984 = global<float>(0xE18984);
inline float& g_E18988 = global<float>(0xE18988);
inline String& g_E18990 = global<String>(0xE18990);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<s32>(k3_004772C0, 0x4772C0, self, {a1}); }
inline Object_4* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_4*>(k3_004773A0, 0x4773A0, self, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
