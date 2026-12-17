// by hand: fix_network, 15.12.2026; the judge: proven
#include "session_message_formation_set_write_calls.h"

namespace game::net_session_message_formation_set_write {
namespace {
// 77A1A0
void SessionMessage_FORMATION_SET_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 3);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 8);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, self->field_28, self->field_24 * 4, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, self->position, self->field_24 * 4, 0, 1, 0x7f7fffff, 32);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_FORMATION_SET_Write), "net_session_message_formation_set_write", "SessionMessage_FORMATION_SET_Write", GAME_MEMBER(SessionMessage_FORMATION_SET_Write)},
};
const bool installed = install(rows);
}  // namespace
}
