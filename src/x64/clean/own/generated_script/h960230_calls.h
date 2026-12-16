#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h960230_types.h"

namespace game::h960230 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_Ambient = 0xCE60DC;   // "Ambient"
constexpr u32 kText_Ammo = 0xCFE7CC;   // "Ammo"
constexpr u32 kText_BomberPilot = 0xD1AC20;   // "BomberPilot"
constexpr u32 kText_Catapult = 0xCE46F8;   // "Catapult"
constexpr u32 kText_CockpitCameraPos = 0xD1AC48;   // "CockpitCameraPos"
constexpr u32 kText_CockpitMesh = 0xD1AC5C;   // "CockpitMesh"
constexpr u32 kText_ContFireEfx = 0xCFE790;   // "ContFireEfx"
constexpr u32 kText_Cost = 0xD1ABA4;   // "Cost"
constexpr u32 kText_DeadMeatEfx = 0xD1ABF8;   // "DeadMeatEfx"
constexpr u32 kText_DefaultEquipment = 0xD1AB10;   // "DefaultEquipment"
constexpr u32 kText_DefaultGun = 0xD1AB64;   // "DefaultGun"
constexpr u32 kText_DirectorFollowPlatforms = 0xD1AB34;   // "DirectorFollowPlatforms"
constexpr u32 kText_ElevatorEfx = 0xD1ABB8;   // "ElevatorEfx"
constexpr u32 kText_EngineSoundEfx = 0xD1AC04;   // "EngineSoundEfx"
constexpr u32 kText_Equipment = 0xCF69AC;   // "Equipment"
constexpr u32 kText_Equipments = 0xD1AB04;   // "Equipments"
constexpr u32 kText_Flags = 0xD09A68;   // "Flags"
constexpr u32 kText_FlyingControll = 0xD1AC2C;   // "FlyingControll"
constexpr u32 kText_ForcedTexture = 0xD1AA84;   // "ForcedTexture"
constexpr u32 kText_ForwardAim = 0xD1AB8C;   // "ForwardAim"
constexpr u32 kText_Gun = 0xCEB730;   // "Gun"
constexpr u32 kText_GunDelayGroups = 0xD1AB24;   // "GunDelayGroups"
constexpr u32 kText_HajoCsavarEfx = 0xD1ABD4;   // "HajoCsavarEfx"
constexpr u32 kText_Height = 0xCE9524;   // "Height"
constexpr u32 kText_LaunchStock = 0xD1AC7C;   // "LaunchStock"
constexpr u32 kText_LaunchedClass = 0xD1AC88;   // "LaunchedClass"
constexpr u32 kText_Length = 0xD0D8AC;   // "Length"
constexpr u32 kText_MainPlatform = 0xD1AB70;   // "MainPlatform"
constexpr u32 kText_Mass = 0xCFA1B4;   // "Mass"
constexpr u32 kText_MaxHorzAngle = 0xCEB6F4;   // "MaxHorzAngle"
constexpr u32 kText_MaxLaunchedPlanes = 0xD1AC68;   // "MaxLaunchedPlanes"
constexpr u32 kText_MaxVertAngle = 0xCEB6D4;   // "MaxVertAngle"
constexpr u32 kText_MinHorzAngle = 0xCEB704;   // "MinHorzAngle"
constexpr u32 kText_MinVertAngle = 0xCEB6E4;   // "MinVertAngle"
constexpr u32 kText_MovieCameraPositions = 0xD1AADC;   // "MovieCameraPositions"
constexpr u32 kText_Name = 0xCE8ED0;   // "Name"
constexpr u32 kText_Nofire = 0xD1AB5C;   // "Nofire"
constexpr u32 kText_OrrHullamEfx = 0xD1ABC4;   // "OrrHullamEfx"
constexpr u32 kText_PilotFires = 0xD1AB98;   // "PilotFires"
constexpr u32 kText_Platform = 0xD0DAE4;   // "Platform"
constexpr u32 kText_Platforms = 0xCEB734;   // "Platforms"
constexpr u32 kText_Positions = 0xD1AAD0;   // "Positions"
constexpr u32 kText_PureSnitt = 0xD1AAC4;   // "PureSnitt"
constexpr u32 kText_ReconClass = 0xD08FF8;   // "ReconClass"
constexpr u32 kText_ReconModifier = 0xD1AAF4;   // "ReconModifier"
constexpr u32 kText_ReloadTime = 0xCFE7B4;   // "ReloadTime"
constexpr u32 kText_Repair = 0xD0AA7C;   // "Repair"
constexpr u32 kText_RestAngles = 0xCEB71C;   // "RestAngles"
constexpr u32 kText_SMIcon = 0xD1ACB8;   // "SMIcon"
constexpr u32 kText_SizeHorizontal = 0xD1AAA4;   // "SizeHorizontal"
constexpr u32 kText_SizeVertical = 0xD1AA94;   // "SizeVertical"
constexpr u32 kText_SnittPositions = 0xD1AAB4;   // "SnittPositions"
constexpr u32 kText_SonarPing = 0xD1ABAC;   // "SonarPing"
constexpr u32 kText_SoundEfx = 0xD1AC14;   // "SoundEfx"
constexpr u32 kText_SpecRole = 0xD1AC3C;   // "SpecRole"
constexpr u32 kText_TooFastEfx = 0xD1ABE4;   // "TooFastEfx"
constexpr u32 kText_TotalHeight = 0xD1AC98;   // "TotalHeight"
constexpr u32 kText_UseBayDoor = 0xD1AB80;   // "UseBayDoor"
constexpr u32 kText_Width = 0xD0CB40;   // "Width"
constexpr u32 kText_WindEfx = 0xD1ABF0;   // "WindEfx"
constexpr u32 kText_Windows = 0xCEB714;   // "Windows"
constexpr u32 kText_gui_units_b25_tga = 0xD1ACA4;   // "gui\units\b25.tga"
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(0xF8BBE8);
inline Ref<Object_32>& g_F8D394 = global<Ref<Object_32>>(0xF8D394);
namespace exe {
inline Ref<Object_13>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return call<Ref<Object_13>*>(0xA83FD0, self, {a1, a2}); }
inline s32 GUI_PreloadTexture(Word a1) { return call<s32>(0xAA2B30, 0, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline u8 LuaObject_GetBoolean(Word self) { return call<u8>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline DeviceClass* LuaObject_GetInteger(Word self) { return call<DeviceClass*>(0xB66290, self); }
inline String* LuaObject_GetString(Word self) { return call<String*>(0xB662B0, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline char* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<char*>(k3_00B66380, 0xB66380, self, {a1}); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline Vec3* LuaObject_GetVector3OrDefault(Word self, Word a1, Word a2) { return call<Vec3*>(0xB680A0, self, {a1, a2}); }
inline String* LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<String*>(0xB685C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline Object_25* operator_new(Word a1) { return call<Object_25*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, 0x438E40, self); }
inline s32 function_440580(Word self, Word a1) { return callVia<s32>(k3_00440580, 0x440580, self, {a1}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline s32 DeviceClass_ResolveFromLua(Word self, Word edx_) { return callRegisters<s32>(0x443090, self, edx_); }
inline s32 PodPointerArray_Reserve(Word self, Word a1) { return call<s32>(0x4674F0, self, {a1}); }
inline Object_16* function_4857F0(Word a1, Word a2, Word a3) { return call<Object_16*>(0x4857F0, 0, {a1, a2, a3}); }
inline s32 function_48FC80(Word self, Word a1) { return call<s32>(0x48FC80, self, {a1}); }
inline s32 GuiManager_GetOrCreate(Word self) { return call<s32>(0x4C12B0, self); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, 0x5471B0, self, {a1}); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(0x5CD640, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 STL_CheckedDwordVectorVector_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6A4710, self, {a1, a2, a3, a4, a5}); }
inline s32 Resource_LoadWithGameFactory(Word self) { return callVia<s32>(k3_007188A0, 0x7188A0, self); }
inline s32 VehicleCameraLimits_Initialize(Word self) { return callVia<s32>(k3_0078E230, 0x78E230, self); }
inline s32 PodPointerArray_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(0x799350, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline PodPointerArray* function_7A4590(Word self, Word a1) { return callVia<PodPointerArray*>(k3_007A4590, 0x7A4590, self, {a1}); }
inline s32 GunPlatform_AddAuthoredArc(Word self, Word a1) { return callVia<s32>(k3_007F6B10, 0x7F6B10, self, {a1}); }
inline GunPlatform* GunPlatform_Construct(Word self) { return callVia<GunPlatform*>(k3_007F7110, 0x7F7110, self); }
inline Ref<Object_21>* SensorClassTable_Resolve(Word self, Word edx_) { return callRegisters<Ref<Object_21>*>(0x808F90, self, edx_); }
inline Ref<Object_11>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_11>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline s32 DamageableClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x87CA80, self, {a1}); }
inline Object_17* function_955BE0() { return call<Object_17*>(0x955BE0, 0); }
inline Object_14* new_class_entry(Word a1, Word a2, Word a3) { return call<Object_14*>(0x958E90, 0, {a1, a2, a3}); }
inline s32 function_95A5E0(Word self, Word a1) { return call<s32>(0x95A5E0, self, {a1}); }
inline s32 function_95D850(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_0095D850, 0x95D850, self, {a1, a2, a3, a4, a5, a6}); }
}
}
