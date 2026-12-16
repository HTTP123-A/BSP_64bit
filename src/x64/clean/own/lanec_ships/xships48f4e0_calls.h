// xships48f4e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships48f4e0_types.h"

namespace game::xships48f4e0 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_GetCurrentThreadId = 0xCE223C;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_AAMACHINEGUN = 0xCFA11C;   // "AAMACHINEGUN"
constexpr u32 kText_AddsSpeed = 0xCFE854;   // "AddsSpeed"
constexpr u32 kText_AimFeedback = 0xCFE860;   // "AimFeedback"
constexpr u32 kText_Ammo = 0xCFE7CC;   // "Ammo"
constexpr u32 kText_BOMBPLATFORM = 0xCFE910;   // "BOMBPLATFORM"
constexpr u32 kText_BackSpeedFact = 0xCFE824;   // "BackSpeedFact"
constexpr u32 kText_BackSpeedStart = 0xCFE834;   // "BackSpeedStart"
constexpr u32 kText_BarrelDelayTime = 0xCFE7A4;   // "BarrelDelayTime"
constexpr u32 kText_BarrelRecoil = 0xCFE844;   // "BarrelRecoil"
constexpr u32 kText_Bullet = 0xCFA720;   // "Bullet"
constexpr u32 kText_CATAPULT = 0xCFE904;   // "CATAPULT"
constexpr u32 kText_ContFireEfx = 0xCFE790;   // "ContFireEfx"
constexpr u32 kText_ContFireRumble = 0xCFE774;   // "ContFireRumble"
constexpr u32 kText_CoolDownTime = 0xCFE7E4;   // "CoolDownTime"
constexpr u32 kText_DEPTHCHARGE = 0xCFA0C8;   // "DEPTHCHARGE"
constexpr u32 kText_DEPTHCHARGELAUNCHER = 0xCFE920;   // "DEPTHCHARGELAUNCHER"
constexpr u32 kText_DistMax = 0xCFE81C;   // "DistMax"
constexpr u32 kText_FLAK = 0xCFA090;   // "FLAK"
constexpr u32 kText_FireEfx = 0xCFE79C;   // "FireEfx"
constexpr u32 kText_FireRumble = 0xCFE784;   // "FireRumble"
constexpr u32 kText_FrontSpeedStart = 0xCFE80C;   // "FrontSpeedStart"
constexpr u32 kText_Function = 0xCFE954;   // "Function"
constexpr u32 kText_HEAVYARTILLERY = 0xCFA0EC;   // "HEAVYARTILLERY"
constexpr u32 kText_HeatUpTime = 0xCFE7F4;   // "HeatUpTime"
constexpr u32 kText_HorzRotSpeed = 0xCFE8CC;   // "HorzRotSpeed"
constexpr u32 kText_LIGHTARTILLERY = 0xCFA10C;   // "LIGHTARTILLERY"
constexpr u32 kText_LIGHTARTILLERYFLAK = 0xCFE934;   // "LIGHTARTILLERYFLAK"
constexpr u32 kText_LoadedBulletMesh = 0xCFE86C;   // "LoadedBulletMesh"
constexpr u32 kText_MEDIUMARTILLERY = 0xCFA0FC;   // "MEDIUMARTILLERY"
constexpr u32 kText_MultiBulletConeAngle = 0xCFE880;   // "MultiBulletConeAngle"
constexpr u32 kText_OneTimeBulletAmount = 0xCFE898;   // "OneTimeBulletAmount"
constexpr u32 kText_OverHeat = 0xCFE800;   // "OverHeat"
constexpr u32 kText_PLANEGUN = 0xCFE948;   // "PLANEGUN"
constexpr u32 kText_PlayerCameraShake = 0xCFE760;   // "PlayerCameraShake"
constexpr u32 kText_ReflectionEnable = 0xCFE8F0;   // "ReflectionEnable"
constexpr u32 kText_ReloadTime = 0xCFE7B4;   // "ReloadTime"
constexpr u32 kText_ShadowCastEnable = 0xCFE8DC;   // "ShadowCastEnable"
constexpr u32 kText_SlowRotLimit = 0xCFE8AC;   // "SlowRotLimit"
constexpr u32 kText_TORPEDO = 0xCFA0D4;   // "TORPEDO"
constexpr u32 kText_Throw = 0xCFE7D4;   // "Throw"
constexpr u32 kText_TracerRatio = 0xCFE7C0;   // "TracerRatio"
constexpr u32 kText_VertRotSpeed = 0xCFE8BC;   // "VertRotSpeed"
constexpr u32 kText_Wind = 0xCFE7DC;   // "Wind"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
inline Ref<Object_48>& g_1090AC0 = global<Ref<Object_48>>(0x1090AC0);
inline s32* const table_1090AC4 = &global<s32>(0x1090AC4);
inline s32& g_1090AEC = global<s32>(0x1090AEC);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, 0xB66380, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline u8 LuaObject_IsInteger(Word self) { return call<u8>(0xB66A60, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 STL_ResourceParserMap_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB7F1B0, self, {a1, a2, a3, a4, a5}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline Object_44* operator_new(Word a1) { return call<Object_44*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline ShipGlobals* GameSettings_GetSingleton(Word self) { return call<ShipGlobals*>(0x424C40, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 GunClass_ReadLuaExplosionEfx(Word self, Word a1) { return callVia<s32>(k3_00440AC0, 0x440AC0, self, {a1}); }
inline s32 GunRecordArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00442A30, 0x442A30, self, {a1}); }
inline Ref<Object_16>* TMPL_RefPtrArray_AtGrow(Word self, Word ebx_, Word a1) { return callWith<Ref<Object_16>*>(0x5472D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 STL_CheckedWordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557590, self, {a1}); }
inline s32 STL_StringWordVectorTree_DestroySubtree_N28(Word self, Word a1) { return call<s32>(0x558310, self, {a1}); }
inline s32 STL_StringBitVectorTree_DestroySubtree_N2C(Word self, Word a1) { return call<s32>(0x558420, self, {a1}); }
inline s32 STL_IntStringTree_CopyConstruct_N1C(Word self, Word a1) { return call<s32>(0x6A2930, self, {a1}); }
inline s32 BombProjectile_SetVisible(Word self, Word a1) { return callVia<s32>(k3_006E0B40, 0x6E0B40, self, {a1}); }
inline s32 GunFireMessage_Construct(Word self, Word a1) { return call<s32>(0x6E3940, self, {a1}); }
inline Ref<Object_40>* BulletClass_GetOrCreate(Word self, Word edx_) { return callRegistersVia<Ref<Object_40>*>(k3_006EA910, 0x6EA910, self, edx_); }
inline s32 Resource_LoadWithGameFactory(Word self) { return callVia<s32>(k3_007188A0, 0x7188A0, self); }
inline s32 Gun_FixedStepTick(Word self, Word a1) { return call<s32>(0x72D130, self, {a1}); }
inline s32 GunClass_ReadBulletLuaFields(Word self, Word a1) { return call<s32>(0x7313E0, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 function_7B9FB0(Word self) { return call<s32>(0x7B9FB0, self); }
inline s32 STL_UninitCopy(Word a1, Word a2, Word a3) { return call<s32>(0x7C3320, 0, {a1, a2, a3}); }
inline s32 STL_UninitCopy_7C4220(Word a1, Word a2, Word a3) { return call<s32>(0x7C4220, 0, {a1, a2, a3}); }
inline u8 Plane_DropAttitudeGate(Word self, Word a1) { return callVia<u8>(k3_007CC8E0, 0x7CC8E0, self, {a1}); }
inline s32 function_7CCDD0(Word a1, Word a2, Word a3) { return call<s32>(0x7CCDD0, 0, {a1, a2, a3}); }
inline s32 STL_UninitCopy_7CCF10(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x7CCF10, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x7CD430, self, edx_, {a1, a2}); }
inline s32 function_7CDB00() { return callVia<s32>(k3_007CDB00, 0x7CDB00, 0); }
inline s32 function_7CDE40(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007CDE40, 0x7CDE40, self, {a1, a2, a3}); }
inline s32 function_7CF350(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x7CF350, self, {a1, a2, a3}); }
inline Ref<Object_39>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_39>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline Ref<Object_7>* UnitTickableEntity_FindDamageSection(Word self, Word a1, Word a2) { return callVia<Ref<Object_7>*>(k3_008782A0, 0x8782A0, self, {a1, a2}); }
inline s32 MissionScoring_RecordComponentFailure(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x913D80, self, {a1, a2, a3}); }
inline s32 SessionMessage9B_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0093A2C0, 0x93A2C0, self, {a1, a2, a3}); }
inline bool function_93A5D0(Word self, Word a1) { return call<bool>(0x93A5D0, self, {a1}); }
inline Object_10* function_93A910(Word self, Word a1) { return call<Object_10*>(0x93A910, self, {a1}); }
inline Object_2* function_93A940(Word self, Word a1) { return call<Object_2*>(0x93A940, self, {a1}); }
inline s32 named_row_find_iterator(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0093A9E0, 0x93A9E0, self, edx_, {a1, a2, a3, a4}); }
inline Object_9* ShipGlobals_FindFailureRowByKind(Word self, Word a1) { return callVia<Object_9*>(k3_0093AA00, 0x93AA00, self, {a1}); }
inline s32 NativeString_ReleaseStorage(Word self) { return call<s32>(0x93AC30, self); }
inline s32 function_93BC30(Word self, Word a1) { return call<s32>(0x93BC30, self, {a1}); }
inline s32 WarningManager_FireFailure(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x982C50, self, {a1, a2, a3}); }
}
}
