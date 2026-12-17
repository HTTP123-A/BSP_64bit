#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7593d0_types.h"

namespace game::h7593d0 {
constexpr u32 kText_airBase = game::exe::var::text::airBase;   // "_airBase"
constexpr u32 kText_elevator_2 = game::exe::var::text::elevator_2;   // "elevator_2"
constexpr u32 kText_motherShip = game::exe::var::text::motherShip;   // "_motherShip"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 Node_GetLocalMatrix(Word self) { return callVia<s32>(k3_00B6DB60, game::exe::fn::ship::movePeriscope, self); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline s32 AirOpsBlock_ForwardToTraffic08(Word self, Word a1) { return callVia<s32>(k3_006BA670, game::exe::fn::ship::stepAirBase, self, {a1}); }
inline s32 function_6BA690(Word self, Word a1) { return callVia<s32>(k3_006BA690, game::exe::fn::other::fn_6BA690, self, {a1}); }
inline s32 AirOpsBlock_ReadTrafficTable(Word self, Word a1) { return callVia<s32>(k3_006BEF30, game::exe::fn::other::BSP_AirOpsBlock_ReadTrafficTable, self, {a1}); }
inline s32 AirOpsBlock_CreateHolder(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C0D20, game::exe::fn::other::BSP_AirOpsBlock_CreateHolder, self, {a1, a2, a3}); }
inline s32 AirOps_LoadFromScene(Word self, Word a1) { return callVia<s32>(k3_006CADD0, game::exe::fn::other::BSP_AirOps_LoadFromScene, self, {a1}); }
inline s32 MotherShipSite_Create(Word self) { return callVia<s32>(k3_006D0A10, game::exe::fn::ships::BSP_MotherShipSite_Create, self); }
inline Node* Model_FindNoteNode(Word self, Word a1) { return callVia<Node*>(k3_0071AD50, game::exe::fn::node::find, self, {a1}); }
inline s32 UnitInstance_SEntityInit(Word self) { return callVia<s32>(k3_00822C20, game::exe::fn::ship::init, self); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
}
}
