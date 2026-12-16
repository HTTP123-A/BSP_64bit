// xmenu690cd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu690cd0e_types.h"

namespace game::xmenu690cd0e {
constexpr u32 kTable_AirOps = 0xCF6564;   // table of functions
constexpr u32 kTable_AirOps_ = 0xCF6514;   // table of functions
constexpr u32 kTable_AirOps__ = 0xCF652C;   // table of functions
constexpr u32 kText_CAPTURE1STGET = 0xCF7E44;   // "CAPTURE1STGET"
constexpr u32 kText_DEVINPUTS = 0xCF81C0;   // "(DEVINPUTS)"
constexpr u32 kText_FE_pc_cs_na = 0xCF81B4;   // "FE_pc.cs_na"
constexpr u32 kText_FE_pc_cs_unknown = 0xCF8008;   // "FE_pc.cs_unknown"
constexpr u32 kText_LANDING1STGET = 0xCF7E54;   // "LANDING1STGET"
constexpr u32 kText_globals_down = 0xCF8024;   // "|. |^globals.down"
constexpr u32 kText_globals_up = 0xCF803C;   // "|. |^globals.up"
constexpr u32 kText_x = 0xCF8020;   // "|.+"
constexpr u32 kText_x_ = 0xCF8038;   // "|.-"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline Ref<EntityPose>& g_E188D8 = global<Ref<EntityPose>>(0xE188D8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline Object_6* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_6*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline bool function_48F230(Word self) { return call<bool>(0x48F230, self); }
inline s32 function_48F930(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048F930, 0x48F930, self, {a1, a2}); }
inline Ref<Object_11>* PooledStringList_AllocateSentinel() { return call<Ref<Object_11>*>(0x4C3020, 0); }
inline Object_12* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<Object_12*>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x4D26A0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_4DCDB0(Word self, Word a1) { return callVia<s32>(k3_004DCDB0, 0x4DCDB0, self, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline Object_24* function_4FBAD0(Word self, Word a1) { return call<Object_24*>(0x4FBAD0, self, {a1}); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return call<s32>(0x501FA0, self); }
inline s32 AwardTable_FindRecord(Word self, Word a1) { return callVia<s32>(k3_0050FC30, 0x50FC30, self, {a1}); }
inline s32 STL_InputDeviceMap_Index_N9C(Word self, Word a1) { return call<s32>(0x55C110, self, {a1}); }
inline Object_8* function_5FD120(Word self, Word a1) { return call<Object_8*>(0x5FD120, self, {a1}); }
inline s32 function_5FE8B0(Word self, Word a1) { return callVia<s32>(k3_005FE8B0, 0x5FE8B0, self, {a1}); }
inline Object_10* function_5FFB20(Word self, Word a1) { return callVia<Object_10*>(k3_005FFB20, 0x5FFB20, self, {a1}); }
inline Length_error_std* STL_StringMapCI_Subscript(Word self, Word a1) { return call<Length_error_std*>(0x6002B0, self, {a1}); }
inline bool AwardTracker_HasHintBeenShown(Word self, Word a1) { return call<bool>(0x68E600, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
inline s32 InputSettings_AppendBindingDisplayText(Word self, Word a1, Word a2) { return call<s32>(0x69E9E0, self, {a1, a2}); }
inline Object_18* STL_DescriptorVectorMap_Index_N28(Word self, Word a1) { return call<Object_18*>(0x6A45C0, self, {a1}); }
inline s32 STL_BitVectorMap_Index_N2C(Word self, Word a1) { return call<s32>(0x6A4CA0, self, {a1}); }
inline Object_22* function_6B8CE0(Word self, Word a1, Word a2) { return callVia<Object_22*>(k3_006B8CE0, 0x6B8CE0, self, {a1, a2}); }
inline s32 AwardRegistry_EraseActualSubtree(Word self, Word a1) { return callVia<s32>(k3_006B9120, 0x6B9120, self, {a1}); }
inline s32 STL_AwardRegistry_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6B91F0, self, {a1, a2, a3, a4, a5}); }
}
}
