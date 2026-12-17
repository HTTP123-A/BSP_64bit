// xships82fe30f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships82fe30f_types.h"

namespace game::xships82fe30f {
constexpr u32 kText_bottomline = game::exe::var::text::bottomline;   // "bottomline"
constexpr u32 kText_debarkation = game::exe::var::text::debarkation;   // "debarkation"
constexpr u32 kText_deckline = game::exe::var::text::deckline;   // "deckline"
constexpr u32 kText_explosion = game::exe::var::text::explosion;   // "explosion"
constexpr u32 kText_farviz = game::exe::var::text::farviz;   // "farviz"
constexpr u32 kText_idle = game::exe::var::text::idle;   // "idle"
constexpr u32 kText_kemeny = game::exe::var::text::kemeny;   // "kemeny"
constexpr u32 kText_orrhullam = game::exe::var::text::orrhullam;   // "orrhullam"
constexpr u32 kText_path = game::exe::var::text::path;   // "path"
constexpr u32 kText_shipcenter = game::exe::var::text::shipcenter;   // "shipcenter"
constexpr u32 kText_wave = game::exe::var::text::wave;   // "wave"
constexpr u32 kText_wave_stern = game::exe::var::text::wave_stern;   // "wave_stern"
namespace exe {
inline s32 function_82C560_placed(Word self, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::ships::fn_82C560, {{&Cpu::ecx, self}}, {a1}, arguments); }
inline s32 ShipClass_ResizeIdleRecords_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::ships::BSP_ShipClass_ResizeIdleRecords, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return callVia<s32>(k3_004215D0, game::exe::fn::effect::appendMuzzle, self, {a1}); }
inline s32 STL_inst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00484270, game::exe::fn::other::STL_inst_00484270, self, {a1, a2}); }
inline s32 STL_CheckedVector12_Resize(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D1510, game::exe::fn::other::STL_CheckedVector12_Resize_004D1510, self, {a1, a2, a3, a4}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline s32 PointGroup_CountPoints(Word self) { return callVia<s32>(k3_004FBA10, game::exe::fn::other::BSP_PointGroup_CountPoints, self); }
inline s32 GameResource_FindLastNamedPointGroup(Word self, Word a1, Word a2) { return callVia<s32>(k3_00718000, game::exe::fn::files::BSP_GameResource_FindLastNamedPointGroup, self, {a1, a2}); }
inline PointGroup* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<PointGroup*>(k3_00718870, game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, self, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, game::exe::fn::other::BSP_PointsArray_ReserveCapacity, self, {a1}); }
inline s32 ShipIndexedPointArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_00829180, game::exe::fn::ships::BSP_ShipIndexedPointArray_ReserveCapacity, self, {a1}); }
inline s32 function_82CA40(Word self, Word a1) { return callVia<s32>(k3_0082CA40, game::exe::fn::other::fn_82CA40, self, {a1}); }
inline s32 ShipClass_BuildBuoyancyElements(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082D040, game::exe::fn::ships::BSP_ShipClass_BuildBuoyancyElements, self, {a1, a2, a3}); }
inline s32 ShipClass_AppendModelType54Pointers_Provisional(Word self) { return callVia<s32>(k3_0082D700, game::exe::fn::models::BSP_ShipClass_AppendModelType54Pointers_Provisio, self); }
inline s32 ShipIdleRecord_Construct(Word self) { return callVia<s32>(k3_0082E1F0, game::exe::fn::ships::BSP_ShipIdleRecord_Construct, self); }
inline s32 function_82E990(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0082E990, game::exe::fn::ships::fn_82E990, self, {a1, a2, a3, a4, a5}); }
inline s32 function_82F4E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0082F4E0, game::exe::fn::ships::fn_82F4E0, self, {a1, a2, a3, a4, a5}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 VehicleClass_BindModelData(Word self) { return callVia<s32>(k3_0095F500, game::exe::fn::models::BSP_VehicleClass_BindModelData, self); }
}
}
