// xcontainers8dd0a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers8dd0a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout8dd0a0 {
namespace {
// 8DE660
void STL_Receive28Range_Destroy(String* self, String* string, u32, u32) {
    for (; self != string; self = advance(self, 28)) self->destroy();
}

// 8E0EC0
void STL_PointerList_Resize(Object_14* self, u32 arg1, s32 arg2) {
    s32 local{};
    local = arg2;
    const u32 value_8 = self->field_8;
    if (arg1 > value_8) {
        exe::function_8E0DA0(self, self, self->field_4, arg1 - value_8, &local);
        return;
    }
    if (arg1 < value_8) {
        do {
            auto* child_4 = self->field_4.get();
            auto* child_42 = child_4->field_4.get();
            if (child_42 != self->field_4.get() || child_42 != self->field_4.get()) {
                child_42->field_4->field_0.address = child_42->field_0.address;
                child_42->field_0->field_4.address = child_42->field_4.address;
                exe::free(child_42);
                --self->field_8;
            }
        } while (arg1 < self->field_8);
    }
}

// 8E1060
void STL_Receive28Vector_InsertCopies(Object_17* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    SessionMessage55Receive sessionMessage55Receive{};
    sessionMessage55Receive.field_20.address = addressOf(self);
    exe::SessionMessage55Receive_CopyConstruct(&sessionMessage55Receive, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_4;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    if (arg3 != 0u) {
        s32 value_42 = self->field_4;
        if (value_42 != 0) {
            const s32 value4 = self->field_8 - value_42;
            const s32 value5 = value4 / 28;
            value_42 = value5;
        }
        if (u32(s32(maxItems(28)) - value_42) < arg3) exe::function_8DE5F0();
        s32 value_43 = self->field_4;
        if (value_43 != 0) {
            const s32 value6 = self->field_8 - value_43;
            const s32 value7 = value6 / 28;
            value_43 = value7;
        }
        if (value >= u32(value_43 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const s32 value8 = value_8 - arg2;
            sessionMessage55Receive.field_1C = value_8;
            const u32 value9 = value8 / 28;
            const s32 value10 = arg3 * 8;
            if (value9 >= arg3) {
                const s32 value11 = (value10 - s32(arg3)) * 4;
                const s32 value12 = value_8 - value11;
                self->field_8 = exe::function_8E1030(self, value12, value_8, value_8);
                exe::function_8E0CA0(arg2, value12, sessionMessage55Receive.field_1C);
                exe::function_8E0A20(arg2, value11 + arg2, &sessionMessage55Receive);
            }
            else {
                const s32 value13 = (value10 - s32(arg3)) * 4;
                exe::function_8E1030(self, arg2, value_8, value13 + arg2);
                const s32 value14 = self->field_8 - arg2;
                const s32 value15 = value14 / 28;
                exe::function_8E0F40(self, self->field_8, s32(arg3) - value15, &sessionMessage55Receive);
                self->field_8 += value13;
                exe::function_8E0A20(arg2, self->field_8 - value13, &sessionMessage55Receive);
            }
        }
        else {
            const s32 value16 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(28)) - value16) >= value ? pointer<Bad_alloc_std>(s32(value) + value16) : nullptr;
            s32 value_44 = self->field_4;
            if (value_44 != 0) {
                const s32 value17 = self->field_8 - value_44;
                const s32 value18 = value17 / 28;
                value_44 = value18;
            }
            if (addressOf(bad_alloc_std) < u32(value_44 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_8DA1A0(self) + s32(arg3));
            }
            const s32 result = exe::function_8DA7B0(bad_alloc_std);
            const s32 value_45 = self->field_4;
            part<u8>(sessionMessage55Receive.field_1C, 0) = 0;
            const s32 result2 = exe::function_8E0F40(self, exe::function_8E0C00(value_45, arg2, result, self, result, sessionMessage55Receive.field_1C), arg3, &sessionMessage55Receive);
            const s32 value_82 = self->field_8;
            part<u8>(sessionMessage55Receive.field_1C, 0) = 0;
            exe::function_8E0C00(arg2, value_82, result2, self, result2, sessionMessage55Receive.field_1C);
            s32 value_46 = self->field_4;
            if (value_46 != 0) {
                const s32 value19 = self->field_8 - value_46;
                const s32 value20 = value19 / 28;
                value_46 = value20;
            }
            const s32 value21 = s32(arg3) + value_46;
            if (self->field_4 != 0) {
                exe::STL_Receive28Range_Destroy(self->field_4, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = result + s32(addressOf(bad_alloc_std)) * 28;
            self->field_8 = result + value21 * 28;
            self->field_4 = result;
        }
    }
    as<String>(&sessionMessage55Receive)->destroy();
}

// 8E17C0
void STL_Receive28Vector_Resize(Object_20* self, u32 arg1, s32 arg2, char* to, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    String& string = argumentObject<String>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_8 - value_4;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            const s32 value4 = value_8 - value_4;
            const u32 value5 = value4 / 28;
            if (arg1 < value5) {
                const s32 value_42 = self->field_4;
                Object_21 local{};
                local.field_4 = value_42;
                const s32 value6 = value_42 + s32(arg1 * 28);
                exe::function_8E0FC0(self, &local, self, value6, self, value_8);
            }
        }
    }
    else {
        s32 value7{};
        if (value_4 == 0) {
            value7 = 0;
        }
        else {
            const s32 value8 = self->field_8 - value_4;
            const s32 value9 = value8 / 28;
            value7 = value9;
        }
        const s32 value_82 = self->field_8;
        exe::STL_Receive28Vector_InsertCopies(self, self, value_82, s32(arg1) - value7, &string);
    }
    string.destroy();
}

// 8E5610
Object_23* ModifierList_EraseNode(Object_22* self, Object_23* object, s32 arg2, Object_24* object2) {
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

// 8E57C0
s32 ModifierIterator_ValueAddress(Object_26* self) {
    return self->field_4 + 8;
}

// 8E57F0
s32 PowerUpIterator_ValueAddress(Object_27* self) {
    return self->field_4 + 8;
}

// 8E5AA0
Object_28* STL_List_BuyNode_8E5AA0(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_28>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 8E8480
Object_29* STL_List_BuyNode_8E8480(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_29>(allocate(48u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* powerupModifier = &allocate2->field_8;
    if (powerupModifier) exe::PowerupModifier_CopyConstruct(powerupModifier, arg3);
    return allocate2;
}

// 8E9680
void STL_List_PushBack(Length_error_std* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    auto* buyNode = exe::STL_List_BuyNode(child_4, child_4->field_4, arg1);
    exe::function_8E7F10(self, 1);
    child_4->field_4.address = addressOf(buyNode);
    (*buyNode->field_4.get()).address = addressOf(buyNode);
}

// 8EB670
void STL_Construct_PowerupItem(Object_34* self, Object_35* object) {
    if (!self) return;
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    exe::function_8E99F0(&self->field_10, &object->field_10);
}

// 8FC4D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_8FC4D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = ecx;
    edx = memory<u32>(eax + 8);
    if (memory<u8>(edx + 0x19) != 0) goto at8FC4EB;
    goto at8FC4E0;
at8FC4E0:
    eax = edx;
    edx = memory<u32>(eax + 8);
    if (memory<u8>(edx + 0x19) == 0) goto at8FC4E0;
at8FC4EB:
    c.esp = entry + 4; return;
}

// 8FC4F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_8FC4F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx;
    const u32 entry = c.esp;
    eax = ecx;
    edx = memory<u32>(eax);
    if (memory<u8>(edx + 0x19) != 0) goto at8FC50A;
    ebx = ebx;
at8FC500:
    eax = edx;
    edx = memory<u32>(eax);
    if (memory<u8>(edx + 0x19) == 0) goto at8FC500;
at8FC50A:
    c.esp = entry + 4; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_Receive28Range_Destroy_008de660), "lanec_shared_containers", "STL_Receive28Range_Destroy", GAME_REGISTERS(STL_Receive28Range_Destroy)},
    {EXE_ROW(fn::other::STL_PointerList_Resize_008e0ec0), "lanec_shared_containers", "STL_PointerList_Resize", GAME_MEMBER(STL_PointerList_Resize)},
    {EXE_ROW(fn::other::STL_Receive28Vector_InsertCopies_008e1060), "lanec_shared_containers", "STL_Receive28Vector_InsertCopies", GAME_MEMBER(STL_Receive28Vector_InsertCopies)},
    {EXE_ROW(fn::other::STL_Receive28Vector_Resize_008e17c0), "lanec_shared_containers", "STL_Receive28Vector_Resize", GAME_MEMBER(STL_Receive28Vector_Resize)},
    {EXE_ROW(fn::network::function_8E5610), "lanec_shared_containers", "ModifierList_EraseNode", GAME_MEMBER(ModifierList_EraseNode)},
    {EXE_ROW(fn::mission::fn_8E57C0), "lanec_shared_containers", "ModifierIterator_ValueAddress", GAME_MEMBER(ModifierIterator_ValueAddress)},
    {EXE_ROW(fn::mission::fn_8E57F0), "lanec_shared_containers", "PowerUpIterator_ValueAddress", GAME_MEMBER(PowerUpIterator_ValueAddress)},
    {EXE_ROW(fn::network::STL_List_BuyNode_8E5AA0), "lanec_shared_containers", "STL_List_BuyNode_8E5AA0", GAME_STDCALL(STL_List_BuyNode_8E5AA0)},
    {EXE_ROW(fn::other::STL_List_BuyNode_008E8480), "lanec_shared_containers", "STL_List_BuyNode_8E8480", GAME_STDCALL(STL_List_BuyNode_8E8480)},
    {EXE_ROW(fn::other::STL_List_PushBack_008E9680), "lanec_shared_containers", "STL_List_PushBack", GAME_MEMBER(STL_List_PushBack)},
    {EXE_ROW(fn::other::STL_Construct_PowerupItem_008EB670), "lanec_shared_containers", "STL_Construct_PowerupItem", GAME_REGISTERS(STL_Construct_PowerupItem)},
    {s32(game::exe::fn::shared::fn_8FC4D0), "lanec_shared_containers", "Tree_RightmostNode", enter_8FC4D0},
    {s32(game::exe::fn::shared::fn_8FC4F0), "lanec_shared_containers", "Tree_LeftmostNode", enter_8FC4F0},
};
extern "C" const x32::Fn k3a_008DE660 = GAME_REGISTERS(STL_Receive28Range_Destroy); extern "C" void k3_008DE660(x32::Cpu& c) { k3a_008DE660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E1060 = GAME_MEMBER(STL_Receive28Vector_InsertCopies); extern "C" void k3_008E1060(x32::Cpu& c) { k3a_008E1060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E57C0 = GAME_MEMBER(ModifierIterator_ValueAddress); extern "C" void k3_008E57C0(x32::Cpu& c) { k3a_008E57C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E57F0 = GAME_MEMBER(PowerUpIterator_ValueAddress); extern "C" void k3_008E57F0(x32::Cpu& c) { k3a_008E57F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E8480 = GAME_STDCALL(STL_List_BuyNode_8E8480); extern "C" void k3_008E8480(x32::Cpu& c) { k3a_008E8480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E9680 = GAME_MEMBER(STL_List_PushBack); extern "C" void k3_008E9680(x32::Cpu& c) { k3a_008E9680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EB670 = GAME_REGISTERS(STL_Construct_PowerupItem); extern "C" void k3_008EB670(x32::Cpu& c) { k3a_008EB670(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008FC4D0 = &::game::xlayout8dd0a0::enter_8FC4D0; extern "C" void k3_008FC4D0(x32::Cpu& c) { k3a_008FC4D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008FC4F0 = &::game::xlayout8dd0a0::enter_8FC4F0; extern "C" void k3_008FC4F0(x32::Cpu& c) { k3a_008FC4F0(c); }   // K3 direct target (batch 6: adapter of this module)
