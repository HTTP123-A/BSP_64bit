#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h960230_types.h"

namespace game::h960230 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_Ambient = game::exe::var::text::Ambient;   // "Ambient"
constexpr u32 kText_Ammo = game::exe::var::text::Ammo;   // "Ammo"
constexpr u32 kText_BomberPilot = game::exe::var::text::BomberPilot;   // "BomberPilot"
constexpr u32 kText_Catapult = game::exe::var::text::Catapult;   // "Catapult"
constexpr u32 kText_CockpitCameraPos = game::exe::var::text::CockpitCameraPos;   // "CockpitCameraPos"
constexpr u32 kText_CockpitMesh = game::exe::var::text::CockpitMesh;   // "CockpitMesh"
constexpr u32 kText_ContFireEfx = game::exe::var::text::ContFireEfx;   // "ContFireEfx"
constexpr u32 kText_Cost = game::exe::var::text::Cost;   // "Cost"
constexpr u32 kText_DeadMeatEfx = game::exe::var::text::DeadMeatEfx;   // "DeadMeatEfx"
constexpr u32 kText_DefaultEquipment = game::exe::var::text::DefaultEquipment;   // "DefaultEquipment"
constexpr u32 kText_DefaultGun = game::exe::var::text::DefaultGun;   // "DefaultGun"
constexpr u32 kText_DirectorFollowPlatforms = game::exe::var::text::DirectorFollowPlatforms;   // "DirectorFollowPlatforms"
constexpr u32 kText_ElevatorEfx = game::exe::var::text::ElevatorEfx;   // "ElevatorEfx"
constexpr u32 kText_EngineSoundEfx = game::exe::var::text::EngineSoundEfx;   // "EngineSoundEfx"
constexpr u32 kText_Equipment = game::exe::var::planes::nameEquipment;   // "Equipment"
constexpr u32 kText_Equipments = game::exe::var::text::Equipments;   // "Equipments"
constexpr u32 kText_Flags = game::exe::var::text::Flags;   // "Flags"
constexpr u32 kText_FlyingControll = game::exe::var::text::FlyingControll;   // "FlyingControll"
constexpr u32 kText_ForcedTexture = game::exe::var::text::ForcedTexture;   // "ForcedTexture"
constexpr u32 kText_ForwardAim = game::exe::var::text::ForwardAim;   // "ForwardAim"
constexpr u32 kText_Gun = game::exe::var::text::Gun;   // "Gun"
constexpr u32 kText_GunDelayGroups = game::exe::var::text::GunDelayGroups;   // "GunDelayGroups"
constexpr u32 kText_HajoCsavarEfx = game::exe::var::text::HajoCsavarEfx;   // "HajoCsavarEfx"
constexpr u32 kText_Height = game::exe::var::text::Height;   // "Height"
constexpr u32 kText_LaunchStock = game::exe::var::text::LaunchStock;   // "LaunchStock"
constexpr u32 kText_LaunchedClass = game::exe::var::text::LaunchedClass;   // "LaunchedClass"
constexpr u32 kText_Length = game::exe::var::text::Length;   // "Length"
constexpr u32 kText_MainPlatform = game::exe::var::text::MainPlatform;   // "MainPlatform"
constexpr u32 kText_Mass = game::exe::var::text::Mass;   // "Mass"
constexpr u32 kText_MaxHorzAngle = game::exe::var::text::MaxHorzAngle;   // "MaxHorzAngle"
constexpr u32 kText_MaxLaunchedPlanes = game::exe::var::text::MaxLaunchedPlanes;   // "MaxLaunchedPlanes"
constexpr u32 kText_MaxVertAngle = game::exe::var::text::MaxVertAngle;   // "MaxVertAngle"
constexpr u32 kText_MinHorzAngle = game::exe::var::text::MinHorzAngle;   // "MinHorzAngle"
constexpr u32 kText_MinVertAngle = game::exe::var::text::MinVertAngle;   // "MinVertAngle"
constexpr u32 kText_MovieCameraPositions = game::exe::var::text::MovieCameraPositions;   // "MovieCameraPositions"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_Nofire = game::exe::var::text::Nofire;   // "Nofire"
constexpr u32 kText_OrrHullamEfx = game::exe::var::text::OrrHullamEfx;   // "OrrHullamEfx"
constexpr u32 kText_PilotFires = game::exe::var::text::PilotFires;   // "PilotFires"
constexpr u32 kText_Platform = game::exe::var::text::Platform;   // "Platform"
constexpr u32 kText_Platforms = game::exe::var::text::Platforms;   // "Platforms"
constexpr u32 kText_Positions = game::exe::var::text::Positions;   // "Positions"
constexpr u32 kText_PureSnitt = game::exe::var::text::PureSnitt;   // "PureSnitt"
constexpr u32 kText_ReconClass = game::exe::var::text::ReconClass;   // "ReconClass"
constexpr u32 kText_ReconModifier = game::exe::var::text::ReconModifier;   // "ReconModifier"
constexpr u32 kText_ReloadTime = game::exe::var::text::ReloadTime;   // "ReloadTime"
constexpr u32 kText_Repair = game::exe::var::text::Repair;   // "Repair"
constexpr u32 kText_RestAngles = game::exe::var::text::RestAngles;   // "RestAngles"
constexpr u32 kText_SMIcon = game::exe::var::text::SMIcon;   // "SMIcon"
constexpr u32 kText_SizeHorizontal = game::exe::var::text::SizeHorizontal;   // "SizeHorizontal"
constexpr u32 kText_SizeVertical = game::exe::var::text::SizeVertical;   // "SizeVertical"
constexpr u32 kText_SnittPositions = game::exe::var::text::SnittPositions;   // "SnittPositions"
constexpr u32 kText_SonarPing = game::exe::var::text::SonarPing;   // "SonarPing"
constexpr u32 kText_SoundEfx = game::exe::var::text::SoundEfx;   // "SoundEfx"
constexpr u32 kText_SpecRole = game::exe::var::text::SpecRole;   // "SpecRole"
constexpr u32 kText_TooFastEfx = game::exe::var::text::TooFastEfx;   // "TooFastEfx"
constexpr u32 kText_TotalHeight = game::exe::var::text::TotalHeight;   // "TotalHeight"
constexpr u32 kText_UseBayDoor = game::exe::var::text::UseBayDoor;   // "UseBayDoor"
constexpr u32 kText_Width = game::exe::var::text::Width;   // "Width"
constexpr u32 kText_WindEfx = game::exe::var::text::WindEfx;   // "WindEfx"
constexpr u32 kText_Windows = game::exe::var::text::Windows;   // "Windows"
constexpr u32 kText_gui_units_b25_tga = game::exe::var::text::gui_units_b25_tga;   // "gui\units\b25.tga"
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(game::exe::var::data::soundSamples);
inline Ref<Object_32>& g_F8D394 = global<Ref<Object_32>>(game::exe::var::mission::renderer);
namespace exe {
inline Ref<Object_13>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return callVia<Ref<Object_13>*>(k3_00A83FD0, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, self, {a1, a2}); }
inline s32 GUI_PreloadTexture(Word a1) { return callVia<s32>(k3_00AA2B30, game::exe::fn::render::BSP_GUI_PreloadTexture, 0, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline u8 LuaObject_GetBoolean(Word self) { return callVia<u8>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline DeviceClass* LuaObject_GetInteger(Word self) { return callVia<DeviceClass*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline String* LuaObject_GetString(Word self) { return callVia<String*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline char* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<char*>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline Vec3* LuaObject_GetVector3OrDefault(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_00B680A0, game::exe::fn::script::BSP_LuaObject_GetVector3OrDefault, self, {a1, a2}); }
inline String* LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<String*>(game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline Object_25* operator_new(Word a1) { return call<Object_25*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline s32 function_440580(Word self, Word a1) { return callVia<s32>(k3_00440580, game::exe::fn::shared::fn_440580, self, {a1}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline s32 DeviceClass_ResolveFromLua(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::weapons::BSP_DeviceClass_ResolveFromLua, self, edx_); }
inline s32 PodPointerArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_004674F0, game::exe::fn::other::BSP_PodPointerArray_Reserve, self, {a1}); }
inline Object_16* function_4857F0(Word a1, Word a2, Word a3) { return callVia<Object_16*>(k3_004857F0, game::exe::fn::shared::makeValueNode, 0, {a1, a2, a3}); }
inline s32 function_48FC80(Word self, Word a1) { return callVia<s32>(k3_0048FC80, game::exe::fn::other::valueListGrow, self, {a1}); }
inline s32 GuiManager_GetOrCreate(Word self) { return callVia<s32>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, game::exe::fn::mountArray::resize, self, {a1}); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::BSP_VehicleCameraArray_Resize, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 STL_CheckedDwordVectorVector_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006A4710, game::exe::fn::other::STL_CheckedDwordVectorVector_Resize_006A4710, self, {a1, a2, a3, a4, a5}); }
inline s32 Resource_LoadWithGameFactory(Word self) { return callVia<s32>(k3_007188A0, game::exe::fn::effect::load, self); }
inline s32 VehicleCameraLimits_Initialize(Word self) { return callVia<s32>(k3_0078E230, game::exe::fn::camera::BSP_VehicleCameraLimits_Initialize, self); }
inline s32 PodPointerArray_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_PodPointerArray_Assign, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline PodPointerArray* function_7A4590(Word self, Word a1) { return callVia<PodPointerArray*>(k3_007A4590, game::exe::fn::camera_and_input::fn_7A4590, self, {a1}); }
inline s32 GunPlatform_AddAuthoredArc(Word self, Word a1) { return callVia<s32>(k3_007F6B10, game::exe::fn::weapons::BSP_GunPlatform_AddAuthoredArc, self, {a1}); }
inline GunPlatform* GunPlatform_Construct(Word self) { return callVia<GunPlatform*>(k3_007F7110, game::exe::fn::weapons::BSP_GunPlatform_Construct, self); }
inline Ref<Object_21>* SensorClassTable_Resolve(Word self, Word edx_) { return callRegistersVia<Ref<Object_21>*>(k3_00808F90, game::exe::fn::other::BSP_SensorClassTable_Resolve, self, edx_); }
inline Ref<Object_11>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_11>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
inline s32 DamageableClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_0087CA80, game::exe::fn::script::BSP_DamageableClass_ReadLuaFields, self, {a1}); }
inline Object_17* function_955BE0() { return callVia<Object_17*>(k3_00955BE0, game::exe::fn::other::fn_955BE0, 0); }
inline Object_14* new_class_entry(Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_00958E90, game::exe::fn::other::new_class_entry_00958e90, 0, {a1, a2, a3}); }
inline s32 function_95A5E0(Word self, Word a1) { return callVia<s32>(k3_0095A5E0, game::exe::fn::other::fn_95A5E0, self, {a1}); }
inline s32 function_95D850(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_0095D850, game::exe::fn::script::fn_95D850, self, {a1, a2, a3, a4, a5, a6}); }
}
}
