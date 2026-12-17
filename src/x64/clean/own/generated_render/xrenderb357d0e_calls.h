// xrenderb357d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb357d0e_types.h"

namespace game::xrenderb357d0e {
constexpr u32 kText_BINORMAL = game::exe::var::text::BINORMAL;   // "BINORMAL"
constexpr u32 kText_BLENDINDICES = game::exe::var::text::BLENDINDICES;   // "BLENDINDICES"
constexpr u32 kText_BLENDWEIGHT = game::exe::var::text::BLENDWEIGHT;   // "BLENDWEIGHT"
constexpr u32 kText_COLOR = game::exe::var::text::COLOR;   // "COLOR"
constexpr u32 kText_FOG = game::exe::var::text::FOG;   // "FOG"
constexpr u32 kText_INDEX = game::exe::var::text::INDEX;   // "INDEX"
constexpr u32 kText_NORMAL = game::exe::var::text::NORMAL;   // "NORMAL"
constexpr u32 kText_POSITION = game::exe::var::text::POSITION;   // "POSITION"
constexpr u32 kText_ScreenSpacePos = game::exe::var::text::ScreenSpacePos;   // "ScreenSpacePos"
constexpr u32 kText_TANGENT = game::exe::var::text::TANGENT;   // "TANGENT"
constexpr u32 kText_TEXCOORD = game::exe::var::text::TEXCOORD;   // "TEXCOORD"
constexpr u32 kText_VPOS = game::exe::var::text::VPOS;   // "VPOS"
constexpr u32 kText_float = game::exe::var::text::float_;   // "float"
constexpr u32 kText_float2_vPos = game::exe::var::rdata::rdata_D60D48;   // "	float2 vPos;"
constexpr u32 kText_float2_vPos_VPOS = game::exe::var::rdata::rdata_D5F528;   // "	float2  vPos	: VPOS;"
constexpr u32 kText_float4_GetMapShadow_sampler2D_ShadowBuff = game::exe::var::rdata::rdata_D60C38;   // " 				 float4 GetMapShadow(sampler2D ShadowBufferSampler, float4 UV0) 				 { 				 float4 ShadowTC; 				 ShadowTC=UV0; 				 "
constexpr u32 kText_float4_Position_POSITION0 = game::exe::var::rdata::rdata_D5F594;   // "	float4 Position	: POSITION0;"
constexpr u32 kText_float4_shadowpos_float4_ShadowTC_xy_Shad = game::exe::var::text::float4_shadowpos_float4_ShadowTC_xy_Shad;   // "float4 shadowpos = float4(ShadowTC.xy/ShadowTC.w,saturate(ShadowTC.z),1);"
constexpr u32 kText_float_Fog_FOG = game::exe::var::rdata::rdata_D5F540;   // "	float  Fog	: FOG;"
constexpr u32 kText_float_i_Color_i_COLOR_i = game::exe::var::rdata::rdata_D5F554;   // "	float%i Color%i	: COLOR%i;"
constexpr u32 kText_float_i_TexCoord_i_TEXCOORD_i = game::exe::var::rdata::rdata_D5F570;   // "	float%i TexCoord%i	: TEXCOORD%i;"
constexpr u32 kText_int = game::exe::var::text::int_;   // "int"
constexpr u32 kText_return_tex2Dproj_ShadowBufferSampler_sha = game::exe::var::text::return_tex2Dproj_ShadowBufferSampler_sha;   // "return tex2Dproj(ShadowBufferSampler, shadowpos)*ShadowMultiplier+shadowfade;"
constexpr u32 kText_return_tex2Dproj_ShadowBufferSampler_sha_ = game::exe::var::text::return_tex2Dproj_ShadowBufferSampler_sha_D60C04;   // "return tex2Dproj(ShadowBufferSampler, shadowpos);"
constexpr u32 kText_s = game::exe::var::rdata::rdata_D60D58;   // "	%s"
constexpr u32 kText_s_s_0 = game::exe::var::rdata::rdata_D5F3F4;   // "		%s.%s=0;"
constexpr u32 kText_sampler1D_s_register_s_i = game::exe::var::rdata::rdata_D5F750;   // "sampler1D	%s		: register(s%i);"
constexpr u32 kText_sampler2D_s_register_s_i = game::exe::var::rdata::rdata_D5F730;   // "sampler2D	%s		: register(s%i);"
constexpr u32 kText_sampler3D_s_register_s_i = game::exe::var::rdata::rdata_D5F710;   // "sampler3D	%s		: register(s%i);"
constexpr u32 kText_samplerCUBE_s_register_s_i = game::exe::var::rdata::rdata_D5F6EC;   // "samplerCUBE	%s		: register(s%i);"
constexpr u32 kText_shaderfx_shaders_bin = game::exe::var::text::shaderfx_shaders_bin;   // "shaderfx/shaders.bin"
constexpr u32 kText_struct_s = game::exe::var::rdata::rdata_D60D5C;   // "\nstruct %s\n{"
constexpr u32 kText_struct_sInterpolators = game::exe::var::rdata::rdata_D5F5B4;   // "\nstruct sInterpolators\n{"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D5F524;   // "};\n"
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_D60D20;   // "		"
constexpr u32 kText_x__ = game::exe::var::rdata::rdata_D60D18;   // "		 : "
inline u8& g_108D6F0 = global<u8>(game::exe::var::data::data_108D6F0);
inline u8& g_108D6F1 = global<u8>(game::exe::var::data::data_108D6F1);
inline Ref<Object_24>& g_109CEEC = global<Ref<Object_24>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 PointerArray_ReserveMinimumTen(Word self, Word a1) { return callVia<s32>(k3_00B34680, game::exe::fn::other::BSP_PointerArray_ReserveMinimumTen, self, {a1}); }
inline s32 ShaderField_ConstructNamed(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B34E20, game::exe::fn::render::BSP_ShaderField_ConstructNamed, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 ShaderSource_AppendCStringLine(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ShaderSource_AppendStringLine(Word self, Word a1) { return callVia<s32>(k3_00B35030, game::exe::fn::render::BSP_ShaderSource_AppendStringLine, self, {a1}); }
template <class... A> s32 ShaderSource_AppendFormattedLine(A... a) { return callVia<s32>(k3_00B35110, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, 0, {Word(a)...}); }
inline s32 ShaderBinaryCache_LoadRecords(Word self) { return callVia<s32>(k3_00B35340, game::exe::fn::render::BSP_ShaderBinaryCache_LoadRecords, self); }
inline Object_15* NativeShaderConstantRecord_CopyConstruct_Provisional(Word self, Word a1) { return callVia<Object_15*>(k3_00B38310, game::exe::fn::render::BSP_NativeShaderConstantRecord_CopyConstruct_Pro, self, {a1}); }
inline String* ShaderField_FormatDeclaration(Word self, Word a1, Word a2) { return callVia<String*>(k3_00B385B0, game::exe::fn::render::BSP_ShaderField_FormatDeclaration, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_18* operator_new(Word a1) { return call<Object_18*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline char* NativeString_DataOrEmpty(Word self) { return callVia<char*>(k3_00419CA0, game::exe::fn::other::BSP_NativeString_DataOrEmpty, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline Object_8* NativeString_Assign(Word self, Word a1) { return callVia<Object_8*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline Object_19* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<Object_19*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_FromUnsigned(Word self, Word a1) { return callVia<String*>(k3_00711370, game::exe::fn::other::BSP_NativeString_FromUnsigned, self, {a1}); }
}
}
