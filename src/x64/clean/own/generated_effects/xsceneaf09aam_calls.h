// xsceneaf09aam_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneaf09aam_types.h"

namespace game::xsceneaf09aam {
constexpr u32 kText_sha = 0xD61C68;   // "sha"
constexpr u32 kText_shadow_passtrough_shfx = 0xD61C6C;   // "shadow_passtrough.shfx"
inline Ref<Object_5>& g_F8BBF0 = global<Ref<Object_5>>(0xF8BBF0);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
namespace exe {
inline s32 MaterialPass_SetEffectOwner(Word self, Word a1) { return callVia<s32>(k3_00B172B0, 0xB172B0, self, {a1}); }
inline s32 MaterialEffect_RetainFinalizedPass(Word self, Word a1) { return callVia<s32>(k3_00B17DD0, 0xB17DD0, self, {a1}); }
inline MaterialPass* ShaderBuilder_CreateMaterialProgram(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegistersVia<MaterialPass*>(k3_00B3C3A0, 0xB3C3A0, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
inline ShaderDescriptor* ShaderDescriptor_Construct(Word self) { return callVia<ShaderDescriptor*>(k3_00B43700, 0xB43700, self); }
inline s32 ShaderDescriptor_ReadShaderTable(Word self, Word a1, Word a2) { return call<s32>(0xB43B00, self, {a1, a2}); }
inline s32 MaterialEffect_BuildSecondaryPass(Word self) { return callVia<s32>(k3_00B45E00, 0xB45E00, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return call<bool>(0xBDF4C0, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, 0x4BCB80, self, {a1, a2}); }
inline String* NativeString_FromUnsigned(Word self, Word a1) { return call<String*>(0x711370, self, {a1}); }
}
}
