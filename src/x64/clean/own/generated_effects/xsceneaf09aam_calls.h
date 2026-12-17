// xsceneaf09aam_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneaf09aam_types.h"

namespace game::xsceneaf09aam {
constexpr u32 kText_sha = game::exe::var::text::sha;   // "sha"
constexpr u32 kText_shadow_passtrough_shfx = game::exe::var::text::shadow_passtrough_shfx;   // "shadow_passtrough.shfx"
inline Ref<Object_5>& g_F8BBF0 = global<Ref<Object_5>>(game::exe::var::data::waterRenderer);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 MaterialPass_SetEffectOwner(Word self, Word a1) { return callVia<s32>(k3_00B172B0, game::exe::fn::render::BSP_MaterialPass_SetEffectOwner, self, {a1}); }
inline s32 MaterialEffect_RetainFinalizedPass(Word self, Word a1) { return callVia<s32>(k3_00B17DD0, game::exe::fn::render::BSP_MaterialEffect_RetainFinalizedPass, self, {a1}); }
inline MaterialPass* ShaderBuilder_CreateMaterialProgram(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegistersVia<MaterialPass*>(k3_00B3C3A0, game::exe::fn::render::BSP_ShaderBuilder_CreateMaterialProgram, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
inline ShaderDescriptor* ShaderDescriptor_Construct(Word self) { return callVia<ShaderDescriptor*>(k3_00B43700, game::exe::fn::render::BSP_ShaderDescriptor_Construct, self); }
inline s32 ShaderDescriptor_ReadShaderTable(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B43B00, game::exe::fn::render::BSP_ShaderDescriptor_ReadShaderTable, self, {a1, a2}); }
inline s32 MaterialEffect_BuildSecondaryPass(Word self) { return callVia<s32>(k3_00B45E00, game::exe::fn::render::BSP_MaterialEffect_BuildSecondaryPass, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return callVia<bool>(k3_00BDF4C0, game::exe::fn::effects::resolveName, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {a1, a2}); }
inline String* NativeString_FromUnsigned(Word self, Word a1) { return callVia<String*>(k3_00711370, game::exe::fn::other::BSP_NativeString_FromUnsigned, self, {a1}); }
}
}
