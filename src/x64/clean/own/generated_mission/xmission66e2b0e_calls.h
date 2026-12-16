// xmission66e2b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission66e2b0e_types.h"

namespace game::xmission66e2b0e {
constexpr u32 kTable_LogoSequence = 0xCF76E4;   // table of functions
constexpr u32 kTable_SessionSearchResult = 0xCEED04;   // table of functions
constexpr u32 kText_R = 0xCF82EC;   // "_R_"
constexpr u32 kText_f = 0xCF8294;   // "_f_"
constexpr u32 kText_p = 0xCF8290;   // "_p_"
constexpr u32 kText_t = 0xCF8298;   // "_t_"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline Ref<Object_16>& g_E19880 = global<Ref<Object_16>>(0xE19880);
inline Ref<LogoSequence>& g_E198A4 = global<Ref<LogoSequence>>(0xE198A4);
inline Ref<Object_26>& g_F8A2FC = global<Ref<Object_26>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(0xF8BBF4);
inline Ref<Object_27>& g_1090AB0 = global<Ref<Object_27>>(0x1090AB0);
namespace exe {
inline String* MissionLoad_ResolveTableRefByNumberKey_placed(Word ebx_, const void* arguments) { return callPlaced<String*>(0x6AE400, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline String* MissionLoad_ResolveFunctionRefByNumberKey_placed(Word ebx_, const void* arguments) { return callPlaced<String*>(0x6AE730, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline String* MissionLoad_ResolveEntityRefByNumberKey_placed(Word ebx_, const void* arguments) { return callPlaced<String*>(0x6AE870, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionLoad_DecodeSlotByStringKey_placed(Word ebx_, const void* arguments) { return callPlaced<s32>(0x6AEA00, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionLoad_DecodeSlotByNumberKey_placed(Word ebx_, const void* arguments) { return callPlaced<s32>(0x6AF120, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionLoad_DecodeTableByStringKey_placed(const void* arguments) { return callPlaced<s32>(0x6B0020, {}, {}, arguments); }
inline s32 MissionLoad_DecodeTableByNumberKey_placed(const void* arguments) { return callPlaced<s32>(0x6B0BE0, {}, {}, arguments); }
inline s32 MissionLoad_StripVisitMarks_placed(const void* arguments) { return callPlaced<s32>(0x6B1490, {}, {}, arguments); }
inline s32 XenonSystemManager_FindSlotForInvitee(Word self) { return callVia<s32>(k3_00A3E470, 0xA3E470, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 InputBackend_ActivateDeviceSlot_Provisional(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A91620, 0xA91620, self, {a1, a2}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_SetObjectAtIndex(Word self, Word a1, Word a2) { return call<s32>(0xB666C0, self, {a1, a2}); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_SetNil(Word self, Word a1) { return call<s32>(0xB67350, self, {a1}); }
inline s32 LuaObject_SetBoolean(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B673A0, 0xB673A0, self, {a1, a2}); }
inline s32 LuaObject_SetObject(Word self, Word a1, Word a2) { return call<s32>(0xB675D0, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<s32>(0xB68100, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 strcspn(Word a1, Word a2) { return call<s32>(0xBF9A50, 0, {a1, a2}); }
inline float function_BFA66C(Word a1) { return callFloat(0xBFA66C, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 function_45AFD0(Word self, Word a1) { return callVia<s32>(k3_0045AFD0, 0x45AFD0, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline Object_19* Timestamp_Subtract(Word self, Word a1, Word a2) { return call<Object_19*>(0x530890, self, {a1, a2}); }
inline s32 SessionRecord_Construct(Word self) { return callVia<s32>(k3_00571E50, 0x571E50, self); }
inline s32 function_663CC0(Word self, Word a1) { return call<s32>(0x663CC0, self, {a1}); }
inline s32 STL_List_ClearNested(Word self) { return call<s32>(0x6654C0, self); }
inline Object_9* STL_List_BuyNode(Word self, Word a1, Word a2, Word a3) { return call<Object_9*>(0x66B260, self, {a1, a2, a3}); }
inline s32 Game_RebindPrimaryInput() { return call<s32>(0x67C970, 0); }
inline s32 STL_WString_AssignN(Word self, Word a1, Word a2) { return call<s32>(0x67D5A0, self, {a1, a2}); }
inline s32 FrontEndManager_ConstructBase(Word self) { return callVia<s32>(k3_00684E10, 0x684E10, self); }
inline s32 LogoSequence_AdvanceOrFinish(Word self) { return call<s32>(0x685070, self); }
inline bool SupportSite_CanSupplyClass(Word self, Word edi_, Word a1) { return callWith<bool>(0x84D050, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
}
}
