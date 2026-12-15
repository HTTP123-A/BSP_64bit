// xrenderb2f910e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xrenderb2f910e_types.h"

namespace game::xrenderb2f910e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_RendererPrimaryBase = 0xD5F1EC;   // table of functions
inline u8& g_108D6DC = global<u8>(0x108D6DC);
inline u8& g_108D6DD = global<u8>(0x108D6DD);
inline s32& g_108D6E0 = global<s32>(0x108D6E0);
namespace exe {
inline s32 NativeDeclarationRecord_Destroy(Word self) { return call<s32>(0xB2F910, self); }
inline s32 RenderResourceRecord_DestroyStorage(Word self) { return call<s32>(0xB2F990, self); }
inline String* NativeDeclarationRecord_CopyConstruct(Word self, Word a1) { return call<String*>(0xB2FBB0, self, {a1}); }
inline String* NativeRenderResourceRecord_CopyConstruct(Word self, Word a1) { return call<String*>(0xB2FC60, self, {a1}); }
inline s32 CG_scalar_deleting_dtor(Word self, Word a1) { return call<s32>(0xB339F0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 CriticalSection_Create() { return call<s32>(0xBD1860, 0); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return call<s32>(0x4D05E0, self); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return call<s32>(0x4D48A0, self, {a1}); }
}
}
