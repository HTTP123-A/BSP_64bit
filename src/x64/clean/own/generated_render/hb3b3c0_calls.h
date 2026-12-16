#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb3b3c0_types.h"

namespace game::hb3b3c0 {
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_ShaderBuilder = 0xD61810;   // table of functions
constexpr u32 kText_ShadowMap = 0xD61828;   // "ShadowMap"
constexpr u32 kText_ShadowTexture = 0xD61818;   // "ShadowTexture"
constexpr u32 kText_pso = 0xD61834;   // ".pso"
constexpr u32 kText_s = 0xCEB484;   // "%s"
constexpr u32 kText_vso = 0xD6183C;   // ".vso"
constexpr u32 kText_nothing = 0x108D6F2;   // ""
constexpr u32 kText_slash = 0xCE7898;   // "/"
inline Ref<Renderer>& g_renderer = global<Ref<Renderer>>(0xF8D394);
inline Ref<ShaderBinaryCache>& g_shaderCache = global<Ref<ShaderBinaryCache>>(0x108D6EC);
inline u8& g_compilesShaders = global<u8>(0x108D6F0);
inline u8& g_compilesWithoutCache = global<u8>(0x108D6F1);
namespace exe {
inline void* operator_new(Word bytes) { return call<void*>(0xBF55BE, 0, {bytes}); }
inline void free(Word block) { call(0xBF6989, 0, {block}); }
inline void log(Word format, Word text) { call(0x4254B0, 0, {format, text}); }
inline const String* NativeString_Concat(Word self, Word result, Word other) { return call<const String*>(0x4261A0, self, {result, other}); }
inline const String* NativeString_Substring(Word self, Word result, Word from, Word to) { return call<const String*>(0x469840, self, {result, from, to}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word bytes, Word from) { return callVia<s32>(k3_004BCB80, 0x4BCB80, self, {bytes, from}); }
inline Device* D3D9Renderer_GetDevice(Word self) { return call<Device*>(0xB1FEF0, self); }
inline bool D3D9Renderer_CheckVertexTextureRenderTargetFormat(Word self, Word format) { return call<bool>(0xB20190, self, {format}); }
inline s32 ShaderDescriptor_FindSamplerByName(Word self, Word name) { return callVia<s32>(k3_00B347E0, 0xB347E0, self, {name}); }
inline CachedShader* ShaderBinaryCache_FindNextName(Word self, Word name) { return callVia<CachedShader*>(k3_00B34890, 0xB34890, self, {name}); }
inline void ShaderBuilder_ApplyDescriptorRenderStates(Word self, Word pass, Word descriptor) { call(0xB34920, self, {pass, descriptor}); }
inline void ShaderBuilder_AppendInterpolatorMapping(Word self, Word fields) { call(0xB34AA0, self, {fields}); }
inline void ShaderBuilder_AppendVertexInputs(Word self) { callVia<u32>(k3_00B35930, 0xB35930, self); }
inline void ShaderBuilder_AppendVertexSystemFields(Word self) { call(0xB35BE0, self); }
inline void ShaderBuilder_SelectInterpolatorFields(Word self, Word texCoords, Word colors, Word fields) { callVia<u32>(k3_00B36800, 0xB36800, self, {texCoords, colors, fields}); }
inline void ShaderBuilder_AppendPixelSystemFields(Word self) { call(0xB372D0, self); }
inline void ShaderBuilder_GenerateVertexSource(Word self) { callVia<u32>(k3_00B39110, 0xB39110, self); }
inline void ShaderBuilder_GeneratePixelSource(Word self, Word allFields, Word usedFields) { call(0xB39880, self, {allFields, usedFields}); }
inline void Shader_ReflectConstantBindings(Word self, Word code, Word constants) { call(0xB3AEA0, self, {code, constants}); }
inline void ShaderBuilder_AddDescriptorSamplers(Word self, Word pass, Word descriptor) { call(0xB3B280, self, {pass, descriptor}); }
inline void* MaterialPassPool_AllocateGlobalSlot() { return call<void*>(0xB41820, 0); }
inline MaterialPass* MaterialPass_Construct(Word self) { return callVia<MaterialPass*>(k3_00B44B10, 0xB44B10, self); }
inline void MaterialPass_SetRenderState(Word self, Word state, Word value) { callVia<u32>(k3_00B5EC40, 0xB5EC40, self, {state, value}); }
inline void MaterialPass_SetSamplerState(Word self, Word sampler, Word state, Word value) { callVia<u32>(k3_00B5ED60, 0xB5ED60, self, {sampler, state, value}); }
inline void MaterialPass_RemoveSamplerSlot(Word self, Word sampler) { call(0xB5EFF0, self, {sampler}); }
inline void MaterialPass_SetPixelShader(Word self, Word shader) { callVia<u32>(k3_00B5F080, 0xB5F080, self, {shader}); }
inline void MaterialPass_SetVertexShader(Word self, Word shader) { callVia<u32>(k3_00B5F0C0, 0xB5F0C0, self, {shader}); }
inline void* construct_native_pixel_shader(Word self, Word shader) { return callVia<void*>(k3_00B5F9B0, 0xB5F9B0, self, {shader}); }
inline void* construct_native_vertex_shader(Word self, Word shader) { return callVia<void*>(k3_00B5FAF0, 0xB5FAF0, self, {shader}); }
inline void VertexShader_CompileWithDiagnostics(Word name, Word mainFunction, Word source, Word compiled) { callRegisters(0xB60F60, name, mainFunction, {source, compiled}); }
inline void PixelShader_CompileAndCollectInputUsage(Word name, Word mainFunction, Word source, Word compiled, Word usedTexCoords, Word usedColors) {
    callRegisters(0xB61280, name, mainFunction, {source, compiled, usedTexCoords, usedColors});
}
}  // namespace exe
}  // namespace game::hb3b3c0
