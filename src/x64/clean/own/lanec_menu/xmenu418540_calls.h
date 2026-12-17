// xmenu418540_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu418540_types.h"

namespace game::xmenu418540 {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_NoRepairGUI = game::exe::var::text::NoRepairGUI;   // "NoRepairGUI"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
constexpr u32 kText_bberror = game::exe::var::text::bberror;   // "bberror"
constexpr u32 kText_bbv = game::exe::var::text::bbv;   // "bbv"
constexpr u32 kText_collOwner = game::exe::var::text::collOwner;   // "collOwner"
constexpr u32 kText_flyTime = game::exe::var::text::flyTime;   // "flyTime"
constexpr u32 kText_hitAnything = game::exe::var::text::hitAnything;   // "hitAnything"
constexpr u32 kText_hitDamageMul = game::exe::var::text::hitDamageMul;   // "hitDamageMul"
constexpr u32 kText_owner = game::exe::var::text::owner;   // "owner"
constexpr u32 kText_ownerTime = game::exe::var::text::ownerTime;   // "ownerTime"
constexpr u32 kText_ownerType = game::exe::var::text::ownerType;   // "ownerType"
constexpr u32 kText_partyIndex = game::exe::var::text::partyIndex;   // "partyIndex"
constexpr u32 kText_penetration = game::exe::var::text::penetration;   // "penetration"
constexpr u32 kText_playerIndex = game::exe::var::text::playerIndex;   // "playerIndex"
constexpr u32 kText_tracers = game::exe::var::text::tracers;   // "tracers"
constexpr u32 kText_underWater = game::exe::var::text::underWater;   // "underWater"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 BotTaskGun_ReseedAimWander(Word self) { return callVia<s32>(k3_009FA620, game::exe::fn::weapons::BSP_BotTaskGun_ReseedAimWander, self); }
inline s32 ResourceFactoryTree_LowerBound(Word self, Word a1) { return callVia<s32>(k3_00B19B90, game::exe::fn::files::BSP_ResourceFactoryTree_LowerBound, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsBoolean(Word self) { return callVia<bool>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline u8 LuaObject_GetBoolean(Word self) { return callVia<u8>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline Object_25* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_25*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 STL_allocator_allocate(Word a1) { return callVia<s32>(k3_00418540, game::exe::fn::other::STL_allocator_allocate_00418540, 0, {a1}); }
inline s32 STL_ByteRange_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041C630, game::exe::fn::other::STL_ByteRange_Fill_0041C630, 0, {a1, a2, a3}); }
inline s32 STL_ByteRange_CopyBackwardMemmove(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041C650, game::exe::fn::other::STL_ByteRange_CopyBackwardMemmove_0041C650, 0, {a1, a2, a3}); }
inline s32 STL_inst_41D7D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0041D7D0, game::exe::fn::other::STL_inst_0041d7d0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_ByteRange_CopyMemmove(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041E630, game::exe::fn::other::STL_ByteRange_CopyMemmove_0041E630, 0, {a1, a2, a3}); }
inline s32 STL_ByteRange_FillN(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041F450, game::exe::fn::other::STL_ByteRange_FillN_0041F450, 0, {a1, a2, a3}); }
inline s32 function_4200D0() { return callVia<s32>(k3_004200D0, game::exe::fn::scene::fn_4200D0, 0); }
inline s32 STL_inst(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00420DD0, game::exe::fn::other::STL_inst_00420dd0, self, {a1, a2, a3, a4}); }
inline s32 transfer_cstring_key(Word self, Word a1) { return callVia<s32>(k3_00438FE0, game::exe::fn::other::transfer_cstring_key_00438fe0, self, {a1}); }
inline u8 compare_cstring_key_casefold(Word self, Word edx_) { return callRegistersVia<u8>(k3_0043A610, game::exe::fn::other::compare_cstring_key_casefold_0043a610, self, edx_); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 function_453710(Word self) { return callVia<s32>(k3_00453710, game::exe::fn::other::fn_453710, self); }
inline s32 function_45C220(Word self) { return callVia<s32>(k3_0045C220, game::exe::fn::menu::fn_45C220, self); }
inline s32 SceneRecord_DestroyEightStrings(Word self) { return callVia<s32>(k3_0045CFC0, game::exe::fn::other::BSP_SceneRecord_DestroyEightStrings, self); }
inline s32 MovieRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0045F110, game::exe::fn::other::BSP_MovieRecord_CopyConstruct, self, {a1}); }
inline s32 function_45FAF0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0045FAF0, game::exe::fn::menu::fn_45FAF0, 0, {a1, a2, a3}); }
inline s32 function_45FBA0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0045FBA0, game::exe::fn::other::fn_45FBA0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_45FCA0() { return callVia<s32>(k3_0045FCA0, game::exe::fn::menu::fn_45FCA0, 0); }
inline s32 function_45FD10(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0045FD10, game::exe::fn::other::fn_45FD10, 0, {a1, a2, a3}); }
inline s32 function_4600E0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004600E0, game::exe::fn::menu::fn_4600E0, self, {a1, a2, a3}); }
inline s32 function_4601B0(Word a1, Word a2) { return callVia<s32>(k3_004601B0, game::exe::fn::menu::fn_4601B0, 0, {a1, a2}); }
inline s32 function_460280(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00460280, game::exe::fn::other::fn_460280, self, {a1, a2, a3}); }
inline Observer* CommandTarget_ResolveObject(Word self) { return callVia<Observer*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline bool TMPL_Vector_ConstructN(Word self, Word a1) { return callVia<bool>(k3_00557200, game::exe::fn::other::TMPL_Vector_ConstructN_00557200, self, {a1}); }
inline s32 Unit_GetHudIconIndex(Word self, Word edx_) { return callRegistersVia<s32>(k3_0059CB90, game::exe::fn::hud::iconOfUnit, self, edx_); }
template <class... A> s32 HudShipScreen45_UpdateFormationIcon(Word self, A... a) { return callVia<s32>(k3_0064A960, game::exe::fn::ships::BSP_HudShipScreen45_UpdateFormationIcon, self, {Word(a)...}); }
inline s32 HudShipScreen45_UpdateThrottleIndicator(Word self, Word a1) { return callVia<s32>(k3_0064A9F0, game::exe::fn::planes::BSP_HudShipScreen45_UpdateThrottleIndicator, self, {a1}); }
inline float HudShipScreen45_UpdateDirIcon(Word self) { return callFloatVia(k3_0064AAD0, game::exe::fn::ships::BSP_HudShipScreen45_UpdateDirIcon, self); }
inline s32 function_684340(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00684340, game::exe::fn::scene::fn_684340, 0, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_EqualRange(Word self, Word a1, Word a2) { return callVia<s32>(k3_006845A0, game::exe::fn::other::STL_Tree_EqualRange_006845a0, self, {a1, a2}); }
inline s32 function_684D00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00684D00, game::exe::fn::other::fn_684D00, self, {a1, a2, a3, a4, a5}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline Object_25* Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<Object_25*>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 STL_CopyDwords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00697080, game::exe::fn::other::STL_CopyDwords_00697080, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006974B0, game::exe::fn::other::STL_TagDispatch_006974b0, self, {a1, a2, a3}); }
inline s32 STL_Vector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006977F0, game::exe::fn::other::STL_Vector_EraseRange_006977f0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_Clear(Word self) { return callVia<s32>(k3_00697890, game::exe::fn::other::STL_Vector_Clear_00697890, self); }
inline s32 SaveReader_ReadObserverRef(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006E6A60, game::exe::fn::other::BSP_SaveReader_ReadObserverRef_006e6a60, self, edx_, {a1, a2}); }
inline s32 SaveReader_ReadUnitHandle(Word self, Word a1) { return callVia<s32>(k3_006E6B10, game::exe::fn::other::BSP_SaveReader_ReadUnitHandle, self, {a1}); }
inline s32 Unit_TorpedoBarrelCount(Word self) { return callVia<s32>(k3_00818300, game::exe::fn::weapons::BSP_Unit_TorpedoBarrelCount, self); }
inline u32 Unit_CountBombPlatformChildren(Word self) { return callVia<u32>(k3_00852350, game::exe::fn::weapons::BSP_Unit_CountBombPlatformChildren, self); }
inline s32 function_8FE020(Word self) { return callVia<s32>(k3_008FE020, game::exe::fn::other::fn_8FE020, self); }
inline Object_40* function_900D60(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_40*>(k3_00900D60, game::exe::fn::other::fn_900D60, self, {a1, a2, a3, a4}); }
}
}
