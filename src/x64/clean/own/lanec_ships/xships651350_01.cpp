// xships651350_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships651350_calls.h"
#include "../auto/plain_support.h"

namespace game::xships651350 {
namespace {
// 651350
s32 HudSubmarineScreen_CollectChildren(HudSubmarineScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_8);
}

// 656420
SessionMessage130* SessionMessage130_ScalarDelete(SessionMessage130* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6565F0
void SessionMessage168_Write(SessionMessageA8* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 2);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_24);
}

// 656630
void SessionMessage168_Read(SessionMessageA8* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 2);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_24);
}

// 6566F0
void SessionMessage169_Write(SessionMessageA9* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 2);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_24);
}

// 656730
void SessionMessage169_Read(SessionMessageA9* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 2);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_24);
}

// 656770
SessionMessage167* SessionMessage167_ScalarDelete(SessionMessage167* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 656790
SessionMessageA8* SessionMessage168_ScalarDelete(SessionMessageA8* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6567B0
SessionMessageA9* SessionMessage169_ScalarDelete(SessionMessageA9* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 659D40
Object_8* STL_List_BuyNode_659D40(s32 arg1, s32 arg2, Object_7* object) {
    auto* allocate2 = as<Object_8>(allocate(28u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* object2 = &allocate2->field_8;
    if (!object2) return allocate2;
    object2->field_0 = object->field_0;
    object2->field_4 = object->field_4;
    object2->field_8 = object->field_8;
    object2->field_C = object->field_C;
    object2->field_10 = object->field_10;
    return allocate2;
}

// 65B090
void ObserverRef_OnObservedReleased(AirOps* self, Object_11* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->observer_14.get()) {
        self->observer_14.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 664070
LegacySboString* STL_UninitCopy_LegacySboString(s32 value, s32 extra, LegacySboString* legacySboString, u32, u32, u32) {
    for (;;) {
        if (value == extra) return legacySboString;
        if (legacySboString) {
            legacySboString->field_18 = 15;
            legacySboString->field_14 = 0;
            legacySboString->field_4 = 0;
            exe::LegacySboString_AssignSubstring(legacySboString, value, 0, -1);
        }
        legacySboString = advance(legacySboString, 28);
        value += 28;
    }
}

// 6652C0
void STL_List_PushFront(Length_error_std* self, s32 arg1) {
    auto* child_0 = self->field_4->field_0.get();
    auto* buyNode = exe::STL_List_BuyNode(child_0, child_0->field_4, arg1);
    exe::function_6632D0(self, 1);
    child_0->field_4.address = addressOf(buyNode);
    (*buyNode->field_4.get()).address = addressOf(buyNode);
}

// 665EF0
void STL_List_PushBack(Object_18* self, s32 arg1) {
    s32 local{};
    local = arg1;
    auto* child_4 = self->field_1F8.field_4.get();
    auto* result = exe::function_659C30(child_4, child_4->field_4, &local);
    exe::function_663050(&self->field_1F8, 1);
    child_4->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
}

// 669660
void STL_allocator_construct_669660(Object_20* self, Object_21* object) {
    if (self) {
        self->field_0 = object->field_0;
        exe::function_5AAAF0(&self->field_4, &object->field_4);
        self->field_10 = object->field_10;
    }
}

// 669FF0
void STL_allocator_construct_669FF0(Object_22* object, Object_23* object2) {
    if (object) {
        object->field_0 = object2->field_0;
        exe::function_5AAAF0(&object->field_4, &object2->field_4);
    }
}

// 66B260
Object_24* STL_List_BuyNode_66B260(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_24>(allocate(24u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    exe::STL_allocator_construct(&allocate2->field_8, arg3);
    return allocate2;
}

// 66B2F0
Object_26* STL_Tree_BuyNode(s32 arg1, s32 arg2, s32 arg3, Object_25* object, s32 arg5) {
    auto* allocate2 = as<Object_26>(allocate(36u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    allocate2->field_10 = object->field_4;
    exe::function_665040(&allocate2->field_14, &object->field_8);
    allocate2->field_20 = u8(arg5);
    allocate2->field_21 = 0;
    return allocate2;
}

// 67AF30
void HudTacticalSheetScreen_OnListboxSelectionChangedNoOp(u32, u32) {

}

// 67AF80
bool HudTacticalSheetScreen_IsSelfManaged() {
    return g_E188A8->field_1FE4 == 0;
}

// 67B0E0
void HudTacticalSheetScreen_OnListboxActivate(HudTacticalSheetScreen* self, u32, u32) {
    exe::HudTacticalSheetScreen_Close(advance(self, -8));
}

// 67B0F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_67B0F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x67B040u, 0x67B0F8u);  // HudTacticalSheetScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at67B108;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x67B105u);  // _free
at67B108:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 67B2A0
s32 HudTacticalSheetScreen_CollectChildren(HudTacticalSheetScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->buffers);
}

// 67B320
s32 HudCursorScreen_GetScreenId() {
    return 40;
}

// 67B330
void HudCursorScreen_Exit() {

}

x32::Rep rows[] = {
    {0x651350, "lanec_ships", "HudSubmarineScreen_CollectChildren", GAME_MEMBER(HudSubmarineScreen_CollectChildren)},
    {0x656420, "lanec_ships", "SessionMessage130_ScalarDelete", GAME_MEMBER(SessionMessage130_ScalarDelete)},
    {0x6565F0, "lanec_ships", "SessionMessage168_Write", GAME_MEMBER(SessionMessage168_Write)},
    {0x656630, "lanec_ships", "SessionMessage168_Read", GAME_MEMBER(SessionMessage168_Read)},
    {0x6566F0, "lanec_ships", "SessionMessage169_Write", GAME_MEMBER(SessionMessage169_Write)},
    {0x656730, "lanec_ships", "SessionMessage169_Read", GAME_MEMBER(SessionMessage169_Read)},
    {0x656770, "lanec_ships", "SessionMessage167_ScalarDelete", GAME_MEMBER(SessionMessage167_ScalarDelete)},
    {0x656790, "lanec_ships", "SessionMessage168_ScalarDelete", GAME_MEMBER(SessionMessage168_ScalarDelete)},
    {0x6567B0, "lanec_ships", "SessionMessage169_ScalarDelete", GAME_MEMBER(SessionMessage169_ScalarDelete)},
    {0x659D40, "lanec_ships", "STL_List_BuyNode_659D40", GAME_STDCALL(STL_List_BuyNode_659D40)},
    {0x65B090, "lanec_ships", "ObserverRef_OnObservedReleased", GAME_MEMBER(ObserverRef_OnObservedReleased)},
    {0x664070, "lanec_ships", "STL_UninitCopy_LegacySboString", GAME_REGISTERS(STL_UninitCopy_LegacySboString)},
    {0x6652C0, "lanec_ships", "STL_List_PushFront", GAME_MEMBER(STL_List_PushFront)},
    {0x665EF0, "lanec_ships", "STL_List_PushBack", GAME_MEMBER(STL_List_PushBack)},
    {0x669660, "lanec_ships", "STL_allocator_construct_669660", GAME_REGISTERS(STL_allocator_construct_669660)},
    {0x669FF0, "lanec_ships", "STL_allocator_construct_669FF0", GAME_STDCALL(STL_allocator_construct_669FF0)},
    {0x66B260, "lanec_ships", "STL_List_BuyNode_66B260", GAME_STDCALL(STL_List_BuyNode_66B260)},
    {0x66B2F0, "lanec_ships", "STL_Tree_BuyNode", GAME_STDCALL(STL_Tree_BuyNode)},
    {0x67AF30, "lanec_ships", "HudTacticalSheetScreen_OnListboxSelectionChangedNoOp", GAME_STDCALL(HudTacticalSheetScreen_OnListboxSelectionChangedNoOp)},
    {0x67AF80, "lanec_ships", "HudTacticalSheetScreen_IsSelfManaged", GAME_STDCALL(HudTacticalSheetScreen_IsSelfManaged)},
    {0x67B0E0, "lanec_ships", "HudTacticalSheetScreen_OnListboxActivate", GAME_MEMBER(HudTacticalSheetScreen_OnListboxActivate)},
    {0x67B0F0, "lanec_ships", "sub_67B0F0", enter_67B0F0},
    {0x67B2A0, "lanec_ships", "HudTacticalSheetScreen_CollectChildren", GAME_MEMBER(HudTacticalSheetScreen_CollectChildren)},
    {0x67B320, "lanec_ships", "HudCursorScreen_GetScreenId", GAME_STDCALL(HudCursorScreen_GetScreenId)},
    {0x67B330, "lanec_ships", "HudCursorScreen_Exit", GAME_STDCALL(HudCursorScreen_Exit)},
};
const bool installed = install(rows);
}  // namespace
}
