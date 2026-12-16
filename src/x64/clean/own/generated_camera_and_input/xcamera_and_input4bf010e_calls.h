// xcamera_and_input4bf010e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input4bf010e_types.h"

namespace game::xcamera_and_input4bf010e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 InputManager_GetContextLevel(Word self, Word a1) { return call<s32>(0xA92290, self, {a1}); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return call<s32>(0xA933F0, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline u32 function_4B4C50(Word self) { return call<u32>(0x4B4C50, self); }
inline Object_1* function_4B86E0(Word self) { return call<Object_1*>(0x4B86E0, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline Object_1* function_4BF010(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_1*>(k3_004BF010, 0x4BF010, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4C2F80(Word a1, Word a2, Word a3) { return call<s32>(0x4C2F80, 0, {a1, a2, a3}); }
inline s32 function_4C5620(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C5620, 0x4C5620, 0, {a1, a2, a3}); }
inline Object_1* function_4C8450(Word self, Word a1, Word a2, Word a3) { return call<Object_1*>(0x4C8450, self, {a1, a2, a3}); }
inline Object_9* function_4C8630(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_9*>(k3_004C8630, 0x4C8630, self, {a1, a2, a3, a4, a5}); }
inline Object_1* function_4C8D50(Word self, Word a1, Word a2, Word a3) { return call<Object_1*>(0x4C8D50, self, {a1, a2, a3}); }
inline s32 function_4CEED0() { return callVia<s32>(k3_004CEED0, 0x4CEED0, 0); }
}
}
