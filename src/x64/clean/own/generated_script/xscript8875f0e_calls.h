// xscript8875f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8875f0e_types.h"

namespace game::xscript8875f0e {
constexpr u32 kTable_MissionLuaHost = game::exe::var::rdata::rdata_D0E6EC;   // table of functions
constexpr u32 kTable_MissionLuaResultSink = game::exe::var::rdata::rdata_D0E798;   // table of functions
constexpr u32 kText_debugtrap = game::exe::var::text::debugtrap;   // "debugtrap"
constexpr u32 kText_thisTable = game::exe::var::text::thisTable;   // "thisTable"
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(game::exe::var::theGame);
inline s32& g_F87900 = global<s32>(game::exe::var::data::data_F87900);
inline Ref<Object_10>& g_109CEEC = global<Ref<Object_10>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 String_SplitNonemptyOnByte(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BD20A0, game::exe::fn::other::BSP_String_SplitNonemptyOnByte, self, edx_, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 LuaMachine_GetTop(Word self) { return callVia<s32>(k3_006B7E70, game::exe::fn::script::BSP_LuaMachine_GetTop, self); }
inline s32 LuaMachine_SetTop(Word self, Word a1) { return callVia<s32>(k3_006B7E80, game::exe::fn::script::BSP_LuaMachine_SetTop, self, {a1}); }
inline s32 LuaMachine_PushValue(Word self, Word a1) { return callVia<s32>(k3_006B7E90, game::exe::fn::script::BSP_LuaMachine_PushValue, self, {a1}); }
inline s32 LuaMachine_Remove(Word self, Word a1) { return callVia<s32>(k3_006B7EA0, game::exe::fn::script::BSP_LuaMachine_Remove, self, {a1}); }
inline s32 LuaMachine_PushString(Word self, Word a1) { return callVia<s32>(k3_006B8120, game::exe::fn::script::BSP_LuaMachine_PushString, self, {a1}); }
inline s32 LuaMachine_GetGlobal(Word self, Word a1) { return callVia<s32>(k3_006B8460, game::exe::fn::script::BSP_LuaMachine_GetGlobal, self, {a1}); }
inline s32 LuaMachine_GetTable(Word self, Word a1) { return callVia<s32>(k3_006B8470, game::exe::fn::script::BSP_LuaMachine_GetTable, self, {a1}); }
inline s32 LuaMachine_ProtectedCall(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006B8530, game::exe::fn::script::BSP_LuaMachine_ProtectedCall, self, {a1, a2, a3}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 VfsFileBlockScope_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::files::BSP_VfsFileBlockScope_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MissionLua_PushArgumentRecord(Word self, Word a1) { return callVia<s32>(k3_00885DA0, game::exe::fn::script::BSP_MissionLua_PushArgumentRecord, self, {a1}); }
inline s32 MissionLua_CollectStackResults(Word self, Word a1, Word a2) { return callVia<s32>(k3_00887220, game::exe::fn::script::BSP_MissionLua_CollectStackResults, self, {a1, a2}); }
inline s32 MissionLuaDeferredCall_CopyArguments(Word self, Word a1) { return callVia<s32>(k3_00887560, game::exe::fn::script::BSP_MissionLuaDeferredCall_CopyArguments, self, {a1}); }
inline s32 MissionLuaHost_CallNamed(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00887750, game::exe::fn::script::BSP_MissionLuaHost_CallNamed, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
