// xnetwork6cd6c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork6cd6c0e_types.h"

namespace game::xnetwork6cd6c0e {
constexpr u32 kTable_BSP = 0xCF8B54;   // table of functions
constexpr u32 kTable_BSP_ = 0xCF8B7C;   // table of functions
constexpr u32 kTable_MotherShip = 0xCF8B40;   // table of functions
constexpr u32 kTable_MotherShip_ = 0xCF8B68;   // table of functions
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 UnitHandle_Resolve20(Word self) { return callVia<s32>(k3_006BDBF0, 0x6BDBF0, self); }
inline s32 AirOps_ApplySlotSetup(Word self, Word a1) { return call<s32>(0x6C47F0, self, {a1}); }
inline s32 AirOps_LaunchStart(Word self, Word a1, Word a2) { return call<s32>(0x6C7490, self, {a1, a2}); }
inline s32 AirOps_ApplySlotRecordMessage84(Word self, Word a1) { return call<s32>(0x6C83B0, self, {a1}); }
inline s32 AirOps_LaunchSlotMessage83(Word self, Word a1, Word a2) { return callVia<s32>(k3_006CA8E0, 0x6CA8E0, self, {a1, a2}); }
inline s32 AirOps_SlotOrderMessage82(Word self, Word a1) { return callVia<s32>(k3_006CD160, 0x6CD160, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 VehicleClass_GetOrCreateThunk(Word self) { return call<s32>(0x7B8A80, self); }
inline Object_11* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_11*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
