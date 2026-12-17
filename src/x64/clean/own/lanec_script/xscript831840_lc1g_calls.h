// xscript831840_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript831840_lc1g_types.h"

namespace game::xscript831840_lc1g {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_ShipClass = game::exe::var::rdata::rdata_D099B0;   // table of functions
constexpr u32 kText_BowParticle = game::exe::var::text::BowParticle;   // "BowParticle"
constexpr u32 kText_BowWave = game::exe::var::text::BowWave;   // "BowWave"
constexpr u32 kText_CameraDistanceFront = game::exe::var::text::CameraDistanceFront;   // "CameraDistanceFront"
constexpr u32 kText_CameraDistanceSide = game::exe::var::text::CameraDistanceSide;   // "CameraDistanceSide"
constexpr u32 kText_CameraDistanceVertical = game::exe::var::text::CameraDistanceVertical;   // "CameraDistanceVertical"
constexpr u32 kText_CameraMinHeight = game::exe::var::text::CameraMinHeight;   // "CameraMinHeight"
constexpr u32 kText_Camos = game::exe::var::text::Camos;   // "Camos"
constexpr u32 kText_CaptainCameraHeight = game::exe::var::text::CaptainCameraHeight;   // "CaptainCameraHeight"
constexpr u32 kText_CapturePower = game::exe::var::text::CapturePower;   // "CapturePower"
constexpr u32 kText_CollisionMaxSpeedDamage = game::exe::var::text::CollisionMaxSpeedDamage;   // "CollisionMaxSpeedDamage"
constexpr u32 kText_DamageSmoke = game::exe::var::text::DamageSmoke;   // "DamageSmoke"
constexpr u32 kText_DamageThreshold = game::exe::var::text::DamageThreshold;   // "DamageThreshold"
constexpr u32 kText_DamageToDeath = game::exe::var::text::DamageToDeath;   // "DamageToDeath"
constexpr u32 kText_DamagedGFXRemove = game::exe::var::text::DamagedGFXRemove;   // "DamagedGFXRemove"
constexpr u32 kText_DeathEfx = game::exe::var::text::DeathEfx;   // "DeathEfx"
constexpr u32 kText_Effect = game::exe::var::text::Effect_D09B84;   // "Effect"
constexpr u32 kText_ExplosionEfx = game::exe::var::text::ExplosionEfx;   // "ExplosionEfx"
constexpr u32 kText_ExplosionTypes = game::exe::var::text::ExplosionTypes;   // "ExplosionTypes"
constexpr u32 kText_Fire = game::exe::var::text::Fire;   // "Fire"
constexpr u32 kText_FireDamagePerFireTick = game::exe::var::text::FireDamagePerFireTick;   // "FireDamagePerFireTick"
constexpr u32 kText_Flag = game::exe::var::text::Flag;   // "Flag"
constexpr u32 kText_Flags = game::exe::var::text::Flags;   // "Flags"
constexpr u32 kText_Funnels = game::exe::var::text::Funnels;   // "Funnels"
constexpr u32 kText_GunColor = game::exe::var::text::GunColor;   // "GunColor"
constexpr u32 kText_HackShipHeightAdd = game::exe::var::text::HackShipHeightAdd;   // "HackShipHeightAdd"
constexpr u32 kText_HackShipRotationAdd = game::exe::var::text::HackShipRotationAdd;   // "HackShipRotationAdd"
constexpr u32 kText_HoD = game::exe::var::text::HoD;   // "HoD"
constexpr u32 kText_Hull = game::exe::var::text::Hull;   // "Hull"
constexpr u32 kText_Idle = game::exe::var::text::Idle;   // "Idle"
constexpr u32 kText_InnerExplosionEfx = game::exe::var::text::InnerExplosionEfx;   // "InnerExplosionEfx"
constexpr u32 kText_KamikazeBlastDamage = game::exe::var::text::KamikazeBlastDamage;   // "KamikazeBlastDamage"
constexpr u32 kText_KamikazeBlastRange = game::exe::var::text::KamikazeBlastRange;   // "KamikazeBlastRange"
constexpr u32 kText_KamikazeDamage = game::exe::var::text::KamikazeDamage;   // "KamikazeDamage"
constexpr u32 kText_LSClassId = game::exe::var::text::LSClassId;   // "LSClassId"
constexpr u32 kText_LSPoints = game::exe::var::text::LSPoints;   // "LSPoints"
constexpr u32 kText_LSReload = game::exe::var::text::LSReload;   // "LSReload"
constexpr u32 kText_LandVehicleclasses = game::exe::var::text::LandVehicleclasses;   // "LandVehicleclasses"
constexpr u32 kText_LandingShip = game::exe::var::text::LandingShip;   // "LandingShip"
constexpr u32 kText_LandingShipAmount = game::exe::var::text::LandingShipAmount;   // "LandingShipAmount"
constexpr u32 kText_LandingShipCoolDown = game::exe::var::text::LandingShipCoolDown;   // "LandingShipCoolDown"
constexpr u32 kText_MaxAccel = game::exe::var::text::MaxAccel;   // "MaxAccel"
constexpr u32 kText_MaxNumber = game::exe::var::text::MaxNumber;   // "MaxNumber"
constexpr u32 kText_MaxRotAngle = game::exe::var::text::MaxRotAngle;   // "MaxRotAngle"
constexpr u32 kText_MaxRotAngleChangeRatio = game::exe::var::text::MaxRotAngleChangeRatio;   // "MaxRotAngleChangeRatio"
constexpr u32 kText_MaxSpeed = game::exe::var::text::MaxSpeed;   // "MaxSpeed"
constexpr u32 kText_MaxTorpedoStock = game::exe::var::text::MaxTorpedoStock;   // "MaxTorpedoStock"
constexpr u32 kText_PumpTimeToEmpty = game::exe::var::text::PumpTimeToEmpty;   // "PumpTimeToEmpty"
constexpr u32 kText_Retardation = game::exe::var::text::Retardation;   // "Retardation"
constexpr u32 kText_RotorParticle = game::exe::var::text::RotorParticle;   // "RotorParticle"
constexpr u32 kText_RotorSpd = game::exe::var::text::RotorSpd;   // "RotorSpd"
constexpr u32 kText_RotorSpdTurnDiff = game::exe::var::text::RotorSpdTurnDiff;   // "RotorSpdTurnDiff"
constexpr u32 kText_Segments = game::exe::var::text::Segments;   // "Segments"
constexpr u32 kText_Slots = game::exe::var::text::Slots;   // "Slots"
constexpr u32 kText_Smoke = game::exe::var::text::Smoke;   // "Smoke"
constexpr u32 kText_SoldierTypes = game::exe::var::text::SoldierTypes;   // "SoldierTypes"
constexpr u32 kText_StructuralDamageEfx = game::exe::var::text::StructuralDamageEfx;   // "StructuralDamageEfx"
constexpr u32 kText_TextureRemaps = game::exe::var::text::TextureRemaps;   // "TextureRemaps"
constexpr u32 kText_TimeToDeath = game::exe::var::text::TimeToDeath;   // "TimeToDeath"
constexpr u32 kText_Traffic = game::exe::var::text::Traffic;   // "Traffic"
constexpr u32 kText_UnderwaterArmour = game::exe::var::text::UnderwaterArmour;   // "UnderwaterArmour"
constexpr u32 kText_WaterForceMultiplier = game::exe::var::text::WaterForceMultiplier;   // "WaterForceMultiplier"
constexpr u32 kText_WaterLineRatio = game::exe::var::text::WaterLineRatio;   // "WaterLineRatio"
constexpr u32 kText_WaveStern = game::exe::var::text::WaveStern;   // "WaveStern"
constexpr u32 kText_anims = game::exe::var::text::anims;   // "anims"
constexpr u32 kText_pathID = game::exe::var::text::pathID;   // "pathID"
constexpr u32 kText_posID = game::exe::var::text::posID;   // "posID"
constexpr u32 kText_templates = game::exe::var::text::templates;   // "templates"
inline Ref<EnumTable>& g_E1867C = global<Ref<EnumTable>>(game::exe::var::data::data_E1867C);
namespace exe {
inline s32 ShipClass_ResizeIdleRecords_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::ships::BSP_ShipClass_ResizeIdleRecords, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 ShipClass_ResizeTrafficRecords_placed(Word self, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::ships::BSP_ShipClass_ResizeTrafficRecords, {{&Cpu::ecx, self}}, {a1}, arguments); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline u8 LuaObject_IsTable(Word self) { return callVia<u8>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaObject_GetVector3(Word self, Word a1) { return callVia<s32>(k3_00B67A80, game::exe::fn::script::BSP_LuaObject_GetVector3, self, {a1}); }
inline s32 LuaObject_GetFloat4(Word self, Word a1) { return callVia<s32>(k3_00B67C40, game::exe::fn::script::BSP_LuaObject_GetFloat4, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_29* GameSettings_GetSingleton(Word self) { return callVia<Object_29*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, self, {a1}); }
inline s32 PodPointerArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_004674F0, game::exe::fn::other::BSP_PodPointerArray_Reserve, self, {a1}); }
inline VehicleClass* EnumSymbol_ReadWord(Word self, Word ebx_, Word a1) { return callWith<VehicleClass*>(game::exe::fn::other::BSP_EnumSymbol_ReadWord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool EnumSymbol_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_EnumSymbol_Contains, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline EnumSymbol* EnumTable_ReadWord(Word self, Word ebx_, Word a1) { return callWith<EnumSymbol*>(game::exe::fn::other::BSP_EnumTable_ReadWord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline float* function_499030(Word self, Word a1) { return callVia<float*>(k3_00499030, game::exe::fn::shared::fn_499030, self, {a1}); }
inline s32 TrafficRecord_ApplyFromLua(Word self, Word a1) { return callVia<s32>(k3_0049D4C0, game::exe::fn::script::BSP_TrafficRecord_ApplyFromLua, self, {a1}); }
inline s32 TrafficRecord_Construct(Word self) { return callVia<s32>(k3_0049F9B0, game::exe::fn::other::BSP_TrafficRecord_Construct, self); }
inline s32 SoldierClass_GetOrLoad(Word self) { return callVia<s32>(k3_004B1400, game::exe::fn::other::SoldierClass_GetOrLoad_004B1400, self); }
inline s32 function_4D17C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D17C0, game::exe::fn::network::fn_4D17C0, self, {a1, a2, a3, a4, a5}); }
inline s32 RefCountedPointerVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_004D9C00, game::exe::fn::other::BSP_RefCountedPointerVector_PushBack, self, {a1}); }
inline s32 NativeStringPair_Destruct(Word self) { return callVia<s32>(k3_0082AD20, game::exe::fn::other::BSP_NativeStringPair_Destruct, self); }
inline s32 NativeStringPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0082B170, game::exe::fn::other::BSP_NativeStringPair_Construct, self, {a1, a2}); }
inline s32 function_82D7F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0082D7F0, game::exe::fn::script::fn_82D7F0, self, {a1, a2}); }
inline s32 function_82E160(Word self, Word a1) { return callVia<s32>(k3_0082E160, game::exe::fn::other::fn_82E160, self, {a1}); }
inline s32 ShipIdleRecord_Construct(Word self) { return callVia<s32>(k3_0082E1F0, game::exe::fn::ships::BSP_ShipIdleRecord_Construct, self); }
inline s32 EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
inline s32 VehicleClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_00960230, game::exe::fn::script::BSP_VehicleClass_ReadLuaFields, self, {a1}); }
inline Object_25* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_25*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
