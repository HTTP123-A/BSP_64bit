// xcamera_and_inputa9a290e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa9a290e_types.h"

namespace game::xcamera_and_inputa9a290e {
constexpr u32 kImport_GetDoubleClickTime = game::exe::var::imports::getDoubleClickTime;   // import
constexpr u32 kImport_GetSystemMetrics = game::exe::var::imports::getSystemMetrics;   // import
constexpr u32 kTable_KeyboardInputDevice = game::exe::var::rdata::rdata_D5B904;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_MouseInputDevice = game::exe::var::rdata::rdata_D5B8B0;   // table of functions
constexpr u32 kTable_XInputDevice = game::exe::var::rdata::rdata_D5BB48;   // table of functions
constexpr u32 kText_Unknown = game::exe::var::text::Unknown;   // "Unknown"
inline s32* const table_E12EB0 = &global<s32>(game::exe::var::data::data_E12EB0);
inline u16* const table_E12F40 = &global<u16>(game::exe::var::data::data_E12F40);
inline s32* const table_E12F60 = &global<s32>(game::exe::var::data::data_E12F60);
inline Ref<Platform>& g_109CF04 = global<Ref<Platform>>(game::exe::var::application);
namespace exe {
inline s32 GamepadForce_DestroyState(Word self) { return callVia<s32>(k3_00A95A80, game::exe::fn::camera::BSP_GamepadForce_DestroyState, self); }
inline s32 GamepadInputDevice_Initialize_Provisional(Word self) { return callVia<s32>(k3_00A95D70, game::exe::fn::camera::BSP_GamepadInputDevice_Initialize_Provisional, self); }
inline s32 CG_adjustor_thunk(Word self) { return callVia<s32>(k3_00A95E60, game::exe::fn::other::CG_adjustor_thunk_00a95e60, self); }
inline s32 KeyboardInputDevice_InitializeState_Provisional(Word self) { return callVia<s32>(k3_00A962F0, game::exe::fn::camera::BSP_KeyboardInputDevice_InitializeState_Provisio, self); }
inline s32 Platform_GetWindow_Provisional(Word self) { return callVia<s32>(k3_00BEC230, game::exe::fn::application::window, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
