// xshared7416b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared7416b0e_types.h"

namespace game::xshared7416b0e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CFF2BC;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CFF354;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_CFFD18;   // table of functions
constexpr u32 kTable_VehicleClass = game::exe::var::rdata::rdata_CFF378;   // table of functions
constexpr u32 kTable_VehicleClass_ = game::exe::var::rdata::rdata_CFF7CC;   // table of functions
constexpr u32 kTable_VehicleClass__ = game::exe::var::rdata::rdata_CFF7C8;   // table of functions
constexpr u32 kText_t = game::exe::var::rdata::rdata_CFF358;   // "`>t"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 SessionMessage_LANDCONVOY_CREATE_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00741A40, game::exe::fn::network::BSP_SessionMessage_LANDCONVOY_CREATE_Construct, self, {a1, a2}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00766FC0, game::exe::fn::other::BSP_NetEntityCreateMessage_Construct, self, {a1, a2, a3, a4}); }
inline s32 NetEntityCreateMessage_Read(Word self, Word a1) { return callVia<s32>(k3_00767E30, game::exe::fn::other::BSP_NetEntityCreateMessage_Read, self, {a1}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 UnitVehicleBase_Destruct(Word self) { return callVia<s32>(k3_0081F3A0, game::exe::fn::unitLife::destructShip, self); }
inline s32 DamageableClass_ConstructBase(Word self) { return callVia<s32>(k3_0087C640, game::exe::fn::deviceClass::construct, self); }
inline bool Unit_HandleMessage(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::ship::handleMessage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
}
}
