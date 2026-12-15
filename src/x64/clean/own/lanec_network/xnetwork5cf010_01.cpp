// xnetwork5cf010_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5cf010_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetwork5cf010 {
namespace {
// 5CF010
s32 function_5CF010(Object_1* self) {
    return self->field_4 + 8;
}

// 5CF8A0
Object_3* STL_ChatOverlayList_Erase(Object_2* self, Object_3* object, s32 arg2, Object_4* object2) {
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::STL_ChatOverlayList_DestroyNodeValue(&object2->field_8);
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// 5CF9B0
Object_7* STL_ChatHistoryList_Erase(Object_6* self, Object_7* object, s32 arg2, Object_8* object2) {
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::STL_ChatHistoryList_DestroyNodeValue(&object2->field_8);
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// 5CFA40
Object_10* STL_ChatOverlayList_BuyNode(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_10>(allocate(32u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* chatOverlayLine = &allocate2->field_8;
    if (chatOverlayLine) exe::ChatOverlayLine_CopyConstruct(chatOverlayLine, arg3);
    return allocate2;
}

// 5CFAE0
Object_12* STL_ChatHistoryList_BuyNode(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_12>(allocate(28u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* chatHistoryLine = &allocate2->field_8;
    if (chatHistoryLine) exe::ChatHistoryLine_CopyConstruct(chatHistoryLine, arg3);
    return allocate2;
}

// 5CFE50
bool MultiChatScreen_IsSelfManaged() {
    return true;
}

// 5D2000
void function_5D2000(u32, u32) {

}

// 5D2F60
s32 MultiErrorScreen_CollectChildren(MultiErrorScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_10);
}

// 5D2F70
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5D2F70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x5D2EB0u, 0x5D2F78u);  // MultiErrorScreen_Destruct_005d2eb0
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5D2F88;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x5D2F85u);  // _free
at5D2F88:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5D3430
void PromptResult_SetQuitFlag(PromptResult* self) {
    if (self == pointer<PromptResult>(0x1)) g_E1AE75 = addressOf(self);
}

// 5D3880
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5D3880(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x5D3710u, 0x5D3888u);  // HudPauseMultiScreen_Destroy
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5D3898;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x5D3895u);  // _free
at5D3898:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5D3990
s32 HudPauseMultiScreen_CollectChildren(HudPauseMultiScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->page);
}

// 5D4AF0
s32 function_5D4AF0(Object_17* self, s32 index) {
    const s32 value_4 = self->field_4;
    return self->field_4 + index * 36;
}

// 5DB000
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5DB000(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    esi = arg2;
    if (ebx == esi) goto at5DB040;
    wordC = edi;
    edi = arg3;
at5DB013:
    eax = memory<u32>(esi - 0x24);
    esi -= 0x24u;
    ecx = esi + 4;
    edi -= 0x24u;
    word10 = ecx;
    ecx = edi + 4;
    memory<u32>(edi) = eax;
    enter(c, entry - 0x10, 0x506C80u, 0x5DB02Au);  // StringVector_Assign
    edx = esi + 0x14;
    word10 = edx;
    ecx = edi + 0x14;
    enter(c, entry - 0x10, 0x506C80u, 0x5DB036u);  // StringVector_Assign
    if (esi != ebx) goto at5DB013;
    eax = edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
at5DB040:
    eax = arg3;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// 5DF010
// to be polished: plain form, because: argument nobody takes at 5DF038
void enter_5DF010(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    edx = arg3;
    wordC = ebx;
    ebx = arg1;
    word10 = esi;
    esi = arg2;
    word14 = edi;
    edi = arg3;
    setLow(eax, 0);
    part<u8>(word4, 0) = u8(u8(eax));
    ecx = word4;
    part<u8>(word8, 0) = u8(u8(eax));
    eax = word8;
    word18 = eax;
    word1C = ecx;
    word20 = edx;
    word24 = edi;
    word28 = esi;
    word2C = ebx;
    enter(c, entry - 0x2C, 0x5DB000u, 0x5DF043u);
    esi -= ebx;
    eax = 0x38E38E39u;
    { const int64_t product = int64_t(s32(eax)) * s32(esi); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    eax = eax + eax * 8;
    eax += eax;
    eax += eax;
    ecx = eax;
    eax = edi;
    edi = word14;
    esi = word10;
    eax -= ecx;
    ebx = wordC;
    c.esp = entry + 4; return;
}

// 5E10F0
s32 MultiGameLobbyScreen_CollectChildren(MultiGameLobbyScreen* self, s32 arg1) {
    exe::function_4D6790(arg1, &self->field_14);
    return exe::function_4D6790(arg1, &self->field_18);
}

// 5E11D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5E11D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x5E0DB0u, 0x5E11D8u);  // MultiGameLobbyScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5E11E8;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x5E11E5u);  // _free
at5E11E8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5E7140
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5E7140(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x5E70B0u, 0x5E7148u);  // MultiMainMenuScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5E7158;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x5E7155u);  // _free
at5E7158:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5EADA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5EADA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x5EABC0u, 0x5EADA8u);  // MultiModeSelectorScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5EADB8;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x5EADB5u);  // _free
at5EADB8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5ED5C0
void HudObjectivesScreen_Exit() {

}

// 5EDFE0
void HudObjectivesScreen_OnListboxActivateNoOp(u32, u32) {

}

// 5EDFF0
void HudObjectivesScreen_OnListboxSelectionChangedNoOp(u32, u32) {

}

// 5EE100
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5EE100(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x5EDF30u, 0x5EE108u);  // HudObjectivesScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5EE118;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x5EE115u);  // _free
at5EE118:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5EE510
s32 HudObjectivesScreen_CollectChildren(HudObjectivesScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_10);
}

x32::Rep rows[] = {
    {0x5CF010, "lanec_network", "function_5CF010", GAME_MEMBER(function_5CF010)},
    {0x5CF8A0, "lanec_network", "STL_ChatOverlayList_Erase", GAME_MEMBER(STL_ChatOverlayList_Erase)},
    {0x5CF9B0, "lanec_network", "STL_ChatHistoryList_Erase", GAME_MEMBER(STL_ChatHistoryList_Erase)},
    {0x5CFA40, "lanec_network", "STL_ChatOverlayList_BuyNode", GAME_STDCALL(STL_ChatOverlayList_BuyNode)},
    {0x5CFAE0, "lanec_network", "STL_ChatHistoryList_BuyNode", GAME_STDCALL(STL_ChatHistoryList_BuyNode)},
    {0x5CFE50, "lanec_network", "MultiChatScreen_IsSelfManaged", GAME_STDCALL(MultiChatScreen_IsSelfManaged)},
    {0x5D2000, "lanec_network", "function_5D2000", GAME_STDCALL(function_5D2000)},
    {0x5D2F60, "lanec_network", "MultiErrorScreen_CollectChildren", GAME_MEMBER(MultiErrorScreen_CollectChildren)},
    {0x5D2F70, "lanec_network", "sub_5D2F70", enter_5D2F70},
    {0x5D3430, "lanec_network", "PromptResult_SetQuitFlag", GAME_MEMBER(PromptResult_SetQuitFlag)},
    {0x5D3880, "lanec_network", "sub_5D3880", enter_5D3880},
    {0x5D3990, "lanec_network", "HudPauseMultiScreen_CollectChildren", GAME_MEMBER(HudPauseMultiScreen_CollectChildren)},
    {0x5D4AF0, "lanec_network", "function_5D4AF0", GAME_MEMBER(function_5D4AF0)},
    {0x5DB000, "lanec_network", "sub_5DB000", enter_5DB000},
    {0x5DF010, "lanec_network", "sub_5DF010", enter_5DF010},
    {0x5E10F0, "lanec_network", "MultiGameLobbyScreen_CollectChildren", GAME_MEMBER(MultiGameLobbyScreen_CollectChildren)},
    {0x5E11D0, "lanec_network", "sub_5E11D0", enter_5E11D0},
    {0x5E7140, "lanec_network", "sub_5E7140", enter_5E7140},
    {0x5EADA0, "lanec_network", "sub_5EADA0", enter_5EADA0},
    {0x5ED5C0, "lanec_network", "HudObjectivesScreen_Exit", GAME_STDCALL(HudObjectivesScreen_Exit)},
    {0x5EDFE0, "lanec_network", "HudObjectivesScreen_OnListboxActivateNoOp", GAME_STDCALL(HudObjectivesScreen_OnListboxActivateNoOp)},
    {0x5EDFF0, "lanec_network", "HudObjectivesScreen_OnListboxSelectionChangedNoOp", GAME_STDCALL(HudObjectivesScreen_OnListboxSelectionChangedNoOp)},
    {0x5EE100, "lanec_network", "sub_5EE100", enter_5EE100},
    {0x5EE510, "lanec_network", "HudObjectivesScreen_CollectChildren", GAME_MEMBER(HudObjectivesScreen_CollectChildren)},
};
const bool installed = install(rows);
}  // namespace
}
