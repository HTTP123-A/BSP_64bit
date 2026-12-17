// by hand: fix_network, 15.12.2026; the judge: proven
#include "x_live_system_refresh_talker_flags_calls.h"

namespace game::net_x_live_system_refresh_talker_flags {
namespace {
// A44150
void XLiveSystem_RefreshTalkerFlags(XLiveSystem* self, u8 muteAll) {
    PlayerList* players = callVirtual<PlayerList*>(self, 32 /* GetPlayerList */);
    PlayerNode* node = players->head->next.get();
    PlayerNode* const end = callVirtual<PlayerList*>(self, 32 /* GetPlayerList */)->head.get();
    bool anybodyHeard = false;
    for (; node != end; node = node->next.get()) {
        if (node->field_42 == 0 && node->field_34 == 0) anybodyHeard = true;
    }
    if (muteAll != 0 && (muteAll != 1 || anybodyHeard)) return;
    PlayerNode* const first = callVirtual<PlayerList*>(self, 32 /* GetPlayerList */)->head->next.get();
    exe::XLiveVoice_SetMuteAllAndReapply(&self->field_1C24, first->field_38, muteAll);
    if (muteAll == 1) callVirtual(self, 60, {self->field_1D40});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_RefreshTalkerFlags), "net_x_live_system_refresh_talker_flags", "XLiveSystem_RefreshTalkerFlags", GAME_MEMBER(XLiveSystem_RefreshTalkerFlags)},
};
const bool installed = install(rows);
}  // namespace
}
