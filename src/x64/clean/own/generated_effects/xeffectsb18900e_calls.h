// xeffectsb18900e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb18900e_types.h"

namespace game::xeffectsb18900e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = 0x415270;
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_OutputDebugStringA = 0xCE2274;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_Material = 0xD5E520;   // table of functions
constexpr u32 kTable_MaterialEffectBase = 0xD5E534;   // table of functions
constexpr u32 kTable_ParticleClock = 0xCE7D38;   // table of functions
constexpr u32 kTable_ParticleClock_ = 0xCE7D24;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_cannot_find_shader_in_shaderfx = 0xD5EFE4;   // "cannot find shader in shaderfx : "
constexpr u32 kText_error_shfx = 0xD5EFD8;   // "error.shfx"
constexpr u32 kText_error_tga = 0xD5E528;   // "error.tga"
constexpr u32 kText_mshd = 0xD5EFC8;   // ".mshd"
constexpr u32 kText_shfx = 0xD5EFD0;   // ".shfx"
inline Ref<Object_16>& g_F8D394 = global<Ref<Object_16>>(0xF8D394);
inline s32& g_F8D3A8 = global<s32>(0xF8D3A8);
inline s32& g_F8D420 = global<s32>(0xF8D420);
inline Ref<RendererLua>& g_F8D434 = global<Ref<RendererLua>>(0xF8D434);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
namespace exe {
inline s32 LightingRecord_Initialize(Word self) { return call<s32>(0xB17840, self); }
inline s32 MaterialEffectBase_ReleaseOwners(Word self) { return callVia<s32>(k3_00B187A0, 0xB187A0, self); }
inline s32 MaterialEffect_AssignName(Word self, Word a1) { return callVia<s32>(k3_00B18F70, 0xB18F70, self, {a1}); }
inline s32 RendererLua_ResolveStringOverride(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xB1BC70, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline MaterialEffect* MaterialEffect_Construct(Word self) { return callVia<MaterialEffect*>(k3_00B407A0, 0xB407A0, self); }
inline bool MaterialEffect_LoadShaderVariants(Word self, Word a1) { return callVia<bool>(k3_00B46950, 0xB46950, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline u8 VFS_ResolveExistingName(Word self, Word a1) { return call<u8>(0xBDF4C0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 String_ReplaceSubstrings(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4CAD40, self, {a1, a2, a3}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, 0x4D48A0, self, {a1}); }
inline s32 ParticleRecordContainer_Destroy(Word self, Word ebx_) { return callWith<s32>(0x4DE290, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
