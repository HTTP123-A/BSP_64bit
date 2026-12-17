// xscene43ec30_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene43ec30_types.h"

namespace game::xscene43ec30 {
constexpr u32 kFunction_A666A0 = game::exe::fn::other::fn_A666A0;
constexpr u32 kFunction_ipairsaux = game::exe::fn::other::ipairsaux;
constexpr u32 kFunction_l_alloc = game::exe::fn::other::l_alloc;
constexpr u32 kFunction_luaB_ipairs = game::exe::fn::script::luaB_ipairs;
constexpr u32 kFunction_luaB_newproxy = game::exe::fn::script::luaB_newproxy;
constexpr u32 kFunction_luaB_pairs = game::exe::fn::script::luaB_pairs;
constexpr u32 kFunction_panic = game::exe::fn::other::panic;
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_GunBot = game::exe::var::rdata::rdata_CFDFA0;   // table of functions
constexpr u32 kTable_GunBot_ = game::exe::var::rdata::rdata_CFDF88;   // table of functions
constexpr u32 kText_G = game::exe::var::rdata::rdata_CF82F4;   // "_G"
constexpr u32 kText_Lua_5_1 = game::exe::var::text::Lua_5_1;   // "Lua 5.1"
constexpr u32 kText_VERSION = game::exe::var::text::VERSION;   // "_VERSION"
constexpr u32 kText_ipairs = game::exe::var::text::ipairs;   // "ipairs"
constexpr u32 kText_kv = game::exe::var::text::kv;   // "kv"
constexpr u32 kText_mode = game::exe::var::text::mode_D57FA8;   // "__mode"
constexpr u32 kText_newproxy = game::exe::var::text::newproxy;   // "newproxy"
constexpr u32 kText_pairs = game::exe::var::text::pairs;   // "pairs"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 function_A67390(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67390, game::exe::fn::other::fn_A67390, self, edx_); }
inline s32 function_A67570(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67570, game::exe::fn::other::fn_A67570, self, edx_); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67A10, game::exe::fn::other::fn_A67A10, self, edx_, {a1}); }
inline s32 function_A67B20(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67B20, game::exe::fn::other::fn_A67B20, self, edx_, {a1}); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67D10, game::exe::fn::other::fn_A67D10, self, edx_, {a1}); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67E40, game::exe::fn::other::fn_A67E40, self, edx_, {a1}); }
inline s32 function_A67F70(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67F70, game::exe::fn::other::fn_A67F70, self, edx_); }
inline s32 function_A68950(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A68950, game::exe::fn::other::fn_A68950, self, edx_); }
inline s32 function_A6AA00(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6AA00, game::exe::fn::other::luaLRegister, self, edx_, {a1}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 ResourceNameTree_LowerBound(Word self, Word a1) { return callVia<s32>(k3_00B7DFA0, game::exe::fn::files::BSP_ResourceNameTree_LowerBound, self, {a1}); }
inline s32 StreamReader_ReadDwordSlot34AndDebit(Word self, Word a1) { return callVia<s32>(k3_00BF0280, game::exe::fn::files::BSP_StreamReader_ReadDwordSlot34AndDebit, self, {a1}); }
inline Object_15* operator_new(Word a1) { return call<Object_15*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 STL_FloatVector_Allocate(Word self) { return callVia<s32>(k3_00412FD0, game::exe::fn::other::STL_FloatVector_Allocate_00412FD0, self); }
inline CString* NativeString_DataOrEmpty(Word self) { return callVia<CString*>(k3_00419CA0, game::exe::fn::other::BSP_NativeString_DataOrEmpty, self); }
inline s32 function_41FCF0() { return callVia<s32>(k3_0041FCF0, game::exe::fn::ocean::fn_41FCF0, 0); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_StringFloatMap_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00444150, game::exe::fn::other::STL_StringFloatMap_ConstructNode_00444150, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_FloatRange_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00455830, game::exe::fn::other::STL_FloatRange_Fill_00455830, 0, {a1, a2, a3}); }
inline s32 STL_FloatRange_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00455850, game::exe::fn::other::STL_FloatRange_CopyBackward_00455850, 0, {a1, a2, a3}); }
inline s32 STL_FloatRange_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00456CE0, game::exe::fn::other::STL_FloatRange_Copy_00456CE0, 0, {a1, a2, a3}); }
inline s32 STL_FloatRange_UninitializedFill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00457F00, game::exe::fn::app::STL_FloatRange_UninitializedFill_00457F00, 0, {a1, a2, a3}); }
inline s32 EnumTable_Bucket(Word a1) { return callVia<s32>(k3_00489610, game::exe::fn::other::BSP_EnumTable_Bucket, 0, {a1}); }
inline Object_34* function_77E950(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_34*>(k3_0077E950, game::exe::fn::other::fn_77E950, self, {a1, a2, a3, a4}); }
}
}
