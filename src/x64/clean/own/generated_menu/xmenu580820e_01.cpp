// xmenu580820e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu580820e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu580820e {
namespace {
// 580820
void MainMenu_PositionHighlight(MainMenu* self, GuiWidget* guiWidget) {
    callVirtual(self->guiWidget_294.get(), 13 /* SetVisible */, {1});
    exe::GuiWidget_FitRelativeToSource(guiWidget, self->guiWidget_294, 0);
    auto* size = exe::GuiWidget_GetSize(self->guiWidget_294);
    const float x_0 = size->field_0;
    auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_294);
    const float x = size2->field_4 + 0.0027777778f;
    auto* guiWidget_294 = self->guiWidget_294.get();
    Object_6 local{};
    local.field_0 = x_0;
    local.field_4 = x;
    callVirtual(guiWidget_294, 22 /* SetSize */, {&local});
}

// 581970
// to polish: 6 places without a name, block left with break
u8 MainMenuWidgetListener_Current0C(MainMenuScreen* self, s32 arg1) {
    u8* child_F0{};
    if (callVirtual<s32>(pointer<void>(arg1), 23) == 3) {
        auto* child_F02 = pointer<Object_12>(arg1)->field_F0.get();
        if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E19508);
        if (*child_F02 != 180) {
            child_F0 = pointer<Object_12>(arg1)->field_F0.get();
            if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E19508);
            if (*child_F0 != 182) return u8(addressOf(child_F0));
        }
        if (g_E08874.get() - 4 <= pointer<u8>(0x4)) at<float>(&self->mapPoints[2], 8) = 0.0f;
        const float x = pointer<Object_12>(arg1)->field_D4 == 0 ? 1.0f : 0.5f;
        return u8(callVirtual<s32>(pointer<void>(arg1), 19, {x}));
    }
    child_F0 = g_E08874.get();
    if (s32(addressOf(child_F0)) >= 4) {
        do {
            if (s32(addressOf(child_F0)) <= 8) {
                if (arg1 == at<s32>(&self->mapPoints[4], 8)) {
                    child_F0 = pointer<u8>(at<u8>(&self->mapPoints[5], 1));
                }
                else {
                    if (arg1 != at<s32>(&self->mapPoints[4], 12)) {
                        if (arg1 == at<s32>(&self->mapPoints[5], 8) || arg1 == s32(self->mapPoints[5].field_4.address)) {
                            exe::GuiScroller_SetAutoScroll(&self->field_194, 0, 0, 0);
                            break;
                        }
                        if (arg1 != self->field_1F4) break;
                        exe::GuiScroller_EndThumbDrag(&self->field_194);
                        break;
                    }
                    child_F0 = pointer<u8>(at<u8>(&self->mapPoints[5], 0));
                }
                if (u8(addressOf(child_F0)) == 0) return u8(addressOf(child_F0));
            }
            else {
                if (child_F0 != pointer<u8>(0x9)) return u8(addressOf(child_F0));
                if (arg1 != self->field_30C && arg1 != self->field_308) {
                    if (arg1 == self->field_374) exe::GuiScroller_EndThumbDrag(&self->field_314);
                }
                else {
                    exe::GuiScroller_SetAutoScroll(&self->field_314, 0, 0, 0);
                }
            }
        } while (false);
        if (callVirtual<s32>(pointer<void>(arg1), 23) == 6) {
            return u8(callVirtual<s32>(pointer<void>(arg1), 34, {pointer<Object_12>(arg1)->field_D4 != 0, 0, 1.0f}));
        }
        child_F0 = callVirtual<u8*>(pointer<void>(arg1), 23);
        if (child_F0 == pointer<u8>(0x12)) {
            child_F0 = callVirtual<u8*>(pointer<void>(arg1), 33, {pointer<Object_12>(arg1)->field_D4 != 0});
        }
    }
    return u8(addressOf(child_F0));
}

