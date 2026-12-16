// by hand: fix_network, 15.12.2026; the judge: weak
#include "ha48f60_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha48f60 {
namespace {
// A48F60
// to polish: 6 places without a name
void XLiveVoice_ApplyMuteListToRemoteTalkers(XLiveVoice* self) {
    auto* child_78 = self->field_78.get();
    struct { Object_3 part; u8 rest[124]; } local_{};
    Object_3& local = local_.part;
    local.field_0 = 16u;
    callInterface(child_78, 12, {&local, &local.field_8});
    u32 value_0 = local.field_0;
    auto* object = &self->field_108;
    s32 value = 0;
    s32 value2{};
    u32 i{};
    s32 value3{};
    while (object->field_0 != 0) {
        for (i = 0u; i < value_0; ++i) {
            exe::XUserMuteListQuery(value, at<s32>(&local.field_8, s32(i) * 8), at<s32>(&local, s32(i) * 8 + 12), &local.field_4);
            value3 = at<s32>(&local, s32(i) * 8 + 12);
            value2 = at<s32>(&local.field_8, s32(i) * 8);
            callInterface(self->field_78.get(), 18, {value2, value3, value, local.field_4 != 0 ? -1 : 0});
            value_0 = local.field_0;
        }
        ++value;
        object = advance(object, 4);
        if (value != 0) break;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_XLiveVoice_ApplyMuteListToRemoteTalkers), "auto_network", "XLiveVoice_ApplyMuteListToRemoteTalkers", GAME_MEMBER(XLiveVoice_ApplyMuteListToRemoteTalkers)},
};
extern "C" const x32::Fn k3a_00A48F60 = GAME_MEMBER(XLiveVoice_ApplyMuteListToRemoteTalkers); extern "C" void k3_00A48F60(x32::Cpu& c) { k3a_00A48F60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
