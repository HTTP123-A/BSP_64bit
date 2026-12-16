// xshared6bb4f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6bb4f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared6bb4f0e {
namespace {
// 6BB4F0
// to polish: 3 places without a name
void ObjectArray58_Destroy(ObjectArray58* self) {
    if (self->field_0) {
        const s32 value = 0;
        for (u32 i = 0u; i < self->field_4; ++i) {
            auto* child_0 = self->field_0.get();
            call(u32(at<s32>(pointer<u8>(at<s32>(child_0, s32(i) * 88)), 0)), advance(child_0, s32(i) * 88), {0});
        }
        exe::free(self->field_0);
    }
}

// 6BC440
void airbase_do_launch_slot_write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 8);
}

// 6BC470
void airbase_do_launch_slot_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 8);
}

// 6BDCE0
void airbase_set_orders_write(AirOpsBlock* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_20);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_21);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 3);
}

// 6BDD30
void airbase_set_orders_read(AirOpsBlock* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_20);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_21);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 3);
}

// 6CDD70
void FollowObserverMember_Destroy(FollowObserverMember* self) {
    self->field_0 = kTable_FollowObserverMember;
    auto* observer_14 = self->observer_14.get();
    if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
    exe::CallbackOwner_Destroy(self);
}

// 6CE8A0
FollowObserverMember* FollowObserverMember_CopyConstruct(FollowObserverMember* self, Object_8* src) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_0 = kTable_FollowObserverMember;
    auto* observer_14 = src->observer_14.get();
    self->observer_14.address = addressOf(observer_14);
    self->field_10 = 1;
    if (observer_14) exe::Observer_RegisterPair(observer_14, self);
    return self;
}

// 6CEA10
FollowObserverMember* FollowObserverMember_Construct(FollowObserverMember* self, Observer* observer) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_FollowObserverMember;
    self->observer_14.address = addressOf(observer);
    self->field_10 = 1;
    if (observer) exe::Observer_RegisterPair(observer, self);
    return self;
}

// 6CEAD0
void SaveWriter_WriteObserverRef(SaveWriter* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, Observer* observer) {
    FollowObserverMember& followObserverMember = argumentObject<FollowObserverMember>(3);
    callVirtual(self, 3, {arg1, arg2, 4, followObserverMember.observer_14});
    exe::FollowObserverMember_Destroy(&followObserverMember);
}

// 6D1D80
AirField* function_6D1D80(AirField* self, u32 arg1) {
    auto* airField = advance(self, -36);
    exe::AirField_Destruct(airField);
    if (arg1 & 1) exe::free(airField);
    return airField;
}

// 6D1D90
AirField* function_6D1D90(AirField* self, u32 arg1) {
    auto* airField = advance(self, -1836);
    exe::AirField_Destruct(airField);
    if (arg1 & 1) exe::free(airField);
    return airField;
}

// 6D1DA0
AirField* function_6D1DA0(AirField* self, u32 arg1) {
    auto* airField = advance(self, -784);
    exe::AirField_Destruct(airField);
    if (arg1 & 1) exe::free(airField);
    return airField;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::ObjectArray58_Destroy), "auto_mixed", "ObjectArray58_Destroy", GAME_MEMBER(ObjectArray58_Destroy)},
    {EXE_ROW(fn::mixed::airbase_do_launch_slot_write), "auto_mixed", "airbase_do_launch_slot_write", GAME_MEMBER(airbase_do_launch_slot_write)},
    {EXE_ROW(fn::mixed::airbase_do_launch_slot_read), "auto_mixed", "airbase_do_launch_slot_read", GAME_MEMBER(airbase_do_launch_slot_read)},
    {EXE_ROW(fn::mixed::airbase_set_orders_write), "auto_mixed", "airbase_set_orders_write", GAME_MEMBER(airbase_set_orders_write)},
    {EXE_ROW(fn::mixed::airbase_set_orders_read), "auto_mixed", "airbase_set_orders_read", GAME_MEMBER(airbase_set_orders_read)},
    {EXE_ROW(fn::followObserverMember::destroy), "auto_mixed", "FollowObserverMember_Destroy", GAME_MEMBER(FollowObserverMember_Destroy)},
    {EXE_ROW(fn::other::BSP_FollowObserverMember_CopyConstruct), "auto_mixed", "FollowObserverMember_CopyConstruct", GAME_MEMBER(FollowObserverMember_CopyConstruct)},
    {EXE_ROW(fn::mixed::FollowObserverMember_Construct), "auto_mixed", "FollowObserverMember_Construct", GAME_MEMBER(FollowObserverMember_Construct)},
    {EXE_ROW(fn::other::BSP_SaveWriter_WriteObserverRef), "auto_mixed", "SaveWriter_WriteObserverRef", GAME_MEMBER(SaveWriter_WriteObserverRef)},
    {EXE_ROW(fn::mixed::function_6D1D80), "auto_mixed", "function_6D1D80", GAME_MEMBER(function_6D1D80)},
    {EXE_ROW(fn::mixed::function_6D1D90), "auto_mixed", "function_6D1D90", GAME_MEMBER(function_6D1D90)},
    {EXE_ROW(fn::mixed::function_6D1DA0), "auto_mixed", "function_6D1DA0", GAME_MEMBER(function_6D1DA0)},
};
extern "C" const x32::Fn k3a_006CDD70 = GAME_MEMBER(FollowObserverMember_Destroy); extern "C" void k3_006CDD70(x32::Cpu& c) { k3a_006CDD70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006CE8A0 = GAME_MEMBER(FollowObserverMember_CopyConstruct); extern "C" void k3_006CE8A0(x32::Cpu& c) { k3a_006CE8A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006CEAD0 = GAME_MEMBER(SaveWriter_WriteObserverRef); extern "C" void k3_006CEAD0(x32::Cpu& c) { k3a_006CEAD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
