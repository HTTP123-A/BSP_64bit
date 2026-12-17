// xcamera_and_input4bf010e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input4bf010e_types.h"

namespace game::xcamera_and_input4bf010e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 InputManager_GetContextLevel(Word self, Word a1) { return callVia<s32>(k3_00A92290, game::exe::fn::camera::BSP_InputManager_GetContextLevel, self, {a1}); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A933F0, game::exe::fn::input::setContext, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline u32 function_4B4C50(Word self) { return callVia<u32>(k3_004B4C50, game::exe::fn::camera_and_input::fn_4B4C50, self); }
inline Object_1* function_4B86E0(Word self) { return callVia<Object_1*>(k3_004B86E0, game::exe::fn::other::fn_4B86E0, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline Object_1* function_4BF010(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_1*>(k3_004BF010, game::exe::fn::camera_and_input::fn_4BF010, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4C2F80(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C2F80, game::exe::fn::other::fn_4C2F80, 0, {a1, a2, a3}); }
inline s32 function_4C5620(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C5620, game::exe::fn::camera_and_input::fn_4C5620, 0, {a1, a2, a3}); }
inline Object_1* function_4C8450(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_004C8450, game::exe::fn::other::fn_4C8450, self, {a1, a2, a3}); }
inline Object_9* function_4C8630(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_9*>(k3_004C8630, game::exe::fn::camera_and_input::fn_4C8630, self, {a1, a2, a3, a4, a5}); }
inline Object_1* function_4C8D50(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_004C8D50, game::exe::fn::other::fn_4C8D50, self, {a1, a2, a3}); }
inline s32 function_4CEED0() { return callVia<s32>(k3_004CEED0, game::exe::fn::camera_and_input::fn_4CEED0, 0); }
}
}
