// xscript7aaf50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript7aaf50e_types.h"

namespace game::xscript7aaf50e {
constexpr u32 kText_Acceleration = 0xD09048;   // "Acceleration"
constexpr u32 kText_Angle = 0xD08ED0;   // "Angle"
constexpr u32 kText_AntiAir = 0xD09030;   // "AntiAir"
constexpr u32 kText_Behaviour = 0xCFACBC;   // "Behaviour"
constexpr u32 kText_CaptureDuration = 0xD0523C;   // "CaptureDuration"
constexpr u32 kText_CapturePower = 0xD05220;   // "CapturePower"
constexpr u32 kText_CloseDuration = 0xD0524C;   // "CloseDuration"
constexpr u32 kText_Color = 0xCE93F8;   // "Color"
constexpr u32 kText_Damage = 0xCE66C8;   // "Damage"
constexpr u32 kText_Details = 0xD08FE4;   // "Details"
constexpr u32 kText_Dist = 0xD08F5C;   // "Dist"
constexpr u32 kText_GUIRange = 0xD08ED8;   // "GUIRange"
constexpr u32 kText_Gain = 0xD08F54;   // "Gain"
constexpr u32 kText_IgnitionDelay = 0xD09038;   // "IgnitionDelay"
constexpr u32 kText_MaxLevel = 0xD08F48;   // "MaxLevel"
constexpr u32 kText_Name = 0xCE8ED0;   // "Name"
constexpr u32 kText_ObserverAir = 0xD08FD8;   // "ObserverAir"
constexpr u32 kText_ObserverDeepUnderwater = 0xD08F70;   // "ObserverDeepUnderwater"
constexpr u32 kText_ObserverPeriscopeIn = 0xD08FB4;   // "ObserverPeriscopeIn"
constexpr u32 kText_ObserverPeriscopeOut = 0xD08F9C;   // "ObserverPeriscopeOut"
constexpr u32 kText_ObserverSurface = 0xD08FC8;   // "ObserverSurface"
constexpr u32 kText_ObserverUnderwater = 0xD08F88;   // "ObserverUnderwater"
constexpr u32 kText_OpenDuration = 0xD0525C;   // "OpenDuration"
constexpr u32 kText_PlaneParentID = 0xCFACC8;   // "PlaneParentID"
constexpr u32 kText_Range = 0xCFA1A8;   // "Range"
constexpr u32 kText_RawType = 0xD08EC8;   // "RawType"
constexpr u32 kText_SlowFactorClosed = 0xD05280;   // "SlowFactorClosed"
constexpr u32 kText_SlowFactorOpened = 0xD0526C;   // "SlowFactorOpened"
constexpr u32 kText_SoldierAnim = 0xD05230;   // "SoldierAnim"
constexpr u32 kText_SoldierClass = 0xCE7164;   // "SoldierClass"
constexpr u32 kText_SubjectAir = 0xD08F64;   // "SubjectAir"
constexpr u32 kText_SubjectDeepUnderwater = 0xD08EE4;   // "SubjectDeepUnderwater"
constexpr u32 kText_SubjectPeriscopeIn = 0xD08F24;   // "SubjectPeriscopeIn"
constexpr u32 kText_SubjectPeriscopeOut = 0xD08F10;   // "SubjectPeriscopeOut"
constexpr u32 kText_SubjectSurface = 0xD08F38;   // "SubjectSurface"
constexpr u32 kText_SubjectUnderwater = 0xD08EFC;   // "SubjectUnderwater"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_VMax = 0xD09058;   // "VMax"
constexpr u32 kText_WingCount = 0xCF8840;   // "WingCount"
constexpr u32 kText_classIndex = 0xD08A24;   // "classIndex"
constexpr u32 kText_climbAngleTangent = 0xD08A10;   // "climbAngleTangent"
constexpr u32 kText_planeSquadron = 0xD08AD4;   // "_planeSquadron"
constexpr u32 kText_x = 0xCF8038;   // "|.-"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_ReadStringField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x4FE080, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadNumberField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x7003B0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_GetFloatField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x7AAE50, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_GetFloatField_placed_7AAED0(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x7AAED0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_GetFloatField_placed_7AAF50(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x7AAF50, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_GetFloatField_placed_7AAFD0(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x7AAFD0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline char* LuaObject_GetInteger(Word self) { return call<char*>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline char* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<char*>(k3_00B66380, 0xB66380, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline Object_19* LuaObject_GetFloat4(Word self, Word a1) { return call<Object_19*>(0xB67C40, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline s32 SoldierClass_GetOrLoad(Word self) { return callVia<s32>(k3_004B1400, 0x4B1400, self); }
inline s32 EntityHandleTable_Resolve(Word self) { return call<s32>(0x521E30, self); }
inline s32 BombClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E1BE0, 0x6E1BE0, self, {a1}); }
inline String* LandConvoy_BuildMemberName(Word self, Word edx_) { return callRegistersVia<String*>(k3_00742A70, 0x742A70, self, edx_); }
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return call<s32>(0x77E830, self); }
inline s32 VehicleClass_GetOrCreateThunk(Word self) { return call<s32>(0x7B8A80, self); }
inline s32 PlaneSquadron_SelectAvoidZoneLayers(Word self, Word a1, Word a2) { return callVia<s32>(k3_007F1D90, 0x7F1D90, self, {a1, a2}); }
inline s32 SensorEntryList_Reserve(Word self, Word a1) { return callVia<s32>(k3_00807BD0, 0x807BD0, self, {a1}); }
inline char* SensorGuiRangeList_PushBack(Word self, Word a1) { return call<char*>(0x807F60, self, {a1}); }
inline Object_11* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_11*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 SpawnDescriptorCopy(Word self, Word a1) { return callVia<s32>(k3_00922DE0, 0x922DE0, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
}
}
