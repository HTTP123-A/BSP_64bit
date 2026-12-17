// xmenub9a030e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenub9a030e_types.h"

namespace game::xmenub9a030e {
constexpr u32 kTable_FileBlock = game::exe::var::rdata::rdata_D68494;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_Win32Platform = game::exe::var::rdata::rdata_D68CC4;   // table of functions
constexpr u32 kText__0x_p = game::exe::var::text::n0x_p;   // "0x%p"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D68520;   // " <>=?:;"*+,./\|"
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 SystemParameters_PublishSlot(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B40860, game::exe::fn::other::BSP_SystemParameters_PublishSlot, self, edx_); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 String_SplitNonemptyOnByte(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BD20A0, game::exe::fn::other::BSP_String_SplitNonemptyOnByte, self, edx_, {a1}); }
inline RandomState* RandomThreads_GetState(Word self) { return callVia<RandomState*>(k3_00BD2ED0, game::exe::fn::other::BSP_RandomThreads_GetState, self); }
inline s32 FileBlock_PrepareIdentifier(Word self) { return callVia<s32>(k3_00BDF950, game::exe::fn::other::BSP_FileBlock_PrepareIdentifier, self); }
inline s32 VFS_EnterFileBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0980, game::exe::fn::vfs::enterFileBlock, self, {a1, a2}); }
inline s32 WindowPlatformBase_Construct(Word self) { return callVia<s32>(k3_00BE2AC0, game::exe::fn::other::BSP_WindowPlatformBase_Construct, self); }
inline s32 TextQueue_CreateSentinel() { return callVia<s32>(k3_00BEC710, game::exe::fn::hud::BSP_TextQueue_CreateSentinel, 0); }
inline s32 RandomState_Seed(Word self, Word a1) { return callVia<s32>(k3_00BF0CF0, game::exe::fn::other::BSP_RandomState_Seed, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 strcspn(Word a1, Word a2) { return callVia<s32>(k3_00BF9A50, game::exe::fn::other::strcspn, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_CopyConstruct(Word self, Word a1) { return callVia<String*>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, game::exe::fn::other::BSP_NativeString_ConstructByte, self, {a1}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return callVia<s32>(k3_0054AA70, game::exe::fn::other::BSP_NativeString_AppendByte, self, {a1}); }
}
}
