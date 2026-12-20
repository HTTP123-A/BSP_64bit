// xshared68a970_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xshared68a970_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared68a970 {
namespace {
// 68A970
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_68A970(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudCommonOverlayScreen_Destruct, game::exe::fn::shared::fn_68A970 + 0x8);  // HudCommonOverlayScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at68A988;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_68A970 + 0x15);  // _free
at68A988:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6935B0
void ObserverEndpoint_NoOp08(u32) {

}

// 6935C0
void function_6935C0(u32) {

}

// 696470
bool GuiListbox_ReadDefaultInput(GuiListbox* self, u8* to, u8* to2) {
    self->vtable = exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 70);
    *to = exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 71);
    const bool actionEdgeOrRepeat = exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74);
    *to2 = actionEdgeOrRepeat;
    return actionEdgeOrRepeat;
}

// 69B790
void STL_Copy20_69B790(Object_2* object, Object_2* object2, Object_3* object3) {
    for (; object != object2; ++object) {
        object3->field_0 = object->field_0;
        object3->field_4 = object->field_4;
        object3->field_8 = object->field_8;
        object3->field_C = object->field_C;
        object3->field_10 = object->field_10;
        object3 = advance(object3, 20);
    }
}

// 69B810
// to polish: 2 places without a name
void STL_CopyBackward20_69B810(Object_4* object, Object_4* object2, Object_5* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -20);
            --object3;
            object3->field_0 = at<s32>(object2, -20);
            object3->field_4 = object4->field_4;
            object3->field_8 = object4->field_8;
            object3->field_C = object4->field_C;
            object3->field_10 = object4->field_10;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 6B8700
Vtable_CF8390* function_6B8700(Vtable_CF8390* self, u32 arg1) {
    self->field_0 = kTable_vtable_CF8390;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6BA440
void ignore_argument_004f16f0(u32) {

}

// 6BA7B0
s32 function_6BA7B0(Object_7* self, s32 index) {
    checked::checkIndex<20>(self, index);
    return s32(u32(self->field_4) + u32(index) * 20);
}

// 6BBBD0
void STL_Fill20_6BBBD0(Object_8* object, Object_8* object2, Object_9* object3) {
    for (; object != object2; ++object) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
        object->field_C = object3->field_C;
        object->field_10 = object3->field_10;
    }
}

// 6BBCA0
void STL_Fill20_6BBCA0(Object_10* object, Object_10* object2, Object_11* object3) {
    for (; object != object2; ++object) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
        object->field_C = object3->field_C;
        object->field_10 = object3->field_10;
    }
}

// 6BBE70
void STL_Copy20_6BBE70(Object_12* object, Object_12* object2, Object_13* object3) {
    for (; object != object2; ++object) {
        object3->field_0 = object->field_0;
        object3->field_4 = object->field_4;
        object3->field_8 = object->field_8;
        object3->field_C = object->field_C;
        object3->field_10 = object->field_10;
        object3 = advance(object3, 20);
    }
}

// 6BBF80
// to polish: 2 places without a name
void STL_CopyBackward20_6BBF80(Object_14* object, Object_14* object2, Object_15* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -20);
            --object3;
            object3->field_0 = at<s32>(object2, -20);
            object3->field_4 = object4->field_4;
            object3->field_8 = object4->field_8;
            object3->field_C = object4->field_C;
            object3->field_10 = object4->field_10;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 6BBFF0
// to polish: 2 places without a name
void STL_CopyBackward20_6BBFF0(Object_16* object, Object_16* object2, Object_17* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -20);
            --object3;
            object3->field_0 = at<s32>(object2, -20);
            object3->field_4 = object4->field_4;
            object3->field_8 = object4->field_8;
            object3->field_C = object4->field_C;
            object3->field_10 = object4->field_10;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 6BD600
LandingSlotMessage* LandingSlotMessage_ScalarDelete(LandingSlotMessage* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6BD980
SessionMessage* function_6BD980(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6BE920
// to polish: 3 places without a name
s32 function_6BE920(Object_20* object, Object_20* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 12;
    const s32 value2 = arg3 + value * 12;
    Object_21* object3 = pointer<Object_21>(arg3 - s32(addressOf(object)));
    for (; object != object2; ++object) {
        at<s32>(object3, s32(addressOf(object))) = object->field_0;
        at<s32>(object3, s32(addressOf(object)) + 4) = object->field_4;
        at<s32>(object3, s32(addressOf(object)) + 8) = object->field_8;
    }
    return value2;
}

// 6BEB10
s32 function_6BEB10(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackward20(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 - value * 20;
}

// 6BEBD0
s32 function_6BEBD0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackward20_6BBFF0(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 - value * 20;
}

// 6BEC70
Object_23* function_6BEC70(Object_22* self, Object_22* object, Object_23* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
        }
        object2 = advance(object2, 20);
    }
    return object2;
}

// 6BECF0
Object_25* function_6BECF0(Object_24* self, Object_24* object, Object_25* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
        }
        object2 = advance(object2, 20);
    }
    return object2;
}

