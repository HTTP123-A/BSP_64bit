// xweapons6fd0d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6fd0d0e_calls.h"

namespace game::xweapons6fd0d0e {
namespace {
// 6FD0D0
void DepthCharge_SendCreateMessage(DepthCharge* self, s32 peerArg) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_BOMB_CREATE_Construct(&sessionMessage, 183, self->field_314->field_C, self);
    sessionMessage.field_120 = self->field_468;
    const float x_470 = self->field_470;
    sessionMessage.vtable = kTable_DepthCharge;
    sessionMessage.field_124 = x_470;
    exe::Entity_SendMessageToPeer(self, peerArg, &sessionMessage);
    sessionMessage.vtable = kTable_SessionMessage;
    exe::NetEntityCreateMessage_Destruct(&sessionMessage);
}

// 6FE730
s32 DummyKamikazePlaneClass_ResolveLinkedClass(DummyKamikazePlaneClass* self, s32 extra) {
    exe::BulletClass_ResolveLinkedClass(self, extra);
    callVirtual(self->field_DC.get(), 4, {0});
    return callVirtual<s32>(self->field_DC.get(), 5);
}

// 6FF100
Object_6* DummyKamikazePlaneClass_CreateEntity(DummyKamikazePlaneClass* self, s32 arg1) {
    auto* new_ = exe::operator_new(1188);
    std::memset(new_, 0, 1188u);
    Object_6* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::DummyKamikazePlane_Construct(new_, arg1);
    }
    construct->dummyKamikazePlaneClass_314.address = addressOf(self);
    return construct;
}

// ---- functions whose arguments come in registers
void enter_6FE730(Cpu& c) { enterPrivate(c, 0, [&] { return DummyKamikazePlaneClass_ResolveLinkedClass(incoming<DummyKamikazePlaneClass*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::DepthCharge_SendCreateMessage), "auto_weapons", "DepthCharge_SendCreateMessage", GAME_MEMBER(DepthCharge_SendCreateMessage)},
    {s32(game::exe::fn::planes::BSP_DummyKamikazePlaneClass_ResolveLinkedClass), "auto_weapons", "DummyKamikazePlaneClass_ResolveLinkedClass", enter_6FE730},
    {EXE_ROW(fn::weapons::DummyKamikazePlaneClass_CreateEntity), "auto_weapons", "DummyKamikazePlaneClass_CreateEntity", GAME_MEMBER(DummyKamikazePlaneClass_CreateEntity)},
};
const bool installed = install(rows);
}  // namespace
}
