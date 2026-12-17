// by hand: fix_rest, 15.12.2026; the judge: proven
#include "plane_send_create_message_calls.h"

namespace game::planes_plane_send_create_message {
namespace {
// 7C2680
void Plane_SendCreateMessage(Plane* self, s32 peer) {
    const s32 member = self->squadron ? exe::PlaneSquadron_MemberIndexOf(self->squadron, self) : -1;
    const bool positive = self->field_AA0 > 0.0f;
    CreateState state{{}, positive, self->field_6B8};
    auto* child_538 = self->field_538.get();
    callVirtual(self, 13, {&state.values});
    PlaneCreateMessage create{};
    exe::SessionMessage_PLANE_CREATE_Construct(&create, child_538->field_70, self, self->squadron, member, self->ordnance, state.values[0], state.values[1], state.values[2], state.field_C, state.field_10);
    exe::Entity_SendMessageToPeer(self, peer, &create);
    const Vec3& scale = self->field_BCC;                                  // the first three of seven words
    if (scale.x != 1.0f || scale.y != 1.0f || scale.z != 1.0f) {
        u32 entries[7];
        std::memcpy(entries, &scale, sizeof entries);
        SessionMessage message{};
        exe::SessionMessage_ConstructBase(&message, 201);
        message.name = 0;
        message.field_1A = 0;
        message.field_4 = 1;
        message.direction = 0;
        message.vtable = game::exe::var::planes::sharesMessage;
        std::memcpy(message.entries, entries, sizeof entries);
        exe::Entity_SendMessageToPeer(self, peer, &message);
        message.vtable = game::exe::vtable::Message;
    }
    create.vtable = game::exe::var::text::pyv;
    exe::NetEntityCreateMessage_Destruct(&create);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::Plane_SendCreateMessage), "planes_plane_send_create_message", "Plane_SendCreateMessage", GAME_MEMBER(Plane_SendCreateMessage)},
};
const bool installed = install(rows);
}  // namespace
}
