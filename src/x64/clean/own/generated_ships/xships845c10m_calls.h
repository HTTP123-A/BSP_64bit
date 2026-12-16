// xships845c10m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships845c10m_types.h"

namespace game::xships845c10m {
constexpr u32 kText_classID = 0xCF86E0;   // "classID"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_equIdx = 0xD0B6B8;   // "equIdx"
constexpr u32 kText_gameUnit = 0xCF8E4C;   // "gameUnit"
constexpr u32 kText_hangarIndex = 0xD0B6AC;   // "hangarIndex"
constexpr u32 kText_hangarVec = 0xD0B6D0;   // "hangarVec"
constexpr u32 kText_nameIdx = 0xD0B6DC;   // "nameIdx"
constexpr u32 kText_nameVecSize = 0xD0B6F0;   // "nameVecSize"
constexpr u32 kText_nameVec_d = 0xD0B6E4;   // "nameVec%d"
constexpr u32 kText_num = 0xD0B6FC;   // "num"
constexpr u32 kText_object = 0xD0B6C8;   // "object"
constexpr u32 kText_path = 0xD099C0;   // "path"
constexpr u32 kText_shipyard = 0xD0B70C;   // "_shipyard"
constexpr u32 kText_slotVec = 0xD0B6C0;   // "slotVec"
constexpr u32 kText_state = 0xCE7324;   // "state"
constexpr u32 kText_stockVec = 0xD0B700;   // "stockVec"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 WeaponDirector_VisitProperties(Word self, Word a1) { return call<s32>(0x8360C0, self, {a1}); }
template <class... A> s32 FormatToBuffer16(A... a) { return callVia<s32>(k3_00843000, 0x843000, 0, {Word(a)...}); }
inline s32 VehicleUnit_LoadArchiveCommon(Word self, Word a1) { return call<s32>(0x95BB10, self, {a1}); }
}
}
