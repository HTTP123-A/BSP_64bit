// xmission66e2b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission66e2b0e_types.h"

namespace game::xmission66e2b0e {
constexpr u32 kTable_LogoSequence = game::exe::var::rdata::rdata_CF76E4;   // table of functions
constexpr u32 kTable_SessionSearchResult = game::exe::var::rdata::rdata_CEED04;   // table of functions
constexpr u32 kText_R = game::exe::var::rdata::rdata_CF82EC;   // "_R_"
constexpr u32 kText_f = game::exe::var::rdata::rdata_CF8294;   // "_f_"
constexpr u32 kText_p = game::exe::var::rdata::rdata_CF8290;   // "_p_"
constexpr u32 kText_t = game::exe::var::rdata::rdata_CF8298;   // "_t_"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline Ref<Object_16>& g_E19880 = global<Ref<Object_16>>(game::exe::var::data::acceptedInvite);
inline Ref<LogoSequence>& g_E198A4 = global<Ref<LogoSequence>>(game::exe::var::menu::logoMovieDoneValue);
inline Ref<Object_26>& g_F8A2FC = global<Ref<Object_26>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(game::exe::var::inputDevices);
inline Ref<Object_27>& g_1090AB0 = global<Ref<Object_27>>(game::exe::var::timer);
namespace exe {
inline String* MissionLoad_ResolveTableRefByNumberKey_placed(Word ebx_, const void* arguments) { return callPlaced<String*>(game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByNumberKey, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline String* MissionLoad_ResolveFunctionRefByNumberKey_placed(Word ebx_, const void* arguments) { return callPlaced<String*>(game::exe::fn::script::BSP_MissionLoad_ResolveFunctionRefByNumberKey, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline String* MissionLoad_ResolveEntityRefByNumberKey_placed(Word ebx_, const void* arguments) { return callPlaced<String*>(game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByNumberKey, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionLoad_DecodeSlotByStringKey_placed(Word ebx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionLoad_DecodeSlotByNumberKey_placed(Word ebx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionLoad_DecodeSlotByNumberKey, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionLoad_DecodeTableByStringKey_placed(const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionLoad_DecodeTableByStringKey, {}, {}, arguments); }
inline s32 MissionLoad_DecodeTableByNumberKey_placed(const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionLoad_DecodeTableByNumberKey, {}, {}, arguments); }
inline s32 MissionLoad_StripVisitMarks_placed(const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionLoad_StripVisitMarks, {}, {}, arguments); }
inline s32 XenonSystemManager_FindSlotForInvitee(Word self) { return callVia<s32>(k3_00A3E470, game::exe::fn::other::BSP_XenonSystemManager_FindSlotForInvitee, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 InputBackend_ActivateDeviceSlot_Provisional(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A91620, game::exe::fn::inputDevices::takeInUse, self, {a1, a2}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_SetObjectAtIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B666C0, game::exe::fn::mission::setValueAtIndex, self, {a1, a2}); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_SetNil(Word self, Word a1) { return callVia<s32>(k3_00B67350, game::exe::fn::mission::setNilAtName, self, {a1}); }
inline s32 LuaObject_SetBoolean(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B673A0, game::exe::fn::lua::setBool, self, {a1, a2}); }
inline s32 LuaObject_SetObject(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B675D0, game::exe::fn::mission::setValueAtName, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 strcspn(Word a1, Word a2) { return callVia<s32>(k3_00BF9A50, game::exe::fn::other::strcspn, 0, {a1, a2}); }
inline float function_BFA66C(Word a1) { return callFloatVia(k3_00BFA66C, game::exe::fn::other::fn_BFA66C, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 function_45AFD0(Word self, Word a1) { return callVia<s32>(k3_0045AFD0, game::exe::fn::shared::fn_45AFD0, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline Object_19* Timestamp_Subtract(Word self, Word a1, Word a2) { return callVia<Object_19*>(k3_00530890, game::exe::fn::other::BSP_Timestamp_Subtract, self, {a1, a2}); }
inline s32 SessionRecord_Construct(Word self) { return callVia<s32>(k3_00571E50, game::exe::fn::network::BSP_SessionRecord_Construct, self); }
inline s32 function_663CC0(Word self, Word a1) { return callVia<s32>(k3_00663CC0, game::exe::fn::other::fn_663CC0, self, {a1}); }
inline s32 STL_List_ClearNested(Word self) { return callVia<s32>(k3_006654C0, game::exe::fn::other::STL_List_ClearNested_006654C0, self); }
inline Object_9* STL_List_BuyNode(Word self, Word a1, Word a2, Word a3) { return callVia<Object_9*>(k3_0066B260, game::exe::fn::other::STL_List_BuyNode_0066B260, self, {a1, a2, a3}); }
inline s32 Game_RebindPrimaryInput() { return callVia<s32>(k3_0067C970, game::exe::fn::camera::BSP_Game_RebindPrimaryInput, 0); }
inline s32 STL_WString_AssignN(Word self, Word a1, Word a2) { return callVia<s32>(k3_0067D5A0, game::exe::fn::other::STL_WString_AssignN_0067d5a0, self, {a1, a2}); }
inline s32 FrontEndManager_ConstructBase(Word self) { return callVia<s32>(k3_00684E10, game::exe::fn::menu::managerBase, self); }
inline s32 LogoSequence_AdvanceOrFinish(Word self) { return callVia<s32>(k3_00685070, game::exe::fn::logoSequence::advanceOrFinish, self); }
inline bool SupportSite_CanSupplyClass(Word self, Word edi_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_SupportSite_CanSupplyClass, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
}
}
