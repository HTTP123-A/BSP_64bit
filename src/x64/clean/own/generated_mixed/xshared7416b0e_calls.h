// xshared7416b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared7416b0e_types.h"

namespace game::xshared7416b0e {
constexpr u32 kTable_SessionMessage = 0xCFF2BC;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xCFF354;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xCFFD18;   // table of functions
constexpr u32 kTable_VehicleClass = 0xCFF378;   // table of functions
constexpr u32 kTable_VehicleClass_ = 0xCFF7CC;   // table of functions
constexpr u32 kTable_VehicleClass__ = 0xCFF7C8;   // table of functions
constexpr u32 kText_t = 0xCFF358;   // "`>t"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 SessionMessage_LANDCONVOY_CREATE_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00741A40, 0x741A40, self, {a1, a2}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x766FC0, self, {a1, a2, a3, a4}); }
inline s32 NetEntityCreateMessage_Read(Word self, Word a1) { return call<s32>(0x767E30, self, {a1}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 UnitVehicleBase_Destruct(Word self) { return call<s32>(0x81F3A0, self); }
inline s32 DamageableClass_ConstructBase(Word self) { return callVia<s32>(k3_0087C640, 0x87C640, self); }
inline bool Unit_HandleMessage(Word self, Word ebx_, Word a1) { return callWith<bool>(0x95ABE0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
}
}