// 581B20
// to polish: 4 places without a name, block left with break
u8 MainMenuWidgetListener_Current18(MainMenuScreen* self, s32 arg1, s32 arg2) {
    u8* child_F0{};
    if (callVirtual<s32>(pointer<void>(arg1), 23) == 3) {
        auto* child_F02 = pointer<Object_12>(arg1)->field_F0.get();
        if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E19508);
        bool yes = *child_F02 == 167;
        auto* child_F03 = pointer<Object_12>(arg1)->field_F0.get();
        if (!child_F03) child_F03 = pointer<u8>(game::exe::var::data::data_E19508);
        if (*child_F03 == 165) yes = true;
        auto* child_F04 = pointer<Object_12>(arg1)->field_F0.get();
        if (!child_F04) child_F04 = pointer<u8>(game::exe::var::data::data_E19508);
        if (*child_F04 == 163) yes = true;
        auto* child_F05 = pointer<Object_12>(arg1)->field_F0.get();
        if (!child_F05) child_F05 = pointer<u8>(game::exe::var::data::data_E19508);
        if (*child_F05 == 162) yes = true;
        auto* child_F06 = pointer<Object_12>(arg1)->field_F0.get();
        if (!child_F06) child_F06 = pointer<u8>(game::exe::var::data::data_E19508);
        if (*child_F06 == 180) yes = true;
        child_F0 = pointer<Object_12>(arg1)->field_F0.get();
        if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E19508);
        if (*child_F0 != 182 && !yes) return u8(addressOf(child_F0));
        const float x = u8(arg2) == 0 ? 1.0f : 0.5f;
        return u8(callVirtual<s32>(pointer<void>(arg1), 19, {x}));
    }
    child_F0 = g_E08874.get();
    if (s32(addressOf(child_F0)) >= 4) {
        do {
            bool yes2{};
            if (s32(addressOf(child_F0)) <= 8) {
                if (arg1 == at<s32>(&self->mapPoints[4], 8)) {
                    if (at<u8>(&self->mapPoints[5], 1) == 0) return u8(addressOf(child_F0));
                    break;
                }
                if (arg1 == at<s32>(&self->mapPoints[4], 12)) {
                    if (at<u8>(&self->mapPoints[5], 0) == 0) return u8(addressOf(child_F0));
                    break;
                }
                if (arg1 != self->field_1F4) {
                    if (arg1 != self->field_528) break;
                    const s32 value = u8(arg2);
                    self->field_52C = u8(value);
                    return u8(value);
                }
                yes2 = self->field_1DC != 0;
            }
            else {
                if (child_F0 != pointer<u8>(0x9)) return u8(addressOf(child_F0));
                if (arg1 != self->field_374) break;
                yes2 = self->field_35C != 0;
            }
            if (yes2) return u8(addressOf(child_F0));
        } while (false);
        if (callVirtual<s32>(pointer<void>(arg1), 23) == 6) {
            return u8(callVirtual<s32>(pointer<void>(arg1), 34, {u8(arg2) != 0, 0, 1.0f}));
        }
        child_F0 = callVirtual<u8*>(pointer<void>(arg1), 23);
        if (child_F0 == pointer<u8>(0x12)) child_F0 = callVirtual<u8*>(pointer<void>(arg1), 33, {u8(arg2) != 0});
    }
    return u8(addressOf(child_F0));
}

// 581CE0
// to polish: 8 places without a name
void MainMenuScreen_LayoutMissionRow(MainMenuScreen* self, s32 list) {
    const s32 global_E194DC = g_E194DC;
    auto* object = advance(&self->mapPoints[0], s32(u32(list) << 4));   // the exe: shl eax,4 / lea edi,[eax+esi+0x134] wraps at 32 bits (list is made-up in the judge)
    checked::checkIndex<12>(object, global_E194DC);
    auto* child_42 = object->field_4.get();
    const s32 value = global_E194DC * 3;
    auto* p = as<Vec3>(child_42 + value);
    const float zoom = self->zoom;
    const float x = p->y * zoom;
    const float x2 = zoom * p->z;
    at<float>(&self->mapPoints[5], 0) = child_42[value] * zoom;
    self->mapPoints[5].field_4.address = bitsOf(x);
    at<float>(&self->mapPoints[5], 8) = x2;
    at<float>(&self->mapPoints[5], 8) = 0.0f;
    const float x3 = self->field_1A4 + at<float>(&self->mapPoints[5], 12) + at<float>(&self->mapPoints[5], 0);
    at<float>(&self->mapPoints[5], 0) = x3;
    const float x4 = self->field_1A8 + self->field_194.field_0 + floatOf(self->mapPoints[5].field_4.address);
    self->mapPoints[5].field_4.address = bitsOf(x4);
    const float x5 = at<float>(&self->mapPoints[5], 8) + self->inputWidget + self->field_198;
    at<float>(&self->mapPoints[5], 8) = x5;
}

