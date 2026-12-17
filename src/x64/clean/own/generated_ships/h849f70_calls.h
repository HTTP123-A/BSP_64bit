// calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/generated.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h849f70_types.h"

namespace game::h849f70 {
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kTable_HudSupportManagerScreen = game::exe::var::rdata::rdata_CF6544;   // table of functions
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_LuaReader_ = game::exe::var::rdata::rdata_CE374C;   // table of functions
constexpr u32 kTable_Shipyard = game::exe::var::rdata::rdata_D0B6A0;   // table of functions
constexpr u32 kTable_ShipyardStockRecord = game::exe::var::rdata::rdata_CF69A8;   // table of functions
constexpr u32 kTable_TargetObserver = game::exe::var::rdata::interfaceRequestVtable;   // table of functions
constexpr u32 kText_Hangar_d = game::exe::var::text::Hangar_d;   // "Hangar %d"
constexpr u32 kText_Object = game::exe::var::text::Object;   // "Object"
constexpr u32 kText_Path = game::exe::var::text::Path;   // "Path"
constexpr u32 kText_Slot_d = game::exe::var::text::Slot_d;   // "Slot %d"
constexpr u32 kText_Unit = game::exe::var::text::Unit;   // "Unit"
constexpr u32 kText_UnitClass = game::exe::var::text::UnitClass;   // "UnitClass"
constexpr u32 kText_UnitEquipment = game::exe::var::text::UnitEquipment;   // "UnitEquipment"
constexpr u32 kText_classID = game::exe::var::text::classID;   // "classID"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_equIdx = game::exe::var::text::equIdx;   // "equIdx"
constexpr u32 kText_gameUnit = game::exe::var::text::gameUnit;   // "gameUnit"
constexpr u32 kText_hangarIndex = game::exe::var::text::hangarIndex;   // "hangarIndex"
constexpr u32 kText_hangarVec = game::exe::var::text::hangarVec;   // "hangarVec"
constexpr u32 kText_nameIdx = game::exe::var::text::nameIdx;   // "nameIdx"
constexpr u32 kText_nameVecSize = game::exe::var::text::nameVecSize;   // "nameVecSize"
constexpr u32 kText_nameVec_d = game::exe::var::text::nameVec_d;   // "nameVec%d"
constexpr u32 kText_num = game::exe::var::text::num_D0B6FC;   // "num"
constexpr u32 kText_object = game::exe::var::text::object;   // "object"
constexpr u32 kText_path = game::exe::var::text::path;   // "path"
constexpr u32 kText_shipyard = game::exe::var::text::shipyard;   // "_shipyard"
constexpr u32 kText_slotVec = game::exe::var::text::slotVec;   // "slotVec"
constexpr u32 kText_state = game::exe::var::text::state;   // "state"
constexpr u32 kText_stockVec = game::exe::var::text::stockVec;   // "stockVec"
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BD5EB0, game::exe::fn::script::BSP_LuaReader_HasKey, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00BD68D0, game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, game::exe::fn::other::BSP_FormatToBuffer32, 0, {Word(a)...}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 LandFort_SetMaster(Word self, Word a1, Word a2) { return callVia<s32>(k3_00744A20, game::exe::fn::other::BSP_LandFort_SetMaster, self, {a1, a2}); }
inline s32 Entity_PathInterfaceForKind(Word self) { return callVia<s32>(k3_007AC9D0, game::exe::fn::entity::pathOf, self); }
inline s32 WeaponDirector_VisitEnables(Word self, Word a1) { return callVia<s32>(k3_00836510, game::exe::fn::weapons::BSP_WeaponDirector_VisitEnables, self, {a1}); }
template <class... A> s32 FormatToBuffer16(A... a) { return callVia<s32>(k3_00843000, game::exe::fn::other::BSP_FormatToBuffer16, 0, {Word(a)...}); }
inline s32 function_848150(Word self, Word a1) { return callVia<s32>(k3_00848150, game::exe::fn::other::fn_848150, self, {a1}); }
inline s32 function_849170(Word self, Word a1) { return callVia<s32>(k3_00849170, game::exe::fn::shared::fn_849170, self, {a1}); }
inline s32 function_849280(Word self, Word a1) { return callVia<s32>(k3_00849280, game::exe::fn::other::fn_849280, self, {a1}); }
inline s32 function_8499A0(Word self, Word a1) { return callVia<s32>(k3_008499A0, game::exe::fn::other::fn_8499A0, self, {a1}); }
inline Object_9* SceneProperty_GetStringValue(Word self) { return callVia<Object_9*>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline Object_9* SceneProperty_GetValueText(Word self) { return callVia<Object_9*>(k3_008F0E20, game::exe::fn::hud::BSP_SceneProperty_GetValueText, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline LandFort* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<LandFort*>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
inline s32 Unit_ReadCommonLuaProperties(Word self) { return callVia<s32>(k3_0095E5B0, game::exe::fn::planes::readUnitProperties, self); }
inline Shipyard* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Shipyard*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
