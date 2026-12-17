// xmenu4faa90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4faa90e_types.h"

namespace game::xmenu4faa90e {
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<Object_18>& g_E198AC = global<Ref<Object_18>>(game::exe::var::menus::main);
namespace exe {
inline s32 function_A9CA00(Word self) { return callVia<s32>(k3_00A9CA00, game::exe::fn::other::fn_A9CA00, self); }
inline s32 GUI_SetStateTextureAndUV(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB2690, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, self, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 TacticalLibraryScreen_ResetOrderState(Word self) { return callVia<s32>(k3_004F8FA0, game::exe::fn::tacticalLibraryScreen::resetOrderState, self); }
inline u32 function_4F92E0(Word self) { return callVia<u32>(k3_004F92E0, game::exe::fn::other::fn_4F92E0, self); }
inline s32 Session_SendPlayerUnlockUnit(Word self, Word a1, Word a2) { return callVia<s32>(k3_004FADC0, game::exe::fn::network::BSP_Session_SendPlayerUnlockUnit, self, {a1, a2}); }
inline Object_10* TacticalLibrary_FindEntryById(Word self, Word a1) { return callVia<Object_10*>(k3_004FB090, game::exe::fn::other::BSP_TacticalLibrary_FindEntryById, self, {a1}); }
inline Object_16* TacticalLibrary_FindEntryByName(Word self, Word a1) { return callVia<Object_16*>(k3_004FBF70, game::exe::fn::other::BSP_TacticalLibrary_FindEntryByName, self, {a1}); }
inline bool Profile_IsUnlockSatisfied(Word self, Word a1) { return callVia<bool>(k3_007FC4C0, game::exe::fn::profile::isUnlockSatisfied, self, {a1}); }
}
}
