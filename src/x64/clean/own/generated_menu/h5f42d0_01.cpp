// by hand: fix_menu, 15.12.2026; the judge: weak. 17/12: + the row of the performance overlay. 22.12: + our pages 8 / 9 / 10 (menu/options/video_page.h)
#include "h5f42d0_calls.h"
#include "own/menu/options/perf_overlay_option.h"
#include "own/menu/options/video_page.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h5f42d0 {
namespace {
// 5F42D0
// to polish: long
void OptionsScreen_AdjustFocusedValue(OptionsScreen* self, s32 extra, s32 arg1) {
    Float float_{};
    float_.field_0 = arg1;
    const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(self->list);
    if (selectedIndex >= 0) {
        self->field_250 = 1;
        const u32 value = g_E19650 - 1;
        float local{};
        float local2{};
        switch (s32(value)) {
        case 0: {
            switch (selectedIndex) {
            case 0: {
                const s32 result = exe::function_8D45C0();
                self->field_DC = exe::Int_WrapIntoRange(self->field_DC + float_.field_0, 0, result);
                return;
            }
            case 1: {
                self->field_E0 = self->field_E0 == 0;
                return;
            }
            case 2: {
                self->field_E1 = self->field_E1 == 0;
                return;
            }
            case 3: {
                self->field_E4 = exe::Int_WrapIntoRange(self->field_E4 + float_.field_0, 0, 3);
                return;
            }
            case 4: {
                self->field_E8 = self->field_E8 == 0;
                return;
            }
            case 5: {
                self->field_154 = self->field_154 == 0;
                return;
            }
            case 6: {
                local = 0.5f;
                const float x = float(float_.field_0) * 0.05f + self->field_158;
                local2 = 0.0f;
                float_.field_0 = bitsOf(x);
                self->field_158 = exe::Float_ClampByPointer(&float_, &local2, &local);
                return;
            }
            case 7: {
                self->field_122 = self->field_122 == 0;
                return;
            }
            case 8: {
                self->field_18A = self->field_18A == 0;
                return;
            }
            case perf_option::kRow: {   // 17/12: performance overlay (menu/options/perf_overlay_option.h); acts and is kept at once
                perf_option::flip();
                return;
            }
            }
            break;
        }
        case 1: {
            switch (selectedIndex) {
            case 0: {
                local2 = 1.0f;
                const float x2 = float(float_.field_0) * 0.1f + self->field_F8;
                local = 0.0f;
                float_.field_0 = bitsOf(x2);
                self->field_F8 = exe::Float_ClampByPointer(&float_, &local, &local2);
                exe::Settings_ApplyAudio(&self->field_D8);
                return;
            }
            case 1: {
                local2 = 1.0f;
                const float x3 = float(float_.field_0) * 0.1f + self->field_100;
                local = 0.0f;
                float_.field_0 = bitsOf(x3);
                self->field_100 = exe::Float_ClampByPointer(&float_, &local, &local2);
                exe::Settings_ApplyAudio(&self->field_D8);
                return;
            }
            case 2: {
                local2 = 1.0f;
                const float x4 = float(float_.field_0) * 0.1f + self->field_108;
                local = 0.0f;
                float_.field_0 = bitsOf(x4);
                self->field_108 = exe::Float_ClampByPointer(&float_, &local, &local2);
                exe::Settings_ApplyAudio(&self->field_D8);
                callVirtual(self->speechTest.get(), 13, {1});
                return;
            }
            case 3: {
                local2 = 1.0f;
                const float x5 = float(float_.field_0) * 0.1f + self->field_104;
                local = 0.0f;
                float_.field_0 = bitsOf(x5);
                self->field_104 = exe::Float_ClampByPointer(&float_, &local, &local2);
                exe::Settings_ApplyAudio(&self->field_D8);
                callVirtual(self->effectsTest.get(), 13, {1});
                return;
            }
            }
            break;
        }
        case 2: {
            switch (selectedIndex) {
            case 0: {
                const s32 wrapIntoRange = exe::Int_WrapIntoRange(self->field_150 + float_.field_0, 0, g_F88960);
                self->field_150 = wrapIntoRange;
                self->field_EC = at<s32>(g_F8895C, wrapIntoRange * 8);
                self->field_F0 = at<s32>(g_F8895C, self->field_150 * 8 + 4);
                return;
            }
            case 1: {
                self->field_F6 = self->field_F6 == 0;
                return;
            }
            case 2: {
                const s32 wrapIntoRange2 = exe::Int_WrapIntoRange(self->field_134 + float_.field_0, 0, g_F8896C);
                self->field_134 = wrapIntoRange2;
                self->field_130 = g_F88968.get()[wrapIntoRange2];
                return;
            }
            case 3: {
                self->field_138 = self->field_138 == 0;
                return;
            }
            case 4: {
                local2 = 1e+01f;
                float_.field_0 = bitsOf(float(float_.field_0) + self->field_13C);
                local = -1e+01f;
                self->field_13C = exe::Float_ClampByPointer(&float_, &local, &local2);
                return;
            }
            case 5: {
                self->field_140 = exe::Int_WrapIntoRange(self->field_140 + float_.field_0, 0, 3);
                return;
            }
            case 6: {
                self->field_12C = exe::Int_WrapIntoRange(self->field_12C + float_.field_0, 0, 3);
                return;
            }
            case 7: {
                self->field_15C = self->field_15C == 0;
                return;
            }
            case 8: {
                self->field_144 = self->field_144 == 0;
                return;
            }
            case 9: {
                const s32 value2 = (value & 0xFFFFFF00u) | (self->field_14C == 0);
                self->field_14C = u8(value2);
                auto* object_5 = g_E188A8.get();
                if (object_5->atmosphere_19E8) {
                    exe::CloudManager_SetEnabled(exe::Atmosphere_GetCloudManager(object_5->atmosphere_19E8), value2);
                    return;
                }
                break;
            }
            case 10: {
                const s32 value3 = (value & 0xFFFFFF00u) | (self->field_15E == 0);
                self->field_15E = u8(value3);
                exe::FoliageSystem_SetEnabled(g_F8C210, value3);
                if (self->field_15E != 0) {
                    exe::FoliageSystem_RenderForCamera_Provisional(g_F8C210, extra, g_E188A8->field_19FC, 1.0f);
                    return;
                }
                break;
            }
            case 11: {
                const bool yes = self->field_165 == 0;
                self->field_165 = yes;
                g_F8D39C->field_219 = yes;
                return;
            }
            case 12: {
                const s32 wrapIntoRange3 = exe::Int_WrapIntoRange(self->field_168 + float_.field_0, 0, 3);
                self->field_168 = wrapIntoRange3;
                exe::RenderService_SetFilmEffect(g_F8D39C, wrapIntoRange3);
                return;
            }
            }
            break;
        }
        case 3: {
            switch (selectedIndex) {
            case 0: {
                self->field_188 = self->field_188 == 0;
                return;
            }
            case 1: {
                self->field_118 = self->field_118 == 0;
                return;
            }
            case 2: {
                self->field_11A = self->field_11A == 0;
                return;
            }
            case 3: {
                self->field_11B = self->field_11B == 0;
                return;
            }
            case 4: {
                self->field_119 = self->field_119 == 0;
                return;
            }
            case 5: {
                self->field_11C = self->field_11C == 0;
                return;
            }
            }
            break;
        }
        case ::game::video_page::kGraphics - 1:
        case ::game::video_page::kRealism - 1:
        case ::game::video_page::kSea - 1: {   // 22.12: Graphics and effects / Realism; kept and written at once, so Back asks nothing
            ::game::video_page::adjust(self, int(g_E19650), selectedIndex, float_.field_0);
            self->field_250 = 0;
            return;
        }
        case 6: {
            if (self->field_174 > 0) {
                s32 value_0 = selectedIndex * 24;
                float_.field_0 = value_0;
                auto* p = &self->disabledContent;
                s32 value4 = 0;
                for (;;) {
                    if (exe::NativeString_EqualsInsensitive(*p + value4 * 8, g_F8A304->field_4 + value_0)) {
                        exe::NativeStringPairArray_RemoveSwapLast(p, exe::NativeStringVector_FindCaseInsensitive(p, *p + value4 * 8));
                        return;
                    }
                    ++value4;
                    if (value4 >= self->field_174) break;
                    value_0 = float_.field_0;
                }
            }
            const s32 value5 = selectedIndex * 24;
            auto* p2 = &self->lockedContent;
            const s32 caseInsensitive = exe::NativeStringVector_FindCaseInsensitive(p2, g_F8A304->field_4 + value5);
            exe::NativeStringPairArray_RemoveSwapLast(p2, caseInsensitive);
            if (caseInsensitive == -1) {
                exe::NativeStringVector_Append(&self->disabledContent, g_F8A304->field_4 + value5);
                return;
            }
            break;
        }
        }
    }
}

// ---- functions whose arguments come in registers
void enter_5F42D0(Cpu& c) { enterPrivate(c, 1, [&] { return OptionsScreen_AdjustFocusedValue(incoming<OptionsScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_OptionsScreen_AdjustFocusedValue), "auto_menu", "OptionsScreen_AdjustFocusedValue", enter_5F42D0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005F42D0 = &::game::h5f42d0::enter_5F42D0; extern "C" void k3_005F42D0(x32::Cpu& c) { k3a_005F42D0(c); }   // K3 direct target (batch 6: adapter of this module)
