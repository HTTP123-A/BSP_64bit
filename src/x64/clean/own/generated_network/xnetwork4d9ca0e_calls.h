#pragma once
#include "../generated_shared_layouts/xlayout4d9ca0e_calls.h"

namespace game::xlayout4d9ca0e::exe {
inline s32 function_A4C2C0() { return callVia<s32>(k3_00A4C2C0, game::exe::fn::network::fn_A4C2C0, 0); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 function_4C1710(Word self) { return callVia<s32>(k3_004C1710, game::exe::fn::menu::soundAnswerCall2, self); }
inline s32 Game_DrainStateRequests(Word self) { return callVia<s32>(k3_004C88A0, game::exe::fn::other::BSP_Game_DrainStateRequests, self); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline s32 Game_TeardownSessionState(Word self) { return callVia<s32>(k3_004DA780, game::exe::fn::network::BSP_Game_TeardownSessionState, self); }
inline s32 STL_LocalisedEntryVector_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22, Word a23, Word a24, Word a25) { return callVia<s32>(k3_004DC2C0, game::exe::fn::other::STL_LocalisedEntryVector_Resize_004dc2c0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_ReceivePlayerUnlockUnit(Word self, Word a1) { return callVia<s32>(k3_0076CB30, game::exe::fn::network::BSP_Session_ReceivePlayerUnlockUnit, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
}
