// xmenu54e6b0y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "xmenu54e6b0y_calls.h"

namespace game::xmenu54e6b0y {
namespace {
// 54E6B0
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
// to polish: 32 places without a name, block left with break
void HudHintsScreen_Update(HudHintsScreen* self, float x1) {
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    auto* copyActiveHintName = exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(self), advance(&string, 8));
    const s32 value = at<s32>(&string, 12);
    const bool yes = copyActiveHintName->length == 0;
    if (value != 0) {
        const s32 value2 = at<s32>(&string, 8) + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(value2);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value, value2, 1);
    }
    if (yes) return;
    const float growTime = self->growTime;
    const float grownTime = self->grownTime;
    if (grownTime >= growTime) {
        if (self->pausing == yes) {
            callVirtual(self->smallText.get(), 13, {1});
            if (self->timeLeft != 0.0f) callVirtual(self->field_44.get(), 13, {1});
            callVirtual(self->smallBack.get(), 22, {&self->smallSize});
            exe::SoundReference_Adopt(&self->playing, 0);
        }
        else {
            callVirtual(self->largeBack.get(), 22, {&self->largeSize});
            self->grownTime = self->growTime;
            callVirtual(self->largeText.get(), 13, {1});
            callVirtual(self->field_3C.get(), 13, {1});
            callVirtual(self->field_40.get(), 13, {1});
            exe::NativeString_Assign(advance(&string, 8), kText_hints_pressa);
            if (g_F88A30 == yes) exe::NativeString_AssignCString(advance(&string, 8), kText_hints_pressenter);
            exe::GuiText_SetLocalisedSource(self->buttonText, yes, advance(&string, 8), 1);
            callVirtual(self->buttonText.get(), 13 /* SetVisible */, {1});
            callVirtual(self->largeTitle.get(), 13, {1});
            exe::SoundReference_Adopt(&self->swap, 0);
            advance(&string, 8)->destroy();
        }
    }
    else {
        const float x = grownTime + x1;
        self->grownTime = x;
        if (self->pausing == 0) {
            auto* smallBack = self->smallBack.get();
            const float x2 = self->smallSize * 0.5f;
            const float x3 = self->field_6C * 0.5f;
            at<float>(&string, 8) = self->smallSize * 0.5f;
            const float x4 = 0.5f * self->field_6C;
            string.length = bitsOf(x);
            const float length2 = floatOf(string.length);
            at<float>(&string, 8) *= length2;
            string.length = bitsOf(growTime);
            const float length3 = floatOf(string.length);
            at<float>(&string, 8) /= length3;
            string.length = bitsOf(length2 * x4 / length3);
            at<float>(&string, 8) += x2;
            string.length = bitsOf(floatOf(string.length) + x3);
            at<float>(&string, 8) = at<float>(&string, 8);
            at<float>(&string, 12) = floatOf(string.length);
            callVirtual(smallBack, 22, {advance(&string, 8)});
        }
        else {
            auto* largeBack = self->largeBack.get();
            string.length = bitsOf(self->largeSize * 0.5f);
            at<float>(&string, 8) = self->field_64 * 0.5f;
            const float x5 = x * 0.5f * self->field_64 / growTime;
            const float x6 = self->largeSize * 0.5f * x / growTime + floatOf(string.length);
            string.length = bitsOf(x6);
            at<float>(&string, 8) = x5 + at<float>(&string, 8);
            string.length = string.length;
            string.characters.address = bitsOf(at<float>(&string, 8));
            callVirtual(largeBack, 22, {&string});
        }
    }
    do {
        if (self->pausing != 0) {
            auto* game2 = g_E188A8.get();
            if (exe::Game_GetEffectiveGameMode(game2) == 8) {
                auto* game3 = g_E188A8.get();
                if (game3->field_634 == 0 && self->grownTime == self->growTime) {
                    exe::Game_SetCinematicMode(game3, 1, 1, 1);
                    exe::InputManager_SetContextLevel5(27);
                }
                if (!exe::InputAction_WasReleasedThisFrame(74) && !exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 14)) return;
                do {
                    exe::Game_SetCinematicMode(g_E188A8, 0, 0, 1);
                    exe::Game_SetHintPause(g_E188A8, 1);
                    exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(0), 27, 0);
                    exe::Game_SetGuiLayersVisible(g_E188A8, 1);
                    self->pausing = 0;
                    self->field_9 = 0;
                    callVirtual(self->largeGroup.get(), 13, {0});
                    exe::Game_SetHintPause(g_E188A8, 0);
                    self->timeLeft = 0.0f;
                    exe::NativeString_Assign(advance(&string, 8), s32(game::exe::var::strings::empty));
                    exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(0), &string);
                    s32 value3{};
                    if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_BASICPLANE)) {
                        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_BASICPLANE2)) {
                            if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_BASICSHIP)) {
                                if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_BASICSUB)) break;
                                value3 = kText_BASICSUB2;
                            }
                            else {
                                value3 = kText_BASICSHIP2;
                            }
                        }
                        else {
                            value3 = kText_BASICPLANE3;
                        }
                    }
                    else {
                        value3 = kText_BASICPLANE2;
                    }
                    exe::NativeString_AssignCString(advance(&string, 8), value3);
                } while (false);
                exe::AwardTracker_FinishActiveHint(exe::AwardTracker_GetSingleton(0));
                if (at<s32>(&string, 8) != 0) exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), advance(&string, 8), 0);
                string.destroy();
                advance(&string, 8)->destroy();
                return;
            }
            if (self->pausing != 0) {
                auto* singleton2 = exe::InputManager_GetSingleton(game2);
                Object_10* object = pointer<Object_10>(singleton2->field_4 + 3552);
                if ((object->field_28 == 0 || !(object->field_24 > 0.0f)) && object->field_20 != 0 && object->field_1C > 0.0f) {
                    exe::TutorialHint_AdvanceBasicStep(self);
                    break;
                }
            }
        }
        if (exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 14)) exe::TutorialHint_AdvanceBasicStep(self);
    } while (false);
    if (self->endless == 0) {
        const float timeLeft = self->timeLeft;
        at<float>(&string, 8) = timeLeft;
        if (timeLeft > 0.0f) {
            self->timeLeft = at<float>(&string, 8) - x1;
        }
        else {
            self->timeLeft = 0.0f;
        }
        if (self->timeLeft == 0.0f) {
            if (!callVirtual<bool>(self->largeGroup.get(), 14)) {
                if (callVirtual<bool>(self->smallGroup.get(), 14)) callVirtual(self->smallGroup.get(), 13, {0});
            }
            else {
                callVirtual(self->largeGroup.get(), 13, {0});
                exe::Game_SetHintPause(g_E188A8, 0);
            }
            exe::AwardTracker_FinishActiveHint(exe::AwardTracker_GetSingleton(0));
        }
    }
}

