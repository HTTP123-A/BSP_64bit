// by hand: fix_network, 15.12.2026; the judge: proven
#include <algorithm>
#include "session_send_game_setup_message_calls.h"

namespace game::net_session_send_game_setup_message {
namespace {
void sendTexts(Session* self, GameSetupMessage& message, s32 part, const TextList& list) {
    message.part = part;
    const s32 count = list.first ? s32(list.last.address - list.first.address) >> 3 : 0;
    for (s32 i = 0; i < count; ++i) {
        const char* from = list.first.get()[i].text();
        size_t length = 0;
        while (length < sizeof message.bytes && from[length]) ++length;
        if (length == sizeof message.bytes) continue;
        std::memcpy(message.bytes, from, length + 1);
        exe::SessionTransport_BroadcastExcept(self->transport, &message, 0);
    }
}

s32 addFlags(GameSetupMessage& message, s32 part, FlagList& list, s32 used) {
    const s32 room = s32(sizeof message.bytes) - used;
    const s32 count = message.counts[part] = std::clamp(list.count, 0, room);
    for (s32 i = 0; i < count; ++i) {
        FlagPlace place{{addressOf(&list)}, list.first, 0};
        exe::STL_BitIterator_Advance(&place, i);
        message.bytes[used++] = (*place.word.get() & 1u << place.bit % 32) != 0;
    }
    return used;
}

s32 addNumbers(GameSetupMessage& message, s32 part, const NumberList& list, s32 used) {
    const s32 wanted = list.first ? s32(list.last.address - list.first.address) >> 2 : 0;
    const s32 room = s32(sizeof message.bytes) - used;
    const s32 count = message.counts[part] = std::clamp(wanted, 0, room);
    for (s32 i = 0; i < count; ++i) message.bytes[used++] = u8(list.first.get()[i]);
    return used;
}

// 773860
void Session_SendGameSetupMessage(Session* self) {
    GameSetupMessage message{};
    exe::SessionMessage_ConstructBase(&message, 22);
    message.field_4 = 1;
    message.vtable = game::exe::var::text::pDv;
    sendTexts(self, message, 0, g_E196CC);
    sendTexts(self, message, 1, g_E196DC);
    sendTexts(self, message, 2, g_E196EC);
    sendTexts(self, message, 3, g_E19768);
    sendTexts(self, message, 4, g_E19778);
    sendTexts(self, message, 5, g_E19788);
    message.part = 6;
    s32 used = addFlags(message, 0, g_E196FC, 0);
    used = addFlags(message, 1, g_E19710, used);
    used = addFlags(message, 2, g_E19724, used);
    used = addNumbers(message, 3, g_E19738, used);
    used = addNumbers(message, 4, g_E19748, used);
    addNumbers(message, 5, g_E19758, used);
    exe::SessionTransport_BroadcastExcept(self->transport, &message, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::sendGameSetup), "net_session_send_game_setup_message", "Session_SendGameSetupMessage", GAME_MEMBER(Session_SendGameSetupMessage)},
};
const bool installed = install(rows);
}  // namespace
}