// 5830A0
void MainMenuScreen_ReleaseMissionPreview(MainMenuScreen* self) {
    auto* child_574 = self->field_574.get();
    if (child_574) callVirtual(child_574, 2, {0});
    auto* child_5742 = self->field_574.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_5742) {
        if (call<s32>(u32(global_CE2220), 0, {&child_5742->field_4}) == 0) callVirtual(child_5742, 0);
        self->field_574.address = 0;
    }
    self->field_574.address = 0;
    auto* previews = self->previews.get();
    if (previews && call<s32>(u32(global_CE2220), 0, {&previews->field_4}) == 0) callVirtual(previews, 0);
    self->previews.address = 0;
}

// 583E50
void MainMenu_ClearObjectiveRows(MainMenu* self) {
    auto* child_2C8 = self->field_2C8.get();
    if (child_2C8) {
        callVirtual(child_2C8, 13, {0});
        self->field_2C8.address = 0;
        callVirtual(self->field_244.get(), 13, {0});
        callVirtual(self->field_248.get(), 13, {0});
    }
    Object_15 local{};
    if (self->field_2C4 != 0) {
        auto* child_2B8 = self->field_2B8.get();
        if (child_2B8) callVirtual(child_2B8, 1, {1});
        auto* child_2BC = self->field_2BC.get();
        if (child_2BC) callVirtual(child_2BC, 1, {1});
        auto* child_2C0 = self->field_2C0.get();
        if (child_2C0) callVirtual(child_2C0, 1, {1});
        auto* object = &self->field_280;
        auto* child_0 = self->field_280.field_4->field_0.get();
        for (;;) {
            auto* child_4 = object->field_4.get();
            checked::checkIterator(addressOf(object) == addressOf(object));
            if (child_0 == child_4) break;
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            auto* child_8 = child_0->field_8.get();
            if (child_8) callVirtual(child_8, 1, {1});
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            child_0 = child_0->field_0.get();
        }
        s32 value_0 = at<s32>(pointer<u8>(self->field_298.field_4), 0);
        auto* object2 = &self->field_298;
        for (;;) {
            local.field_4 = object2->field_4;
            checked::checkIterator(addressOf(object2) == addressOf(object2));
            if (value_0 == local.field_4) break;
            checked::checkIterator(u32(value_0) != at<u32>(object2, 4));
            auto* child_82 = pointer<Object_22>(value_0)->field_8.get();
            if (child_82) callVirtual(child_82, 1, {1});
            checked::checkIterator(u32(value_0) != at<u32>(object2, 4));
            value_0 = pointer<Object_22>(value_0)->field_0;
        }
        auto* object3 = &self->field_2A4;
        s32 value_02 = at<s32>(pointer<u8>(self->field_2A4.field_4), 0);
        for (;;) {
            local.field_4 = object3->field_4;
            checked::checkIterator(addressOf(object3) == addressOf(object3));
            if (value_02 == local.field_4) break;
            checked::checkIterator(u32(value_02) != at<u32>(object3, 4));
            auto* child_83 = pointer<Object_22>(value_02)->field_8.get();
            if (child_83) callVirtual(child_83, 1, {1});
            checked::checkIterator(u32(value_02) != at<u32>(object3, 4));
            value_02 = pointer<Object_22>(value_02)->field_0;
        }
        auto* child_42 = object->field_4.get();
        auto* child_02 = child_42->field_0.get();
        child_42->field_0.address = addressOf(child_42);
        auto* child_43 = object->field_4.get();
        child_43->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        if (child_02 != object->field_4.get()) {
            for (;;) {
                auto* child_03 = child_02->field_0.get();
                exe::free(child_02);
                if (child_03 == object->field_4.get()) break;
                child_02 = child_03;
            }
        }
        const s32 value_4 = object2->field_4;
        s32 value_03 = pointer<Object_22>(value_4)->field_0;
        pointer<Object_22>(value_4)->field_0 = value_4;
        const s32 value_42 = object2->field_4;
        pointer<Object_22>(value_42)->field_4 = value_42;
        object2->field_8 = 0;
        if (value_03 != object2->field_4) {
            for (;;) {
                const s32 value_04 = pointer<Object_22>(value_03)->field_0;
                exe::free(value_03);
                if (value_04 == object2->field_4) break;
                value_03 = value_04;
            }
        }
        const s32 value_43 = object3->field_4;
        s32 value_05 = pointer<Object_22>(value_43)->field_0;
        pointer<Object_22>(value_43)->field_0 = value_43;
        const s32 value_44 = object3->field_4;
        pointer<Object_22>(value_44)->field_4 = value_44;
        object3->field_8 = 0;
        if (value_05 != object3->field_4) {
            for (;;) {
                const s32 value_06 = pointer<Object_22>(value_05)->field_0;
                exe::free(value_05);
                if (value_06 == object3->field_4) break;
                value_05 = value_06;
            }
        }
    }
    self->field_2C4 = 0;
    auto* guiWidget_1B8 = self->guiWidget_1B8.get();
    local.field_0 = self->field_558 + 0.0f;
    local.field_4 = bitsOf(self->field_55C + 0.0f);
    local.field_8 = 0.0f + self->field_560;
    exe::GuiWidget_SetResolvedPosition(guiWidget_1B8, &local);
    exe::GuiWidget_SetListenerFields(self->guiWidget_1B8, &self->field_40, 0);
}

