// xscript831840_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript831840_lc1g_types.h"

namespace game::xscript831840_lc1g {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_ShipClass = 0xD099B0;   // table of functions
constexpr u32 kText_BowParticle = 0xD09BC8;   // "BowParticle"
constexpr u32 kText_BowWave = 0xD09BC0;   // "BowWave"
constexpr u32 kText_CameraDistanceFront = 0xD09C54;   // "CameraDistanceFront"
constexpr u32 kText_CameraDistanceSide = 0xD09C40;   // "CameraDistanceSide"
constexpr u32 kText_CameraDistanceVertical = 0xD09C28;   // "CameraDistanceVertical"
constexpr u32 kText_CameraMinHeight = 0xD09C18;   // "CameraMinHeight"
constexpr u32 kText_Camos = 0xD09B24;   // "Camos"
constexpr u32 kText_CaptainCameraHeight = 0xD09C68;   // "CaptainCameraHeight"
constexpr u32 kText_CapturePower = 0xD05220;   // "CapturePower"
constexpr u32 kText_CollisionMaxSpeedDamage = 0xD09D04;   // "CollisionMaxSpeedDamage"
constexpr u32 kText_DamageSmoke = 0xD09B98;   // "DamageSmoke"
constexpr u32 kText_DamageThreshold = 0xD09C7C;   // "DamageThreshold"
constexpr u32 kText_DamageToDeath = 0xD09C08;   // "DamageToDeath"
constexpr u32 kText_DamagedGFXRemove = 0xD09A80;   // "DamagedGFXRemove"
constexpr u32 kText_DeathEfx = 0xD09CA0;   // "DeathEfx"
constexpr u32 kText_Effect = 0xD09B84;   // "Effect"
constexpr u32 kText_ExplosionEfx = 0xCE44AC;   // "ExplosionEfx"
constexpr u32 kText_ExplosionTypes = 0xD09B60;   // "ExplosionTypes"
constexpr u32 kText_Fire = 0xCE7310;   // "Fire"
constexpr u32 kText_FireDamagePerFireTick = 0xD09AA4;   // "FireDamagePerFireTick"
constexpr u32 kText_Flag = 0xD09B78;   // "Flag"
constexpr u32 kText_Flags = 0xD09A68;   // "Flags"
constexpr u32 kText_Funnels = 0xD09A70;   // "Funnels"
constexpr u32 kText_GunColor = 0xD09B08;   // "GunColor"
constexpr u32 kText_HackShipHeightAdd = 0xD09A18;   // "HackShipHeightAdd"
constexpr u32 kText_HackShipRotationAdd = 0xD09A2C;   // "HackShipRotationAdd"
constexpr u32 kText_HoD = 0xD09B80;   // "HoD"
constexpr u32 kText_Hull = 0xD09B58;   // "Hull"
constexpr u32 kText_Idle = 0xD09B70;   // "Idle"
constexpr u32 kText_InnerExplosionEfx = 0xD09A54;   // "InnerExplosionEfx"
constexpr u32 kText_KamikazeBlastDamage = 0xD09CE0;   // "KamikazeBlastDamage"
constexpr u32 kText_KamikazeBlastRange = 0xD09CCC;   // "KamikazeBlastRange"
constexpr u32 kText_KamikazeDamage = 0xD09CF4;   // "KamikazeDamage"
constexpr u32 kText_LSClassId = 0xD09AFC;   // "LSClassId"
constexpr u32 kText_LSPoints = 0xD09AF0;   // "LSPoints"
constexpr u32 kText_LSReload = 0xD09AE4;   // "LSReload"
constexpr u32 kText_LandVehicleclasses = 0xCE6710;   // "LandVehicleclasses"
constexpr u32 kText_LandingShip = 0xCEB7BC;   // "LandingShip"
constexpr u32 kText_LandingShipAmount = 0xD09AD0;   // "LandingShipAmount"
constexpr u32 kText_LandingShipCoolDown = 0xD09ABC;   // "LandingShipCoolDown"
constexpr u32 kText_MaxAccel = 0xD09D28;   // "MaxAccel"
constexpr u32 kText_MaxNumber = 0xD09B8C;   // "MaxNumber"
constexpr u32 kText_MaxRotAngle = 0xD09D58;   // "MaxRotAngle"
constexpr u32 kText_MaxRotAngleChangeRatio = 0xD09D40;   // "MaxRotAngleChangeRatio"
constexpr u32 kText_MaxSpeed = 0xD09D34;   // "MaxSpeed"
constexpr u32 kText_MaxTorpedoStock = 0xD09A94;   // "MaxTorpedoStock"
constexpr u32 kText_PumpTimeToEmpty = 0xD09BEC;   // "PumpTimeToEmpty"
constexpr u32 kText_Retardation = 0xD09D1C;   // "Retardation"
constexpr u32 kText_RotorParticle = 0xD09BA4;   // "RotorParticle"
constexpr u32 kText_RotorSpd = 0xD09CAC;   // "RotorSpd"
constexpr u32 kText_RotorSpdTurnDiff = 0xD09CB8;   // "RotorSpdTurnDiff"
constexpr u32 kText_Segments = 0xD09B3C;   // "Segments"
constexpr u32 kText_Slots = 0xD09A78;   // "Slots"
constexpr u32 kText_Smoke = 0xCE72E4;   // "Smoke"
constexpr u32 kText_SoldierTypes = 0xCE6700;   // "SoldierTypes"
constexpr u32 kText_StructuralDamageEfx = 0xD09A40;   // "StructuralDamageEfx"
constexpr u32 kText_TextureRemaps = 0xD09B14;   // "TextureRemaps"
constexpr u32 kText_TimeToDeath = 0xD09BFC;   // "TimeToDeath"
constexpr u32 kText_Traffic = 0xD09B34;   // "Traffic"
constexpr u32 kText_UnderwaterArmour = 0xD09C8C;   // "UnderwaterArmour"
constexpr u32 kText_WaterForceMultiplier = 0xD09BD4;   // "WaterForceMultiplier"
constexpr u32 kText_WaterLineRatio = 0xD09B48;   // "WaterLineRatio"
constexpr u32 kText_WaveStern = 0xD09BB4;   // "WaveStern"
constexpr u32 kText_anims = 0xCE66EC;   // "anims"
constexpr u32 kText_pathID = 0xD05378;   // "pathID"
constexpr u32 kText_posID = 0xD09B2C;   // "posID"
constexpr u32 kText_templates = 0xCE66F4;   // "templates"
inline Ref<EnumTable>& g_E1867C = global<Ref<EnumTable>>(0xE1867C);
namespace exe {
inline s32 ShipClass_ResizeIdleRecords_placed(Word self, const void* arguments) { return callPlaced<s32>(0x82F8E0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 ShipClass_ResizeTrafficRecords_placed(Word self, Word a1, const void* arguments) { return callPlaced<s32>(0x82FD20, {{&Cpu::ecx, self}}, {a1}, arguments); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline u8 LuaObject_IsTable(Word self) { return call<u8>(0xB661B0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, 0xB66380, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 LuaObject_GetVector3(Word self, Word a1) { return call<s32>(0xB67A80, self, {a1}); }
inline s32 LuaObject_GetFloat4(Word self, Word a1) { return call<s32>(0xB67C40, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_29* GameSettings_GetSingleton(Word self) { return call<Object_29*>(0x424C40, self); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, 0x444BE0, self, {a1}); }
inline s32 PodPointerArray_Reserve(Word self, Word a1) { return call<s32>(0x4674F0, self, {a1}); }
inline VehicleClass* EnumSymbol_ReadWord(Word self, Word ebx_, Word a1) { return callWith<VehicleClass*>(0x48E840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool EnumSymbol_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(0x48E8D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline EnumSymbol* EnumTable_ReadWord(Word self, Word ebx_, Word a1) { return callWith<EnumSymbol*>(0x48E960, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline float* function_499030(Word self, Word a1) { return callVia<float*>(k3_00499030, 0x499030, self, {a1}); }
inline s32 TrafficRecord_ApplyFromLua(Word self, Word a1) { return callVia<s32>(k3_0049D4C0, 0x49D4C0, self, {a1}); }
inline s32 TrafficRecord_Construct(Word self) { return callVia<s32>(k3_0049F9B0, 0x49F9B0, self); }
inline s32 SoldierClass_GetOrLoad(Word self) { return callVia<s32>(k3_004B1400, 0x4B1400, self); }
inline s32 function_4D17C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D17C0, 0x4D17C0, self, {a1, a2, a3, a4, a5}); }
inline s32 RefCountedPointerVector_PushBack(Word self, Word a1) { return call<s32>(0x4D9C00, self, {a1}); }
inline s32 NativeStringPair_Destruct(Word self) { return call<s32>(0x82AD20, self); }
inline s32 NativeStringPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0082B170, 0x82B170, self, {a1, a2}); }
inline s32 function_82D7F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0082D7F0, 0x82D7F0, self, {a1, a2}); }
inline s32 function_82E160(Word self, Word a1) { return call<s32>(0x82E160, self, {a1}); }
inline s32 ShipIdleRecord_Construct(Word self) { return callVia<s32>(k3_0082E1F0, 0x82E1F0, self); }
inline s32 EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline s32 VehicleClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x960230, self, {a1}); }
inline Object_25* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_25*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
