// xrenderb18b60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb18b60e_types.h"

namespace game::xrenderb18b60e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_Material = game::exe::var::rdata::rdata_D5E520;   // table of functions
constexpr u32 kTable_TextureResourceBase = game::exe::vtable::TextureAnimationBase;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_Default = game::exe::var::text::Default;   // "Default"
constexpr u32 kText_cShaderDataSource = game::exe::var::text::cShaderDataSource;   // "cShaderDataSource"
inline u8& g_F8D424 = global<u8>(game::exe::var::data::data_F8D424);
inline s32& g_F8D43C = global<s32>(game::exe::var::data::data_F8D43C);
inline s32& g_F8D440 = global<s32>(game::exe::var::data::data_F8D440);
inline TypeInfo& g_109DB84 = global<TypeInfo>(game::exe::var::scene::rootTypeId);
inline s32& g_109DBBC = global<s32>(game::exe::var::data::data_109DBBC);
namespace exe {
inline s32 LightingRecord_Initialize(Word self) { return callVia<s32>(k3_00B17840, game::exe::fn::scene::beginLight, self); }
inline s32 ReturnNative88BytePoolSlot(Word self, Word a1) { return callVia<s32>(k3_00B17AF0, game::exe::fn::other::BSP_ReturnNative88BytePoolSlot, self, {a1}); }
inline s32 load_native_sampler_cache(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B1A4F0, game::exe::fn::other::load_native_sampler_cache_00b1a4f0, self, {a1, a2, a3, a4}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, game::exe::fn::scene::rootType, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return callVia<String*>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 String_LowercaseAscii(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::BSP_String_LowercaseAscii, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_13* TypeId_GetCounterSingleton(Word self) { return callVia<Object_13*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