// 5845D0
void MainMenuScreen_AdvanceBackgroundMovie(MainMenuScreen* self, s32 extra) {
    const s32 value = self->items_44[5] + 1;
    self->items_44[5] = value % 3;
    exe::GuiMovie_Stop(self->guiMovie_340, value / 3);
    String string{};
    string.construct(pointer<char>(kText_bik));
    auto* characters = string.characters.get();
    String string2{};
    String string3{};
    String string4{};
    const s32 concat = exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(&string3, kText_movies_FE_bg_0, extra, exe::NativeString_FromInt(&string4, self->items_44[self->items_44[5]])), &string2, &string);
    exe::GuiMovie_SetSource(self->guiMovie_340, concat, 0);
    string2.destroy();
    string3.destroy();
    string4.destroy();
    if (characters) {
        const s32 value2 = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
    }
    exe::GuiMovie_Start(self->guiMovie_340);
}

// 584A30
u8 FrontEnd_IsIntroMovieActive() {
    String string{};
    string.construct(pointer<char>(kText_movies_midwaytheme_bik));
    const bool isNamedClipPlaying = exe::MoviePlayer_IsNamedClipPlaying(g_E18D48, &string);
    auto* characters = string.characters.get();
    const s32 value = isNamedClipPlaying;
    if (characters) {
        const s32 value2 = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
    }
    return u8(value);
}

// 5853C0
// to polish: 16 places without a name
void MainMenu_BuildMultiplayerPage(MainMenu* self) {
    String string{};
    string.construct(pointer<char>(kText_FE_main_multiplayer_title));
    exe::FrontEndFrame_Select(12, 0, 0, &string);
    string.destroy();
    exe::FrontEndFrame_SetFlag(2, 0);
    g_E08874.address = addressOf(pointer<u8>(0x3));
    callVirtual(self->field_2F0.get(), 13, {0});
    callVirtual(self->field_3DC.get(), 13, {0});
    callVirtual(self->guiWidget_1B8.get(), 13 /* SetVisible */, {0});
    callVirtual(self->field_41C.get(), 13, {0});
    exe::GuiListbox_SetListener(self->guiWidget_1B8, 0);
    exe::GuiListbox_ClearRows(self->guiWidget_1B8);
    s32 value = 0;
    do {
        auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_238, 0);
        exe::GuiListbox_InsertRow(self->guiWidget_1B8, cloneSubtree, 0, 0);
        exe::GuiText_SetLocalisedCString(cloneSubtree, 0, table_E08820[value], 1);
        cloneSubtree->field_D8 = value;
        ++value;
    } while (value < 2);
    exe::GuiListbox_SelectIndex(self->guiWidget_1B8, g_E194CC);
    exe::GuiListbox_SetListener(self->guiWidget_1B8, &self->field_8);
    callVirtual(self->guiWidget_1B8.get(), 32, {1});
    callVirtual(self->guiWidget_1B8.get(), 13 /* SetVisible */, {1});
    callVirtual(self->guiWidget_1B8.get(), 24 /* SetActive */, {1});
    self->guiWidget_1B8->field_14A = 1;
    exe::GuiListbox_ResetHighlight(self->guiWidget_1B8, 1, 1);
    auto* guiWidget_1B8 = self->guiWidget_1B8.get();
    const float x = self->field_558 + 0.0f;
    const float x2 = self->field_55C + 0.0f;
    string.length = bitsOf(0.0f + self->field_560);
    struct { String part; u8 rest[44]; } string2_{};
    String& string2 = string2_.part;
    at<float>(&string2, 40) = x;
    at<float>(&string2, 44) = x2;
    at<float>(&string2, 48) = floatOf(string.length);
    exe::GuiWidget_SetResolvedPosition(guiWidget_1B8, advance(&string2, 40));
    exe::GuiWidget_SetListenerFields(self->guiWidget_1B8, &self->field_40, 0);
    advance(&string2, 32)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string2, 24)->construct(pointer<char>(kText_globals_back));
    advance(&string2, 16)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string2, 8)->construct(pointer<char>(kText_globals_navigate));
    string2.construct(pointer<char>(kText_globals_select));
    auto* mainMenuCommandBar = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, &string2, 0, -77, advance(&string2, 8), 1, 0, advance(&string2, 16), 1, -93, advance(&string2, 24), 2, 0, advance(&string2, 32), 1);
    string2.destroy();
    advance(&string2, 8)->destroy();
    advance(&string2, 16)->destroy();
    advance(&string2, 24)->destroy();
    advance(&string2, 32)->destroy();
    auto* object_27 = g_E198B4.get();
    g_E08878 = -1;
    if (object_27) {
        if (object_27->multiMainMenu_44) {
            exe::MultiMainMenu_ResetFlags(object_27->multiMainMenu_44);
            object_27 = g_E198B4.get();
        }
        if (object_27 && object_27->field_40) object_27->field_40->field_F4 = 0;
    }
}

