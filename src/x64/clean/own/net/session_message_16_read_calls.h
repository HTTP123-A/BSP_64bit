#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "session_message_16_read_types.h"

namespace game::net_session_message_16_read {

namespace exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 SmoothedRemainderTriplet_Update(Word self, Word a1, Word a2) { return callVia<s32>(k3_007862C0, game::exe::fn::other::BSP_SmoothedRemainderTriplet_Update, self, {a1, a2}); }
}
}
