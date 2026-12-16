// xscenebf03e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebf03e0e_types.h"

namespace game::xscenebf03e0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
namespace exe {
inline s32 StringTableRows_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B80C70, 0xB80C70, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StreamWriterChunk_CopyConstruct(Word self, Word a1) { return call<s32>(0xBF0580, self, {a1}); }
inline s32 ResourceReaderBuffer_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BF05D0, 0xBF05D0, self, {a1}); }
inline s32 StreamWriterChunkStack_PushBack(Word self, Word a1) { return callVia<s32>(k3_00BF0810, 0xBF0810, self, {a1}); }
inline s32 NativeStringVectorArray_PushBack(Word self, Word ebx_, Word a1) { return callWith<s32>(0xBF0BD0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_4* operator_new(Word a1) { return call<Object_4*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline s32 NativeStringVector_CopyContents(Word self, Word a1) { return callVia<s32>(k3_00543E50, 0x543E50, self, {a1}); }
}
}