// 585B40
bool MainMenu_CheckConnectionGate() {
    if (callVirtual<bool>(g_F8A2FC.get(), 5)) return true;
    String string3{};
    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
    String string2{};
    exe::NativeString_Assign(&string2, kText_FE_multi_cablelost_live);
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
    exe::MenuPromptScreen_Raise(singleton, 2, &string2, 2, 0, 0, &string3, 0, 0, string.length, string.characters, 1);
    string2.destroy();
    string3.destroy();
    return false;
}

// 585C50
void MainMenuScreen_PlayTestSpeech(MainMenuScreen* self, Object_30* object) {
    Ref<Object_30> local2{};
    local2.address = addressOf(object);
    Ref<Object_31> local{};
    auto* acquireByName = exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, local2);
    auto* acquireByName2 = (*acquireByName).get();
    auto* previews = self->previews.get();
    if (previews != acquireByName2) {
        self->previews.address = addressOf(acquireByName2);
        hold(acquireByName2);
        if (previews && call<s32>(imported(kImport_InterlockedDecrement), 0, {&previews->field_4}) == 0) callVirtual(previews, 0);
    }
    auto* local3 = local.get();
    if (local3 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(local3, 4)}) == 0) callVirtual(local3, 0);
    String string{};
    if (!(g_E19510 & 1)) {
        global<u32>(game::exe::var::data::data_E19510) |= 1;
        exe::NativeString_Assign(&string, kText_GUITestSpeech);
        const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, &string);
        auto* characters = string.characters.get();
        g_E1950C = classByName;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    string.construct(pointer<char>(kText_Normal));
    auto* soundManager = g_F8BBD8.get();
    const s32 value_570 = g_E198AC->field_58->field_570;
    const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string);
    auto* trackedSound = exe::SoundManager_CreateTrackedSound(soundManager, &local2, value_570, g_E1950C, typeByName, 1);
    auto* child_58 = g_E198AC->field_58.get();
    auto* trackedSound2 = (*trackedSound).get();
    auto* child_574 = child_58->field_574.get();
    auto* p = &child_58->field_574;
    if (child_574 != trackedSound2) {
        (*p).address = addressOf(trackedSound2);
        hold(trackedSound2);
        if (child_574 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_574->field_4}) == 0) callVirtual(child_574, 0);
    }
    auto* local22 = local2.get();
    if (local22) {
        letGo(local22);
        local2.address = 0;
    }
    string.destroy();
}

// 588280
// to polish: 2 places without a name
void MainMenuWidgetListener_Current1C(MainMenuScreen* self) {
    auto* guiWidget_2E8 = self->guiWidget_2E8.get();
    u32 local[3]{};
    if (guiWidget_2E8) {
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(guiWidget_2E8, local);
        self->items_44[40] = bitsOf(resolvedPosition->x);
        self->items_44[41] = bitsOf(resolvedPosition->y);
        self->items_44[42] = bitsOf(resolvedPosition->z);
    }
    auto* child_4 = as<GuiWidget>(self->mapPoints[4].field_4.get());
    if (child_4) {
        auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(child_4, local);
        self->field_518 = resolvedPosition2->x;
        self->field_51C = resolvedPosition2->y;
        self->field_520 = resolvedPosition2->z;
    }
    auto* object = &self->field_FC;
    s32 value = 5;
    for (;;) {
        const s32 value_0 = object->field_0;
        checked::checkIteratorRange(at<u32>(object, -4), value_0);
        const s32 value2 = at<s32>(object, -4);
        checked::checkIteratorRange(value2, object->field_0);
        checked::checkIterator(addressOf(object) - 8 != 0);
        if (value2 != value_0) object->field_0 = exe::STL_Vector12_MoveForward(value_0, object->field_0, value2);
        object = advance(object, 16);
        const s32 value3 = value - 1;
        if (value == 1) {
            exe::GuiScroller_RecaptureBasePositions(&self->field_194);
            exe::GuiScroller_RecaptureBasePositions(&self->field_314);
            return;
        }
        value = value3;
    }
}

