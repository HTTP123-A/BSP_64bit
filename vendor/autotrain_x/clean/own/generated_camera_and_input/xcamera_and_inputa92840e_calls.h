// xcamera_and_inputa92840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xcamera_and_inputa92840e_types.h"

namespace game::xcamera_and_inputa92840e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_InputActionListener = 0xD5B610;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
namespace exe {
inline s32 InputAction_ApplyModifierName(Word self, Word a1) { return call<s32>(0xA926F0, self, {a1}); }
inline Object_13* NativeInputModifierVector_Assign(Word self, Word a1) { return call<Object_13*>(0xA92EE0, self, {a1}); }
inline s32 InputBinding_Destruct(Word self) { return call<s32>(0xA93070, self); }
inline InputBinding* InputBinding_CopyConstruct(Word self, Word a1) { return call<InputBinding*>(0xA93100, self, {a1}); }
inline s32 InputBindingVector_Reserve(Word self, Word a1) { return call<s32>(0xA93220, self, {a1}); }
inline InputBinding* InputBinding_ConstructFromDescriptor(Word self, Word a1, Word a2, Word a3, Word a4) { return call<InputBinding*>(0xA93350, self, {a1, a2, a3, a4}); }
inline s32 NativeInputBindingVector_AppendCopy(Word self, Word a1) { return call<s32>(0xA93440, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeInputModifierVector_Reserve(Word self, Word a1) { return call<s32>(0x696DE0, self, {a1}); }
inline s32 NativeInputModifierVector_Resize(Word self, Word a1) { return call<s32>(0x697220, self, {a1}); }
}
}
