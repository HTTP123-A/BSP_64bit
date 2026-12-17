// xships848de0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships848de0e_types.h"

namespace game::xships848de0e {
constexpr u32 kTable_ShipyardStockRecord = game::exe::var::rdata::rdata_CF69A8;   // table of functions
constexpr u32 kText_Count = game::exe::var::text::Count;   // "Count"
constexpr u32 kText_ManagerCameraPos = game::exe::var::text::ManagerCameraPos;   // "ManagerCameraPos"
constexpr u32 kText_ManagerLookAtPos = game::exe::var::text::ManagerLookAtPos;   // "ManagerLookAtPos"
constexpr u32 kText_Names = game::exe::var::text::Names;   // "Names"
constexpr u32 kText_NumSlots = game::exe::var::text::NumSlots;   // "NumSlots"
constexpr u32 kText_Stock_d = game::exe::var::text::Stock_d;   // "Stock %d"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, game::exe::fn::other::BSP_FormatToBuffer32, 0, {Word(a)...}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 UnitSlotEntry_Destroy(Word self) { return callVia<s32>(k3_0065BB00, game::exe::fn::other::BSP_UnitSlotEntry_Destroy, self); }
inline s32 StringVectorHolder_Destruct(Word self) { return callVia<s32>(k3_006683D0, game::exe::fn::other::BSP_StringVectorHolder_Destruct_006683D0, self); }
inline s32 ScenePosition_FromNamedEntity(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006D2190, game::exe::fn::other::BSP_ScenePosition_FromNamedEntity, self, edx_, {a1, a2}); }
inline s32 Shipyard_RegisterStockFromProperties(Word self) { return callVia<s32>(k3_008433C0, game::exe::fn::ships::BSP_Shipyard_RegisterStockFromProperties, self); }
inline s32 function_848220(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00848220, game::exe::fn::ships::fn_848220, self, {a1, a2, a3, a4, a5}); }
inline s32 ShipyardStockRecord_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008485F0, game::exe::fn::ships::BSP_ShipyardStockRecord_Construct, self, {a1, a2, a3}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008486F0, game::exe::fn::other::STL_Vector_InsertN_008486F0, self, {a1, a2, a3, a4}); }
inline s32 STL_Vector_InsertN_848A10(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00848A10, game::exe::fn::other::STL_Vector_InsertN_00848A10, self, {a1, a2, a3, a4}); }
inline s32 STL_CopyBackwardShipyardStock(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00849070, game::exe::fn::ships::STL_CopyBackwardShipyardStock_00849070, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedFillNShipyardStock(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00849330, game::exe::fn::ships::STL_UninitializedFillNShipyardStock_00849330, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_8499A0(Word self, Word a1) { return callVia<s32>(k3_008499A0, game::exe::fn::other::fn_8499A0, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 PropertyBag_GetSkill(Word self) { return callVia<s32>(k3_00927A80, game::exe::fn::other::BSP_PropertyBag_GetSkill, self); }
inline s32 UnitInstance_InitializeSceneBindings(Word self) { return callVia<s32>(k3_00955420, game::exe::fn::units::initializeScene, self); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
