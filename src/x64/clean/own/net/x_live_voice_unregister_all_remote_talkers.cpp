// by hand: fix_rest, 15.12.2026; the judge: proven
#include "x_live_voice_unregister_all_remote_talkers_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_x_live_voice_unregister_all_remote_talkers {
namespace {
// A49070
// to polish: 4 places without a name
s32 XLiveVoice_UnregisterAllRemoteTalkers(XLiveVoice* self) {
    const s32 value = 0;
    for (u32 i = 0u; i < self->field_7C; ++i) {
        auto* child_80 = self->field_80.get();
        callInterface(self->field_78.get(), 11, {at<s32>(child_80, s32(i) * 56), at<s32>(child_80, s32(i) * 56 + 4)});
    }
    self->field_7C = 0u;
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_XLiveVoice_UnregisterAllRemoteTalkers), "net_x_live_voice_unregister_all_remote_talkers", "XLiveVoice_UnregisterAllRemoteTalkers", GAME_MEMBER(XLiveVoice_UnregisterAllRemoteTalkers)},
};
extern "C" const x32::Fn k3a_00A49070 = GAME_MEMBER(XLiveVoice_UnregisterAllRemoteTalkers); extern "C" void k3_00A49070(x32::Cpu& c) { k3a_00A49070(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