// ---- functions whose arguments come in registers
void enter_5845D0(Cpu& c) { enterPrivate(c, 0, [&] { return MainMenuScreen_AdvanceBackgroundMovie(incoming<MainMenuScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_MainMenu_PositionHighlight), "auto_menu", "MainMenu_PositionHighlight", GAME_MEMBER(MainMenu_PositionHighlight)},
    {EXE_ROW(fn::menu::MainMenuWidgetListener_Current0C), "auto_menu", "MainMenuWidgetListener_Current0C", GAME_MEMBER(MainMenuWidgetListener_Current0C)},
    {EXE_ROW(fn::menu::MainMenuWidgetListener_Current18), "auto_menu", "MainMenuWidgetListener_Current18", GAME_MEMBER(MainMenuWidgetListener_Current18)},
    {EXE_ROW(fn::menu::MainMenuScreen_LayoutMissionRow), "auto_menu", "MainMenuScreen_LayoutMissionRow", GAME_MEMBER(MainMenuScreen_LayoutMissionRow)},
    {EXE_ROW(fn::script::BSP_MainMenuScreen_ReleaseMissionPreview), "auto_menu", "MainMenuScreen_ReleaseMissionPreview", GAME_MEMBER(MainMenuScreen_ReleaseMissionPreview)},
    {EXE_ROW(fn::mainMenu::clearObjectiveRows), "auto_menu", "MainMenu_ClearObjectiveRows", GAME_MEMBER(MainMenu_ClearObjectiveRows)},
    {s32(game::exe::fn::mainMenuScreen::advanceBackgroundMovie), "auto_menu", "MainMenuScreen_AdvanceBackgroundMovie", enter_5845D0},
    {EXE_ROW(fn::other::BSP_FrontEnd_IsIntroMovieActive), "auto_menu", "FrontEnd_IsIntroMovieActive", GAME_STDCALL(FrontEnd_IsIntroMovieActive)},
    {EXE_ROW(fn::hud::BSP_MainMenu_BuildMultiplayerPage), "auto_menu", "MainMenu_BuildMultiplayerPage", GAME_MEMBER(MainMenu_BuildMultiplayerPage)},
    {EXE_ROW(fn::hud::BSP_MainMenu_CheckConnectionGate), "auto_menu", "MainMenu_CheckConnectionGate", GAME_STDCALL(MainMenu_CheckConnectionGate)},
    {EXE_ROW(fn::mainMenuScreen::playTestSpeech), "auto_menu", "MainMenuScreen_PlayTestSpeech", GAME_MEMBER(MainMenuScreen_PlayTestSpeech)},
    {EXE_ROW(fn::menu::MainMenuWidgetListener_Current1C), "auto_menu", "MainMenuWidgetListener_Current1C", GAME_MEMBER(MainMenuWidgetListener_Current1C)},
};
extern "C" const x32::Fn k3a_00583E50 = GAME_MEMBER(MainMenu_ClearObjectiveRows); extern "C" void k3_00583E50(x32::Cpu& c) { k3a_00583E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005830A0 = GAME_MEMBER(MainMenuScreen_ReleaseMissionPreview); extern "C" void k3_005830A0(x32::Cpu& c) { k3a_005830A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00584A30 = GAME_STDCALL(FrontEnd_IsIntroMovieActive); extern "C" void k3_00584A30(x32::Cpu& c) { k3a_00584A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005853C0 = GAME_MEMBER(MainMenu_BuildMultiplayerPage); extern "C" void k3_005853C0(x32::Cpu& c) { k3a_005853C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00585C50 = GAME_MEMBER(MainMenuScreen_PlayTestSpeech); extern "C" void k3_00585C50(x32::Cpu& c) { k3a_00585C50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
