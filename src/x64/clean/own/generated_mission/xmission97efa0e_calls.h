// xmission97efa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission97efa0e_types.h"

namespace game::xmission97efa0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_LuaReader_ = 0xCE374C;   // table of functions
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_inst(Word self, Word a1) { return call<s32>(0x44DA70, self, {a1}); }
inline Object_4* function_4858D0() { return call<Object_4*>(0x4858D0, 0); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return call<s32>(0x4990B0, self, {a1}); }
inline s32 function_96B560(Word self, Word a1) { return call<s32>(0x96B560, self, {a1}); }
inline Object_8* function_96BDA0() { return call<Object_8*>(0x96BDA0, 0); }
inline s32 function_973940(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x973940, self, {a1, a2, a3, a4, a5}); }
inline s32* function_978D60(Word self, Word a1) { return call<s32*>(0x978D60, self, {a1}); }
inline s32 function_979F90(Word self) { return callVia<s32>(k3_00979F90, 0x979F90, self); }
inline s32 function_97B9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0097B9F0, 0x97B9F0, self, {a1, a2}); }
inline s32 WarningManager_ParseEventBlock(Word self, Word edx_) { return callRegisters<s32>(0x97E360, self, edx_); }
inline Object_5* function_97E8E0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_5*>(0x97E8E0, self, {a1, a2, a3, a4}); }
inline Object_9* function_97F0F0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_9*>(0x97F0F0, self, {a1, a2, a3, a4}); }
inline s32 WarningManager_ChannelIndex(Word self, Word a1) { return call<s32>(0x980150, self, {a1}); }
}
}
