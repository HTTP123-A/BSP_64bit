// xscriptb68d70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptb68d70e_types.h"

namespace game::xscriptb68d70e {

namespace exe {
inline s32 function_A675A0(Word self, Word edx_) { return callRegisters<s32>(0xA675A0, self, edx_); }
inline s32 LuaStateOwner_ReleaseTrackedObject(Word self, Word esi_, Word a1, Word a2, Word a3) { return callWith<s32>(0xB66DE0, {{&Cpu::ecx, self}, {&Cpu::esi, esi_}}, {a1, a2, a3}); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<s32>(0xB68100, self, {a1, a2}); }
inline s32 function_B68130(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B68130, 0xB68130, self, edx_); }
inline s32 function_B68220(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00B68220, 0xB68220, self, edx_, {a1, a2, a3}); }
inline s32 function_B69380(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B69380, 0xB69380, self, edx_, {a1}); }
inline s32 function_B69420(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00B69420, 0xB69420, self, edx_, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline LuaObject* function_BF8417(Word a1) { return call<LuaObject*>(0xBF8417, 0, {a1}); }
inline s32 strcspn(Word a1, Word a2) { return call<s32>(0xBF9A50, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
}
}
