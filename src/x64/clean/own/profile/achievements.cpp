#include "own/guest_field.h"
#include "achievements_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka3eb20e {
namespace {
// A3EB20
u8 XenonSystemManager_GetActiveSlotByte118(XenonSystemManager* self) {
    return at<u8>(self, self->field_11C + 280);
}

// A3F440
void XLiveManager_ToggleSigninDebounce_Provisional(XLiveManager* self) {
    if (self->field_4 != 0) {
        exe::XLiveManager_RefreshCachedLocalUser_Provisional(self, 1);
        self->field_4 = 0;
        return;
    }
    exe::XLiveManager_RefreshCachedLocalUser_Provisional(self, 0);
    self->field_4 = 1;
    u32 local[4]{};
    auto* result = callVirtual<Object_11*>(g_1090AB0.get(), 8, {local});
    self->field_8 = result->field_0;
    self->field_C = result->field_4;
    self->field_10 = result->field_8;
    self->field_14 = result->field_C;
}

// A3FA70
// to polish: 6 places without a name
void XLiveSystem_PumpAchievements(XLiveSystem* self, s32) {
    auto* child_4 = self->field_360.field_4.get();
    auto* object = &self->field_360;
    if (child_4 && s32(object->field_8.address - addressOf(child_4)) >> 2 != 0) {
        if (self->field_3A8 == 997 || self->field_3A4 != 0 || self->field_384 == 997) {
            auto* p = &self->field_384;
            if (self->field_384 == 997) {
                const s32 result = exe::function_A4D422(p);
                self->field_3A8 = result;
                exe::function_4254B0_2(result, game::exe::var::text::Achievement_Upload_ERROR_x, result);
            }
            else if (exe::function_A4D42E(p, 0, 1) == 0) {
                if (self->field_3A4 > 0) {
                    s32 value = 0;
                    Object_12* child_8{};
                    for (;;) {
                        auto* child_42 = object->field_4.get();
                        bool leave = false;
                        for (;;) {
                            child_8 = object->field_8.get();
                            if (child_42 == child_8) {
                                leave = true;
                                break;
                            }
                            if (child_42->items_0[0] == at<s32>(self->field_3A0, value * 8 + 4)) break;
                            child_42 = advance(child_42, 4);
                        }
                        if (!leave) {
                            const u32 next = hot::guestField(addressOf(child_42), offsetof(Object_12, field_4));
                            const s32 value2 = s32(object->field_8.address - next) >> 2;
                            if (value2 > 0) {
                                const s32 value3 = value2 * 4;
                                exe::memmove_s(child_42, value3, next, value3);
                            }
                            object->field_8.address = addressOf(advance(object->field_8.get(), -4));
                            ++value;
                            if (value >= self->field_3A4) break;
                        }
                        else {
                            ++value;
                            if (value >= self->field_3A4) break;
                        }
                    }
                }
                self->field_3A4 = 0;
                auto* child_3A0 = self->field_3A0.get();
                if (child_3A0) {
                    exe::free(child_3A0);
                    self->field_3A0.address = 0;
                }
                self->field_3A8 = 0;
            }
        }
        else {
            // AwardTracker already owns the local award. Discard only its publication copy.
            object->field_8.address = object->field_4.address;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetActiveSlotByte118), "auto_network", "XenonSystemManager_GetActiveSlotByte118", GAME_MEMBER(XenonSystemManager_GetActiveSlotByte118)},
    {EXE_ROW(fn::network::BSP_XLiveManager_ToggleSigninDebounce_Provisiona), "auto_network", "XLiveManager_ToggleSigninDebounce_Provisional", GAME_MEMBER(XLiveManager_ToggleSigninDebounce_Provisional)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_PumpAchievements), "auto_network", "XLiveSystem_PumpAchievements", GAME_MEMBER(XLiveSystem_PumpAchievements)},
};
extern "C" const x32::Fn k3a_00A3FA70 = GAME_MEMBER(XLiveSystem_PumpAchievements); extern "C" void k3_00A3FA70(x32::Cpu& c) { k3a_00A3FA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3F440 = GAME_MEMBER(XLiveManager_ToggleSigninDebounce_Provisional); extern "C" void k3_00A3F440(x32::Cpu& c) { k3a_00A3F440(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
