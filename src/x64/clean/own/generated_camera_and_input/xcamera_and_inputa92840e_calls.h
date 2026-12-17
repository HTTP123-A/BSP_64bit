// xcamera_and_inputa92840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa92840e_types.h"

namespace game::xcamera_and_inputa92840e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_InputActionListener = game::exe::var::rdata::rdata_D5B610;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
namespace exe {
inline s32 InputAction_ApplyModifierName(Word self, Word a1) { return callVia<s32>(k3_00A926F0, game::exe::fn::camera::BSP_InputAction_ApplyModifierName, self, {a1}); }
inline Object_13* NativeInputModifierVector_Assign(Word self, Word a1) { return callVia<Object_13*>(k3_00A92EE0, game::exe::fn::camera::BSP_NativeInputModifierVector_Assign, self, {a1}); }
inline s32 InputBinding_Destruct(Word self) { return callVia<s32>(k3_00A93070, game::exe::fn::binding::end, self); }
inline InputBinding* InputBinding_CopyConstruct(Word self, Word a1) { return callVia<InputBinding*>(k3_00A93100, game::exe::fn::binding::copy, self, {a1}); }
inline s32 InputBindingVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A93220, game::exe::fn::binding::reserve, self, {a1}); }
inline InputBinding* InputBinding_ConstructFromDescriptor(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<InputBinding*>(k3_00A93350, game::exe::fn::camera::BSP_InputBinding_ConstructFromDescriptor, self, {a1, a2, a3, a4}); }
inline s32 NativeInputBindingVector_AppendCopy(Word self, Word a1) { return callVia<s32>(k3_00A93440, game::exe::fn::camera::BSP_NativeInputBindingVector_AppendCopy, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeInputModifierVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00696DE0, game::exe::fn::camera::BSP_NativeInputModifierVector_Reserve, self, {a1}); }
inline s32 NativeInputModifierVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00697220, game::exe::fn::camera::BSP_NativeInputModifierVector_Resize, self, {a1}); }
}
}
