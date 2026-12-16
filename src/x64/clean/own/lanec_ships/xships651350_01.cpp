// xships651350_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships651350_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudTacticalSheetScreen_Destruct, game::exe::fn::shared::fn_67B0F0 + 0x8);  // HudTacticalSheetScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at67B108;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_67B0F0 + 0x15);  // _free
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
    {EXE_ROW(fn::ships::HudSubmarineScreen_CollectChildren), "lanec_ships", "HudSubmarineScreen_CollectChildren", GAME_MEMBER(HudSubmarineScreen_CollectChildren)},
    {EXE_ROW(fn::ships::SessionMessage130_ScalarDelete), "lanec_ships", "SessionMessage130_ScalarDelete", GAME_MEMBER(SessionMessage130_ScalarDelete)},
    {EXE_ROW(fn::ships::SessionMessage168_Write), "lanec_ships", "SessionMessage168_Write", GAME_MEMBER(SessionMessage168_Write)},
    {EXE_ROW(fn::ships::SessionMessage168_Read), "lanec_ships", "SessionMessage168_Read", GAME_MEMBER(SessionMessage168_Read)},
    {EXE_ROW(fn::ships::SessionMessage169_Write), "lanec_ships", "SessionMessage169_Write", GAME_MEMBER(SessionMessage169_Write)},
    {EXE_ROW(fn::ships::SessionMessage169_Read), "lanec_ships", "SessionMessage169_Read", GAME_MEMBER(SessionMessage169_Read)},
    {EXE_ROW(fn::ships::SessionMessage167_ScalarDelete), "lanec_ships", "SessionMessage167_ScalarDelete", GAME_MEMBER(SessionMessage167_ScalarDelete)},
    {EXE_ROW(fn::ships::SessionMessage168_ScalarDelete), "lanec_ships", "SessionMessage168_ScalarDelete", GAME_MEMBER(SessionMessage168_ScalarDelete)},
    {EXE_ROW(fn::ships::SessionMessage169_ScalarDelete), "lanec_ships", "SessionMessage169_ScalarDelete", GAME_MEMBER(SessionMessage169_ScalarDelete)},
    {EXE_ROW(fn::other::STL_List_BuyNode_00659D40), "lanec_ships", "STL_List_BuyNode_659D40", GAME_STDCALL(STL_List_BuyNode_659D40)},
    {EXE_ROW(fn::ships::ObserverRef_OnObservedReleased), "lanec_ships", "ObserverRef_OnObservedReleased", GAME_MEMBER(ObserverRef_OnObservedReleased)},
    {EXE_ROW(fn::ships::STL_UninitCopy_LegacySboString), "lanec_ships", "STL_UninitCopy_LegacySboString", GAME_REGISTERS(STL_UninitCopy_LegacySboString)},
    {EXE_ROW(fn::ships::STL_List_PushFront), "lanec_ships", "STL_List_PushFront", GAME_MEMBER(STL_List_PushFront)},
    {EXE_ROW(fn::stl::listPushBack), "lanec_ships", "STL_List_PushBack", GAME_MEMBER(STL_List_PushBack)},
    {EXE_ROW(fn::other::STL_allocator_construct_00669660), "lanec_ships", "STL_allocator_construct_669660", GAME_REGISTERS(STL_allocator_construct_669660)},
    {EXE_ROW(fn::other::STL_allocator_construct_00669FF0), "lanec_ships", "STL_allocator_construct_669FF0", GAME_STDCALL(STL_allocator_construct_669FF0)},
    {EXE_ROW(fn::other::STL_List_BuyNode_0066B260), "lanec_ships", "STL_List_BuyNode_66B260", GAME_STDCALL(STL_List_BuyNode_66B260)},
    {EXE_ROW(fn::ships::STL_Tree_BuyNode), "lanec_ships", "STL_Tree_BuyNode", GAME_STDCALL(STL_Tree_BuyNode)},
    {EXE_ROW(fn::ships::HudTacticalSheetScreen_OnListboxSelectionChanged), "lanec_ships", "HudTacticalSheetScreen_OnListboxSelectionChangedNoOp", GAME_STDCALL(HudTacticalSheetScreen_OnListboxSelectionChangedNoOp)},
    {EXE_ROW(fn::ships::HudTacticalSheetScreen_IsSelfManaged), "lanec_ships", "HudTacticalSheetScreen_IsSelfManaged", GAME_STDCALL(HudTacticalSheetScreen_IsSelfManaged)},
    {EXE_ROW(fn::ships::HudTacticalSheetScreen_OnListboxActivate), "lanec_ships", "HudTacticalSheetScreen_OnListboxActivate", GAME_MEMBER(HudTacticalSheetScreen_OnListboxActivate)},
    {s32(game::exe::fn::shared::fn_67B0F0), "lanec_ships", "sub_67B0F0", enter_67B0F0},
    {EXE_ROW(fn::ships::HudTacticalSheetScreen_CollectChildren), "lanec_ships", "HudTacticalSheetScreen_CollectChildren", GAME_MEMBER(HudTacticalSheetScreen_CollectChildren)},
    {EXE_ROW(fn::ships::HudCursorScreen_GetScreenId), "lanec_ships", "HudCursorScreen_GetScreenId", GAME_STDCALL(HudCursorScreen_GetScreenId)},
    {EXE_ROW(fn::ships::HudCursorScreen_Exit), "lanec_ships", "HudCursorScreen_Exit", GAME_STDCALL(HudCursorScreen_Exit)},
};
extern "C" const x32::Fn k3a_00659D40 = GAME_STDCALL(STL_List_BuyNode_659D40); extern "C" void k3_00659D40(x32::Cpu& c) { k3a_00659D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00665EF0 = GAME_MEMBER(STL_List_PushBack); extern "C" void k3_00665EF0(x32::Cpu& c) { k3a_00665EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00669660 = GAME_REGISTERS(STL_allocator_construct_669660); extern "C" void k3_00669660(x32::Cpu& c) { k3a_00669660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00669FF0 = GAME_STDCALL(STL_allocator_construct_669FF0); extern "C" void k3_00669FF0(x32::Cpu& c) { k3a_00669FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0066B260 = GAME_STDCALL(STL_List_BuyNode_66B260); extern "C" void k3_0066B260(x32::Cpu& c) { k3a_0066B260(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
