// xrenderb38c60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb38c60e_types.h"

namespace game::xrenderb38c60e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_ShaderBuilder = game::exe::var::rdata::rdata_D5F314;   // table of functions
constexpr u32 kText_OUT = game::exe::var::text::OUT_;   // "OUT"
constexpr u32 kText_SYS = game::exe::var::text::SYS;   // "SYS"
constexpr u32 kText_ShaderCode_IN_SYS_OUT_EffectCode_SYS_OUT = game::exe::var::rdata::rdata_D60E18;   // "\n		ShaderCode(IN,SYS,OUT);\n		EffectCode(SYS,OUT);\n		\n		OUT.ScreenSpacePos = SYS.ScreenSpacePos;\n"
constexpr u32 kText_define_RM_DRAW_SHADOW_1 = game::exe::var::text::define_RM_DRAW_SHADOW_1;   // "#define RM_DRAW_SHADOW 1"
constexpr u32 kText_define_RM_MAP_1 = game::exe::var::text::define_RM_MAP_1;   // "#define RM_MAP 1"
constexpr u32 kText_define_RM_NORMAL_1 = game::exe::var::text::define_RM_NORMAL_1;   // "#define RM_NORMAL 1"
constexpr u32 kText_define_RM_REFLECTION_1 = game::exe::var::text::define_RM_REFLECTION_1;   // "#define RM_REFLECTION 1"
constexpr u32 kText_define_RM_REFRACTION_1 = game::exe::var::text::define_RM_REFRACTION_1;   // "#define RM_REFRACTION 1"
constexpr u32 kText_define_RM_UNDERWATER_1 = game::exe::var::text::define_RM_UNDERWATER_1;   // "#define RM_UNDERWATER 1"
constexpr u32 kText_float_i_s_i_s = game::exe::var::text::float_i_s_i_s;   // "float%i %s[%i]%s;"
constexpr u32 kText_float_i_s_s = game::exe::var::text::float_i_s_s;   // "float%i %s%s;"
constexpr u32 kText_float_ix_i_s_i_s = game::exe::var::text::float_ix_i_s_i_s;   // "float%ix%i %s[%i]%s;"
constexpr u32 kText_float_ix_i_s_s = game::exe::var::text::float_ix_i_s_s;   // "float%ix%i %s%s;"
constexpr u32 kText_float_s_i_s = game::exe::var::text::float_s_i_s;   // "float %s[%i]%s;"
constexpr u32 kText_float_s_s = game::exe::var::text::float_s_s;   // "float %s%s;"
constexpr u32 kText_register_c = game::exe::var::text::register_c;   // " : register(c"
constexpr u32 kText_return_PackInterpolators_OUT = game::exe::var::rdata::rdata_D60DF0;   // "		return PackInterpolators(OUT);"
constexpr u32 kText_sInterpolators_main_sVertexIn_IN = game::exe::var::rdata::rdata_D60EAC;   // "\nsInterpolators main(sVertexIn IN)"
constexpr u32 kText_sSysValues = game::exe::var::text::sSysValues;   // "sSysValues"
constexpr u32 kText_sSysValues_SYS_sVertexOut_OUT = game::exe::var::rdata::rdata_D60E84;   // "		sSysValues		SYS;\n		sVertexOut		OUT;\n"
constexpr u32 kText_sVertexIn = game::exe::var::text::sVertexIn;   // "sVertexIn"
constexpr u32 kText_sVertexOut = game::exe::var::text::sVertexOut;   // "sVertexOut"
constexpr u32 kText_s_s = game::exe::var::rdata::rdata_D60DE8;   // "\n%s\n%s"
constexpr u32 kText_void_EffectCode_inout_sSysValues_SYS_ino = game::exe::var::rdata::rdata_D60ED0;   // "\nvoid EffectCode(inout sSysValues SYS, inout sVertexOut OUT)"
constexpr u32 kText_void_ShaderCode_sVertexIn_IN_inout_sSysV = game::exe::var::rdata::rdata_D60F10;   // "\nvoid ShaderCode(sVertexIn IN, inout sSysValues SYS, inout sVertexOut OUT)"
inline u32& g_E13078 = global<u32>(game::exe::var::data::data_E13078);
inline Ref<ShaderBinaryCache>& g_108D6EC = global<Ref<ShaderBinaryCache>>(game::exe::var::data::data_108D6EC);
inline Ref<SystemConstantRegistry>& g_108FE94 = global<Ref<SystemConstantRegistry>>(game::exe::var::data::data_108FE94);
namespace exe {
inline s32 MaterialEffect_SetTextureName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18FB0, game::exe::fn::render::BSP_MaterialEffect_SetTextureName, self, {a1, a2}); }
inline Object_30* load_native_sampler_with_default_options(Word self, Word a1) { return callVia<Object_30*>(k3_00B1B4D0, game::exe::fn::other::load_native_sampler_with_default_options_00b1b4d, self, {a1}); }
inline s32 ShaderSource_AppendCStringLine(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ShaderSource_AppendStringLine(Word self, Word a1) { return callVia<s32>(k3_00B35030, game::exe::fn::render::BSP_ShaderSource_AppendStringLine, self, {a1}); }
template <class... A> s32 ShaderSource_AppendFormattedLine(A... a) { return callVia<s32>(k3_00B35110, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, 0, {Word(a)...}); }
inline s32 ShaderBinaryCache_Destroy(Word self) { return callVia<s32>(k3_00B352B0, game::exe::fn::render::BSP_ShaderBinaryCache_Destroy, self); }
inline s32 ShaderBuilder_ConstructNativeStorage(Word self) { return callVia<s32>(k3_00B354D0, game::exe::fn::render::BSP_ShaderBuilder_ConstructNativeStorage, self); }
inline s32 ShaderBuilder_AppendInterpolatorPack(Word self) { return callVia<s32>(k3_00B35540, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack, self); }
inline s32 ShaderBuilder_AppendZeroFieldAssignments(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B357D0, game::exe::fn::render::BSP_ShaderBuilder_AppendZeroFieldAssignments, self, {a1, a2}); }
inline s32 ShaderBuilder_AppendVertexInputDecode(Word self) { return callVia<s32>(k3_00B35820, game::exe::fn::render::BSP_ShaderBuilder_AppendVertexInputDecode, self); }
inline s32 ShaderBuilder_AppendInterpolatorStruct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B36E30, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorStruct, self, {a1, a2, a3}); }
inline s32 ShaderBuilder_AppendVertexSamplers(Word self) { return callVia<s32>(k3_00B38080, game::exe::fn::render::BSP_ShaderBuilder_AppendVertexSamplers, self); }
inline s32 NativeShaderConstantRecord_CopyConstruct_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B38310, game::exe::fn::render::BSP_NativeShaderConstantRecord_CopyConstruct_Pro, self, {a1}); }
inline s32 NativeShaderConstantArray_Reserve16_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B38390, game::exe::fn::render::BSP_NativeShaderConstantArray_Reserve16_Provisio, self, {a1}); }
inline s32 NativeShaderConstantArray_Resize_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B38490, game::exe::fn::render::BSP_NativeShaderConstantArray_Resize_Provisional, self, {a1}); }
inline ShaderBinaryCache* ShaderBinaryCache_Construct(Word self) { return callVia<ShaderBinaryCache*>(k3_00B38A70, game::exe::fn::render::BSP_ShaderBinaryCache_Construct, self); }
inline s32 ShaderBuilder_AppendStructDeclaration(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B38B50, game::exe::fn::render::BSP_ShaderBuilder_AppendStructDeclaration, self, {a1, a2, a3, a4, a5}); }
inline s32 ShaderBuilder_AppendSystemConstant(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B38C60, game::exe::fn::render::BSP_ShaderBuilder_AppendSystemConstant, self, {a1, a2}); }
inline s32 ShaderBuilder_AppendSystemConstantHeader(Word self, Word a1) { return callVia<s32>(k3_00B38FF0, game::exe::fn::render::BSP_ShaderBuilder_AppendSystemConstantHeader, self, {a1}); }
inline s32 NativeShaderConstantArray_Append8_Provisional(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::render::BSP_NativeShaderConstantArray_Append8_Provisiona, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ShaderBuilder_DestroyNativeStorage(Word self) { return callVia<s32>(k3_00B3A7E0, game::exe::fn::render::BSP_ShaderBuilder_DestroyNativeStorage, self); }
inline s32 ShaderBuilder_CompileMaterialPass(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B3B3C0, game::exe::fn::render::BSP_ShaderBuilder_CompileMaterialPass, self, {a1, a2, a3}); }
inline s32 MaterialPass_AppendBinding(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B44CF0, game::exe::fn::render::BSP_MaterialPass_AppendBinding, self, {a1, a2, a3}); }
inline Object_6* ShaderConstant_GetNameHeader(Word self) { return callVia<Object_6*>(k3_00B5B820, game::exe::fn::render::BSP_ShaderConstant_GetNameHeader, self); }
inline char* ShaderConstant_GetSecondDimension(Word self) { return callVia<char*>(k3_00B5B840, game::exe::fn::render::BSP_ShaderConstant_GetSecondDimension, self); }
inline char* ShaderConstant_GetFirstDimension(Word self) { return callVia<char*>(k3_00B5B850, game::exe::fn::render::BSP_ShaderConstant_GetFirstDimension, self); }
inline char* ShaderConstant_GetArrayCount(Word self) { return callVia<char*>(k3_00B5B860, game::exe::fn::render::BSP_ShaderConstant_GetArrayCount, self); }
inline Object_7* SystemConstantRegistry_GetListHeader(Word self) { return callVia<Object_7*>(k3_00B5B890, game::exe::fn::other::BSP_SystemConstantRegistry_GetListHeader, self); }
inline s32 NativeShaderConstantRecord_ConstructValues_Provisional(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00B5BC60, game::exe::fn::render::BSP_NativeShaderConstantRecord_ConstructValues_P, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 MaterialPass_SetSamplerState(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B5ED60, game::exe::fn::render::BSP_MaterialPass_SetSamplerState, self, {a1, a2, a3}); }
inline s32 MaterialPass_AppendTextureReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B5F100, game::exe::fn::render::BSP_MaterialPass_AppendTextureReference, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline Object_19* operator_new(Word a1) { return call<Object_19*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 ParticleClock_GetSingleton(Word self) { return callVia<s32>(k3_004DE4B0, game::exe::fn::render::clock, self); }
inline Object_5* NativeString_ConstructSignedDecimal(Word self, Word a1) { return callVia<Object_5*>(k3_005F1840, game::exe::fn::other::BSP_NativeString_ConstructSignedDecimal, self, {a1}); }
}
}
