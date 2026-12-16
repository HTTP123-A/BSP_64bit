// xeffectsb2ffe0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb2ffe0e_types.h"

namespace game::xeffectsb2ffe0e {
constexpr u32 kTable_DestroyNativeInstanceGeneratorBinding = 0xD619F8;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_MaterialEffect = 0xD61A00;   // table of functions
constexpr u32 kText_building = 0xD61C5C;   // "building"
constexpr u32 kText_generic = 0xD61C54;   // "generic"
constexpr u32 kText_reloading_shader_s = 0xD61CA4;   // "reloading shader : %s"
constexpr u32 kText_sha = 0xD61C68;   // "sha"
constexpr u32 kText_shaderfx_common_error_shfx = 0xD61C88;   // "shaderfx/common/error.shfx"
constexpr u32 kText_shadow_passtrough_shfx = 0xD61C6C;   // "shadow_passtrough.shfx"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_27>& g_F8BBF0 = global<Ref<Object_27>>(0xF8BBF0);
inline Ref<s32>& g_F8D394 = global<Ref<s32>>(0xF8D394);
inline u8& g_108D6F0 = global<u8>(0x108D6F0);
inline u8& g_108D6F1 = global<u8>(0x108D6F1);
inline s32& g_108FD30 = global<s32>(0x108FD30);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
namespace exe {
inline s32 MaterialPass_SetEffectOwner(Word self, Word a1) { return callVia<s32>(k3_00B172B0, 0xB172B0, self, {a1}); }
inline String* Effect_GetName(Word self) { return callVia<String*>(k3_00B172D0, 0xB172D0, self); }
inline s32 MaterialEffect_RetainFinalizedPass(Word self, Word a1) { return callVia<s32>(k3_00B17DD0, 0xB17DD0, self, {a1}); }
inline String* MaterialParameter_Allocate() { return call<String*>(0xB18790, 0); }
inline s32 MaterialEffectBase_ReleaseOwners(Word self) { return callVia<s32>(k3_00B187A0, 0xB187A0, self); }
inline s32 MaterialEffectBase_Construct(Word self) { return call<s32>(0xB18D60, self); }
inline s32 MaterialEffectBase_Destroy(Word self) { return callVia<s32>(k3_00B18EB0, 0xB18EB0, self); }
inline s32 MaterialEffectCacheEntry_DestroyStorage(Word self) { return callVia<s32>(k3_00B2FA10, 0xB2FA10, self); }
inline s32 MaterialEffectCacheEntry_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B2FD10, 0xB2FD10, self, {a1}); }
inline MaterialSection* ShaderBuilder_CreateMaterialProgram(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegistersVia<MaterialSection*>(k3_00B3C3A0, 0xB3C3A0, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
inline MaterialPass* MaterialPassPool_AllocateSlot(Word self) { return call<MaterialPass*>(0xB41210, self); }
inline s32 InstanceGeneratorBinding_SetGenerator(Word self, Word a1) { return callVia<s32>(k3_00B41780, 0xB41780, self, {a1}); }
inline s32 DrawSection_SetInstanceGeneratorBinding(Word self, Word a1) { return callVia<s32>(k3_00B417E0, 0xB417E0, self, {a1}); }
inline s32 MaterialEffect_ReleaseOwnedMembers(Word self) { return callVia<s32>(k3_00B41B10, 0xB41B10, self); }
inline ShaderDescriptor* ShaderDescriptor_Construct(Word self) { return callVia<ShaderDescriptor*>(k3_00B43700, 0xB43700, self); }
inline s32 ShaderDescriptor_ReadShaderTable(Word self, Word a1, Word a2) { return call<s32>(0xB43B00, self, {a1, a2}); }
inline u32 MaterialPass_BindGeometryAndDraw(Word self, Word a1, Word a2) { return call<u32>(0xB44750, self, {a1, a2}); }
inline MaterialPass* MaterialPass_Construct(Word self) { return callVia<MaterialPass*>(k3_00B44B10, 0xB44B10, self); }
inline s32 MaterialSection_ApplyInstanceGeneratorModes(Word self) { return callVia<s32>(k3_00B44C00, 0xB44C00, self); }
inline Object_18* ConstructNativeGenericInstanceGenerator(Word self, Word a1, Word a2) { return call<Object_18*>(0xB44FD0, self, {a1, a2}); }
inline Object_18* BuildingInstanceGenerator_Construct(Word self, Word a1, Word a2) { return callVia<Object_18*>(k3_00B450D0, 0xB450D0, self, {a1, a2}); }
inline s32 MaterialPass_CopyStateAndAppendBindings(Word self, Word a1) { return callVia<s32>(k3_00B455C0, 0xB455C0, self, {a1}); }
inline s32 MaterialEffect_BuildSecondaryPass(Word self) { return callVia<s32>(k3_00B45E00, 0xB45E00, self); }
inline u8 MaterialEffect_LoadDescriptorAndModePrograms(Word self, Word a1, Word a2, Word a3) { return call<u8>(0xB45EE0, self, {a1, a2, a3}); }
inline u8 MaterialEffect_LoadShaderVariants(Word self, Word a1) { return callVia<u8>(k3_00B46950, 0xB46950, self, {a1}); }
inline Object_13* ShaderConstant_GetNameHeader(Word self) { return call<Object_13*>(0xB5B820, self); }
inline s32 ShaderConstant_GetRegisterIndex(Word self) { return call<s32>(0xB5B870, self); }
inline s32 MaterialPass_SetRenderState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B5EC40, 0xB5EC40, self, {a1, a2}); }
inline s32 Render_GetOverrideContextWord() { return call<s32>(0xB7AAE0, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return call<bool>(0xBDF4C0, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, 0x4BCB80, self, {a1, a2}); }
inline String* NativeString_FromUnsigned(Word self, Word a1) { return call<String*>(0x711370, self, {a1}); }
}
}
