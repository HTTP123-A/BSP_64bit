#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb3b3c0_types.h"

namespace game::hb3b3c0 {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_ShaderBuilder = game::exe::var::rdata::rdata_D61810;   // table of functions
constexpr u32 kText_ShadowMap = game::exe::var::text::ShadowMap;   // "ShadowMap"
constexpr u32 kText_ShadowTexture = game::exe::var::text::ShadowTexture;   // "ShadowTexture"
constexpr u32 kText_pso = game::exe::var::text::pso;   // ".pso"
constexpr u32 kText_s = game::exe::var::rdata::rdata_CEB484;   // "%s"
constexpr u32 kText_vso = game::exe::var::text::vso;   // ".vso"
constexpr u32 kText_nothing = game::exe::var::data::data_108D6F2;   // ""
constexpr u32 kText_slash = game::exe::var::rdata::rdata_CE7898;   // "/"
inline Ref<Renderer>& g_renderer = global<Ref<Renderer>>(game::exe::var::mission::renderer);
inline Ref<ShaderBinaryCache>& g_shaderCache = global<Ref<ShaderBinaryCache>>(game::exe::var::data::data_108D6EC);
inline u8& g_compilesShaders = global<u8>(game::exe::var::data::data_108D6F0);
inline u8& g_compilesWithoutCache = global<u8>(game::exe::var::data::data_108D6F1);
namespace exe {
inline void* operator_new(Word bytes) { return call<void*>(game::exe::fn::memory::takeBytes, 0, {bytes}); }
inline void free(Word block) { call(game::exe::fn::crt::free, 0, {block}); }
inline void log(Word format, Word text) { call(game::exe::fn::planes::complain, 0, {format, text}); }
inline const String* NativeString_Concat(Word self, Word result, Word other) { return callVia<const String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {result, other}); }
inline const String* NativeString_Substring(Word self, Word result, Word from, Word to) { return callVia<const String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {result, from, to}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word bytes, Word from) { return callVia<s32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {bytes, from}); }
inline Device* D3D9Renderer_GetDevice(Word self) { return callVia<Device*>(k3_00B1FEF0, game::exe::fn::render::BSP_D3D9Renderer_GetDevice, self); }
inline bool D3D9Renderer_CheckVertexTextureRenderTargetFormat(Word self, Word format) { return callVia<bool>(k3_00B20190, game::exe::fn::render::BSP_D3D9Renderer_CheckVertexTextureRenderTargetF, self, {format}); }
inline s32 ShaderDescriptor_FindSamplerByName(Word self, Word name) { return callVia<s32>(k3_00B347E0, game::exe::fn::render::BSP_ShaderDescriptor_FindSamplerByName, self, {name}); }
inline CachedShader* ShaderBinaryCache_FindNextName(Word self, Word name) { return callVia<CachedShader*>(k3_00B34890, game::exe::fn::render::BSP_ShaderBinaryCache_FindNextName, self, {name}); }
inline void ShaderBuilder_ApplyDescriptorRenderStates(Word self, Word pass, Word descriptor) { callVia<u32>(k3_00B34920, game::exe::fn::render::BSP_ShaderBuilder_ApplyDescriptorRenderStates, self, {pass, descriptor}); }
inline void ShaderBuilder_AppendInterpolatorMapping(Word self, Word fields) { callVia<u32>(k3_00B34AA0, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorMapping, self, {fields}); }
inline void ShaderBuilder_AppendVertexInputs(Word self) { callVia<u32>(k3_00B35930, game::exe::fn::render::BSP_ShaderBuilder_AppendVertexInputs, self); }
inline void ShaderBuilder_AppendVertexSystemFields(Word self) { callVia<u32>(k3_00B35BE0, game::exe::fn::render::BSP_ShaderBuilder_AppendVertexSystemFields, self); }
inline void ShaderBuilder_SelectInterpolatorFields(Word self, Word texCoords, Word colors, Word fields) { callVia<u32>(k3_00B36800, game::exe::fn::render::BSP_ShaderBuilder_SelectInterpolatorFields, self, {texCoords, colors, fields}); }
inline void ShaderBuilder_AppendPixelSystemFields(Word self) { callVia<u32>(k3_00B372D0, game::exe::fn::render::BSP_ShaderBuilder_AppendPixelSystemFields, self); }
inline void ShaderBuilder_GenerateVertexSource(Word self) { callVia<u32>(k3_00B39110, game::exe::fn::render::BSP_ShaderBuilder_GenerateVertexSource, self); }
inline void ShaderBuilder_GeneratePixelSource(Word self, Word allFields, Word usedFields) { callVia<u32>(k3_00B39880, game::exe::fn::render::BSP_ShaderBuilder_GeneratePixelSource, self, {allFields, usedFields}); }
inline void Shader_ReflectConstantBindings(Word self, Word code, Word constants) { callVia<u32>(k3_00B3AEA0, game::exe::fn::render::BSP_Shader_ReflectConstantBindings, self, {code, constants}); }
inline void ShaderBuilder_AddDescriptorSamplers(Word self, Word pass, Word descriptor) { callVia<u32>(k3_00B3B280, game::exe::fn::render::BSP_ShaderBuilder_AddDescriptorSamplers, self, {pass, descriptor}); }
inline void* MaterialPassPool_AllocateGlobalSlot() { return callVia<void*>(k3_00B41820, game::exe::fn::render::BSP_MaterialPassPool_AllocateGlobalSlot, 0); }
inline MaterialPass* MaterialPass_Construct(Word self) { return callVia<MaterialPass*>(k3_00B44B10, game::exe::fn::render::BSP_MaterialPass_Construct, self); }
inline void MaterialPass_SetRenderState(Word self, Word state, Word value) { callVia<u32>(k3_00B5EC40, game::exe::fn::render::BSP_MaterialPass_SetRenderState, self, {state, value}); }
inline void MaterialPass_SetSamplerState(Word self, Word sampler, Word state, Word value) { callVia<u32>(k3_00B5ED60, game::exe::fn::render::BSP_MaterialPass_SetSamplerState, self, {sampler, state, value}); }
inline void MaterialPass_RemoveSamplerSlot(Word self, Word sampler) { callVia<u32>(k3_00B5EFF0, game::exe::fn::render::BSP_MaterialPass_RemoveSamplerSlot, self, {sampler}); }
inline void MaterialPass_SetPixelShader(Word self, Word shader) { callVia<u32>(k3_00B5F080, game::exe::fn::render::BSP_MaterialPass_SetPixelShader, self, {shader}); }
inline void MaterialPass_SetVertexShader(Word self, Word shader) { callVia<u32>(k3_00B5F0C0, game::exe::fn::render::BSP_MaterialPass_SetVertexShader, self, {shader}); }
inline void* construct_native_pixel_shader(Word self, Word shader) { return callVia<void*>(k3_00B5F9B0, game::exe::fn::render::construct_native_pixel_shader_00b5f9b0, self, {shader}); }
inline void* construct_native_vertex_shader(Word self, Word shader) { return callVia<void*>(k3_00B5FAF0, game::exe::fn::render::construct_native_vertex_shader_00b5faf0, self, {shader}); }
inline void VertexShader_CompileWithDiagnostics(Word name, Word mainFunction, Word source, Word compiled) { callRegistersVia<u32>(k3_00B60F60, game::exe::fn::render::BSP_VertexShader_CompileWithDiagnostics, name, mainFunction, {source, compiled}); }
inline void PixelShader_CompileAndCollectInputUsage(Word name, Word mainFunction, Word source, Word compiled, Word usedTexCoords, Word usedColors) {
    callRegistersVia<u32>(k3_00B61280, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage, name, mainFunction, {source, compiled, usedTexCoords, usedColors});
}
}  // namespace exe
}  // namespace game::hb3b3c0
