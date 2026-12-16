// xscript8d1a10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8d1a10e_types.h"

namespace game::xscript8d1a10e {
constexpr u32 kTable_PerfTimingRegistry = 0xD15860;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_luaMW_PerfTimingStart_failed = 0xD15864;   // "luaMW_PerfTimingStart failed:"
inline s32& g_F87908 = global<s32>(0xF87908);
namespace exe {
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline char* NativeString_Assign(Word self, Word a1) { return callVia<char*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return call<s32*>(0x5070C0, self, {a1}); }
inline Object_5* STL_WarningTree28_AllocateBlankNode() { return call<Object_5*>(0x5826B0, 0); }
inline s32 STL_NativeStringIntTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x58D860, self, {a1, a2, a3, a4, a5}); }
inline Object_4* function_88A520() { return call<Object_4*>(0x88A520, 0); }
inline s32* function_8CFB20(Word self, Word a1) { return call<s32*>(0x8CFB20, self, {a1}); }
inline s32 function_8CFD30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x8CFD30, self, {a1, a2, a3, a4, a5}); }
inline s32 PerfTimingRegistry_GetSingleton(Word self) { return call<s32>(0x8D1B80, self); }
}
}
