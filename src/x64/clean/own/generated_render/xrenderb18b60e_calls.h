// xrenderb18b60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb18b60e_types.h"

namespace game::xrenderb18b60e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_Material = 0xD5E520;   // table of functions
constexpr u32 kTable_TextureResourceBase = 0xD5E554;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_Default = 0xCE3C5C;   // "Default"
constexpr u32 kText_cShaderDataSource = 0xD5E580;   // "cShaderDataSource"
inline u8& g_F8D424 = global<u8>(0xF8D424);
inline s32& g_F8D43C = global<s32>(0xF8D43C);
inline s32& g_F8D440 = global<s32>(0xF8D440);
inline TypeInfo& g_109DB84 = global<TypeInfo>(0x109DB84);
inline s32& g_109DBBC = global<s32>(0x109DBBC);
namespace exe {
inline s32 LightingRecord_Initialize(Word self) { return call<s32>(0xB17840, self); }
inline s32 ReturnNative88BytePoolSlot(Word self, Word a1) { return call<s32>(0xB17AF0, self, {a1}); }
inline s32 load_native_sampler_cache(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB1A4F0, self, {a1, a2, a3, a4}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, 0xBEA780, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return call<String*>(0x41DD40, self, {a1, a2}); }
inline s32 String_LowercaseAscii(Word self, Word eax_) { return callWith<s32>(0x4BCC00, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_13* TypeId_GetCounterSingleton(Word self) { return callVia<Object_13*>(k3_006FAC20, 0x6FAC20, self); }
}
}
