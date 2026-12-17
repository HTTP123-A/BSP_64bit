// xships48f4e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships48f4e0_types.h"

namespace game::xships48f4e0 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_GetCurrentThreadId = game::exe::var::import::kernel32_GetCurrentThreadId;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_AAMACHINEGUN = game::exe::var::text::AAMACHINEGUN;   // "AAMACHINEGUN"
constexpr u32 kText_AddsSpeed = game::exe::var::text::AddsSpeed;   // "AddsSpeed"
constexpr u32 kText_AimFeedback = game::exe::var::text::AimFeedback;   // "AimFeedback"
constexpr u32 kText_Ammo = game::exe::var::text::Ammo;   // "Ammo"
constexpr u32 kText_BOMBPLATFORM = game::exe::var::text::BOMBPLATFORM;   // "BOMBPLATFORM"
constexpr u32 kText_BackSpeedFact = game::exe::var::text::BackSpeedFact;   // "BackSpeedFact"
constexpr u32 kText_BackSpeedStart = game::exe::var::text::BackSpeedStart;   // "BackSpeedStart"
constexpr u32 kText_BarrelDelayTime = game::exe::var::text::BarrelDelayTime;   // "BarrelDelayTime"
constexpr u32 kText_BarrelRecoil = game::exe::var::text::BarrelRecoil;   // "BarrelRecoil"
constexpr u32 kText_Bullet = game::exe::var::text::Bullet;   // "Bullet"
constexpr u32 kText_CATAPULT = game::exe::var::text::CATAPULT;   // "CATAPULT"
constexpr u32 kText_ContFireEfx = game::exe::var::text::ContFireEfx;   // "ContFireEfx"
constexpr u32 kText_ContFireRumble = game::exe::var::text::ContFireRumble;   // "ContFireRumble"
constexpr u32 kText_CoolDownTime = game::exe::var::text::CoolDownTime;   // "CoolDownTime"
constexpr u32 kText_DEPTHCHARGE = game::exe::var::text::DEPTHCHARGE;   // "DEPTHCHARGE"
constexpr u32 kText_DEPTHCHARGELAUNCHER = game::exe::var::text::DEPTHCHARGELAUNCHER;   // "DEPTHCHARGELAUNCHER"
constexpr u32 kText_DistMax = game::exe::var::text::DistMax;   // "DistMax"
constexpr u32 kText_FLAK = game::exe::var::text::FLAK;   // "FLAK"
constexpr u32 kText_FireEfx = game::exe::var::text::FireEfx;   // "FireEfx"
constexpr u32 kText_FireRumble = game::exe::var::text::FireRumble;   // "FireRumble"
constexpr u32 kText_FrontSpeedStart = game::exe::var::text::FrontSpeedStart;   // "FrontSpeedStart"
constexpr u32 kText_Function = game::exe::var::text::Function_CFE954;   // "Function"
constexpr u32 kText_HEAVYARTILLERY = game::exe::var::text::HEAVYARTILLERY;   // "HEAVYARTILLERY"
constexpr u32 kText_HeatUpTime = game::exe::var::text::HeatUpTime;   // "HeatUpTime"
constexpr u32 kText_HorzRotSpeed = game::exe::var::text::HorzRotSpeed;   // "HorzRotSpeed"
constexpr u32 kText_LIGHTARTILLERY = game::exe::var::text::LIGHTARTILLERY;   // "LIGHTARTILLERY"
constexpr u32 kText_LIGHTARTILLERYFLAK = game::exe::var::text::LIGHTARTILLERYFLAK;   // "LIGHTARTILLERYFLAK"
constexpr u32 kText_LoadedBulletMesh = game::exe::var::text::LoadedBulletMesh;   // "LoadedBulletMesh"
constexpr u32 kText_MEDIUMARTILLERY = game::exe::var::text::MEDIUMARTILLERY;   // "MEDIUMARTILLERY"
constexpr u32 kText_MultiBulletConeAngle = game::exe::var::text::MultiBulletConeAngle;   // "MultiBulletConeAngle"
constexpr u32 kText_OneTimeBulletAmount = game::exe::var::text::OneTimeBulletAmount;   // "OneTimeBulletAmount"
constexpr u32 kText_OverHeat = game::exe::var::text::OverHeat;   // "OverHeat"
constexpr u32 kText_PLANEGUN = game::exe::var::text::PLANEGUN;   // "PLANEGUN"
constexpr u32 kText_PlayerCameraShake = game::exe::var::text::PlayerCameraShake;   // "PlayerCameraShake"
constexpr u32 kText_ReflectionEnable = game::exe::var::text::ReflectionEnable;   // "ReflectionEnable"
constexpr u32 kText_ReloadTime = game::exe::var::text::ReloadTime;   // "ReloadTime"
constexpr u32 kText_ShadowCastEnable = game::exe::var::text::ShadowCastEnable;   // "ShadowCastEnable"
constexpr u32 kText_SlowRotLimit = game::exe::var::text::SlowRotLimit;   // "SlowRotLimit"
constexpr u32 kText_TORPEDO = game::exe::var::text::TORPEDO;   // "TORPEDO"
constexpr u32 kText_Throw = game::exe::var::text::Throw;   // "Throw"
constexpr u32 kText_TracerRatio = game::exe::var::text::TracerRatio;   // "TracerRatio"
constexpr u32 kText_VertRotSpeed = game::exe::var::text::VertRotSpeed;   // "VertRotSpeed"
constexpr u32 kText_Wind = game::exe::var::text::Wind;   // "Wind"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
inline Ref<Object_48>& g_1090AC0 = global<Ref<Object_48>>(game::exe::var::data::data_1090AC0);
inline s32* const table_1090AC4 = &global<s32>(game::exe::var::data::data_1090AC4);
inline s32& g_1090AEC = global<s32>(game::exe::var::data::data_1090AEC);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline u8 LuaObject_IsInteger(Word self) { return callVia<u8>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 STL_ResourceParserMap_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B7F1B0, game::exe::fn::files::STL_ResourceParserMap_ConstructNode, self, {a1, a2, a3, a4, a5}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline Object_44* operator_new(Word a1) { return call<Object_44*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline ShipGlobals* GameSettings_GetSingleton(Word self) { return callVia<ShipGlobals*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 GunClass_ReadLuaExplosionEfx(Word self, Word a1) { return callVia<s32>(k3_00440AC0, game::exe::fn::weapons::BSP_GunClass_ReadLuaExplosionEfx, self, {a1}); }
inline s32 GunRecordArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00442A30, game::exe::fn::weapons::BSP_GunRecordArray_Resize, self, {a1}); }
inline Ref<Object_16>* TMPL_RefPtrArray_AtGrow(Word self, Word ebx_, Word a1) { return callWith<Ref<Object_16>*>(game::exe::fn::other::TMPL_RefPtrArray_AtGrow_005472d0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 STL_CheckedWordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557590, game::exe::fn::other::STL_CheckedWordVector_CopyConstruct_00557590, self, {a1}); }
inline s32 STL_StringWordVectorTree_DestroySubtree_N28(Word self, Word a1) { return callVia<s32>(k3_00558310, game::exe::fn::other::STL_StringWordVectorTree_DestroySubtree_N28_0055, self, {a1}); }
inline s32 STL_StringBitVectorTree_DestroySubtree_N2C(Word self, Word a1) { return callVia<s32>(k3_00558420, game::exe::fn::other::STL_StringBitVectorTree_DestroySubtree_N2C_00558, self, {a1}); }
inline s32 STL_IntStringTree_CopyConstruct_N1C(Word self, Word a1) { return callVia<s32>(k3_006A2930, game::exe::fn::other::STL_IntStringTree_CopyConstruct_N1C_006A2930, self, {a1}); }
inline s32 BombProjectile_SetVisible(Word self, Word a1) { return callVia<s32>(k3_006E0B40, game::exe::fn::shot::setVisible, self, {a1}); }
inline s32 GunFireMessage_Construct(Word self, Word a1) { return callVia<s32>(k3_006E3940, game::exe::fn::rack::gunFireMessage, self, {a1}); }
inline Ref<Object_40>* BulletClass_GetOrCreate(Word self, Word edx_) { return callRegistersVia<Ref<Object_40>*>(k3_006EA910, game::exe::fn::weapons::BSP_BulletClass_GetOrCreate, self, edx_); }
inline s32 Resource_LoadWithGameFactory(Word self) { return callVia<s32>(k3_007188A0, game::exe::fn::effect::load, self); }
inline s32 Gun_FixedStepTick(Word self, Word a1) { return callVia<s32>(k3_0072D130, game::exe::fn::gun::fixedStep, self, {a1}); }
inline s32 GunClass_ReadBulletLuaFields(Word self, Word a1) { return callVia<s32>(k3_007313E0, game::exe::fn::weapons::BSP_GunClass_ReadBulletLuaFields, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 function_7B9FB0(Word self) { return callVia<s32>(k3_007B9FB0, game::exe::fn::planes::fn_7B9FB0, self); }
inline s32 STL_UninitCopy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007C3320, game::exe::fn::app::STL_UninitCopy_007c3320, 0, {a1, a2, a3}); }
inline s32 STL_UninitCopy_7C4220(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007C4220, game::exe::fn::app::STL_UninitCopy_007c4220, 0, {a1, a2, a3}); }
inline u8 Plane_DropAttitudeGate(Word self, Word a1) { return callVia<u8>(k3_007CC8E0, game::exe::fn::planes::BSP_Plane_DropAttitudeGate, self, {a1}); }
inline s32 function_7CCDD0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007CCDD0, game::exe::fn::planes::fn_7CCDD0, 0, {a1, a2, a3}); }
inline s32 STL_UninitCopy_7CCF10(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007CCF10, game::exe::fn::app::STL_UninitCopy_007ccf10, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_007CD430, game::exe::fn::other::STL_DestroyRange_007cd430, self, edx_, {a1, a2}); }
inline s32 function_7CDB00() { return callVia<s32>(k3_007CDB00, game::exe::fn::planes::fn_7CDB00, 0); }
inline s32 function_7CDE40(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007CDE40, game::exe::fn::planes::fn_7CDE40, self, {a1, a2, a3}); }
inline s32 function_7CF350(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007CF350, game::exe::fn::other::fn_7CF350, self, {a1, a2, a3}); }
inline Ref<Object_39>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_39>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
inline Ref<Object_7>* UnitTickableEntity_FindDamageSection(Word self, Word a1, Word a2) { return callVia<Ref<Object_7>*>(k3_008782A0, game::exe::fn::failure::explosionNode, self, {a1, a2}); }
inline s32 MissionScoring_RecordComponentFailure(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00913D80, game::exe::fn::script::BSP_MissionScoring_RecordComponentFailure, self, {a1, a2, a3}); }
inline s32 SessionMessage9B_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0093A2C0, game::exe::fn::network::BSP_SessionMessage9B_Construct, self, {a1, a2, a3}); }
inline bool function_93A5D0(Word self, Word a1) { return callVia<bool>(k3_0093A5D0, game::exe::fn::ships::fn_93A5D0, self, {a1}); }
inline Object_10* function_93A910(Word self, Word a1) { return callVia<Object_10*>(k3_0093A910, game::exe::fn::ships::fn_93A910, self, {a1}); }
inline Object_2* function_93A940(Word self, Word a1) { return callVia<Object_2*>(k3_0093A940, game::exe::fn::ships::fn_93A940, self, {a1}); }
inline s32 named_row_find_iterator(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0093A9E0, game::exe::fn::other::named_row_find_iterator_0093a9e0, self, edx_, {a1, a2, a3, a4}); }
inline Object_9* ShipGlobals_FindFailureRowByKind(Word self, Word a1) { return callVia<Object_9*>(k3_0093AA00, game::exe::fn::ships::BSP_ShipGlobals_FindFailureRowByKind, self, {a1}); }
inline s32 NativeString_ReleaseStorage(Word self) { return callVia<s32>(k3_0093AC30, game::exe::fn::other::BSP_NativeString_ReleaseStorage_0093ac30, self); }
inline s32 function_93BC30(Word self, Word a1) { return callVia<s32>(k3_0093BC30, game::exe::fn::other::fn_93BC30, self, {a1}); }
inline s32 WarningManager_FireFailure(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00982C50, game::exe::fn::other::BSP_WarningManager_FireFailure, self, {a1, a2, a3}); }
}
}
