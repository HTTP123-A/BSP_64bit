// xships848de0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships848de0e_types.h"

namespace game::xships848de0e {
constexpr u32 kTable_ShipyardStockRecord = 0xCF69A8;   // table of functions
constexpr u32 kText_Count = 0xCE5710;   // "Count"
constexpr u32 kText_ManagerCameraPos = 0xD0B990;   // "ManagerCameraPos"
constexpr u32 kText_ManagerLookAtPos = 0xD0B97C;   // "ManagerLookAtPos"
constexpr u32 kText_Names = 0xD0B974;   // "Names"
constexpr u32 kText_NumSlots = 0xCE56FC;   // "NumSlots"
constexpr u32 kText_Stock_d = 0xCE56DC;   // "Stock %d"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, 0x467310, 0, {Word(a)...}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE520, self, edx_, {a1, a2}); }
inline s32 UnitSlotEntry_Destroy(Word self) { return callVia<s32>(k3_0065BB00, 0x65BB00, self); }
inline s32 StringVectorHolder_Destruct(Word self) { return callVia<s32>(k3_006683D0, 0x6683D0, self); }
inline s32 ScenePosition_FromNamedEntity(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006D2190, 0x6D2190, self, edx_, {a1, a2}); }
inline s32 Shipyard_RegisterStockFromProperties(Word self) { return callVia<s32>(k3_008433C0, 0x8433C0, self); }
inline s32 function_848220(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00848220, 0x848220, self, {a1, a2, a3, a4, a5}); }
inline s32 ShipyardStockRecord_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008485F0, 0x8485F0, self, {a1, a2, a3}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x8486F0, self, {a1, a2, a3, a4}); }
inline s32 STL_Vector_InsertN_848A10(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x848A10, self, {a1, a2, a3, a4}); }
inline s32 STL_CopyBackwardShipyardStock(Word a1, Word a2, Word a3) { return call<s32>(0x849070, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedFillNShipyardStock(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x849330, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_8499A0(Word self, Word a1) { return call<s32>(0x8499A0, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 PropertyBag_GetSkill(Word self) { return callVia<s32>(k3_00927A80, 0x927A80, self); }
inline s32 UnitInstance_InitializeSceneBindings(Word self) { return call<s32>(0x955420, self); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
