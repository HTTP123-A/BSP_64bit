// xmission4b54f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4b54f0e_types.h"

namespace game::xmission4b54f0e {
constexpr u32 kImport_CloseHandle = game::exe::var::imports::closeHandle;   // import
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
inline u8& g_E1AE75 = global<u8>(game::exe::var::menu::quitAnswerValue);
inline Ref<Object_26>& g_F8A2FC = global<Ref<Object_26>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<Object_24>& g_109CF04 = global<Ref<Object_24>>(game::exe::var::application);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 function_A4D3F2(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D3F2, game::exe::fn::network::fn_A4D3F2, 0, {a1, a2, a3}); }
inline s32 function_A4D3F8(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D3F8, game::exe::fn::mission::fn_A4D3F8, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D3FE(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D3FE, game::exe::fn::mission::fn_A4D3FE, 0, {a1, a2, a3, a4, a5}); }
inline s32 strcmp(Word a1, Word a2) { return callVia<s32>(k3_00C05920, game::exe::fn::other::strcmp, 0, {a1, a2}); }
inline s32 Game_CountActiveParticipantsBySide(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BB770, game::exe::fn::other::BSP_Game_CountActiveParticipantsBySide, self, {a1, a2}); }
}
}
