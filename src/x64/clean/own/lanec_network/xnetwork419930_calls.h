#pragma once
#include "../lanec_shared_layouts/xlayout419930_calls.h"

namespace game::xlayout419930::exe {
inline Object_39* STL_ParticipantPairList_AllocateNode(Word a1, Word a2, Word a3) { return callVia<Object_39*>(k3_004C3700, game::exe::fn::other::STL_ParticipantPairList_AllocateNode, 0, {a1, a2, a3}); }
inline s32 STL_ParticipantPairList_GrowCountChecked(Word self, Word a1) { return callVia<s32>(k3_004CE990, game::exe::fn::other::STL_ParticipantPairList_GrowCountChecked, self, {a1}); }
inline s32 STL_ParticipantPairList_InsertCopiesBefore(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D0D50, game::exe::fn::other::STL_ParticipantPairList_InsertCopiesBefore, self, {a1, a2, a3, a4}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
}
