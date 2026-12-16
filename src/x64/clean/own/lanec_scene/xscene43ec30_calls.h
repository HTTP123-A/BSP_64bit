// xscene43ec30_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene43ec30_types.h"

namespace game::xscene43ec30 {
constexpr u32 kFunction_A666A0 = 0xA666A0;
constexpr u32 kFunction_ipairsaux = 0xA66720;
constexpr u32 kFunction_l_alloc = 0xA6A1D0;
constexpr u32 kFunction_luaB_ipairs = 0xA66770;
constexpr u32 kFunction_luaB_newproxy = 0xA66CB0;
constexpr u32 kFunction_luaB_pairs = 0xA666E0;
constexpr u32 kFunction_panic = 0xA6A230;
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_GunBot = 0xCFDFA0;   // table of functions
constexpr u32 kTable_GunBot_ = 0xCFDF88;   // table of functions
constexpr u32 kText_G = 0xCF82F4;   // "_G"
constexpr u32 kText_Lua_5_1 = 0xD57FD0;   // "Lua 5.1"
constexpr u32 kText_VERSION = 0xD57FC4;   // "_VERSION"
constexpr u32 kText_ipairs = 0xD57FBC;   // "ipairs"
constexpr u32 kText_kv = 0xD57FB0;   // "kv"
constexpr u32 kText_mode = 0xD57FA8;   // "__mode"
constexpr u32 kText_newproxy = 0xD57F9C;   // "newproxy"
constexpr u32 kText_pairs = 0xD57FB4;   // "pairs"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 function_A67390(Word self, Word edx_) { return callRegisters<s32>(0xA67390, self, edx_); }
inline s32 function_A67570(Word self, Word edx_) { return callRegisters<s32>(0xA67570, self, edx_); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67A10, self, edx_, {a1}); }
inline s32 function_A67B20(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67B20, self, edx_, {a1}); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67D10, self, edx_, {a1}); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67E40, self, edx_, {a1}); }
inline s32 function_A67F70(Word self, Word edx_) { return callRegisters<s32>(0xA67F70, self, edx_); }
inline s32 function_A68950(Word self, Word edx_) { return callRegisters<s32>(0xA68950, self, edx_); }
inline s32 function_A6AA00(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6AA00, self, edx_, {a1}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 ResourceNameTree_LowerBound(Word self, Word a1) { return call<s32>(0xB7DFA0, self, {a1}); }
inline s32 StreamReader_ReadDwordSlot34AndDebit(Word self, Word a1) { return call<s32>(0xBF0280, self, {a1}); }
inline Object_15* operator_new(Word a1) { return call<Object_15*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 STL_FloatVector_Allocate(Word self) { return call<s32>(0x412FD0, self); }
inline CString* NativeString_DataOrEmpty(Word self) { return call<CString*>(0x419CA0, self); }
inline s32 function_41FCF0() { return callVia<s32>(k3_0041FCF0, 0x41FCF0, 0); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_StringFloatMap_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x444150, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_FloatRange_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x455830, 0, {a1, a2, a3}); }
inline s32 STL_FloatRange_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(0x455850, 0, {a1, a2, a3}); }
inline s32 STL_FloatRange_Copy(Word a1, Word a2, Word a3) { return call<s32>(0x456CE0, 0, {a1, a2, a3}); }
inline s32 STL_FloatRange_UninitializedFill(Word a1, Word a2, Word a3) { return call<s32>(0x457F00, 0, {a1, a2, a3}); }
inline s32 EnumTable_Bucket(Word a1) { return call<s32>(0x489610, 0, {a1}); }
inline Object_34* function_77E950(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_34*>(0x77E950, self, {a1, a2, a3, a4}); }
}
}
