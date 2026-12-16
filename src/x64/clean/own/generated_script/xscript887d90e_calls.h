// xscript887d90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript887d90e_types.h"

namespace game::xscript887d90e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_MissionLuaHost = 0xD0E6EC;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_debugtrap = 0xD0E79C;   // "debugtrap"
constexpr u32 kText_thisTable = 0xCE7494;   // "thisTable"
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(0xE188A8);
inline s32& g_F87900 = global<s32>(0xF87900);
inline Ref<Object_14>& g_109CEEC = global<Ref<Object_14>>(0x109CEEC);
namespace exe {
inline s32 String_SplitNonemptyOnByte(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BD20A0, 0xBD20A0, self, edx_, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline Object_12* FrameJobPool_GetSingleton(Word self) { return call<Object_12*>(0x4C1130, self); }
inline Object_18* MissionEntityLock_Get(Word self) { return call<Object_18*>(0x4C1570, self); }
inline s32 LuaMachine_GetTop(Word self) { return callVia<s32>(k3_006B7E70, 0x6B7E70, self); }
inline s32 LuaMachine_SetTop(Word self, Word a1) { return call<s32>(0x6B7E80, self, {a1}); }
inline s32 LuaMachine_PushValue(Word self, Word a1) { return callVia<s32>(k3_006B7E90, 0x6B7E90, self, {a1}); }
inline s32 LuaMachine_Remove(Word self, Word a1) { return callVia<s32>(k3_006B7EA0, 0x6B7EA0, self, {a1}); }
inline s32 LuaMachine_PushString(Word self, Word a1) { return call<s32>(0x6B8120, self, {a1}); }
inline s32 LuaMachine_GetGlobal(Word self, Word a1) { return callVia<s32>(k3_006B8460, 0x6B8460, self, {a1}); }
inline s32 LuaMachine_GetTable(Word self, Word a1) { return call<s32>(0x6B8470, self, {a1}); }
inline s32 LuaMachine_ProtectedCall(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006B8530, 0x6B8530, self, {a1, a2, a3}); }
inline s32 VfsFileBlockScope_Destruct(Word self, Word ebx_) { return callWith<s32>(0x885350, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MissionLua_PushArgumentRecord(Word self, Word a1) { return callVia<s32>(k3_00885DA0, 0x885DA0, self, {a1}); }
inline s32 function_885F10(Word self, Word a1) { return call<s32>(0x885F10, self, {a1}); }
inline s32 MissionLuaDeferredCall_CopyArguments(Word self, Word a1) { return callVia<s32>(k3_00887560, 0x887560, self, {a1}); }
inline s32 MissionLuaDeferredCall_Destruct(Word self) { return call<s32>(0x8876B0, self); }
inline Object_20* MissionLuaCallQueue_InsertNode(Word a1, Word a2, Word a3) { return call<Object_20*>(0x887C30, 0, {a1, a2, a3}); }
inline s32 MissionLuaCallQueue_Clear(Word self) { return callVia<s32>(k3_00887D90, 0x887D90, self); }
}
}
