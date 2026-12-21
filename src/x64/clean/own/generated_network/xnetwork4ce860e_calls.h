#pragma once
#include "../generated_shared_layouts/xlayout4ce860e_calls.h"

namespace game::xlayout4ce860e::exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadQword(Word self, Word a1) { return callVia<s32>(k3_00428E90, game::exe::fn::other::BSP_BitCursor_ReadQword, self, {a1}); }
inline s32 function_4B8B00(Word self) { return callVia<s32>(k3_004B8B00, game::exe::fn::network::fn_4B8B00, self); }
inline Object_22* function_4C6090(Word a1, Word a2, Word a3) { return callVia<Object_22*>(k3_004C6090, game::exe::fn::network::fn_4C6090, 0, {a1, a2, a3}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, game::exe::fn::session::setCinematic, self, {a1, a2, a3}); }
inline s32 function_4CF790() { return callVia<s32>(k3_004CF790, game::exe::fn::network::fn_4CF790, 0); }
inline s32 function_4CF800(Word self, Word a1) { return callVia<s32>(k3_004CF800, game::exe::fn::other::fn_4CF800, self, {a1}); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, self); }
}
