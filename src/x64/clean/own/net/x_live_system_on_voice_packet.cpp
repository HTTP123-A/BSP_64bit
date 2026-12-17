// by hand: fix_network, 15.12.2026; the judge: proven
#include "x_live_system_on_voice_packet_calls.h"

namespace game::net_x_live_system_on_voice_packet {
namespace {
// A44000
void XLiveSystem_OnVoicePacket(XLiveSystem* self, VoicePacket* packet) {
    if (self->field_84 != 0 && !exe::function_A43F40(self, packet->xuidLow, packet->xuidHigh)) return;
    MenuManager* menuManager = g_E198B4.get();
    const bool talking = menuManager && (self->field_2210->field_5D4 == 13 || exe::MenuManager_HasScreen(menuManager, 20, 0));
    if (self->field_1D28 == 0 || !talking) return;
    self->field_1F34 = 0.0f;
    const Xuid sender{packet->xuidLow, packet->xuidHigh};
    for (u32 i = 0; packet->first && i < u32((packet->last.address - packet->first.address) / VOICE_FRAME); ++i) {
        exe::XLiveVoice_SubmitIncomingChatData(&self->field_1C24, advance(packet->first, s32(i) * VOICE_FRAME), VOICE_FRAME, &sender);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_OnVoicePacket), "net_x_live_system_on_voice_packet", "XLiveSystem_OnVoicePacket", GAME_MEMBER(XLiveSystem_OnVoicePacket)},
};
const bool installed = install(rows);
}  // namespace
}
