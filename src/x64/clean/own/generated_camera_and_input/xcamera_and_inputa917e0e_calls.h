// xcamera_and_inputa917e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa917e0e_types.h"

namespace game::xcamera_and_inputa917e0e {
constexpr u32 kTable_InputActionListener = game::exe::var::rdata::rdata_D5B610;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_fastRelease = game::exe::var::text::fastRelease;   // "fastRelease"
constexpr u32 kText_holdPress = game::exe::var::text::holdPress;   // "holdPress"
inline s32& g_F8BBF8 = global<s32>(game::exe::var::input::manager);
namespace exe {
inline s32 function_A90D00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A90D00, game::exe::fn::other::fn_A90D00, self, {a1, a2, a3, a4, a5}); }
inline s32 InputAction_RebindDeviceReferences(Word self) { return callVia<s32>(k3_00A91E80, game::exe::fn::camera::BSP_InputAction_RebindDeviceReferences, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004685A0, game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004685A0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, game::exe::fn::shared::fn_4F60E0, self, {a1}); }
}
}
