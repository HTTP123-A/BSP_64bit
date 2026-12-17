// xscript7aaf50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript7aaf50e_types.h"

namespace game::xscript7aaf50e {
constexpr u32 kText_Acceleration = game::exe::var::text::Acceleration;   // "Acceleration"
constexpr u32 kText_Angle = game::exe::var::text::Angle;   // "Angle"
constexpr u32 kText_AntiAir = game::exe::var::text::AntiAir;   // "AntiAir"
constexpr u32 kText_Behaviour = game::exe::var::text::Behaviour;   // "Behaviour"
constexpr u32 kText_CaptureDuration = game::exe::var::text::CaptureDuration;   // "CaptureDuration"
constexpr u32 kText_CapturePower = game::exe::var::text::CapturePower;   // "CapturePower"
constexpr u32 kText_CloseDuration = game::exe::var::text::CloseDuration;   // "CloseDuration"
constexpr u32 kText_Color = game::exe::var::text::Color;   // "Color"
constexpr u32 kText_Damage = game::exe::var::text::Damage;   // "Damage"
constexpr u32 kText_Details = game::exe::var::text::Details;   // "Details"
constexpr u32 kText_Dist = game::exe::var::text::Dist;   // "Dist"
constexpr u32 kText_GUIRange = game::exe::var::text::GUIRange;   // "GUIRange"
constexpr u32 kText_Gain = game::exe::var::text::Gain;   // "Gain"
constexpr u32 kText_IgnitionDelay = game::exe::var::text::IgnitionDelay;   // "IgnitionDelay"
constexpr u32 kText_MaxLevel = game::exe::var::text::MaxLevel;   // "MaxLevel"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_ObserverAir = game::exe::var::text::ObserverAir;   // "ObserverAir"
constexpr u32 kText_ObserverDeepUnderwater = game::exe::var::text::ObserverDeepUnderwater;   // "ObserverDeepUnderwater"
constexpr u32 kText_ObserverPeriscopeIn = game::exe::var::text::ObserverPeriscopeIn;   // "ObserverPeriscopeIn"
constexpr u32 kText_ObserverPeriscopeOut = game::exe::var::text::ObserverPeriscopeOut;   // "ObserverPeriscopeOut"
constexpr u32 kText_ObserverSurface = game::exe::var::text::ObserverSurface;   // "ObserverSurface"
constexpr u32 kText_ObserverUnderwater = game::exe::var::text::ObserverUnderwater;   // "ObserverUnderwater"
constexpr u32 kText_OpenDuration = game::exe::var::text::OpenDuration;   // "OpenDuration"
constexpr u32 kText_PlaneParentID = game::exe::var::text::PlaneParentID;   // "PlaneParentID"
constexpr u32 kText_Range = game::exe::var::text::Range;   // "Range"
constexpr u32 kText_RawType = game::exe::var::text::RawType;   // "RawType"
constexpr u32 kText_SlowFactorClosed = game::exe::var::text::SlowFactorClosed;   // "SlowFactorClosed"
constexpr u32 kText_SlowFactorOpened = game::exe::var::text::SlowFactorOpened;   // "SlowFactorOpened"
constexpr u32 kText_SoldierAnim = game::exe::var::text::SoldierAnim;   // "SoldierAnim"
constexpr u32 kText_SoldierClass = game::exe::var::units::soldierClassName;   // "SoldierClass"
constexpr u32 kText_SubjectAir = game::exe::var::text::SubjectAir;   // "SubjectAir"
constexpr u32 kText_SubjectDeepUnderwater = game::exe::var::text::SubjectDeepUnderwater;   // "SubjectDeepUnderwater"
constexpr u32 kText_SubjectPeriscopeIn = game::exe::var::text::SubjectPeriscopeIn;   // "SubjectPeriscopeIn"
constexpr u32 kText_SubjectPeriscopeOut = game::exe::var::text::SubjectPeriscopeOut;   // "SubjectPeriscopeOut"
constexpr u32 kText_SubjectSurface = game::exe::var::text::SubjectSurface;   // "SubjectSurface"
constexpr u32 kText_SubjectUnderwater = game::exe::var::text::SubjectUnderwater;   // "SubjectUnderwater"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_VMax = game::exe::var::text::VMax;   // "VMax"
constexpr u32 kText_WingCount = game::exe::var::planes::nameWingCount;   // "WingCount"
constexpr u32 kText_classIndex = game::exe::var::text::classIndex;   // "classIndex"
constexpr u32 kText_climbAngleTangent = game::exe::var::text::climbAngleTangent;   // "climbAngleTangent"
constexpr u32 kText_planeSquadron = game::exe::var::text::planeSquadron;   // "_planeSquadron"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CF8038;   // "|.-"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_ReadStringField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadStringField_004fe080, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadNumberField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadNumberField_007003b0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_GetFloatField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_GetFloatField_007aae50, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_GetFloatField_placed_7AAED0(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_GetFloatField_007aaed0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_GetFloatField_placed_7AAF50(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_GetFloatField_007aaf50, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_GetFloatField_placed_7AAFD0(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_GetFloatField_007aafd0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline char* LuaObject_GetInteger(Word self) { return callVia<char*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline char* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<char*>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline Object_19* LuaObject_GetFloat4(Word self, Word a1) { return callVia<Object_19*>(k3_00B67C40, game::exe::fn::script::BSP_LuaObject_GetFloat4, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline s32 SoldierClass_GetOrLoad(Word self) { return callVia<s32>(k3_004B1400, game::exe::fn::other::SoldierClass_GetOrLoad_004B1400, self); }
inline s32 EntityHandleTable_Resolve(Word self) { return callVia<s32>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline s32 BombClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E1BE0, game::exe::fn::weapons::BSP_BombClass_ReadLuaFields, self, {a1}); }
inline String* LandConvoy_BuildMemberName(Word self, Word edx_) { return callRegistersVia<String*>(k3_00742A70, game::exe::fn::other::BSP_LandConvoy_BuildMemberName, self, edx_); }
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return callVia<s32>(k3_0077E830, game::exe::fn::script::BSP_MissionEntity_AttachLuaSelfWithResourceUsage, self); }
inline s32 VehicleClass_GetOrCreateThunk(Word self) { return callVia<s32>(k3_007B8A80, game::exe::fn::plane::classOf, self); }
inline s32 PlaneSquadron_SelectAvoidZoneLayers(Word self, Word a1, Word a2) { return callVia<s32>(k3_007F1D90, game::exe::fn::planes::BSP_PlaneSquadron_SelectAvoidZoneLayers, self, {a1, a2}); }
inline s32 SensorEntryList_Reserve(Word self, Word a1) { return callVia<s32>(k3_00807BD0, game::exe::fn::other::BSP_SensorEntryList_Reserve, self, {a1}); }
inline char* SensorGuiRangeList_PushBack(Word self, Word a1) { return callVia<char*>(k3_00807F60, game::exe::fn::hud::BSP_SensorGuiRangeList_PushBack, self, {a1}); }
inline Object_11* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_11*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SpawnDescriptorCopy(Word self, Word a1) { return callVia<s32>(k3_00922DE0, game::exe::fn::script::BSP_SpawnDescriptorCopy, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
}
}
