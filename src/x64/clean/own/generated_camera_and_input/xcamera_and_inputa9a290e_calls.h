// xcamera_and_inputa9a290e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa9a290e_types.h"

namespace game::xcamera_and_inputa9a290e {
constexpr u32 kImport_GetDoubleClickTime = 0xCE2308;   // import
constexpr u32 kImport_GetSystemMetrics = 0xCE230C;   // import
constexpr u32 kTable_KeyboardInputDevice = 0xD5B904;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_MouseInputDevice = 0xD5B8B0;   // table of functions
constexpr u32 kTable_XInputDevice = 0xD5BB48;   // table of functions
constexpr u32 kText_Unknown = 0xD1CEE8;   // "Unknown"
inline s32* const table_E12EB0 = &global<s32>(0xE12EB0);
inline u16* const table_E12F40 = &global<u16>(0xE12F40);
inline s32* const table_E12F60 = &global<s32>(0xE12F60);
inline Ref<Platform>& g_109CF04 = global<Ref<Platform>>(0x109CF04);
namespace exe {
inline s32 GamepadForce_DestroyState(Word self) { return call<s32>(0xA95A80, self); }
inline s32 GamepadInputDevice_Initialize_Provisional(Word self) { return callVia<s32>(k3_00A95D70, 0xA95D70, self); }
inline s32 CG_adjustor_thunk(Word self) { return call<s32>(0xA95E60, self); }
inline s32 KeyboardInputDevice_InitializeState_Provisional(Word self) { return callVia<s32>(k3_00A962F0, 0xA962F0, self); }
inline s32 Platform_GetWindow_Provisional(Word self) { return call<s32>(0xBEC230, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
