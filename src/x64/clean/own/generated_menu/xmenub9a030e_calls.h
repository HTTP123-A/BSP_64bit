// xmenub9a030e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenub9a030e_types.h"

namespace game::xmenub9a030e {
constexpr u32 kTable_FileBlock = 0xD68494;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_Win32Platform = 0xD68CC4;   // table of functions
constexpr u32 kText__0x_p = 0xD68230;   // "0x%p"
constexpr u32 kText_x = 0xD68520;   // " <>=?:;"*+,./\|"
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
namespace exe {
inline s32 SystemParameters_PublishSlot(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B40860, 0xB40860, self, edx_); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 String_SplitNonemptyOnByte(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BD20A0, 0xBD20A0, self, edx_, {a1}); }
inline RandomState* RandomThreads_GetState(Word self) { return call<RandomState*>(0xBD2ED0, self); }
inline s32 FileBlock_PrepareIdentifier(Word self) { return callVia<s32>(k3_00BDF950, 0xBDF950, self); }
inline s32 VFS_EnterFileBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0980, 0xBE0980, self, {a1, a2}); }
inline s32 WindowPlatformBase_Construct(Word self) { return callVia<s32>(k3_00BE2AC0, 0xBE2AC0, self); }
inline s32 TextQueue_CreateSentinel() { return call<s32>(0xBEC710, 0); }
inline s32 RandomState_Seed(Word self, Word a1) { return call<s32>(0xBF0CF0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline s32 strcspn(Word a1, Word a2) { return call<s32>(0xBF9A50, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_CopyConstruct(Word self, Word a1) { return callVia<String*>(k3_00426060, 0x426060, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, 0x531030, self, {a1}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return callVia<s32>(k3_0054AA70, 0x54AA70, self, {a1}); }
}
}
