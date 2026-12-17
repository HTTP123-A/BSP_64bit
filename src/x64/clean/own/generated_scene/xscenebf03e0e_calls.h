// xscenebf03e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebf03e0e_types.h"

namespace game::xscenebf03e0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
namespace exe {
inline s32 StringTableRows_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B80C70, game::exe::fn::other::BSP_StringTableRows_Reserve, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StreamWriterChunk_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BF0580, game::exe::fn::models::BSP_StreamWriterChunk_CopyConstruct, self, {a1}); }
inline s32 ResourceReaderBuffer_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BF05D0, game::exe::fn::files::BSP_ResourceReaderBuffer_Reserve, self, {a1}); }
inline s32 StreamWriterChunkStack_PushBack(Word self, Word a1) { return callVia<s32>(k3_00BF0810, game::exe::fn::models::BSP_StreamWriterChunkStack_PushBack, self, {a1}); }
inline s32 NativeStringVectorArray_PushBack(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_NativeStringVectorArray_PushBack, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_4* operator_new(Word a1) { return call<Object_4*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline s32 NativeStringVector_CopyContents(Word self, Word a1) { return callVia<s32>(k3_00543E50, game::exe::fn::other::BSP_NativeStringVector_CopyContents, self, {a1}); }
}
}
