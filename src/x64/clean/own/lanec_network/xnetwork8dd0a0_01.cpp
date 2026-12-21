// xnetwork8dd0a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork8dd0a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout8dd0a0 {
namespace {
// 8DD0A0
void SessionMessage62_Write(SessionMessage62* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_20);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_28);
}

// 8DD0E0
void SessionMessage62_Read(SessionMessage62* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_20);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_28);
}

// 8DDBE0
s32 ObjectiveSync_DescribeObjectives(ObjectiveSync* self, Object_5* object) {
    callVirtual(object, 1, {0, kText_objectiveEntities});
    void* child_0 = &self->field_18;
    auto* child_02 = self->field_1C->field_0.get();
    Object_6 local{};
    local.field_4.address = addressOf(child_02);
    local.field_0.address = addressOf(child_0);
    s32 value = 0;
    for (;;) {
        local.field_C.address = self->field_1C.address;
        if (child_02 == local.field_C.get()) break;
        callVirtual(object, 3, {1, value, 4, child_02->field_C});
        exe::function_8DA530(&local);
        child_02 = local.field_4.get();
        child_0 = local.field_0.get();
        ++value;
    }
    callVirtual(object, 2);
    callVirtual(object, 1, {0, kText_objectiveList});
    auto* child_03 = self->field_24.field_4->field_0.get();
    auto* object2 = &self->field_24;
    s32 value2 = 0;
    for (;;) {
        auto* child_4 = object2->field_4.get();
        if (child_03 == child_4) return callVirtual<s32>(object, 2);
        auto* mapPingEntry_8 = child_03->mapPingEntry_8.get();
        callVirtual(object, 1, {1, value2});
        exe::MapPingEntry_DescribeProperties(mapPingEntry_8, object);
        callVirtual(object, 2);
        child_03 = child_03->field_0.get();
        ++value2;
    }
}

// 8DF000
s32 ObjectiveSync_ReadObjectives(ObjectiveSync* self, Observer* observer) {
    Ref<Observer> local3{};
    local3.address = addressOf(observer);
    auto* local32 = local3.get();
    Object_12 local{};
    local.objectiveSync_4.address = addressOf(self);
    callVirtual(local32, 1, {0, kText_objectiveEntities});
    struct { Observer part; u8 rest[4]; } observer2_{};
    Observer& observer2 = observer2_.part;
    u32 local2[3]{};
    for (s32 i = 0; callVirtual<bool>(local32, 5, {1, i}); ++i) {
        local.observer_0.address = addressOf(&observer2);
        callVirtual(local32, 4, {1, i, 4, &local3});
        auto* local33 = local3.get();
        local.observer_0.address = addressOf(local33);
        exe::STL_SetPtr_Insert(&self->field_18, local2, &local);
        if (!exe::Observer_IsPairRegistered(local33, self)) exe::Observer_RegisterPair(local33, self);
    }
    callVirtual(local32, 2);
    callVirtual(local32, 1, {0, kText_objectiveList});
    local3.address = 0;
    Observer* local34 = nullptr;
    for (;;) {
        if (!callVirtual<bool>(local32, 5, {1, local34})) return callVirtual<s32>(local32, 2);
        callVirtual(local32, 1, {1, local34});
        auto* allocate2 = as<Observer>(allocate(44u));
        local.observer_0.address = addressOf(allocate2);
        Observer* properties{};
        if (!allocate2) {
            properties = nullptr;
        }
        else {
            properties = exe::SessionMessage55Entry_ReadProperties(allocate2, local32);
        }
        auto* child_4 = self->field_24.field_4.get();
        auto* child_42 = child_4->field_4.get();
        local.observer_0.address = addressOf(properties);
        auto* buyNode4 = exe::STL_List_BuyNode4(child_4, child_42, &local);
        exe::STL_List_CheckedSizeAdd(&self->field_24, 1);
        child_4->field_4.address = addressOf(buyNode4);
        (*buyNode4->field_4.get()).address = addressOf(buyNode4);
        callVirtual(local32, 2);
        local3.address = addressOf(advance(local3.get(), 1));
        self = local.objectiveSync_4.get();
        local34 = local3.get();
    }
}

// 8E2543
// to be polished: plain form, because: stack pointer: mov esp, dword ptr [ebp - 0x18]
void enter_8E2543(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esp = memory<u32>(ebp - 0x18);
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    ecx = memory<u32>(ebp - 0x10);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage62_Write), "lanec_network", "SessionMessage62_Write", GAME_MEMBER(SessionMessage62_Write)},
    {EXE_ROW(fn::network::SessionMessage62_Read), "lanec_network", "SessionMessage62_Read", GAME_MEMBER(SessionMessage62_Read)},
    {EXE_ROW(fn::network::ObjectiveSync_DescribeObjectives), "lanec_network", "ObjectiveSync_DescribeObjectives", GAME_MEMBER(ObjectiveSync_DescribeObjectives)},
    {EXE_ROW(fn::network::ObjectiveSync_ReadObjectives), "lanec_network", "ObjectiveSync_ReadObjectives", GAME_MEMBER(ObjectiveSync_ReadObjectives)},
    {s32(game::exe::fn::shared::fn_8E2543), "lanec_network", "sub_8E2543", enter_8E2543},
};
const bool installed = install(rows);
}  // namespace
}