// 6BEDB0
SessionMessage* airbase_message_delete_006bdd80(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6BEDD0
SessionMessage* function_6BEDD0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6BEDF0
SessionMessage* function_6BEDF0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6BFB30
Object_27* function_6BFB30(Object_26* self, Object_27* object, s32 arg2, Object_28* object2) {
    checked::checkIteratorNode(arg2, addressOf(object2));
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_68A970), "lanec_shared", "sub_68A970", enter_68A970},
    {EXE_ROW(fn::shared::ObserverEndpoint_NoOp08), "lanec_shared", "ObserverEndpoint_NoOp08", GAME_STDCALL(ObserverEndpoint_NoOp08)},
    {EXE_ROW(fn::shared::function_6935C0), "lanec_shared", "function_6935C0", GAME_STDCALL(function_6935C0)},
    {EXE_ROW(fn::camera::BSP_GuiListbox_ReadDefaultInput), "lanec_shared", "GuiListbox_ReadDefaultInput", GAME_REGISTERS(GuiListbox_ReadDefaultInput)},
    {EXE_ROW(fn::other::STL_Copy20_0069b790), "lanec_shared", "STL_Copy20_69B790", GAME_CDECL(STL_Copy20_69B790)},
    {EXE_ROW(fn::other::STL_CopyBackward20_0069b810), "lanec_shared", "STL_CopyBackward20_69B810", GAME_CDECL(STL_CopyBackward20_69B810)},
    {EXE_ROW(fn::shared::function_6B8700), "lanec_shared", "function_6B8700", GAME_MEMBER(function_6B8700)},
    {EXE_ROW(fn::shared::ignore_argument_004f16f0), "lanec_shared", "ignore_argument_004f16f0", GAME_STDCALL(ignore_argument_004f16f0)},
    {EXE_ROW(fn::shared::function_6BA7B0), "lanec_shared", "function_6BA7B0", GAME_MEMBER(function_6BA7B0)},
    {EXE_ROW(fn::other::STL_Fill20_006bbbd0), "lanec_shared", "STL_Fill20_6BBBD0", GAME_CDECL(STL_Fill20_6BBBD0)},
    {EXE_ROW(fn::other::STL_Fill20_006bbca0), "lanec_shared", "STL_Fill20_6BBCA0", GAME_CDECL(STL_Fill20_6BBCA0)},
    {EXE_ROW(fn::other::STL_Copy20_006bbe70), "lanec_shared", "STL_Copy20_6BBE70", GAME_CDECL(STL_Copy20_6BBE70)},
    {EXE_ROW(fn::other::STL_CopyBackward20_006bbf80), "lanec_shared", "STL_CopyBackward20_6BBF80", GAME_CDECL(STL_CopyBackward20_6BBF80)},
    {EXE_ROW(fn::other::STL_CopyBackward20_006bbff0), "lanec_shared", "STL_CopyBackward20_6BBFF0", GAME_CDECL(STL_CopyBackward20_6BBFF0)},
    {EXE_ROW(fn::shared::LandingSlotMessage_ScalarDelete), "lanec_shared", "LandingSlotMessage_ScalarDelete", GAME_MEMBER(LandingSlotMessage_ScalarDelete)},
    {EXE_ROW(fn::shared::function_6BD980), "lanec_shared", "function_6BD980", GAME_MEMBER(function_6BD980)},
    {EXE_ROW(fn::planes::fn_6BE920), "lanec_shared", "function_6BE920", GAME_CDECL(function_6BE920)},
    {EXE_ROW(fn::shared::function_6BEB10), "lanec_shared", "function_6BEB10", GAME_CDECL(function_6BEB10)},
    {EXE_ROW(fn::shared::function_6BEBD0), "lanec_shared", "function_6BEBD0", GAME_CDECL(function_6BEBD0)},
    {EXE_ROW(fn::planes::fn_6BEC70), "lanec_shared", "function_6BEC70", GAME_REGISTERS(function_6BEC70)},
    {EXE_ROW(fn::planes::fn_6BECF0), "lanec_shared", "function_6BECF0", GAME_REGISTERS(function_6BECF0)},
    {EXE_ROW(fn::shared::airbase_message_delete_006bdd80), "lanec_shared", "airbase_message_delete_006bdd80", GAME_MEMBER(airbase_message_delete_006bdd80)},
    {EXE_ROW(fn::shared::function_6BEDD0), "lanec_shared", "function_6BEDD0", GAME_MEMBER(function_6BEDD0)},
    {EXE_ROW(fn::shared::function_6BEDF0), "lanec_shared", "function_6BEDF0", GAME_MEMBER(function_6BEDF0)},
    {EXE_ROW(fn::shared::function_6BFB30), "lanec_shared", "function_6BFB30", GAME_MEMBER(function_6BFB30)},
};
extern "C" const x32::Fn k3a_0069B790 = GAME_CDECL(STL_Copy20_69B790); extern "C" void k3_0069B790(x32::Cpu& c) { k3a_0069B790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069B810 = GAME_CDECL(STL_CopyBackward20_69B810); extern "C" void k3_0069B810(x32::Cpu& c) { k3a_0069B810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BBBD0 = GAME_CDECL(STL_Fill20_6BBBD0); extern "C" void k3_006BBBD0(x32::Cpu& c) { k3a_006BBBD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BBCA0 = GAME_CDECL(STL_Fill20_6BBCA0); extern "C" void k3_006BBCA0(x32::Cpu& c) { k3a_006BBCA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BBE70 = GAME_CDECL(STL_Copy20_6BBE70); extern "C" void k3_006BBE70(x32::Cpu& c) { k3a_006BBE70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BBF80 = GAME_CDECL(STL_CopyBackward20_6BBF80); extern "C" void k3_006BBF80(x32::Cpu& c) { k3a_006BBF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BBFF0 = GAME_CDECL(STL_CopyBackward20_6BBFF0); extern "C" void k3_006BBFF0(x32::Cpu& c) { k3a_006BBFF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BE920 = GAME_CDECL(function_6BE920); extern "C" void k3_006BE920(x32::Cpu& c) { k3a_006BE920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BEC70 = GAME_REGISTERS(function_6BEC70); extern "C" void k3_006BEC70(x32::Cpu& c) { k3a_006BEC70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BECF0 = GAME_REGISTERS(function_6BECF0); extern "C" void k3_006BECF0(x32::Cpu& c) { k3a_006BECF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