// 5FAD70
// to polish: block left with break
void HudOrderScreen_Enter(HudOrderScreen* self) {
    callVirtual(self->pages.get(), 13, {0});
    callVirtual(self->field_48.get(), 13, {0});
    callVirtual(self->field_4C.get(), 13, {0});
    callVirtual(self->field_50.get(), 13, {0});
    callVirtual(self->field_54.get(), 13, {1});
    if (self->state != 236) return;
    String string{};
    String string3{};
    String string4{};
    u32 value{};
    u32 value2{};
    do {
        self->field_74 = 0.0f;
        self->field_78 = 1;
        self->field_7C = 0.0f;
        self->field_80 = 1;
        exe::NativeString_Assign(&string, kText_ORDPERMANENT);
        if (!exe::NativeString_NotEqualCaseInsensitive(exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(0), &string4), &string)) {
            auto* copyActiveHintName = exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(0), &string3);
            if (copyActiveHintName->length != 0) {
                value2 = 7u;
                value = 0u;
                break;
            }
            value2 = 7u;
        }
        else {
            value2 = 3u;
        }
        value = 0x1000000u;
    } while (false);
    if (value2 & 4) {
        const s32 characters = string3.characters.address;
        value2 &= 0xFBu;
        if (characters != 0) {
            const s32 value3 = string3.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value3, 1);
        }
    }
    if (value2 & 2) {
        const s32 characters2 = string4.characters.address;
        value2 &= 0xFDu;
        if (characters2 != 0) {
            const s32 value4 = string4.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value4, 1);
        }
    }
    if (value2 & 1) string.destroy();
    if (value >> 24 != 0u) {
        String string2{};
        exe::NativeString_Assign(&string2, kText_ORDPERMANENT);
        exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string2, 0);
        string2.destroy();
    }
    Object_12* child_30{};
    s32 value5{};
    Object_13* table{};
    if (!callVirtual<bool>(g_E188D8.get(), 23, {6})) {
        if (!callVirtual<bool>(g_E188D8.get(), 23, {24})) return;
        const u32 result = callVirtual<u32>(g_E188D8->field_348.get(), 20);
        const u32 value6 = (result & 0xFFFFFF00u) | (result == 1u);
        self->permanent = u8(value6);
        callVirtual(self->field_10.get(), 13, {(value6 & 0xFFFFFF00u) | (u8(value6) == 0)});
        callVirtual(self->field_C.get(), 13, {self->permanent});
        callVirtual(self->field_18.get(), 13, {0});
        callVirtual(self->field_14.get(), 13, {1});
        callVirtual(self->field_1C.get(), 13, {1});
        callVirtual(self->field_34.get(), 13, {1});
        child_30 = self->field_30.get();
        table = pointer<Object_13>(child_30->table);
        value5 = 0;
    }
    else {
        auto* object_14 = g_E188D8.get();
        const u32 result2 = callVirtual<u32>(object_14->field_738.get(), 20);
        const u32 value7 = (result2 & 0xFFFFFF00u) | (result2 == 1u);
        self->permanent = u8(value7);
        callVirtual(self->field_10.get(), 13, {(value7 & 0xFFFFFF00u) | (u8(value7) == 0)});
        callVirtual(self->field_C.get(), 13, {self->permanent});
        callVirtual(self->field_18.get(), 13, {1});
        callVirtual(self->field_14.get(), 13, {0});
        auto* object = ::units::roleOf(object_14).group == 0 ? self->field_28.get() : self->field_2C.get();
        callVirtual(object, 13, {1});
        child_30 = self->field_1C.get();
        table = pointer<Object_13>(child_30->table);
        value5 = 1;
    }
    call(u32(table->field_34), child_30, {value5});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudHintsScreen_Update), "auto_menu", "HudHintsScreen_Update", GAME_MEMBER(HudHintsScreen_Update)},
    {EXE_ROW(fn::menu::HudOrderScreen_Enter), "auto_menu", "HudOrderScreen_Enter", GAME_MEMBER(HudOrderScreen_Enter)},
};
const bool installed = install(rows);
}  // namespace
}
