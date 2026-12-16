// xrenderb38c60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb38c60e_types.h"

namespace game::xrenderb38c60e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_ShaderBuilder = 0xD5F314;   // table of functions
constexpr u32 kText_OUT = 0xD60E7C;   // "OUT"
constexpr u32 kText_SYS = 0xD60E80;   // "SYS"
constexpr u32 kText_ShaderCode_IN_SYS_OUT_EffectCode_SYS_OUT = 0xD60E18;   // "\n		ShaderCode(IN,SYS,OUT);\n		EffectCode(SYS,OUT);\n		\n		OUT.ScreenSpacePos = SYS.ScreenSpacePos;\n"
constexpr u32 kText_define_RM_DRAW_SHADOW_1 = 0xD60FB0;   // "#define RM_DRAW_SHADOW 1"
constexpr u32 kText_define_RM_MAP_1 = 0xD60FCC;   // "#define RM_MAP 1"
constexpr u32 kText_define_RM_NORMAL_1 = 0xD60FF8;   // "#define RM_NORMAL 1"
constexpr u32 kText_define_RM_REFLECTION_1 = 0xD60F98;   // "#define RM_REFLECTION 1"
constexpr u32 kText_define_RM_REFRACTION_1 = 0xD60F80;   // "#define RM_REFRACTION 1"
constexpr u32 kText_define_RM_UNDERWATER_1 = 0xD60FE0;   // "#define RM_UNDERWATER 1"
constexpr u32 kText_float_i_s_i_s = 0xD60D98;   // "float%i %s[%i]%s;"
constexpr u32 kText_float_i_s_s = 0xD60D78;   // "float%i %s%s;"
constexpr u32 kText_float_ix_i_s_i_s = 0xD60DC0;   // "float%ix%i %s[%i]%s;"
constexpr u32 kText_float_ix_i_s_s = 0xD60DAC;   // "float%ix%i %s%s;"
constexpr u32 kText_float_s_i_s = 0xD60D88;   // "float %s[%i]%s;"
constexpr u32 kText_float_s_s = 0xD60D6C;   // "float %s%s;"
constexpr u32 kText_register_c = 0xD60DD8;   // " : register(c"
constexpr u32 kText_return_PackInterpolators_OUT = 0xD60DF0;   // "		return PackInterpolators(OUT);"
constexpr u32 kText_sInterpolators_main_sVertexIn_IN = 0xD60EAC;   // "\nsInterpolators main(sVertexIn IN)"
constexpr u32 kText_sSysValues = 0xD60F68;   // "sSysValues"
constexpr u32 kText_sSysValues_SYS_sVertexOut_OUT = 0xD60E84;   // "		sSysValues		SYS;\n		sVertexOut		OUT;\n"
constexpr u32 kText_sVertexIn = 0xD60F74;   // "sVertexIn"
constexpr u32 kText_sVertexOut = 0xD60F5C;   // "sVertexOut"
constexpr u32 kText_s_s = 0xD60DE8;   // "\n%s\n%s"
constexpr u32 kText_void_EffectCode_inout_sSysValues_SYS_ino = 0xD60ED0;   // "\nvoid EffectCode(inout sSysValues SYS, inout sVertexOut OUT)"
constexpr u32 kText_void_ShaderCode_sVertexIn_IN_inout_sSysV = 0xD60F10;   // "\nvoid ShaderCode(sVertexIn IN, inout sSysValues SYS, inout sVertexOut OUT)"
inline u32& g_E13078 = global<u32>(0xE13078);
inline Ref<ShaderBinaryCache>& g_108D6EC = global<Ref<ShaderBinaryCache>>(0x108D6EC);
inline Ref<SystemConstantRegistry>& g_108FE94 = global<Ref<SystemConstantRegistry>>(0x108FE94);
namespace exe {
inline s32 MaterialEffect_SetTextureName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18FB0, 0xB18FB0, self, {a1, a2}); }
inline Object_30* load_native_sampler_with_default_options(Word self, Word a1) { return callVia<Object_30*>(k3_00B1B4D0, 0xB1B4D0, self, {a1}); }
inline s32 ShaderSource_AppendCStringLine(Word self, Word ebx_, Word a1) { return callWith<s32>(0xB34F20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ShaderSource_AppendStringLine(Word self, Word a1) { return callVia<s32>(k3_00B35030, 0xB35030, self, {a1}); }
template <class... A> s32 ShaderSource_AppendFormattedLine(A... a) { return call<s32>(0xB35110, 0, {Word(a)...}); }
inline s32 ShaderBinaryCache_Destroy(Word self) { return callVia<s32>(k3_00B352B0, 0xB352B0, self); }
inline s32 ShaderBuilder_ConstructNativeStorage(Word self) { return callVia<s32>(k3_00B354D0, 0xB354D0, self); }
inline s32 ShaderBuilder_AppendInterpolatorPack(Word self) { return call<s32>(0xB35540, self); }
inline s32 ShaderBuilder_AppendZeroFieldAssignments(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B357D0, 0xB357D0, self, {a1, a2}); }
inline s32 ShaderBuilder_AppendVertexInputDecode(Word self) { return callVia<s32>(k3_00B35820, 0xB35820, self); }
inline s32 ShaderBuilder_AppendInterpolatorStruct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B36E30, 0xB36E30, self, {a1, a2, a3}); }
inline s32 ShaderBuilder_AppendVertexSamplers(Word self) { return call<s32>(0xB38080, self); }
inline s32 NativeShaderConstantRecord_CopyConstruct_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B38310, 0xB38310, self, {a1}); }
inline s32 NativeShaderConstantArray_Reserve16_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B38390, 0xB38390, self, {a1}); }
inline s32 NativeShaderConstantArray_Resize_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B38490, 0xB38490, self, {a1}); }
inline ShaderBinaryCache* ShaderBinaryCache_Construct(Word self) { return callVia<ShaderBinaryCache*>(k3_00B38A70, 0xB38A70, self); }
inline s32 ShaderBuilder_AppendStructDeclaration(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B38B50, 0xB38B50, self, {a1, a2, a3, a4, a5}); }
inline s32 ShaderBuilder_AppendSystemConstant(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B38C60, 0xB38C60, self, {a1, a2}); }
inline s32 ShaderBuilder_AppendSystemConstantHeader(Word self, Word a1) { return call<s32>(0xB38FF0, self, {a1}); }
inline s32 NativeShaderConstantArray_Append8_Provisional(Word self, Word ebx_, Word a1) { return callWith<s32>(0xB3A660, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ShaderBuilder_DestroyNativeStorage(Word self) { return call<s32>(0xB3A7E0, self); }
inline s32 ShaderBuilder_CompileMaterialPass(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB3B3C0, self, {a1, a2, a3}); }
inline s32 MaterialPass_AppendBinding(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B44CF0, 0xB44CF0, self, {a1, a2, a3}); }
inline Object_6* ShaderConstant_GetNameHeader(Word self) { return call<Object_6*>(0xB5B820, self); }
inline char* ShaderConstant_GetSecondDimension(Word self) { return call<char*>(0xB5B840, self); }
inline char* ShaderConstant_GetFirstDimension(Word self) { return call<char*>(0xB5B850, self); }
inline char* ShaderConstant_GetArrayCount(Word self) { return call<char*>(0xB5B860, self); }
inline Object_7* SystemConstantRegistry_GetListHeader(Word self) { return call<Object_7*>(0xB5B890, self); }
inline s32 NativeShaderConstantRecord_ConstructValues_Provisional(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00B5BC60, 0xB5BC60, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 MaterialPass_SetSamplerState(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B5ED60, 0xB5ED60, self, {a1, a2, a3}); }
inline s32 MaterialPass_AppendTextureReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B5F100, 0xB5F100, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline Object_19* operator_new(Word a1) { return call<Object_19*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 ParticleClock_GetSingleton(Word self) { return call<s32>(0x4DE4B0, self); }
inline Object_5* NativeString_ConstructSignedDecimal(Word self, Word a1) { return callVia<Object_5*>(k3_005F1840, 0x5F1840, self, {a1}); }
}
}
