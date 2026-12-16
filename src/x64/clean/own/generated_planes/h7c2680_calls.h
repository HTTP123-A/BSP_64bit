#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7c2680_types.h"

namespace game::h7c2680 {
constexpr u32 kTable_SessionMessage = game::exe::var::planes::sharesMessage;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_pyv = game::exe::var::text::pyv;   // "pyv"
namespace exe {
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 SessionMessage_PLANE_CREATE_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_007BD3E0, game::exe::fn::planes::BSP_SessionMessage_PLANE_CREATE_Construct, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 PlaneSquadron_MemberIndexOf(Word self, Word a1) { return callVia<s32>(k3_007ED160, game::exe::fn::planes::BSP_PlaneSquadron_MemberIndexOf, self, {a1}); }
}
}
