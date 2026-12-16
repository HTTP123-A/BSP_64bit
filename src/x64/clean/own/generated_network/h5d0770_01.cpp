// by hand: fix_network, 15.12.2026; the judge: proven
#include "h5d0770_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h5d0770 {
namespace {
// 5D0770
void MultiChatScreen_AddMessageUnlessMuted(MultiChatScreen* self, s32 arg1, u32, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    auto* object_2 = g_E188A8.get();
    const s32 value_18CC = object_2->items_18CC[8].address;
    s32 value_84{};
    s32 value_80{};
    if (value_18CC >= 0 && value_18CC <= 7) {
        auto* child_18CC = object_2->items_18CC[value_18CC].get();
        value_80 = child_18CC->field_80;
        value_84 = child_18CC->field_84;
    }
    else {
        value_84 = -1;
        value_80 = -1;
    }
    if (!exe::VoiceMuteTable_IsMuted(&object_2->field_2080, value_80, value_84, arg6, arg7)) {
        exe::MultiChatScreen_AddMessage(self, arg1, arg3, arg4, arg5);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MultiChatScreen_AddMessageUnlessMuted), "auto_network", "MultiChatScreen_AddMessageUnlessMuted", GAME_MEMBER(MultiChatScreen_AddMessageUnlessMuted)},
};
extern "C" const x32::Fn k3a_005D0770 = GAME_MEMBER(MultiChatScreen_AddMessageUnlessMuted); extern "C" void k3_005D0770(x32::Cpu& c) { k3a_005D0770(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
