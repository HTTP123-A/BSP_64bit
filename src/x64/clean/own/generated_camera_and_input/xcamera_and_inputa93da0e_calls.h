// xcamera_and_inputa93da0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa93da0e_types.h"

namespace game::xcamera_and_inputa93da0e {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_D5B638;   // table of functions
constexpr u32 kTable_InputActionOwner = game::exe::var::rdata::rdata_D5B630;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline u8& g_E12F2C = global<u8>(game::exe::var::input::shakesPads);
inline Ref<Object_9>& g_F8BBF4 = global<Ref<Object_9>>(game::exe::var::inputDevices);
inline s32& g_F8BBF8 = global<s32>(game::exe::var::input::manager);
namespace exe {
inline s32 NativeInputActionVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00A93C10, game::exe::fn::camera::BSP_NativeInputActionVector_Resize, self, {a1}); }
inline s32 GamepadForce_RefreshChannel(Word self, Word a1) { return callVia<s32>(k3_00A949A0, game::exe::fn::camera::BSP_GamepadForce_RefreshChannel, self, {a1}); }
inline s32 function_A94AB0(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A94AB0, game::exe::fn::camera_and_input::fn_A94AB0, self, {a1, a2}); }
inline s32 STL_tree_erase(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A94E90, game::exe::fn::input::eraseShake, self, {a1, a2, a3}); }
inline bool GamepadForce_RemoveRequest(Word self, Word a1) { return callVia<bool>(k3_00A95410, game::exe::fn::camera::BSP_GamepadForce_RemoveRequest, self, {a1}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeDwordVector_Resize(Word self, Word a1) { return callVia<s32>(k3_0086A430, game::exe::fn::other::BSP_NativeDwordVector_Resize_0086A430, self, {a1}); }
}
}
