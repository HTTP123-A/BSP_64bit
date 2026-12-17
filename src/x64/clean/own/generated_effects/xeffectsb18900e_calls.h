// xeffectsb18900e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb18900e_types.h"

namespace game::xeffectsb18900e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_OutputDebugStringA = game::exe::var::import::kernel32_OutputDebugStringA;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_Material = game::exe::var::rdata::rdata_D5E520;   // table of functions
constexpr u32 kTable_MaterialEffectBase = game::exe::var::rdata::rdata_D5E534;   // table of functions
constexpr u32 kTable_ParticleClock = game::exe::var::rdata::rdata_CE7D38;   // table of functions
constexpr u32 kTable_ParticleClock_ = game::exe::var::rdata::rdata_CE7D24;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_cannot_find_shader_in_shaderfx = game::exe::var::text::cannot_find_shader_in_shaderfx;   // "cannot find shader in shaderfx : "
constexpr u32 kText_error_shfx = game::exe::var::text::error_shfx;   // "error.shfx"
constexpr u32 kText_error_tga = game::exe::var::text::error_tga;   // "error.tga"
constexpr u32 kText_mshd = game::exe::var::text::mshd;   // ".mshd"
constexpr u32 kText_shfx = game::exe::var::text::shfx;   // ".shfx"
inline Ref<Object_16>& g_F8D394 = global<Ref<Object_16>>(game::exe::var::mission::renderer);
inline s32& g_F8D3A8 = global<s32>(game::exe::var::data::data_F8D3A8);
inline s32& g_F8D420 = global<s32>(game::exe::var::data::data_F8D420);
inline Ref<RendererLua>& g_F8D434 = global<Ref<RendererLua>>(game::exe::var::data::data_F8D434);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 LightingRecord_Initialize(Word self) { return callVia<s32>(k3_00B17840, game::exe::fn::scene::beginLight, self); }
inline s32 MaterialEffectBase_ReleaseOwners(Word self) { return callVia<s32>(k3_00B187A0, game::exe::fn::render::BSP_MaterialEffectBase_ReleaseOwners, self); }
inline s32 MaterialEffect_AssignName(Word self, Word a1) { return callVia<s32>(k3_00B18F70, game::exe::fn::render::BSP_MaterialEffect_AssignName, self, {a1}); }
inline s32 RendererLua_ResolveStringOverride(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::render::BSP_RendererLua_ResolveStringOverride, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline MaterialEffect* MaterialEffect_Construct(Word self) { return callVia<MaterialEffect*>(k3_00B407A0, game::exe::fn::render::BSP_MaterialEffect_Construct, self); }
inline bool MaterialEffect_LoadShaderVariants(Word self, Word a1) { return callVia<bool>(k3_00B46950, game::exe::fn::render::BSP_MaterialEffect_LoadShaderVariants, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline u8 VFS_ResolveExistingName(Word self, Word a1) { return callVia<u8>(k3_00BDF4C0, game::exe::fn::effects::resolveName, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 String_ReplaceSubstrings(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CAD40, game::exe::fn::other::BSP_String_ReplaceSubstrings, self, {a1, a2, a3}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, game::exe::fn::other::BSP_PooledStringList_CopyConstruct, self, {a1}); }
inline s32 ParticleRecordContainer_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::effects::BSP_ParticleRecordContainer_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
