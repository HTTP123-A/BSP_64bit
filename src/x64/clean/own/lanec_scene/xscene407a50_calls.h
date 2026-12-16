// xscene407a50_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene407a50_types.h"

namespace game::xscene407a50 {
constexpr u32 kTable_Gun = 0xCFE0A8;   // table of functions
constexpr u32 kTable_Gun_ = 0xCFE08C;   // table of functions
constexpr u32 kTable_Gun__ = 0xCFE084;   // table of functions
constexpr u32 kTable_Gun___ = 0xCFE080;   // table of functions
constexpr u32 kTable_Gun____ = 0xCFE078;   // table of functions
constexpr u32 kTable_Gun_____ = 0xCFE060;   // table of functions
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_DT = 0xCFDF48;   // "DT"
constexpr u32 kText_barrel = 0xCF70C4;   // "barrel"
constexpr u32 kText_barrelDelayTime = 0xCFDF1C;   // "barrelDelayTime"
constexpr u32 kText_barrelNum = 0xCFDEB8;   // "barrelNum"
constexpr u32 kText_barrelRecoilVec = 0xCFDF4C;   // "barrelRecoilVec"
constexpr u32 kText_base = 0xCFACD8;   // "base"
constexpr u32 kText_contFiring = 0xCFDED4;   // "contFiring"
constexpr u32 kText_delayGroupCnt = 0xCFDEE0;   // "delayGroupCnt"
constexpr u32 kText_delayGroupIndex = 0xCFDEF0;   // "delayGroupIndex"
constexpr u32 kText_delayGroupSize = 0xCFDF00;   // "delayGroupSize"
constexpr u32 kText_destroyed = 0xCE44D0;   // "destroyed"
constexpr u32 kText_dist = 0xCFD71C;   // "dist"
constexpr u32 kText_fireMode = 0xCFDF5C;   // "fireMode"
constexpr u32 kText_fireModeAmmo = 0xCFDF68;   // "fireModeAmmo"
constexpr u32 kText_genParam = 0xCFDF10;   // "genParam"
constexpr u32 kText_gun = 0xCEB6BC;   // "gun"
constexpr u32 kText_gun_ = 0xCFDF78;   // "_gun"
constexpr u32 kText_loadTime = 0xCFDF2C;   // "loadTime"
constexpr u32 kText_nextFireBarrel = 0xCFDEC4;   // "nextFireBarrel"
constexpr u32 kText_speed = 0xCE6748;   // "speed"
constexpr u32 kText_throwA = 0xCFDF40;   // "throwA"
constexpr u32 kText_throwB = 0xCFDF38;   // "throwB"
constexpr u32 kText_underwater = 0xCE442C;   // "underwater"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(0xE188A8);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return call<s32>(0x9FADA0, self, {a1}); }
inline s32 STL_SoundSampleTree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA83700, self, {a1, a2, a3, a4, a5}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline Vec3* Node_CopyLocalPosition(Word self, Word a1) { return call<Vec3*>(0xB6E0A0, self, {a1}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 NativeNode_AllocateRawSlot() { return call<s32>(0xB6ED70, 0); }
inline Node* Node_Construct(Word self, Word a1) { return call<Node*>(0xB6F5A0, self, {a1}); }
inline s32 Node_CollectDescendantsMatching(Word self, Word a1, Word a2) { return call<s32>(0xB6F9A0, self, {a1, a2}); }
inline s32 Model_GetDiffuseColorByEffect_Provisional(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xB85200, self, edx_, {a1}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return call<bool>(0xBD5EB0, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline Object_14* operator_new(Word a1) { return call<Object_14*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF9010(Word a1, Word a2, Word a3) { return call<s32>(0xBF9010, 0, {a1, a2, a3}); }
inline s32 DYN_EdgeHashMap_CopyKeyValue(Word self, Word eax_) { return callWith<s32>(0x4080D0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 DYN_EdgeHashMap_CopyValue(Word self, Word eax_) { return callWith<s32>(0x408470, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_79* Mit_PoolAllocator_20_128_Allocate() { return call<Object_79*>(0x40D860, 0); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 DeviceEntity_InitHealthAndParts(Word self) { return call<s32>(0x43F7B0, self); }
inline s32 DeviceEntity_SetLuaClass(Word self) { return callVia<s32>(k3_00440E10, 0x440E10, self); }
inline Model* Entity_GetVisualClassField160(Word self) { return callVia<Model*>(k3_00476B90, 0x476B90, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, 0x4B7EF0, self); }
inline s32 STL_CheckedVector12_Resize(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4D1510, self, {a1, a2, a3, a4}); }
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0x553260, self); }
inline s32 STL_allocator_allocate_553300(Word self) { return call<s32>(0x553300, self); }
inline s32 STL_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x555000, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_xlen_throw() { return call<s32>(0x556C20, 0); }
inline s32 STL_xlen_throw_556C90() { return call<s32>(0x556C90, 0); }
inline s32 STL_IntScalarTree_CopyConstruct_N18(Word self, Word a1) { return call<s32>(0x558570, self, {a1}); }
inline s32 TMPL_NativeStringVector_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x559E00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_701CA0(Word self) { return call<s32>(0x701CA0, self); }
inline s32 STL_UninitCopy_MessageTimedKeys(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x703590, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_703710() { return callVia<s32>(k3_00703710, 0x703710, 0); }
inline bool STL_Vector_Buy_MessageTimedKeys(Word self, Word a1) { return call<bool>(0x703920, self, {a1}); }
inline Node* Model_FindNoteNode(Word self, Word a1) { return call<Node*>(0x71AD50, self, {a1}); }
inline s32 GunShotDecision_InstallLineOfFirePredicate(Word self) { return callVia<s32>(k3_00729560, 0x729560, self); }
inline s32 GunShotDecision_Destruct(Word self) { return callVia<s32>(k3_00729600, 0x729600, self); }
inline s32 Gun_ApplyDescriptorNodeFlag(Word self) { return callVia<s32>(k3_00729700, 0x729700, self); }
inline s32 GunClass_MuzzleCount(Word self) { return callVia<s32>(k3_0072AB80, 0x72AB80, self); }
inline s32 NativeVector14_Resize(Word self, Word a1) { return callVia<s32>(k3_0072B6D0, 0x72B6D0, self, {a1}); }
inline s32 Gun_CreateAiBots(Word self) { return callVia<s32>(k3_0072C6A0, 0x72C6A0, self); }
inline s32 Gun_SetBarrelReloadTimer(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x72CF00, self, {a1, a2, a3}); }
inline s32 Gun_SelectFireMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0072D5B0, 0x72D5B0, self, {a1, a2}); }
inline Object_25* Gun_PlatformMountFrame(Word self, Word a1) { return call<Object_25*>(0x72DD20, self, {a1}); }
inline s32 function_72E370(Word self, Word a1, Word a2) { return call<s32>(0x72E370, self, {a1, a2}); }
inline s32 function_72E430(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_0072E430, 0x72E430, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_33* GunShotCommand_ReadAndCreate(Word self) { return call<Object_33*>(0x731AE0, self); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9320, 0x7B9320, self, {a1}); }
inline bool WeaponController_HasParatrooperOrdnance(Word self, Word a1) { return call<bool>(0x7B9500, self, {a1}); }
inline float Weapon_DropFallTime(Word self, Word a1) { return callFloatVia(k3_007BCC80, 0x7BCC80, self, {a1}); }
inline Vec3* Plane_OrdnanceReleasePointWorld(Word self, Word a1) { return callVia<Vec3*>(k3_007BCCF0, 0x7BCCF0, self, {a1}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline s32 UnitTickableEntity_Destruct(Word self) { return callVia<s32>(k3_0087A410, 0x87A410, self); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline Object_41* function_954F90(Word self, Word a1) { return call<Object_41*>(0x954F90, self, {a1}); }
}
}
