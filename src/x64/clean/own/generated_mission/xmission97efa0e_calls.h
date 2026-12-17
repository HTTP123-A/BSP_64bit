// xmission97efa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission97efa0e_types.h"

namespace game::xmission97efa0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_LuaReader_ = game::exe::var::rdata::rdata_CE374C;   // table of functions
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_inst(Word self, Word a1) { return callVia<s32>(k3_0044DA70, game::exe::fn::other::STL_inst_0044da70, self, {a1}); }
inline Object_4* function_4858D0() { return callVia<Object_4*>(k3_004858D0, game::exe::fn::other::fn_4858D0, 0); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00492A00, game::exe::fn::other::fn_492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004990B0, game::exe::fn::other::STL_Tree_CopyConstruct_004990B0, self, {a1}); }
inline s32 function_96B560(Word self, Word a1) { return callVia<s32>(k3_0096B560, game::exe::fn::other::fn_96B560, self, {a1}); }
inline Object_8* function_96BDA0() { return callVia<Object_8*>(k3_0096BDA0, game::exe::fn::other::fn_96BDA0, 0); }
inline s32 function_973940(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00973940, game::exe::fn::other::fn_973940, self, {a1, a2, a3, a4, a5}); }
inline s32* function_978D60(Word self, Word a1) { return callVia<s32*>(k3_00978D60, game::exe::fn::other::fn_978D60, self, {a1}); }
inline s32 function_979F90(Word self) { return callVia<s32>(k3_00979F90, game::exe::fn::mission::fn_979F90, self); }
inline s32 function_97B9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0097B9F0, game::exe::fn::mission::fn_97B9F0, self, {a1, a2}); }
inline s32 WarningManager_ParseEventBlock(Word self, Word edx_) { return callRegistersVia<s32>(k3_0097E360, game::exe::fn::other::BSP_WarningManager_ParseEventBlock, self, edx_); }
inline Object_5* function_97E8E0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_5*>(k3_0097E8E0, game::exe::fn::other::fn_97E8E0, self, {a1, a2, a3, a4}); }
inline Object_9* function_97F0F0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_9*>(k3_0097F0F0, game::exe::fn::other::fn_97F0F0, self, {a1, a2, a3, a4}); }
inline s32 WarningManager_ChannelIndex(Word self, Word a1) { return callVia<s32>(k3_00980150, game::exe::fn::mission::listenersOf, self, {a1}); }
}
}
