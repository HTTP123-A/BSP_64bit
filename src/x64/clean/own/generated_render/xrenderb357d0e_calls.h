// xrenderb357d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb357d0e_types.h"

namespace game::xrenderb357d0e {
constexpr u32 kText_BINORMAL = 0xD60CEC;   // "BINORMAL"
constexpr u32 kText_BLENDINDICES = 0xD60CD4;   // "BLENDINDICES"
constexpr u32 kText_BLENDWEIGHT = 0xD60CC8;   // "BLENDWEIGHT"
constexpr u32 kText_COLOR = 0xD60D04;   // "COLOR"
constexpr u32 kText_FOG = 0xD60CC4;   // "FOG"
constexpr u32 kText_INDEX = 0xD60CBC;   // "INDEX"
constexpr u32 kText_NORMAL = 0xD052D4;   // "NORMAL"
constexpr u32 kText_POSITION = 0xD60D0C;   // "POSITION"
constexpr u32 kText_ScreenSpacePos = 0xD5F514;   // "ScreenSpacePos"
constexpr u32 kText_TANGENT = 0xD60CE4;   // "TANGENT"
constexpr u32 kText_TEXCOORD = 0xD60CF8;   // "TEXCOORD"
constexpr u32 kText_VPOS = 0xD60CB4;   // "VPOS"
constexpr u32 kText_float = 0xD60D24;   // "float"
constexpr u32 kText_float2_vPos = 0xD60D48;   // "	float2 vPos;"
constexpr u32 kText_float2_vPos_VPOS = 0xD5F528;   // "	float2  vPos	: VPOS;"
constexpr u32 kText_float4_GetMapShadow_sampler2D_ShadowBuff = 0xD60C38;   // " 				 float4 GetMapShadow(sampler2D ShadowBufferSampler, float4 UV0) 				 { 				 float4 ShadowTC; 				 ShadowTC=UV0; 				 "
constexpr u32 kText_float4_Position_POSITION0 = 0xD5F594;   // "	float4 Position	: POSITION0;"
constexpr u32 kText_float4_shadowpos_float4_ShadowTC_xy_Shad = 0xD60060;   // "float4 shadowpos = float4(ShadowTC.xy/ShadowTC.w,saturate(ShadowTC.z),1);"
constexpr u32 kText_float_Fog_FOG = 0xD5F540;   // "	float  Fog	: FOG;"
constexpr u32 kText_float_i_Color_i_COLOR_i = 0xD5F554;   // "	float%i Color%i	: COLOR%i;"
constexpr u32 kText_float_i_TexCoord_i_TEXCOORD_i = 0xD5F570;   // "	float%i TexCoord%i	: TEXCOORD%i;"
constexpr u32 kText_int = 0xD60D2C;   // "int"
constexpr u32 kText_return_tex2Dproj_ShadowBufferSampler_sha = 0xD60010;   // "return tex2Dproj(ShadowBufferSampler, shadowpos)*ShadowMultiplier+shadowfade;"
constexpr u32 kText_return_tex2Dproj_ShadowBufferSampler_sha_ = 0xD60C04;   // "return tex2Dproj(ShadowBufferSampler, shadowpos);"
constexpr u32 kText_s = 0xD60D58;   // "	%s"
constexpr u32 kText_s_s_0 = 0xD5F3F4;   // "		%s.%s=0;"
constexpr u32 kText_sampler1D_s_register_s_i = 0xD5F750;   // "sampler1D	%s		: register(s%i);"
constexpr u32 kText_sampler2D_s_register_s_i = 0xD5F730;   // "sampler2D	%s		: register(s%i);"
constexpr u32 kText_sampler3D_s_register_s_i = 0xD5F710;   // "sampler3D	%s		: register(s%i);"
constexpr u32 kText_samplerCUBE_s_register_s_i = 0xD5F6EC;   // "samplerCUBE	%s		: register(s%i);"
constexpr u32 kText_shaderfx_shaders_bin = 0xD60D30;   // "shaderfx/shaders.bin"
constexpr u32 kText_struct_s = 0xD60D5C;   // "\nstruct %s\n{"
constexpr u32 kText_struct_sInterpolators = 0xD5F5B4;   // "\nstruct sInterpolators\n{"
constexpr u32 kText_x = 0xD5F524;   // "};\n"
constexpr u32 kText_x_ = 0xD60D20;   // "		"
constexpr u32 kText_x__ = 0xD60D18;   // "		 : "
inline u8& g_108D6F0 = global<u8>(0x108D6F0);
inline u8& g_108D6F1 = global<u8>(0x108D6F1);
inline Ref<Object_24>& g_109CEEC = global<Ref<Object_24>>(0x109CEEC);
namespace exe {
inline s32 PointerArray_ReserveMinimumTen(Word self, Word a1) { return call<s32>(0xB34680, self, {a1}); }
inline s32 ShaderField_ConstructNamed(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B34E20, 0xB34E20, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 ShaderSource_AppendCStringLine(Word self, Word ebx_, Word a1) { return callWith<s32>(0xB34F20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ShaderSource_AppendStringLine(Word self, Word a1) { return callVia<s32>(k3_00B35030, 0xB35030, self, {a1}); }
template <class... A> s32 ShaderSource_AppendFormattedLine(A... a) { return call<s32>(0xB35110, 0, {Word(a)...}); }
inline s32 ShaderBinaryCache_LoadRecords(Word self) { return callVia<s32>(k3_00B35340, 0xB35340, self); }
inline Object_15* NativeShaderConstantRecord_CopyConstruct_Provisional(Word self, Word a1) { return callVia<Object_15*>(k3_00B38310, 0xB38310, self, {a1}); }
inline String* ShaderField_FormatDeclaration(Word self, Word a1, Word a2) { return call<String*>(0xB385B0, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_18* operator_new(Word a1) { return call<Object_18*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline char* NativeString_DataOrEmpty(Word self) { return call<char*>(0x419CA0, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline Object_8* NativeString_Assign(Word self, Word a1) { return callVia<Object_8*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
inline Object_19* NativeString_Concat(Word self, Word a1, Word a2) { return call<Object_19*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_FromUnsigned(Word self, Word a1) { return call<String*>(0x711370, self, {a1}); }
}
}
