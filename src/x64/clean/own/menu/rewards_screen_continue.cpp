// by hand: fix_menu, 15.12.2026; the judge: proven
#include "rewards_screen_continue_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_rewards_screen_continue {
namespace {
// 62B110
void RewardsScreen_Continue(RewardsScreen* self) {
    if (self->field_258 != 0) {
        const s32 value_4 = self->field_238.field_4;
        auto* object = &self->field_238;
        u32 local[2]{};
        exe::STL_Vector_Erase(object, local, object, value_4);
        const s32 value_42 = object->field_4;
        if (value_42 != 0 && object->field_8 - value_42 >> 4 != 0) {
            exe::RewardsScreen_FillRankPage(self);
            return;
        }
        self->field_258 = 0;
        callVirtual(self->field_25C.get(), 13, {0});
        callVirtual(self->field_D4.get(), 24, {1});
        exe::RewardsScreen_RefreshPage(self, self->field_58);
        return;
    }
    g_E188A8->field_610 = 0;
    if (g_E198AC->active != 0) {
        exe::MainMenu_PublishMissionSelection();
        exe::FrontEndManager_PushInterfaceRequest(g_E198AC, 1, 0);
        return;
    }
    const bool result = callVirtual<bool>(g_F8A2FC.get(), 102);
    const s32 value_1FE8 = g_E188A8->field_1FE8;
    const u32 value = ((value_1FE8 == 2) * 65536 & ~(0xFFu << 8)) | g_F8A2FC->field_4D * 256;
    const u32 value2 = (value & ~(0xFFu << 24)) | (value_1FE8 == 1) << 24;
    exe::MultiMenu_PopRequestInterface(g_E198B4);
    if (result && u8(value2 >> 8) != 0) {
        if (u8(value2 >> 16) == 0) {
            if (value2 >> 24 != 0u) {
                g_E08700 = 0;
                if (callVirtual<bool>(g_F8A2FC.get(), 96)) callVirtual(g_F8A2FC.get(), 92, {1});
            }
        }
        else {
            if (callVirtual<bool>(g_F8A2FC.get(), 96)) callVirtual(g_F8A2FC.get(), 92, {1});
            if (callVirtual<bool>(g_F8A2FC.get(), 36)) callVirtual(g_F8A2FC.get(), 35);
            exe::Session_SetMode(&g_E188A8->field_1EF0, 2);
            exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 26);
            g_E19610 = 2;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_RewardsScreen_Continue), "menu_rewards_screen_continue", "RewardsScreen_Continue", GAME_MEMBER(RewardsScreen_Continue)},
};
extern "C" const x32::Fn k3a_0062B110 = GAME_MEMBER(RewardsScreen_Continue); extern "C" void k3_0062B110(x32::Cpu& c) { k3a_0062B110(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
