// xships803b80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships803b80e_calls.h"

namespace game::xships803b80e {
namespace {
// 803B80
void Recon_ArmRefreshNow() {
    g_F874B8 = -0.0001f;
}

// 803E40
void ReconSlot_SendDetectionLevelsToPeer(ReconSlot* self, s32 arg1) {
    if (g_E188A8->field_1FE4 == 1) {
        auto* child_E0C = self->field_E0C.get();
        SessionMessage sessionMessage{};
        while (child_E0C) {
            const s32 value_28 = self->field_28;
            auto* entity_4 = child_E0C->field_8->entity_4.get();
            exe::SessionMessage_ConstructBase(&sessionMessage, 97);
            auto* object = as<Object_7>(advance(entity_4, value_28 * 52 + 488));
            sessionMessage.name = 0;
            sessionMessage.field_1A = 0;
            sessionMessage.field_4 = 1;
            sessionMessage.direction = 0;
            sessionMessage.vtable = kTable_SessionMessage97;
            if (object->field_10 == 0) {
                sessionMessage.entries = object->field_4;
            }
            else {
                sessionMessage.entries = object->field_8;
            }
            sessionMessage.field_24 = value_28;
            auto* entity_42 = child_E0C->field_8->entity_4.get();
            exe::Entity_SendMessageToPeer(entity_42, at<s32>(g_E188A8, arg1 * 4 + 6348), &sessionMessage);
            child_E0C = child_E0C->field_4.get();
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::Recon_ArmRefreshNow), "auto_ships", "Recon_ArmRefreshNow", GAME_STDCALL(Recon_ArmRefreshNow)},
    {EXE_ROW(fn::ships::ReconSlot_SendDetectionLevelsToPeer), "auto_ships", "ReconSlot_SendDetectionLevelsToPeer", GAME_MEMBER(ReconSlot_SendDetectionLevelsToPeer)},
};
const bool installed = install(rows);
}  // namespace
}
