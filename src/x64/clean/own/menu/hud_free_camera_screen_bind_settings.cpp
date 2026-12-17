// by hand: fix_network, 15.12.2026; the judge: proven
#include "hud_free_camera_screen_bind_settings_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_hud_free_camera_screen_bind_settings {
namespace {
// 540D50
// to polish: 13 places without a name
void HudFreeCameraScreen_BindSettings(HudFreeCameraScreen* self) {
    auto* singleton = exe::GameSettings_GetSingleton(self);
    FreeCameraEffectRecord freeCameraEffectRecord{};
    freeCameraEffectRecord.field_0 = 0.0f;
    freeCameraEffectRecord.field_4 = 0.0f;
    freeCameraEffectRecord.field_8 = 0.0f;
    freeCameraEffectRecord.field_C = 0.0f;
    freeCameraEffectRecord.field_10 = 0.0f;
    freeCameraEffectRecord.field_14 = 0.0f;
    freeCameraEffectRecord.field_18 = 0;
    freeCameraEffectRecord.name.length = 0;
    freeCameraEffectRecord.name.characters.address = 0;
    freeCameraEffectRecord.first.address = 0;
    freeCameraEffectRecord.second.address = 0;
    freeCameraEffectRecord.third.address = 0;
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        const s32 value_740 = singleton->field_740;
        if (value_740 == 0) break;
        const u32 value3 = (singleton->field_744 - value_740) / 48;
        if (value >= value3) break;
        const s32 value_7402 = singleton->field_740;
        String* string = pointer<String>(singleton->field_740 + value2);
        auto* first = freeCameraEffectRecord.first.get();
        freeCameraEffectRecord.field_10 = at<float>(string, 28);
        freeCameraEffectRecord.field_14 = at<float>(string, 32);
        Object_5* object = pointer<Object_5>(at<s32>(string, 36));
        if (first != object) {
            freeCameraEffectRecord.first.address = addressOf(object);
            hold(object);
            if (first && call<s32>(imported(game::exe::var::imports::interlockedDecrement), 0, {&first->field_4}) == 0) callVirtual(first, 0);
        }
        Object_6* object2 = pointer<Object_6>(at<s32>(string, 40));
        auto* second = freeCameraEffectRecord.second.get();
        if (second != object2) {
            freeCameraEffectRecord.second.address = addressOf(object2);
            hold(object2);
            if (second && call<s32>(imported(game::exe::var::imports::interlockedDecrement), 0, {&second->field_4}) == 0) callVirtual(second, 0);
        }
        Object_7* object3 = pointer<Object_7>(at<s32>(string, 44));
        auto* third = freeCameraEffectRecord.third.get();
        if (third != object3) {
            freeCameraEffectRecord.third.address = addressOf(object3);
            hold(object3);
            if (third && call<s32>(imported(game::exe::var::imports::interlockedDecrement), 0, {&third->field_4}) == 0) callVirtual(third, 0);
        }
        freeCameraEffectRecord.field_4 = at<float>(string, 12);
        freeCameraEffectRecord.field_C = at<float>(string, 24);
        freeCameraEffectRecord.field_8 = at<float>(string, 20);
        freeCameraEffectRecord.field_18 = at<u8>(string, 16);
        freeCameraEffectRecord.field_0 = at<float>(string, 8);
        freeCameraEffectRecord.name.assign(*string);
        exe::function_540CA0(&self->field_4, &freeCameraEffectRecord);
        value2 += 48;
        ++value;
    }
    const s32 value_7403 = singleton->field_740;
    if (value_7403 != 0) {
        const s32 value4 = (singleton->field_744 - value_7403) / 48;
        if (value4 != 0) {
            exe::FreeCameraEffectRecord_Destroy(&freeCameraEffectRecord);
            return;
        }
    }
    exe::HudFreeCameraScreen_AcquireTestEffects(&freeCameraEffectRecord);
    exe::function_540CA0(&self->field_4, &freeCameraEffectRecord);
    exe::FreeCameraEffectRecord_Destroy(&freeCameraEffectRecord);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_HudFreeCameraScreen_BindSettings), "menu_hud_free_camera_screen_bind_settings", "HudFreeCameraScreen_BindSettings", GAME_MEMBER(HudFreeCameraScreen_BindSettings)},
};
extern "C" const x32::Fn k3a_00540D50 = GAME_MEMBER(HudFreeCameraScreen_BindSettings); extern "C" void k3_00540D50(x32::Cpu& c) { k3a_00540D50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
