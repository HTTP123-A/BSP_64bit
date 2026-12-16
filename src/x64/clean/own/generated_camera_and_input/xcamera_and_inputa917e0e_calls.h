// xcamera_and_inputa917e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa917e0e_types.h"

namespace game::xcamera_and_inputa917e0e {
constexpr u32 kTable_InputActionListener = 0xD5B610;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_fastRelease = 0xD5B624;   // "fastRelease"
constexpr u32 kText_holdPress = 0xD5B618;   // "holdPress"
inline s32& g_F8BBF8 = global<s32>(0xF8BBF8);
namespace exe {
inline s32 function_A90D00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA90D00, self, {a1, a2, a3, a4, a5}); }
inline s32 InputAction_RebindDeviceReferences(Word self) { return call<s32>(0xA91E80, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4685A0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, 0x4F60E0, self, {a1}); }
}
}
