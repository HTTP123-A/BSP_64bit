// by hand: fix_network, 15.12.2026; the judge: proven
#include "session_apply_server_info_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_session_apply_server_info {
namespace {
// 76A7B0
void Session_ApplyServerInfo(Session* self, ServerInfo* info, u32) {
    self->field_128 = info->field_18;
    self->field_12A = info->field_19;
    const char* from = info->name;
    char* to = self->name;
    while ((*to++ = *from++) != 0) {}
    self->field_169 = info->field_3B;
    self->field_129 = info->field_3D;
    self->field_127 = info->field_3C;
    self->field_16C = info->field_40;
    self->field_12D = info->field_45;
    self->field_12C = info->field_44;
    self->field_170 = info->field_48;
    self->field_174 = info->field_4C;
    for (s32 i = 0; i < 14; ++i) self->settings[i] = info->settings[i];
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_ApplyServerInfo), "net_session_apply_server_info", "Session_ApplyServerInfo", GAME_MEMBER(Session_ApplyServerInfo)},
};
extern "C" const x32::Fn k3a_0076A7B0 = GAME_MEMBER(Session_ApplyServerInfo); extern "C" void k3_0076A7B0(x32::Cpu& c) { k3a_0076A7B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
