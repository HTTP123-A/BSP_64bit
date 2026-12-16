// xrenderb39880f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb39880f_types.h"

namespace game::xrenderb39880f {
constexpr u32 kText_Color0_0 = 0xD616B0;   // "{\n\nColor0=0;"
constexpr u32 kText_Color0_0_Color1_0 = 0xD615AC;   // "{\n\nColor0=0; Color1=0;"
constexpr u32 kText_Color0_0_Color1_0_Color2_0 = 0xD61458;   // "{\n\nColor0=0; Color1=0; Color2=0;"
constexpr u32 kText_Color0_0_Color1_0_Color2_0_Color3_0 = 0xD612BC;   // "{\n\nColor0=0; Color1=0; Color2=0; Color3=0;"
constexpr u32 kText_Color0_0_Color1_0_Color2_0_Color3_0_Dept = 0xD61378;   // "{\n\nColor0=0; Color1=0; Color2=0; Color3=0; Depth=0;"
constexpr u32 kText_Color0_0_Color1_0_Color2_0_Depth_0 = 0xD614F4;   // "{\n\nColor0=0; Color1=0; Color2=0; Depth=0;"
constexpr u32 kText_Color0_0_Color1_0_Depth_0 = 0xD61620;   // "{\n\nColor0=0; Color1=0; Depth=0;"
constexpr u32 kText_Color0_0_Depth_0 = 0xD616FC;   // "{\n\nColor0=0; Depth=0;"
constexpr u32 kText_Color0_FinalColors_0 = 0xD610FC;   // "\nColor0=FinalColors[0];\n"
constexpr u32 kText_Color0_a_SYS_DiffuseColor_a = 0xD61070;   // "Color0.a=SYS.DiffuseColor.a;\n"
constexpr u32 kText_Color0_a_SYS_DiffuseColor_a_saturate_cVi = 0xD61090;   // "Color0.a=SYS.DiffuseColor.a * saturate(cVisibility);\n"
constexpr u32 kText_Color0_rgb_Color0_a = 0xD61058;   // "Color0.rgb *= Color0.a;"
constexpr u32 kText_Color0_rgb_lerp_cFogDirColor_Color0_rgb = 0xD610C8;   // "Color0.rgb=lerp(cFogDirColor,Color0.rgb,INT.Fog);\n"
constexpr u32 kText_Color1_FinalColors_1 = 0xD61040;   // "\nColor1=FinalColors[1];"
constexpr u32 kText_Color2_FinalColors_2 = 0xD61028;   // "\nColor2=FinalColors[2];"
constexpr u32 kText_Color3_FinalColors_3 = 0xD61010;   // "\nColor3=FinalColors[3];"
constexpr u32 kText_FinalColors_0_xyz_min_pow_FinalColors_0 = 0xD61188;   // "\nFinalColors[0].xyz = min(pow(FinalColors[0].xyz,0.25)*23,120*FinalColors[0].xyz);\n"
constexpr u32 kText_SYS = 0xD60E80;   // "SYS"
constexpr u32 kText_ShaderCode_IN_SYS_EffectCode_IN_SYS_Fina = 0xD611DC;   // "\n			ShaderCode(IN,SYS);\n			EffectCode(IN,SYS,FinalColors);"
constexpr u32 kText_ShaderCode_IN_SYS_EffectCode_IN_SYS_Fina_ = 0xD61218;   // "\n			ShaderCode(IN,SYS);\n			EffectCode(IN,SYS,FinalColors,Depth);"
constexpr u32 kText_define_RM_DRAW_SHADOW_1 = 0xD60FB0;   // "#define RM_DRAW_SHADOW 1"
constexpr u32 kText_define_RM_MAP_1 = 0xD60FCC;   // "#define RM_MAP 1"
constexpr u32 kText_define_RM_NORMAL_1 = 0xD60FF8;   // "#define RM_NORMAL 1"
constexpr u32 kText_define_RM_REFLECTION_1 = 0xD60F98;   // "#define RM_REFLECTION 1"
constexpr u32 kText_define_RM_REFRACTION_1 = 0xD60F80;   // "#define RM_REFRACTION 1"
constexpr u32 kText_define_RM_UNDERWATER_1 = 0xD60FE0;   // "#define RM_UNDERWATER 1"
constexpr u32 kText_if_cElapsedTime_1_0_5_FinalColors_0_xyz = 0xD61118;   // "\nif(cElapsedTime[1]>0.5)\nFinalColors[0].xyz = min(pow(FinalColors[0].xyz,0.25)*23,120*FinalColors[0].xyz);\n"
constexpr u32 kText_out_float_Depth = 0xD617BC;   // "], out float Depth)"
constexpr u32 kText_sPixelIn = 0xD61804;   // "sPixelIn"
constexpr u32 kText_sPixelIn_IN_UnpackInterpolators_INT_sSys = 0xD61260;   // "		sPixelIn		IN = UnpackInterpolators(INT);\n		sSysValues		SYS;\n		float4			FinalColors["
constexpr u32 kText_sSysValues = 0xD60F68;   // "sSysValues"
constexpr u32 kText_s_s = 0xD60DE8;   // "\n%s\n%s"
constexpr u32 kText_void_EffectCode_sPixelIn_IN_inout_sSysVa = 0xD61770;   // "\nvoid EffectCode(sPixelIn IN, inout sSysValues SYS, out float4 FinalColor["
constexpr u32 kText_void_ShaderCode_sPixelIn_IN_inout_sSysVa = 0xD617D0;   // "\nvoid ShaderCode(sPixelIn IN, inout sSysValues SYS)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4 = 0xD616C0;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4_ = 0xD61718;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float Depth : DEPTH)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4__ = 0xD615C8;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4___ = 0xD61640;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1, out float Depth : DEPTH)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4____ = 0xD612E8;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1, out float4 Color2 : COLOR2, out float4 Color3 : COLOR3)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4_____ = 0xD613B0;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1, out float4 Color2 : COLOR2, out float4 Color3 : COLOR3, out float Depth : DEPTH)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4______ = 0xD61480;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1, out float4 Color2 : COLOR2)"
constexpr u32 kText_void_main_sInterpolators_INT_out_float4_______ = 0xD61520;   // "\nvoid main(sInterpolators INT, out float4 Color0 : COLOR0, out float4 Color1 : COLOR1, out float4 Color2 : COLOR2, out float Depth : DEPTH)"
constexpr u32 kText_x = 0xD04260;   // "])"
constexpr u32 kText_x_ = 0xD612B8;   // "];"
constexpr u32 kText_x__ = 0xD6100C;   // "\n}"
namespace exe {
inline s32 ShaderSource_AppendCStringLine(Word self, Word ebx_, Word a1) { return callWith<s32>(0xB34F20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ShaderSource_AppendStringLine(Word self, Word a1) { return callVia<s32>(k3_00B35030, 0xB35030, self, {a1}); }
template <class... A> s32 ShaderSource_AppendFormattedLine(A... a) { return call<s32>(0xB35110, 0, {Word(a)...}); }
inline s32 ShaderBuilder_AppendZeroFieldAssignments(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B357D0, 0xB357D0, self, {a1, a2}); }
inline s32 ShaderBuilder_AppendInterpolatorStruct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B36E30, 0xB36E30, self, {a1, a2, a3}); }
inline s32 ShaderBuilder_AppendInterpolatorUnpack(Word self, Word a1) { return call<s32>(0xB37000, self, {a1}); }
inline s32 ShaderBuilder_AppendPixelSamplers(Word self) { return call<s32>(0xB37EF0, self); }
inline s32 ShaderBuilder_AppendShadowHelper(Word self) { return call<s32>(0xB38230, self); }
inline s32 ShaderBuilder_AppendMapShadowHelper(Word self) { return call<s32>(0xB382B0, self); }
inline s32 ShaderBuilder_AppendStructDeclaration(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B38B50, 0xB38B50, self, {a1, a2, a3, a4, a5}); }
inline s32 ShaderBuilder_AppendSystemConstantHeader(Word self, Word a1) { return call<s32>(0xB38FF0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_FromUnsigned(Word self, Word a1) { return call<String*>(0x711370, self, {a1}); }
}
}
