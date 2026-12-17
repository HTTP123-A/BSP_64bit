// by hand: fix_network, 15.12.2026; the judge: proven
#include "session_message_16_read_calls.h"

namespace game::net_session_message_16_read {
namespace {
// 75CDB0
void SessionMessage16_Read(SessionMessage16* self, Packet* packet) {
    BitCursor* const reader = &packet->reader;
    exe::BitCursor_ReadUnsignedByte(reader, &self->field_10, 8);
    for (SmoothedRemainderTriplet& triplet : self->triplets) {
        exe::BitCursor_ReadNumericFloat(reader, &triplet.first, 0, 0, 1.0f, 10);
        exe::BitCursor_ReadNumericFloat(reader, &triplet.second, 0, 0, 1.0f, 10);
        exe::SmoothedRemainderTriplet_Update(&triplet, triplet.first, triplet.second);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage16_Read), "net_session_message_16_read", "SessionMessage16_Read", GAME_MEMBER(SessionMessage16_Read)},
};
const bool installed = install(rows);
}  // namespace
}
