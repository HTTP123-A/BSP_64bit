// xnetwork419930_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork419930_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout419930 {
namespace {
// 4C3700
Object_36* STL_ParticipantPairList_AllocateNode(s32 arg1, s32 arg2, Object_35* object) {
    auto* allocate2 = as<Object_36>(allocate(16u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* object2 = &allocate2->field_8;
    if (object2) {
        object2->field_0 = object->field_0;
        object2->field_4 = object->field_4;
    }
    return allocate2;
}

// 4D0D50
void STL_ParticipantPairList_InsertCopiesBefore(s32 value, u32, Object_38* object, s32 arg3, s32 arg4) {
    for (;;) {
        if (arg3 == 0) return;
        auto* allocateNode = exe::STL_ParticipantPairList_AllocateNode(object, object->field_4, arg4);
        exe::STL_ParticipantPairList_GrowCountChecked(value, 1);
        object->field_4.address = addressOf(allocateNode);
        --arg3;
        (*allocateNode->field_4.get()).address = addressOf(allocateNode);
    }
}

// 4D2920
void STL_ParticipantPairList_InsertCopiesAtBegin(Object_40* self, s32 arg1, s32 arg2) {
    exe::STL_ParticipantPairList_InsertCopiesBefore(self, self, *self->field_4.get(), arg1, arg2);
}

// 7BA890
// to polish: 2 places without a name
s32 SessionMessage_ResolveEntityByNetId(SessionMessage* self) {
    const s32 entries = self->entries;
    if (entries >= g_F89A10) return at<s32>(g_F89AA8, (entries - g_F89A60) * 16 + 12);
    return at<s32>(g_F89A54, (entries - g_F89A0C) * 16 + 12);
}

// 80FFD0
UnitMessage* UnitMessage_AddHullTorque_Construct(UnitMessage* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::SessionMessage_ConstructBase(self, 147);
    self->unitId = 0;
    self->isFromGuest = 0;
    self->field_1C = arg1;
    self->field_20 = arg2;
    self->field_4 = 1;
    self->table = kTable_UnitMessage;
    self->field_24 = arg3;
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_ParticipantPairList_AllocateNode), "lanec_network", "STL_ParticipantPairList_AllocateNode", GAME_STDCALL(STL_ParticipantPairList_AllocateNode)},
    {EXE_ROW(fn::other::STL_ParticipantPairList_InsertCopiesBefore), "lanec_network", "STL_ParticipantPairList_InsertCopiesBefore", GAME_MEMBER(STL_ParticipantPairList_InsertCopiesBefore)},
    {EXE_ROW(fn::other::STL_ParticipantPairList_InsertCopiesAtBegin), "lanec_network", "STL_ParticipantPairList_InsertCopiesAtBegin", GAME_MEMBER(STL_ParticipantPairList_InsertCopiesAtBegin)},
    {EXE_ROW(fn::planes::unitOfMessage), "lanec_network", "SessionMessage_ResolveEntityByNetId", GAME_MEMBER(SessionMessage_ResolveEntityByNetId)},
    {EXE_ROW(fn::unitMessage::addHullTorqueConstruct), "lanec_network", "UnitMessage_AddHullTorque_Construct", GAME_MEMBER(UnitMessage_AddHullTorque_Construct)},
};
extern "C" const x32::Fn k3a_004C3700 = GAME_STDCALL(STL_ParticipantPairList_AllocateNode); extern "C" void k3_004C3700(x32::Cpu& c) { k3a_004C3700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0D50 = GAME_MEMBER(STL_ParticipantPairList_InsertCopiesBefore); extern "C" void k3_004D0D50(x32::Cpu& c) { k3a_004D0D50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D2920 = GAME_MEMBER(STL_ParticipantPairList_InsertCopiesAtBegin); extern "C" void k3_004D2920(x32::Cpu& c) { k3a_004D2920(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
