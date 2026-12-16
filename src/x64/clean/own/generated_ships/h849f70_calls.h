// calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/generated.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h849f70_types.h"

namespace game::h849f70 {
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kTable_HudSupportManagerScreen = 0xCF6544;   // table of functions
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_LuaReader_ = 0xCE374C;   // table of functions
constexpr u32 kTable_Shipyard = 0xD0B6A0;   // table of functions
constexpr u32 kTable_ShipyardStockRecord = 0xCF69A8;   // table of functions
constexpr u32 kTable_TargetObserver = 0xCE3C8C;   // table of functions
constexpr u32 kText_Hangar_d = 0xCF8F08;   // "Hangar %d"
constexpr u32 kText_Object = 0xCF8F00;   // "Object"
constexpr u32 kText_Path = 0xCEA738;   // "Path"
constexpr u32 kText_Slot_d = 0xCE56F4;   // "Slot %d"
constexpr u32 kText_Unit = 0xCF7C8C;   // "Unit"
constexpr u32 kText_UnitClass = 0xD0B9B4;   // "UnitClass"
constexpr u32 kText_UnitEquipment = 0xD0B9A4;   // "UnitEquipment"
constexpr u32 kText_classID = 0xCF86E0;   // "classID"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_equIdx = 0xD0B6B8;   // "equIdx"
constexpr u32 kText_gameUnit = 0xCF8E4C;   // "gameUnit"
constexpr u32 kText_hangarIndex = 0xD0B6AC;   // "hangarIndex"
constexpr u32 kText_hangarVec = 0xD0B6D0;   // "hangarVec"
constexpr u32 kText_nameIdx = 0xD0B6DC;   // "nameIdx"
constexpr u32 kText_nameVecSize = 0xD0B6F0;   // "nameVecSize"
constexpr u32 kText_nameVec_d = 0xD0B6E4;   // "nameVec%d"
constexpr u32 kText_num = 0xD0B6FC;   // "num"
constexpr u32 kText_object = 0xD0B6C8;   // "object"
constexpr u32 kText_path = 0xD099C0;   // "path"
constexpr u32 kText_shipyard = 0xD0B70C;   // "_shipyard"
constexpr u32 kText_slotVec = 0xD0B6C0;   // "slotVec"
constexpr u32 kText_state = 0xCE7324;   // "state"
constexpr u32 kText_stockVec = 0xD0B700;   // "stockVec"
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(0xE188A8);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return call<bool>(0xBD5EB0, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBD68D0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, 0x467310, 0, {Word(a)...}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE520, self, edx_, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 LandFort_SetMaster(Word self, Word a1, Word a2) { return callVia<s32>(k3_00744A20, 0x744A20, self, {a1, a2}); }
inline s32 Entity_PathInterfaceForKind(Word self) { return callVia<s32>(k3_007AC9D0, 0x7AC9D0, self); }
inline s32 WeaponDirector_VisitEnables(Word self, Word a1) { return callVia<s32>(k3_00836510, 0x836510, self, {a1}); }
template <class... A> s32 FormatToBuffer16(A... a) { return callVia<s32>(k3_00843000, 0x843000, 0, {Word(a)...}); }
inline s32 function_848150(Word self, Word a1) { return call<s32>(0x848150, self, {a1}); }
inline s32 function_849170(Word self, Word a1) { return callVia<s32>(k3_00849170, 0x849170, self, {a1}); }
inline s32 function_849280(Word self, Word a1) { return call<s32>(0x849280, self, {a1}); }
inline s32 function_8499A0(Word self, Word a1) { return call<s32>(0x8499A0, self, {a1}); }
inline Object_9* SceneProperty_GetStringValue(Word self) { return callVia<Object_9*>(k3_008F0DF0, 0x8F0DF0, self); }
inline Object_9* SceneProperty_GetValueText(Word self) { return call<Object_9*>(0x8F0E20, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline LandFort* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<LandFort*>(k3_00925A90, 0x925A90, self, {a1}); }
inline s32 Unit_ReadCommonLuaProperties(Word self) { return call<s32>(0x95E5B0, self); }
inline Shipyard* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Shipyard*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
