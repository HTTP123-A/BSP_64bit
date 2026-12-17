// xplanes6bc270e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes6bc270e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes6bc270e {
namespace {
// 6BC270
s32 function_6BC270(Object_1* self) {
    const s32 value_1C = self->field_1C;
    if (value_1C == 0) return value_1C;
    const s32 value = (self->field_20 - value_1C) / 20;
    return value;
}

// 6BD620
// to polish: 2 places without a name
Object_4* AirOpsSlot_CheckSquadronHandle(AirOpsSlot* self) {
    const s32 value_34 = self->field_34;
    if (u16(value_34) == 0) return nullptr;
    const s32 value = u16(value_34);
    s32 value2{};
    Object_3* object_3{};
    if (value >= g_F89A10) {
        value2 = value - g_F89A60;
        object_3 = g_F89AA8.get();
    }
    else {
        value2 = value - g_F89A0C;
        object_3 = g_F89A54.get();
    }
    Object_4* object = pointer<Object_4>(at<s32>(object_3, value2 * 16 + 12));
    if (object && object->field_5D == 0 && object->field_5E == 0) return object;
    self->orderPlayer50 = 5;
    self->field_34 = 0;
    return nullptr;
}

// 6BEB70
// to polish: 5 places without a name
s32 function_6BEB70(Object_5* object, Object_5* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 12;
    const s32 value2 = arg3 - value * 12;
    if (object != object2) {
        Object_6* object3 = pointer<Object_6>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -12);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -12);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            at<s32>(object3, s32(addressOf(object4)) + 8) = object4->field_8;
            if (object4 == object) break;
            object2 = object4;
        }
    }
    return value2;
}

// 6BECB0
Object_8* function_6BECB0(Object_7* self, Object_7* object, Object_8* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
        }
        object2 = advance(object2, 12);
    }
    return object2;
}

// 6BEEC0
void BufferedCallbackOwner_Destruct(BufferedCallbackOwner* self) {
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    exe::CallbackOwner_Destroy(self);
}

// 6BEF00
AirOpsBlock* function_6BEF00(AirOpsBlock* self, u32 arg1) {
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    exe::CallbackOwner_Destroy(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6BF050
s32 function_6BF050(AirOps* self, s32 extra) {
    return exe::AirOps_GetBlock(self, extra);
}

// 6C0210
Object_12* function_6C0210(Object_12* object, Object_12* object2, Object_13* object3) {
    for (; object != object2; ++object) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
    }
    return object;
}

// 6C03B0
void function_6C03B0(Object_14* self, s32 i, Object_15* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
        }
        self = advance(self, 12);
    }
}

// 6C4780
void thunk_BSP_AirOps_FillSlot(AirOps* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::AirOps_FillSlot(self, arg1, arg2, arg3);
}

// 6C4FA0
AirOpsCallbackList* AirOpsCallbackList_Construct(AirOpsCallbackList* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    auto* object = &self->field_14;
    self->field_0 = kText_Pl;
    object->field_4 = exe::STL_List_BuyHeadNode();
    object->field_8 = 0;
    return self;
}

// 6C5020
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_6C5020(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    ecx = esi + 0x14;
    enter(c, entry - 4, game::exe::fn::other::STL_List_Clear_006c1430, game::exe::fn::planes::function_6C5020 + 0xB);  // STL_List_Clear_006c1430
    ecx = esi;
    enter(c, entry - 4, game::exe::fn::observer::end, game::exe::fn::planes::function_6C5020 + 0x12);  // CallbackOwner_Destroy
    if ((part<u8>(arg1, 0) & 1) == 0) goto at6C5042;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::planes::function_6C5020 + 0x1F);  // _free
at6C5042:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::planes::function_6BC270), "auto_planes", "function_6BC270", GAME_MEMBER(function_6BC270)},
    {EXE_ROW(fn::planes::AirOpsSlot_CheckSquadronHandle), "auto_planes", "AirOpsSlot_CheckSquadronHandle", GAME_MEMBER(AirOpsSlot_CheckSquadronHandle)},
    {EXE_ROW(fn::planes::function_6BEB70), "auto_planes", "function_6BEB70", GAME_CDECL(function_6BEB70)},
    {EXE_ROW(fn::planes::fn_6BECB0), "auto_planes", "function_6BECB0", GAME_REGISTERS(function_6BECB0)},
    {EXE_ROW(fn::planes::BufferedCallbackOwner_Destruct), "auto_planes", "BufferedCallbackOwner_Destruct", GAME_MEMBER(BufferedCallbackOwner_Destruct)},
    {EXE_ROW(fn::planes::function_6BEF00), "auto_planes", "function_6BEF00", GAME_MEMBER(function_6BEF00)},
    {EXE_ROW(fn::planes::airBaseFor), "auto_planes", "function_6BF050", GAME_REGISTERS(function_6BF050)},
    {EXE_ROW(fn::planes::fn_6C0210), "auto_planes", "function_6C0210", GAME_CDECL(function_6C0210)},
    {EXE_ROW(fn::planes::fn_6C03B0), "auto_planes", "function_6C03B0", GAME_REGISTERS(function_6C03B0)},
    {EXE_ROW(fn::script::fillSlotCall), "auto_planes", "thunk_BSP_AirOps_FillSlot", GAME_MEMBER(thunk_BSP_AirOps_FillSlot)},
    {EXE_ROW(fn::other::BSP_AirOpsCallbackList_Construct), "auto_planes", "AirOpsCallbackList_Construct", GAME_MEMBER(AirOpsCallbackList_Construct)},
    {EXE_ROW(fn::planes::function_6C5020), "auto_planes", "function_6C5020", enter_6C5020},
};
extern "C" const x32::Fn k3a_006C4780 = GAME_MEMBER(thunk_BSP_AirOps_FillSlot); extern "C" void k3_006C4780(x32::Cpu& c) { k3a_006C4780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C4FA0 = GAME_MEMBER(AirOpsCallbackList_Construct); extern "C" void k3_006C4FA0(x32::Cpu& c) { k3a_006C4FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BECB0 = GAME_REGISTERS(function_6BECB0); extern "C" void k3_006BECB0(x32::Cpu& c) { k3a_006BECB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C0210 = GAME_CDECL(function_6C0210); extern "C" void k3_006C0210(x32::Cpu& c) { k3a_006C0210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C03B0 = GAME_REGISTERS(function_6C03B0); extern "C" void k3_006C03B0(x32::Cpu& c) { k3a_006C03B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
