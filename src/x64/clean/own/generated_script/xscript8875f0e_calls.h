// xscript8875f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8875f0e_types.h"

namespace game::xscript8875f0e {
constexpr u32 kTable_MissionLuaHost = 0xD0E6EC;   // table of functions
constexpr u32 kTable_MissionLuaResultSink = 0xD0E798;   // table of functions
constexpr u32 kText_debugtrap = 0xD0E79C;   // "debugtrap"
constexpr u32 kText_thisTable = 0xCE7494;   // "thisTable"
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(0xE188A8);
inline s32& g_F87900 = global<s32>(0xF87900);
inline Ref<Object_10>& g_109CEEC = global<Ref<Object_10>>(0x109CEEC);
namespace exe {
inline s32 String_SplitNonemptyOnByte(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BD20A0, 0xBD20A0, self, edx_, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 LuaMachine_GetTop(Word self) { return callVia<s32>(k3_006B7E70, 0x6B7E70, self); }
inline s32 LuaMachine_SetTop(Word self, Word a1) { return call<s32>(0x6B7E80, self, {a1}); }
inline s32 LuaMachine_PushValue(Word self, Word a1) { return callVia<s32>(k3_006B7E90, 0x6B7E90, self, {a1}); }
inline s32 LuaMachine_Remove(Word self, Word a1) { return callVia<s32>(k3_006B7EA0, 0x6B7EA0, self, {a1}); }
inline s32 LuaMachine_PushString(Word self, Word a1) { return call<s32>(0x6B8120, self, {a1}); }
inline s32 LuaMachine_GetGlobal(Word self, Word a1) { return callVia<s32>(k3_006B8460, 0x6B8460, self, {a1}); }
inline s32 LuaMachine_GetTable(Word self, Word a1) { return call<s32>(0x6B8470, self, {a1}); }
inline s32 LuaMachine_ProtectedCall(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006B8530, 0x6B8530, self, {a1, a2, a3}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, 0x6B88E0, self, {a1}); }
inline s32 VfsFileBlockScope_Destruct(Word self, Word ebx_) { return callWith<s32>(0x885350, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MissionLua_PushArgumentRecord(Word self, Word a1) { return callVia<s32>(k3_00885DA0, 0x885DA0, self, {a1}); }
inline s32 MissionLua_CollectStackResults(Word self, Word a1, Word a2) { return callVia<s32>(k3_00887220, 0x887220, self, {a1, a2}); }
inline s32 MissionLuaDeferredCall_CopyArguments(Word self, Word a1) { return callVia<s32>(k3_00887560, 0x887560, self, {a1}); }
inline s32 MissionLuaHost_CallNamed(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x887750, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
