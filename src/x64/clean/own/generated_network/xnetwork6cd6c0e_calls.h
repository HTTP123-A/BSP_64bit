// xnetwork6cd6c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork6cd6c0e_types.h"

namespace game::xnetwork6cd6c0e {
constexpr u32 kTable_BSP = game::exe::vtable::RunwayIsMendedNote;   // table of functions
constexpr u32 kTable_BSP_ = game::exe::vtable::HangarIsMendedNote;   // table of functions
constexpr u32 kTable_MotherShip = game::exe::vtable::RunwayBreaksNote;   // table of functions
constexpr u32 kTable_MotherShip_ = game::exe::vtable::HangarBreaksNote;   // table of functions
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 UnitHandle_Resolve20(Word self) { return callVia<s32>(k3_006BDBF0, game::exe::fn::other::BSP_UnitHandle_Resolve20_006bdbf0, self); }
inline s32 AirOps_ApplySlotSetup(Word self, Word a1) { return callVia<s32>(k3_006C47F0, game::exe::fn::other::BSP_AirOps_ApplySlotSetup, self, {a1}); }
inline s32 AirOps_LaunchStart(Word self, Word a1, Word a2) { return callVia<s32>(k3_006C7490, game::exe::fn::planes::startSlot, self, {a1, a2}); }
inline s32 AirOps_ApplySlotRecordMessage84(Word self, Word a1) { return callVia<s32>(k3_006C83B0, game::exe::fn::other::BSP_AirOps_ApplySlotRecordMessage84, self, {a1}); }
inline s32 AirOps_LaunchSlotMessage83(Word self, Word a1, Word a2) { return callVia<s32>(k3_006CA8E0, game::exe::fn::other::BSP_AirOps_LaunchSlotMessage83, self, {a1, a2}); }
inline s32 AirOps_SlotOrderMessage82(Word self, Word a1) { return callVia<s32>(k3_006CD160, game::exe::fn::other::BSP_AirOps_SlotOrderMessage82, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 VehicleClass_GetOrCreateThunk(Word self) { return callVia<s32>(k3_007B8A80, game::exe::fn::plane::classOf, self); }
inline Object_11* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_11*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
