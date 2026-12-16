#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7593d0_types.h"

namespace game::h7593d0 {
constexpr u32 kText_airBase = 0xCF88BC;   // "_airBase"
constexpr u32 kText_elevator_2 = 0xD01890;   // "elevator_2"
constexpr u32 kText_motherShip = 0xD01884;   // "_motherShip"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 Node_GetLocalMatrix(Word self) { return call<s32>(0xB6DB60, self); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline s32 AirOpsBlock_ForwardToTraffic08(Word self, Word a1) { return call<s32>(0x6BA670, self, {a1}); }
inline s32 function_6BA690(Word self, Word a1) { return callVia<s32>(k3_006BA690, 0x6BA690, self, {a1}); }
inline s32 AirOpsBlock_ReadTrafficTable(Word self, Word a1) { return callVia<s32>(k3_006BEF30, 0x6BEF30, self, {a1}); }
inline s32 AirOpsBlock_CreateHolder(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C0D20, 0x6C0D20, self, {a1, a2, a3}); }
inline s32 AirOps_LoadFromScene(Word self, Word a1) { return call<s32>(0x6CADD0, self, {a1}); }
inline s32 MotherShipSite_Create(Word self) { return callVia<s32>(k3_006D0A10, 0x6D0A10, self); }
inline Node* Model_FindNoteNode(Word self, Word a1) { return call<Node*>(0x71AD50, self, {a1}); }
inline s32 UnitInstance_SEntityInit(Word self) { return call<s32>(0x822C20, self); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
}
}
