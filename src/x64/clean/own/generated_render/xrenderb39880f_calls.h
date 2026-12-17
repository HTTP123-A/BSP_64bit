// xrenderb39880f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb39880f_types.h"

namespace game::xrenderb39880f {
constexpr u32 kText_Color0_0 = game::exe::var::rdata::rdata_D616B0;   // "{\n\nColor0=0;"
constexpr u32 kText_Color0_0_Color1_0 = game::exe::var::rdata::rdata_D615AC;   // "{\n\nColor0=0; Color1=0;"
constexpr u32 kText_Color0_0_Color1_0_Color2_0 = game::exe::var::rdata::rdata_D61458;   // "{\n\nColor0=0; Color1=0; Color2=0;"
constexpr u32 kText_Color0_0_Color1_0_Color2_0_Color3_0 = game::exe::var::rdata::rdata_D612BC;   // "{\n\nColor0=0; Color1=0; Color2=0; Color3=0;"
constexpr u32 kText_Color0_0_Color1_0_Color2_0_Color3_0_Dept = game::exe::var::rdata::rdata_D61378;   // "{\n\nColor0=0; Color1=0; Color2=0; Color3=0; Depth=0;"
constexpr u32 kText_Color0_0_Color1_0_Color2_0_Depth_0 = game::exe::var::rdata::rdata_D614F4;   // "{\n\nColor0=0; Color1=0; Color2=0; Depth=0;"
constexpr u32 kText_Color0_0_Color1_0_Depth_0 = game::exe::var::rdata::rdata_D61620;   // "{\n\nColor0=0; Color1=0; Depth=0;"
constexpr u32 kText_Color0_0_Depth_0 = game::exe::var::rdata::rdata_D616FC;   // "{\n\nColor0=0; Depth=0;"
constexpr u32 kText_Color0_FinalColors_0 = game::exe::var::rdata::rdata_D610FC;   // "\nColor0=FinalColors[0];\n"
constexpr u32 kText_Color0_a_SYS_DiffuseColor_a = game::exe::var::rdata::rdata_D61070;   // "Color0.a=SYS.DiffuseColor.a;\n"
constexpr u32 kText_Color0_a_SYS_DiffuseColor_a_saturate_cVi = game::exe::var::rdata::rdata_D61090;   // "Color0.a=SYS.DiffuseColor.a * saturate(cVisibility);\n"
constexpr u32 kText_Color0_rgb_Color0_a = game::exe::var::text::Color0_rgb_Color0_a;   // "Color0.rgb *= Color0.a;"
constexpr u32 kText_Color0_rgb_lerp_cFogDirColor_Color0_rgb = game::exe::var::rdata::rdata_D610C8;   // "Color0.rgb=lerp(cFogDirColor,Color0.rgb,INT.Fog);\n"
constexpr u32 kText_Color1_FinalColors_1 = game::exe::var::rdata::rdata_D61040;   // "\nColor1=FinalColors[1];"
constexpr u32 kText_Color2_FinalColors_2 = game::exe::var::rdata::rdata_D61028;   // "\nColor2=FinalColors[2];"
constexpr u32 kText_Color3_FinalColors_3 = game::exe::var::rdata::rdata_D61010;   // "\nColor3=FinalColors[3];"
constexpr u32 kText_FinalColors_0_xyz_min_pow_FinalColors_0 = game::exe::var::rdata::rdata_D61188;   // "\nFinalColors[0].xyz = min(pow(FinalColors[0].xyz,0.25)*23,120*FinalColors[0].xyz);\n"
constexpr u32 kText_SYS = game::exe::var::text::SYS;   // "SYS"
constexpr u32 kText_ShaderCode_IN_SYS_EffectCode_IN_SYS_Fina = game::exe::var::rdata::rdata_D611DC;   // "\n			ShaderCode(IN,SYS);\n			EffectCode(IN,SYS,FinalColors);"
constexpr u32 kText_ShaderCode_IN_SYS_EffectCode_IN_SYS_Fina_ = game::exe::var::rdata::rdata_D61218;   // "\n			ShaderCode(IN,SYS);\n			EffectCode(IN,SYS,FinalColors,Depth);"
constexpr u32 kText_define_RM_DRAW_SHADOW_1 = game::exe::var::text::define_RM_DRAW_SHADOW_1;   // "#define RM_DRAW_SHADOW 1"
constexpr u32 kText_define_RM_MAP_1 = game::exe::var::text::define_RM_MAP_1;   // "#define RM_MAP 1"
constexpr u32 kText_define_RM_NORMAL_1 = game::exe::var::text::define_RM_NORMAL_1;   // "#define RM_NORMAL 1"
constexpr u32 kText_define_RM_REFLECTION_1 = game::exe::var::text::define_RM_REFLECTION_1;   // "#define RM_REFLECTION 1"
constexpr u32 kText_define_RM_REFRACTION_1 = game::exe::var::text::define_RM_REFRACTION_1;   // "#define RM_REFRACTION 1"
constexpr u32 kText_define_RM_UNDERWATER_1 = game::exe::var::text::define_RM_UNDERWATER_1;   // "#define RM_UNDERWATER 1"
constexpr u32 kText_if_cElapsedTime_1_0_5_FinalColors_0_xyz = game::exe::var::rdata::rdata_D61118;   // "\nif(cElapsedTime[1]>0.5)\nFinalColors[0].xyz = min(pow(FinalColors[0].xyz,0.25)*23,120*FinalColors[0].xyz);\n"
constexpr u32 kText_out_float_Depth = game::exe::var::text::out_float_Depth;   // "], out float Depth)"
constexpr u32 kText_sPixelIn = game::exe::var::text::sPixelIn;   // "sPixelIn"
constexpr u32 kText_sPixelIn_IN_UnpackInterpolators_INT_sSys = game::exe::var::rdata::rdata_D61260;   // "		sPixelIn		IN = UnpackInterpolators(INT);\n		sSysValues		SYS;\n		float4			FinalColors["
constexpr u32 kText_sSysValues = game::exe::var::text::sSysValues;   // "sSysValues"
constexpr u32 kText_s_s = game::exe::var::rdata::rdata_D60DE8;   // "\n%s\n%s"
constexpr u32 kText_void_EffectCode_sPixelIn_IN_inout_sSysVa = game::exe::var::rdata::rdata_D61770;   // "\nvoid EffectCode(sPixelIn IN, inout sSysValues SYS, out float4 FinalColor["
constexpr u32 kText_void_ShaderCode_sPixelIn_IN_inout_sSysVa = game::exe::var::rdata::rdata_D617D0;   // "\nvoid ShaderCode(sPixelIn IN, inout sSysValues SYS)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4 = game::exe::var::rdata::rdata_D616C0;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4_ = game::exe::var::rdata::rdata_D61718;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float Depth : DEPTH)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4__ = game::exe::var::rdata::rdata_D615C8;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4___ = game::exe::var::rdata::rdata_D61640;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1, out float Depth : DEPTH)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4____ = game::exe::var::rdata::rdata_D612E8;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1, out float4 Color2 : COLOR2, out float4 Color3 : COLOR3)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4_____ = game::exe::var::rdata::rdata_D613B0;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1, out float4 Color2 : COLOR2, out float4 Color3 : COLOR3, out float Depth : DEPTH)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4______ = game::exe::var::rdata::rdata_D61480;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1, out float4 Color2 : COLOR2)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4_______ = game::exe::var::rdata::rdata_D61520;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1, out float4 Color2 : COLOR2, out float Depth : DEPTH)"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D04260;   // "])"
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_D612B8;   // "];"
constexpr u32 kText_x__ = game::exe::var::rdata::rdata_D6100C;   // "\n}"
namespace exe {
inline s32 ShaderSource_AppendCStringLine(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ShaderSource_AppendStringLine(Word self, Word a1) { return callVia<s32>(k3_00B35030, game::exe::fn::render::BSP_ShaderSource_AppendStringLine, self, {a1}); }
template <class... A> s32 ShaderSource_AppendFormattedLine(A... a) { return callVia<s32>(k3_00B35110, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, 0, {Word(a)...}); }
inline s32 ShaderBuilder_AppendZeroFieldAssignments(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B357D0, game::exe::fn::render::BSP_ShaderBuilder_AppendZeroFieldAssignments, self, {a1, a2}); }
inline s32 ShaderBuilder_AppendInterpolatorStruct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B36E30, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorStruct, self, {a1, a2, a3}); }
inline s32 ShaderBuilder_AppendInterpolatorUnpack(Word self, Word a1) { return callVia<s32>(k3_00B37000, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack, self, {a1}); }
inline s32 ShaderBuilder_AppendPixelSamplers(Word self) { return callVia<s32>(k3_00B37EF0, game::exe::fn::render::BSP_ShaderBuilder_AppendPixelSamplers, self); }
inline s32 ShaderBuilder_AppendShadowHelper(Word self) { return callVia<s32>(k3_00B38230, game::exe::fn::render::BSP_ShaderBuilder_AppendShadowHelper, self); }
inline s32 ShaderBuilder_AppendMapShadowHelper(Word self) { return callVia<s32>(k3_00B382B0, game::exe::fn::render::BSP_ShaderBuilder_AppendMapShadowHelper, self); }
inline s32 ShaderBuilder_AppendStructDeclaration(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B38B50, game::exe::fn::render::BSP_ShaderBuilder_AppendStructDeclaration, self, {a1, a2, a3, a4, a5}); }
inline s32 ShaderBuilder_AppendSystemConstantHeader(Word self, Word a1) { return callVia<s32>(k3_00B38FF0, game::exe::fn::render::BSP_ShaderBuilder_AppendSystemConstantHeader, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_FromUnsigned(Word self, Word a1) { return callVia<String*>(k3_00711370, game::exe::fn::other::BSP_NativeString_FromUnsigned, self, {a1}); }
}
}
