// xmenu6529c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu6529c0e_types.h"

namespace game::xmenu6529c0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline Object_18* GuiWidget_GetSize(Word self) { return call<Object_18*>(game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetLocalPosition(Word self) { return call<Vec3*>(game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
}
}
