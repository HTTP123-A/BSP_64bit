// xmission4b54f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4b54f0e_types.h"

namespace game::xmission4b54f0e {
constexpr u32 kImport_CloseHandle = 0xCE225C;   // import
inline s32& g_E198C4 = global<s32>(0xE198C4);
inline u8& g_E1AE75 = global<u8>(0xE1AE75);
inline Ref<Object_26>& g_F8A2FC = global<Ref<Object_26>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<Object_24>& g_109CF04 = global<Ref<Object_24>>(0x109CF04);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 function_A4D3F2(Word a1, Word a2, Word a3) { return call<s32>(0xA4D3F2, 0, {a1, a2, a3}); }
inline s32 function_A4D3F8(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D3F8, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D3FE(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D3FE, 0, {a1, a2, a3, a4, a5}); }
inline s32 strcmp(Word a1, Word a2) { return call<s32>(0xC05920, 0, {a1, a2}); }
inline s32 Game_CountActiveParticipantsBySide(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BB770, 0x4BB770, self, {a1, a2}); }
}
}
