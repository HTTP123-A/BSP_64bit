#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h66df30_types.h"

namespace game::h66df30 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Interface>& g_E198C4 = global<Ref<Interface>>(0xE198C4);
namespace exe {
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline ListNode* function_59FD60() { return call<ListNode*>(0x59FD60, 0); }
inline ListNode* function_5A0650(Word a1, Word a2, Word a3) { return call<ListNode*>(0x5A0650, 0, {a1, a2, a3}); }
inline s32 function_5A5880(Word self, Word a1) { return call<s32>(0x5A5880, self, {a1}); }
inline s32 function_663190(Word self, Word a1) { return call<s32>(0x663190, self, {a1}); }
inline s32 STL_List_ClearNested(Word self) { return call<s32>(0x665210, self); }
inline s32 function_665D20(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00665D20, 0x665D20, self, {a1, a2, a3, a4, a5}); }
inline SiteNode* function_66AFA0(Word a1, Word a2, Word a3) { return callVia<SiteNode*>(k3_0066AFA0, 0x66AFA0, 0, {a1, a2, a3}); }
}
}
