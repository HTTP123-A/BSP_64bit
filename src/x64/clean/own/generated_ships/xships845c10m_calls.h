// xships845c10m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships845c10m_types.h"

namespace game::xships845c10m {
constexpr u32 kText_classID = game::exe::var::text::classID;   // "classID"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_equIdx = game::exe::var::text::equIdx;   // "equIdx"
constexpr u32 kText_gameUnit = game::exe::var::text::gameUnit;   // "gameUnit"
constexpr u32 kText_hangarIndex = game::exe::var::text::hangarIndex;   // "hangarIndex"
constexpr u32 kText_hangarVec = game::exe::var::text::hangarVec;   // "hangarVec"
constexpr u32 kText_nameIdx = game::exe::var::text::nameIdx;   // "nameIdx"
constexpr u32 kText_nameVecSize = game::exe::var::text::nameVecSize;   // "nameVecSize"
constexpr u32 kText_nameVec_d = game::exe::var::text::nameVec_d;   // "nameVec%d"
constexpr u32 kText_num = game::exe::var::text::num_D0B6FC;   // "num"
constexpr u32 kText_object = game::exe::var::text::object;   // "object"
constexpr u32 kText_path = game::exe::var::text::path;   // "path"
constexpr u32 kText_shipyard = game::exe::var::text::shipyard;   // "_shipyard"
constexpr u32 kText_slotVec = game::exe::var::text::slotVec;   // "slotVec"
constexpr u32 kText_state = game::exe::var::text::state;   // "state"
constexpr u32 kText_stockVec = game::exe::var::text::stockVec;   // "stockVec"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 WeaponDirector_VisitProperties(Word self, Word a1) { return callVia<s32>(k3_008360C0, game::exe::fn::weapons::BSP_WeaponDirector_VisitProperties, self, {a1}); }
template <class... A> s32 FormatToBuffer16(A... a) { return callVia<s32>(k3_00843000, game::exe::fn::other::BSP_FormatToBuffer16, 0, {Word(a)...}); }
inline s32 VehicleUnit_LoadArchiveCommon(Word self, Word a1) { return callVia<s32>(k3_0095BB10, game::exe::fn::files::BSP_VehicleUnit_LoadArchiveCommon, self, {a1}); }
}
}
