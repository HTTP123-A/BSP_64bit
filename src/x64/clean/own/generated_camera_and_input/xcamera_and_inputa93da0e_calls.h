// xcamera_and_inputa93da0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa93da0e_types.h"

namespace game::xcamera_and_inputa93da0e {
constexpr u32 kTable_CG = 0xD5B638;   // table of functions
constexpr u32 kTable_InputActionOwner = 0xD5B630;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline u8& g_E12F2C = global<u8>(0xE12F2C);
inline Ref<Object_9>& g_F8BBF4 = global<Ref<Object_9>>(0xF8BBF4);
inline s32& g_F8BBF8 = global<s32>(0xF8BBF8);
namespace exe {
inline s32 NativeInputActionVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00A93C10, 0xA93C10, self, {a1}); }
inline s32 GamepadForce_RefreshChannel(Word self, Word a1) { return call<s32>(0xA949A0, self, {a1}); }
inline s32 function_A94AB0(Word self, Word a1, Word a2) { return call<s32>(0xA94AB0, self, {a1, a2}); }
inline s32 STL_tree_erase(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA94E90, self, {a1, a2, a3}); }
inline bool GamepadForce_RemoveRequest(Word self, Word a1) { return callVia<bool>(k3_00A95410, 0xA95410, self, {a1}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeDwordVector_Resize(Word self, Word a1) { return call<s32>(0x86A430, self, {a1}); }
}
}
