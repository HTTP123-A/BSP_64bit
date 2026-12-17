#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6888e0_types.h"

namespace game::h6888e0 {
constexpr u32 kTable_MultiMenu = game::exe::var::rdata::rdata_CF7820;   // table of functions
inline s32& g_E198B4 = global<s32>(game::exe::var::menus::network);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline s32 FrontEndManager_DestroyBase(Word self) { return callVia<s32>(k3_00684FA0, game::exe::fn::menu::endManager, self); }
inline s32 ScreenList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00686C20, game::exe::fn::other::fn_686C20, self, {a1}); }
}
}
