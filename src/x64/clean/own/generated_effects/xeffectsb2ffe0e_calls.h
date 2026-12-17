// xeffectsb2ffe0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb2ffe0e_types.h"

namespace game::xeffectsb2ffe0e {
constexpr u32 kTable_DestroyNativeInstanceGeneratorBinding = game::exe::var::rdata::rdata_D619F8;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_MaterialEffect = game::exe::var::rdata::rdata_D61A00;   // table of functions
constexpr u32 kText_building = game::exe::var::text::building;   // "building"
constexpr u32 kText_generic = game::exe::var::text::generic;   // "generic"
constexpr u32 kText_reloading_shader_s = game::exe::var::text::reloading_shader_s;   // "reloading shader : %s"
constexpr u32 kText_sha = game::exe::var::text::sha;   // "sha"
constexpr u32 kText_shaderfx_common_error_shfx = game::exe::var::text::shaderfx_common_error_shfx;   // "shaderfx/common/error.shfx"
constexpr u32 kText_shadow_passtrough_shfx = game::exe::var::text::shadow_passtrough_shfx;   // "shadow_passtrough.shfx"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_27>& g_F8BBF0 = global<Ref<Object_27>>(game::exe::var::data::waterRenderer);
inline Ref<s32>& g_F8D394 = global<Ref<s32>>(game::exe::var::mission::renderer);
inline u8& g_108D6F0 = global<u8>(game::exe::var::data::data_108D6F0);
inline u8& g_108D6F1 = global<u8>(game::exe::var::data::data_108D6F1);
inline s32& g_108FD30 = global<s32>(game::exe::var::data::data_108FD30);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 MaterialPass_SetEffectOwner(Word self, Word a1) { return callVia<s32>(k3_00B172B0, game::exe::fn::render::BSP_MaterialPass_SetEffectOwner, self, {a1}); }
inline String* Effect_GetName(Word self) { return callVia<String*>(k3_00B172D0, game::exe::fn::render::effectName, self); }
inline s32 MaterialEffect_RetainFinalizedPass(Word self, Word a1) { return callVia<s32>(k3_00B17DD0, game::exe::fn::render::BSP_MaterialEffect_RetainFinalizedPass, self, {a1}); }
inline String* MaterialParameter_Allocate() { return callVia<String*>(k3_00B18790, game::exe::fn::render::BSP_MaterialParameter_Allocate, 0); }
inline s32 MaterialEffectBase_ReleaseOwners(Word self) { return callVia<s32>(k3_00B187A0, game::exe::fn::render::BSP_MaterialEffectBase_ReleaseOwners, self); }
inline s32 MaterialEffectBase_Construct(Word self) { return callVia<s32>(k3_00B18D60, game::exe::fn::render::BSP_MaterialEffectBase_Construct, self); }
inline s32 MaterialEffectBase_Destroy(Word self) { return callVia<s32>(k3_00B18EB0, game::exe::fn::render::BSP_MaterialEffectBase_Destroy, self); }
inline s32 MaterialEffectCacheEntry_DestroyStorage(Word self) { return callVia<s32>(k3_00B2FA10, game::exe::fn::render::BSP_MaterialEffectCacheEntry_DestroyStorage, self); }
inline s32 MaterialEffectCacheEntry_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B2FD10, game::exe::fn::render::BSP_MaterialEffectCacheEntry_CopyConstruct, self, {a1}); }
inline MaterialSection* ShaderBuilder_CreateMaterialProgram(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegistersVia<MaterialSection*>(k3_00B3C3A0, game::exe::fn::render::BSP_ShaderBuilder_CreateMaterialProgram, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
inline MaterialPass* MaterialPassPool_AllocateSlot(Word self) { return callVia<MaterialPass*>(k3_00B41210, game::exe::fn::render::BSP_MaterialPassPool_AllocateSlot, self); }
inline s32 InstanceGeneratorBinding_SetGenerator(Word self, Word a1) { return callVia<s32>(k3_00B41780, game::exe::fn::camera::BSP_InstanceGeneratorBinding_SetGenerator, self, {a1}); }
inline s32 DrawSection_SetInstanceGeneratorBinding(Word self, Word a1) { return callVia<s32>(k3_00B417E0, game::exe::fn::render::BSP_DrawSection_SetInstanceGeneratorBinding, self, {a1}); }
inline s32 MaterialEffect_ReleaseOwnedMembers(Word self) { return callVia<s32>(k3_00B41B10, game::exe::fn::render::BSP_MaterialEffect_ReleaseOwnedMembers, self); }
inline ShaderDescriptor* ShaderDescriptor_Construct(Word self) { return callVia<ShaderDescriptor*>(k3_00B43700, game::exe::fn::render::BSP_ShaderDescriptor_Construct, self); }
inline s32 ShaderDescriptor_ReadShaderTable(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B43B00, game::exe::fn::render::BSP_ShaderDescriptor_ReadShaderTable, self, {a1, a2}); }
inline u32 MaterialPass_BindGeometryAndDraw(Word self, Word a1, Word a2) { return call<u32>(game::exe::fn::materialPass::bindGeometryAndDraw, self, {a1, a2}); }
inline MaterialPass* MaterialPass_Construct(Word self) { return callVia<MaterialPass*>(k3_00B44B10, game::exe::fn::render::BSP_MaterialPass_Construct, self); }
inline s32 MaterialSection_ApplyInstanceGeneratorModes(Word self) { return callVia<s32>(k3_00B44C00, game::exe::fn::render::BSP_MaterialSection_ApplyInstanceGeneratorModes, self); }
inline Object_18* ConstructNativeGenericInstanceGenerator(Word self, Word a1, Word a2) { return callVia<Object_18*>(k3_00B44FD0, game::exe::fn::other::BSP_ConstructNativeGenericInstanceGenerator_00b4, self, {a1, a2}); }
inline Object_18* BuildingInstanceGenerator_Construct(Word self, Word a1, Word a2) { return callVia<Object_18*>(k3_00B450D0, game::exe::fn::other::BSP_BuildingInstanceGenerator_Construct, self, {a1, a2}); }
inline s32 MaterialPass_CopyStateAndAppendBindings(Word self, Word a1) { return callVia<s32>(k3_00B455C0, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings, self, {a1}); }
inline s32 MaterialEffect_BuildSecondaryPass(Word self) { return callVia<s32>(k3_00B45E00, game::exe::fn::render::BSP_MaterialEffect_BuildSecondaryPass, self); }
inline u8 MaterialEffect_LoadDescriptorAndModePrograms(Word self, Word a1, Word a2, Word a3) { return callVia<u8>(k3_00B45EE0, game::exe::fn::render::BSP_MaterialEffect_LoadDescriptorAndModePrograms, self, {a1, a2, a3}); }
inline u8 MaterialEffect_LoadShaderVariants(Word self, Word a1) { return callVia<u8>(k3_00B46950, game::exe::fn::render::BSP_MaterialEffect_LoadShaderVariants, self, {a1}); }
inline Object_13* ShaderConstant_GetNameHeader(Word self) { return callVia<Object_13*>(k3_00B5B820, game::exe::fn::render::BSP_ShaderConstant_GetNameHeader, self); }
inline s32 ShaderConstant_GetRegisterIndex(Word self) { return callVia<s32>(k3_00B5B870, game::exe::fn::render::BSP_ShaderConstant_GetRegisterIndex, self); }
inline s32 MaterialPass_SetRenderState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B5EC40, game::exe::fn::render::BSP_MaterialPass_SetRenderState, self, {a1, a2}); }
inline s32 Render_GetOverrideContextWord() { return callVia<s32>(k3_00B7AAE0, game::exe::fn::render::BSP_Render_GetOverrideContextWord, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return callVia<bool>(k3_00BDF4C0, game::exe::fn::effects::resolveName, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {a1, a2}); }
inline String* NativeString_FromUnsigned(Word self, Word a1) { return callVia<String*>(k3_00711370, game::exe::fn::other::BSP_NativeString_FromUnsigned, self, {a1}); }
}
}
