// xscene407a50_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene407a50_types.h"

namespace game::xscene407a50 {
constexpr u32 kTable_Gun = game::exe::vtable::Gun;   // table of functions
constexpr u32 kTable_Gun_ = game::exe::vtable::Gun_at10;   // table of functions
constexpr u32 kTable_Gun__ = game::exe::vtable::Gun_at24;   // table of functions
constexpr u32 kTable_Gun___ = game::exe::vtable::Gun_at170;   // table of functions
constexpr u32 kTable_Gun____ = game::exe::vtable::Gun_at1E4;   // table of functions
constexpr u32 kTable_Gun_____ = game::exe::vtable::Gun_at310;   // table of functions
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_DT = game::exe::var::text::DT;   // "DT"
constexpr u32 kText_barrel = game::exe::var::text::barrel;   // "barrel"
constexpr u32 kText_barrelDelayTime = game::exe::var::text::barrelDelayTime;   // "barrelDelayTime"
constexpr u32 kText_barrelNum = game::exe::var::text::barrelNum;   // "barrelNum"
constexpr u32 kText_barrelRecoilVec = game::exe::var::text::barrelRecoilVec;   // "barrelRecoilVec"
constexpr u32 kText_base = game::exe::var::text::base;   // "base"
constexpr u32 kText_contFiring = game::exe::var::text::contFiring;   // "contFiring"
constexpr u32 kText_delayGroupCnt = game::exe::var::text::delayGroupCnt;   // "delayGroupCnt"
constexpr u32 kText_delayGroupIndex = game::exe::var::text::delayGroupIndex;   // "delayGroupIndex"
constexpr u32 kText_delayGroupSize = game::exe::var::text::delayGroupSize;   // "delayGroupSize"
constexpr u32 kText_destroyed = game::exe::var::text::destroyed;   // "destroyed"
constexpr u32 kText_dist = game::exe::var::text::dist;   // "dist"
constexpr u32 kText_fireMode = game::exe::var::text::fireMode;   // "fireMode"
constexpr u32 kText_fireModeAmmo = game::exe::var::text::fireModeAmmo;   // "fireModeAmmo"
constexpr u32 kText_genParam = game::exe::var::text::genParam;   // "genParam"
constexpr u32 kText_gun = game::exe::var::text::gun;   // "gun"
constexpr u32 kText_gun_ = game::exe::var::text::gun_CFDF78;   // "_gun"
constexpr u32 kText_loadTime = game::exe::var::text::loadTime;   // "loadTime"
constexpr u32 kText_nextFireBarrel = game::exe::var::text::nextFireBarrel;   // "nextFireBarrel"
constexpr u32 kText_speed = game::exe::var::text::speed;   // "speed"
constexpr u32 kText_throwA = game::exe::var::text::throwA;   // "throwA"
constexpr u32 kText_throwB = game::exe::var::text::throwB;   // "throwB"
constexpr u32 kText_underwater = game::exe::var::text::underwater;   // "underwater"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return callVia<s32>(k3_009FADA0, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, self, {a1}); }
inline s32 STL_SoundSampleTree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A83700, game::exe::fn::sound::STL_SoundSampleTree_ConstructNode, self, {a1, a2, a3, a4, a5}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline Vec3* Node_CopyLocalPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00B6E0A0, game::exe::fn::planes::placeOfPart, self, {a1}); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32 NativeNode_AllocateRawSlot() { return callVia<s32>(k3_00B6ED70, game::exe::fn::node::memory, 0); }
inline Node* Node_Construct(Word self, Word a1) { return callVia<Node*>(k3_00B6F5A0, game::exe::fn::node::construct, self, {a1}); }
inline s32 Node_CollectDescendantsMatching(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6F9A0, game::exe::fn::other::BSP_Node_CollectDescendantsMatching, self, {a1, a2}); }
inline s32 Model_GetDiffuseColorByEffect_Provisional(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B85200, game::exe::fn::models::BSP_Model_GetDiffuseColorByEffect_Provisional, self, edx_, {a1}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BD5EB0, game::exe::fn::script::BSP_LuaReader_HasKey, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline Object_14* operator_new(Word a1) { return call<Object_14*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF9010(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF9010, game::exe::fn::other::fn_BF9010, 0, {a1, a2, a3}); }
inline s32 DYN_EdgeHashMap_CopyKeyValue(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::DYN_EdgeHashMap_CopyKeyValue_004080D0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 DYN_EdgeHashMap_CopyValue(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::DYN_EdgeHashMap_CopyValue_00408470, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_79* Mit_PoolAllocator_20_128_Allocate() { return callVia<Object_79*>(k3_0040D860, game::exe::fn::other::Mit_PoolAllocator_20_128_Allocate_0040D860, 0); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 DeviceEntity_InitHealthAndParts(Word self) { return callVia<s32>(k3_0043F7B0, game::exe::fn::device::setUp, self); }
inline s32 DeviceEntity_SetLuaClass(Word self) { return callVia<s32>(k3_00440E10, game::exe::fn::script::BSP_DeviceEntity_SetLuaClass, self); }
inline Model* Entity_GetVisualClassField160(Word self) { return callVia<Model*>(k3_00476B90, game::exe::fn::entity::getVisualClassField160, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, game::exe::fn::mission::endLink, self); }
inline s32 STL_CheckedVector12_Resize(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D1510, game::exe::fn::other::STL_CheckedVector12_Resize_004D1510, self, {a1, a2, a3, a4}); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_00553260, game::exe::fn::other::STL_allocator_allocate_00553260, self); }
inline s32 STL_allocator_allocate_553300(Word self) { return callVia<s32>(k3_00553300, game::exe::fn::other::STL_allocator_allocate_00553300, self); }
inline s32 STL_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00555000, game::exe::fn::app::STL_UninitCopy_00555000, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00556C20, game::exe::fn::other::STL_xlen_throw_00556c20, 0); }
inline s32 STL_xlen_throw_556C90() { return callVia<s32>(k3_00556C90, game::exe::fn::other::STL_xlen_throw_00556c90, 0); }
inline s32 STL_IntScalarTree_CopyConstruct_N18(Word self, Word a1) { return callVia<s32>(k3_00558570, game::exe::fn::other::STL_IntScalarTree_CopyConstruct_N18_00558570, self, {a1}); }
inline s32 TMPL_NativeStringVector_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00559E00, game::exe::fn::app::TMPL_NativeStringVector_UninitCopy_00559e00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_701CA0(Word self) { return callVia<s32>(k3_00701CA0, game::exe::fn::mission::fn_701CA0, self); }
inline s32 STL_UninitCopy_MessageTimedKeys(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00703590, game::exe::fn::app::STL_UninitCopy_MessageTimedKeys_00703590, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_703710() { return callVia<s32>(k3_00703710, game::exe::fn::mission::fn_703710, 0); }
inline bool STL_Vector_Buy_MessageTimedKeys(Word self, Word a1) { return callVia<bool>(k3_00703920, game::exe::fn::other::STL_Vector_Buy_MessageTimedKeys_00703920, self, {a1}); }
inline Node* Model_FindNoteNode(Word self, Word a1) { return callVia<Node*>(k3_0071AD50, game::exe::fn::node::find, self, {a1}); }
inline s32 GunShotDecision_InstallLineOfFirePredicate(Word self) { return callVia<s32>(k3_00729560, game::exe::fn::weapons::BSP_GunShotDecision_InstallLineOfFirePredicate, self); }
inline s32 GunShotDecision_Destruct(Word self) { return callVia<s32>(k3_00729600, game::exe::fn::weapons::BSP_GunShotDecision_Destruct, self); }
inline s32 Gun_ApplyDescriptorNodeFlag(Word self) { return callVia<s32>(k3_00729700, game::exe::fn::gun::applyNodeFlags, self); }
inline s32 GunClass_MuzzleCount(Word self) { return callVia<s32>(k3_0072AB80, game::exe::fn::weapons::BSP_GunClass_MuzzleCount, self); }
inline s32 NativeVector14_Resize(Word self, Word a1) { return callVia<s32>(k3_0072B6D0, game::exe::fn::gun::resizeModes, self, {a1}); }
inline s32 Gun_CreateAiBots(Word self) { return callVia<s32>(k3_0072C6A0, game::exe::fn::gun::createBots, self); }
inline s32 Gun_SetBarrelReloadTimer(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0072CF00, game::exe::fn::gun::setReload, self, {a1, a2, a3}); }
inline s32 Gun_SelectFireMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0072D5B0, game::exe::fn::gun::selectMode, self, {a1, a2}); }
inline Object_25* Gun_PlatformMountFrame(Word self, Word a1) { return callVia<Object_25*>(k3_0072DD20, game::exe::fn::gun::mountFrame, self, {a1}); }
inline s32 function_72E370(Word self, Word a1, Word a2) { return callVia<s32>(k3_0072E370, game::exe::fn::other::fn_72E370, self, {a1, a2}); }
inline s32 function_72E430(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_0072E430, game::exe::fn::weapons::fn_72E430, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_33* GunShotCommand_ReadAndCreate(Word self) { return callVia<Object_33*>(k3_00731AE0, game::exe::fn::weapons::BSP_GunShotCommand_ReadAndCreate, self); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9320, game::exe::fn::armedPlane::carriesBombs, self, {a1}); }
inline bool WeaponController_HasParatrooperOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9500, game::exe::fn::armedPlane::carriesMen, self, {a1}); }
inline float Weapon_DropFallTime(Word self, Word a1) { return callFloatVia(k3_007BCC80, game::exe::fn::weapon::dropFallTime, self, {a1}); }
inline Vec3* Plane_OrdnanceReleasePointWorld(Word self, Word a1) { return callVia<Vec3*>(k3_007BCCF0, game::exe::fn::planes::BSP_Plane_OrdnanceReleasePointWorld, self, {a1}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline s32 UnitTickableEntity_Destruct(Word self) { return callVia<s32>(k3_0087A410, game::exe::fn::other::BSP_UnitTickableEntity_Destruct, self); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline Object_41* function_954F90(Word self, Word a1) { return callVia<Object_41*>(k3_00954F90, game::exe::fn::weapons::fn_954F90, self, {a1}); }
}
}
