// xscenebdb680e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebdb680e_types.h"

namespace game::xscenebdb680e {
constexpr u32 kTable_VFS = 0xD68380;   // table of functions
constexpr u32 kTable_VFS_ = 0xD68478;   // table of functions
constexpr u32 kTable_VfsEnumerationVisitor = 0xD6846C;   // table of functions
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 PhysicalDirectory_AdvanceIndexIterator(Word self) { return call<s32>(0xBD9860, self); }
inline s32 PhysicalDirectory_LowerBoundIndexedName(Word self, Word a1) { return call<s32>(0xBDA260, self, {a1}); }
inline s32 VFS_ExtensionPrefixUpperBound(Word self, Word a1) { return callVia<s32>(k3_00BDA2C0, 0xBDA2C0, self, {a1}); }
inline s32 Path_CanonicalizeMountName(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BEE390, 0xBEE390, self, edx_); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return call<String*>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline String* String_LowercaseAscii(Word self, Word eax_) { return callWith<String*>(0x4BCC00, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return callVia<s32>(k3_0054AA70, 0x54AA70, self, {a1}); }
}
}
