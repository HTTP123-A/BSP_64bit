#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "support_sites_build_with_icons_types.h"

namespace game::mission_support_sites_build_with_icons {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Interface>& g_E198C4 = global<Ref<Interface>>(game::exe::var::view);
namespace exe {
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline ListNode* function_59FD60() { return callVia<ListNode*>(k3_0059FD60, game::exe::fn::other::fn_59FD60, 0); }
inline ListNode* function_5A0650(Word a1, Word a2, Word a3) { return callVia<ListNode*>(k3_005A0650, game::exe::fn::scene::fn_5A0650, 0, {a1, a2, a3}); }
inline s32 function_5A5880(Word self, Word a1) { return callVia<s32>(k3_005A5880, game::exe::fn::other::fn_5A5880, self, {a1}); }
inline s32 function_663190(Word self, Word a1) { return callVia<s32>(k3_00663190, game::exe::fn::other::fn_663190, self, {a1}); }
inline s32 STL_List_ClearNested(Word self) { return callVia<s32>(k3_00665210, game::exe::fn::other::STL_List_ClearNested_00665210, self); }
inline s32 function_665D20(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00665D20, game::exe::fn::menu::fn_665D20, self, {a1, a2, a3, a4, a5}); }
inline SiteNode* function_66AFA0(Word a1, Word a2, Word a3) { return callVia<SiteNode*>(k3_0066AFA0, game::exe::fn::mission::fn_66AFA0, 0, {a1, a2, a3}); }
}
}
