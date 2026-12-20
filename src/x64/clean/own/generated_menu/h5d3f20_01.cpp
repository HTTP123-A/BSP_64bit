// by hand: fix_menu, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h5d3f20_calls.h"

namespace game::h5d3f20 {
namespace {
// 5D3F20
// to polish: 25 places without a name
u8 HudPauseMultiScreen_Update(s32 value, float x1) {
    auto* hudPauseScreen_D8 = g_E198C4->hudPauseScreen_D8.get();
    const s32 value_10 = hudPauseScreen_D8->field_10;
    struct { String part; u8 rest[48]; } string_{};
    String& string = string_.part;
    string.length = value;
    if (value_10 == 0) {
        auto* singleton = exe::AwardTracker_GetSingleton(value);
        if (singleton->field_84 == 0) {
            callVirtual(pointer<HudPauseMultiScreen>(value)->left.get(), 13, {0});
            callVirtual(pointer<HudPauseMultiScreen>(value)->right.get(), 13, {0});
        }
        else {
            auto* singleton2 = exe::AwardTracker_GetSingleton(0);
            auto* child_80 = singleton2->field_80.get();
            auto* child_0 = child_80->field_0.get();
            void* p = &singleton2->field_7C;
            at<s32>(&string, 48) = addressOf(child_0);
            at<s32>(&string, 44) = addressOf(p);
            bool leave = false;
            for (;;) {
                auto* singleton3 = exe::AwardTracker_GetSingleton(0);
                auto* child_802 = singleton3->field_80.get();
                checked::checkIteratorOwner(addressOf(p), addressOf(&singleton3->field_7C));
                if (child_0 == child_802) {
                    leave = true;
                    break;
                }
                checked::checkIteratorNode(addressOf(p), addressOf(child_0));
                auto* copyConstruct = exe::PooledStringList_CopyConstruct(advance(&string, 32), &child_0->field_14);
                const bool yes = copyConstruct->field_8 != 0;
                exe::PooledStringList_ClearStorage(advance(&string, 32));
                exe::free(at<s32>(&string, 36));
                at<s32>(&string, 36) = 0;
                if (yes) break;
                exe::function_4B7DE0(advance(&string, 44));
                child_0 = pointer<Object_7>(at<s32>(&string, 48));
                p = pointer<void>(at<s32>(&string, 44));
            }
            s32 value2{};
            if (!leave) {
                value = string.length;
                callVirtual(pointer<HudPauseMultiScreen>(value)->left.get(), 13, {1});
                value2 = 1;
            }
            else {
                value = string.length;
                callVirtual(pointer<HudPauseMultiScreen>(value)->left.get(), 13, {0});
                value2 = 0;
            }
            callVirtual(pointer<HudPauseMultiScreen>(value)->right.get(), 13, {value2});
        }
    }
    else {
        exe::GuiScroller_Update(&hudPauseScreen_D8->scroller, 1);
        exe::HudPauseScreen_UpdateHints(g_E198C4->hudPauseScreen_D8);
    }
    const float timer = pointer<HudPauseMultiScreen>(value)->timer;
    auto* game2 = g_E188A8.get();
    string.length = bitsOf(timer);
    if (timer > 0.0f && game2->paused == 0) {
        pointer<HudPauseMultiScreen>(value)->timer = floatOf(string.length) - x1;
    }
    else if (exe::InputAction_WasPressedThisFrame(75) || exe::InputAction_WasPressedThisFrame(1)) {
        auto* singleton4 = exe::MenuPromptScreen_GetSingleton(0);
        if (singleton4->field_4 == 0) {
            auto* hudPauseScreen_D82 = g_E198C4->hudPauseScreen_D8.get();
            if (hudPauseScreen_D82->field_10 != 0) return u8(exe::HudPauseScreen_ShowPage(hudPauseScreen_D82, 0, 1));
            const s32 togglePauseMenu = exe::Game_TogglePauseMenu(g_E188A8);
            g_E19550 = 0;
            return u8(togglePauseMenu);
        }
    }
    advance(&string, 32)->construct(pointer<char>(kText_globals_back));
    advance(&string, 24)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 16)->construct(pointer<char>(kText_globals_navigate));
    advance(&string, 8)->construct(pointer<char>(game::exe::var::strings::empty));
    string.construct(pointer<char>(kText_globals_select));
    auto* mainMenuCommandBar = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, &string, 0, 0, advance(&string, 8), 1, -77, advance(&string, 16), 1, 0, advance(&string, 24), 1, -93, advance(&string, 32), 2);
    string.destroy();
    advance(&string, 8)->destroy();
    advance(&string, 16)->destroy();
    advance(&string, 24)->destroy();
    advance(&string, 32)->destroy();
    advance(&string, 44)->construct(pointer<char>(game::exe::var::strings::empty));
    exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 44));
    advance(&string, 44)->destroy();
    return exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 16);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudPauseMultiScreen_Update), "auto_menu", "HudPauseMultiScreen_Update", GAME_MEMBER(HudPauseMultiScreen_Update)},
};
const bool installed = install(rows);
}  // namespace
}
