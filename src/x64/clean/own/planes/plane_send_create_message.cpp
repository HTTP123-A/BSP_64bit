#include "airframe.h"
#include "own/shared/removed.h"
#include <limits>
// by hand: fix_rest, 15.12.2026; the judge: proven
#include "plane_send_create_message_calls.h"

namespace game::planes_plane_send_create_message {
namespace {
// 7C2680
void Plane_SendCreateMessage(Plane* self, s32 peer) {
    const s32 member = self->squadron ? exe::PlaneSquadron_MemberIndexOf(self->squadron, self) : -1;
    const bool positive = planes::statusOf(reinterpret_cast<planes::Plane*>(self)).launchDelay > 0.0f;
    CreateState state{{}, positive, self->field_6B8};
    auto* child_538 = self->field_538.get();
    callVirtual(self, 13, {&state.values});
    PlaneCreateMessage create{};
    exe::SessionMessage_PLANE_CREATE_Construct(&create, child_538->field_70, self, self->squadron, member, static_cast<s32>(planes::bayOf(self).loadout), state.values[0], state.values[1], state.values[2], state.field_C, state.field_10);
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

#include "own/generated_network/xnetwork7bd240e_calls.h"
#include "own/generated_planes/xplanes7681f0e_calls.h"

namespace game::xnetwork7bd240e {
namespace {
SessionMessage* createPlaneMessage(SessionMessage* message, s32 kind, Object_4* plane, Object_5* squadron,
                                   s32 member, s32 loadout, float x, float y, float z, s32 delayed, s32 flags) {
    exe::NetEntityCreateMessage_Construct(message, 192, kind, plane, 1);
    message->vtable = kText_pyv;
    message->field_110 = squadron ? u16(squadron->field_174) : 0;
    message->field_114 = x;
    message->field_118 = bitsOf(y);
    message->field_11C = z;
    message->field_120 = member;
    message->field_124 = loadout;
    message->field_128 = u8(call<s32>(u32(*plane->field_170.get()), &plane->field_170));
    message->field_12A = u8(delayed);
    message->field_129 = u8(planes::statusOf(reinterpret_cast<planes::Plane*>(plane)).state);
    message->field_12C = flags;
    return message;
}

void sendFlightToHost(Plane* plane, s32 holder) {
    removedRow("7C29F0 sendFlightToHost");
}
x32::Rep messageRows[] = {
    {EXE_ROW(fn::planes::BSP_SessionMessage_PLANE_CREATE_Construct), "planes_messages", "createPlaneMessage", GAME_MEMBER(createPlaneMessage)},
    {EXE_ROW(fn::network::Plane_SendSyncMessage), "planes_messages", "sendFlightToHost", GAME_MEMBER(sendFlightToHost)},
};
extern "C" const x32::Fn k3a_007BD3E0 = GAME_MEMBER(createPlaneMessage); extern "C" void k3_007BD3E0(x32::Cpu& c) { k3a_007BD3E0(c); }   // K3 direct target
const bool messagesInstalled = install(messageRows);

}
}

namespace game::xplanes7681f0e {
namespace {
void buildFlightDelta(Plane* plane, Ref<Object_16>* peer) {
    const s32 state = planes::statusOf(reinterpret_cast<planes::Plane*>(plane)).state;
    if (state < 4 || state > 7) return;
    const s32 role = *peer ? (*peer)->field_20 : 8;
    const u8 local = call<u8>(game::exe::fn::other::BSP_UnitHasRoleSlotValue, plane, {role});
    // Distance bands and the number of ticks between updates.
    call(game::exe::fn::other::BSP_Replication_BuildSyncDelta, 0,
         {plane, peer, local, 0.0f, 1, 400.0f, 3, 800.0f, 6, 1200.0f, 10,
          1600.0f, 15, 3000.0f, 20, (std::numeric_limits<float>::max)(), 35});
}

s32 sendFlightToPeer(Plane* plane, Ref<Object_16>* peer, s32 force) {
    removedRow("7C2880 sendFlightToPeer");
}
x32::Rep messageRows[] = {
    {EXE_ROW(fn::planes::BSP_Plane_BuildReplicationDelta), "planes_messages", "buildFlightDelta", GAME_MEMBER(buildFlightDelta)},
    {EXE_ROW(fn::planes::Plane_SendControlStateMessage), "planes_messages", "sendFlightToPeer", GAME_MEMBER(sendFlightToPeer)},
};
const bool messagesInstalled = install(messageRows);

}
}
