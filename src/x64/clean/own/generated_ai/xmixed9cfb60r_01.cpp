// xmixed9cfb60r_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmixed9cfb60r_calls.h"

namespace game::xmixed9cfb60r {
namespace {
// 9CFB60
bool TakeoffStateSlow_ShouldLeave(TakeoffStateSlow* self) {
    auto* child_4 = self->field_4.get();
    auto* entityPose_4 = child_4->entityPose_4.get();
    if (!(entityPose_4->field_AA0 > 0.0f)) return true;
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, child_4);
    const float x = entityPose_4->field_FC - self->field_18;
    const float x2 = entityPose_4->field_104 - self->field_20;
    if (!(x * x + 0.0f * 0.0f + x2 * x2 > 3.6e+03f)) return false;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 122);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage;
    sessionMessage.entries = 0;
    exe::Session_RouteMessage(self->field_4->entityPose_4, &sessionMessage, 0, 0);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::TakeoffStateSlow_ShouldLeave), "auto_ai", "TakeoffStateSlow_ShouldLeave", GAME_MEMBER(TakeoffStateSlow_ShouldLeave)},
};
const bool installed = install(rows);
}  // namespace
}
