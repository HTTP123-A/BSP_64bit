// xmenu603120e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu603120e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu603120e {
namespace {
// 603CA0
// to polish: 39 places without a name, block left with break
void HudPauseScreen_Update(HudPauseScreen* self, u32) {
    struct { String part; u8 rest[48]; } string_{};
    String& string = string_.part;
    if (self->field_10 == 0) {
        auto* singleton = exe::AwardTracker_GetSingleton(self);
        if (singleton->field_84 == 0) {
            callVirtual(self->guiWidget_5C.get(), 13 /* SetVisible */, {0});
            callVirtual(self->guiWidget_60.get(), 13 /* SetVisible */, {0});
        }
        else {
            auto* singleton2 = exe::AwardTracker_GetSingleton(0);
            char* p = pointer<char>(part<s32>(singleton2->field_7C.items_1, 3));
            char* characters = pointer<char>(at<s32>(p, 0));
            s32 length2 = addressOf(&singleton2->field_7C);
            string.characters.address = addressOf(characters);
            string.length = length2;
            bool leave = false;
            for (;;) {
                auto* singleton3 = exe::AwardTracker_GetSingleton(0);
                char* p2 = pointer<char>(part<s32>(singleton3->field_7C.items_1, 3));
                checked::checkIteratorOwner(length2, addressOf(&singleton3->field_7C));
                if (characters == p2) {
                    leave = true;
                    break;
                }
                checked::checkIteratorNode(length2, addressOf(characters));
                auto* copyConstruct = exe::PooledStringList_CopyConstruct(advance(&string, 32), characters + 20);
                const bool yes = copyConstruct->field_8 != 0;
                exe::PooledStringList_ClearStorage(advance(&string, 32));
                exe::free(at<s32>(&string, 36));
                at<s32>(&string, 36) = 0;
                if (yes) break;
                exe::function_4B7DE0(&string);
                characters = string.characters.get();
                length2 = string.length;
            }
            s32 value{};
            if (!leave) {
                callVirtual(self->guiWidget_5C.get(), 13 /* SetVisible */, {1});
                value = 1;
            }
            else {
                callVirtual(self->guiWidget_5C.get(), 13 /* SetVisible */, {0});
                value = 0;
            }
            callVirtual(self->guiWidget_60.get(), 13 /* SetVisible */, {value});
        }
    }
    else {
        exe::GuiScroller_Update(&self->scroller, 1);
        exe::HudPauseScreen_UpdateHints(self);
    }
    bool leave2{};
    s32 value2{};
    do {
        auto* game2 = g_E188A8.get();
        leave2 = false;
        if (game2->field_38) {
            auto* child_38 = game2->field_38.get();
            if (child_38->field_60 == 1) break;
        }
        auto* singleton4 = exe::AwardTracker_GetSingleton(0);
        if (singleton4->field_9C != 0) {
            value2 = 1;
            leave2 = true;
        }
    } while (false);
    if (!leave2) value2 = 0;
    exe::GuiListControl_SetItemVisible(self->guiWidget_13C, 1, value2);
    if (!exe::InputAction_WasPressedThisFrame(75)) {
        if (!exe::InputAction_WasPressedThisFrame(1)) {
            char* p3{};
            s32 value3{};
            if (self->field_10 == 0) {
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(advance(&string, 8), kText_globals_back);
                exe::NativeString_Assign(advance(&string, 16), kText_globals_navigate);
                exe::NativeString_Assign(advance(&string, 24), s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(advance(&string, 32), kText_globals_select);
                auto* mainMenuCommandBar = g_E1930C.get();
                exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, advance(&string, 32), 0, 0, advance(&string, 24), 1, -77, advance(&string, 16), 1, -93, advance(&string, 8), 2, 0, &string, 1);
                advance(&string, 32)->destroy();
                advance(&string, 24)->destroy();
                advance(&string, 16)->destroy();
                advance(&string, 8)->destroy();
                string.destroy();
                exe::NativeString_Assign(advance(&string, 44), s32(game::exe::var::strings::empty));
                exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 44));
                p3 = pointer<char>(at<s32>(&string, 48));
                if (!p3) {
                    exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 15);
                    return;
                }
                value3 = at<s32>(&string, 44);
            }
            else {
                exe::GuiScroller_Update(&self->scroller, 1);
                exe::NativeString_Assign(advance(&string, 32), s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(advance(&string, 24), kText_globals_back);
                exe::NativeString_Assign(advance(&string, 16), kText_globals_navigate);
                exe::NativeString_Assign(advance(&string, 8), s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* mainMenuCommandBar2 = g_E1930C.get();
                exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar2, 0, &string, 1, 0, advance(&string, 8), 1, -77, advance(&string, 16), 1, -93, advance(&string, 24), 2, 0, advance(&string, 32), 1);
                string.destroy();
                advance(&string, 8)->destroy();
                advance(&string, 16)->destroy();
                advance(&string, 24)->destroy();
                p3 = pointer<char>(at<s32>(&string, 36));
                if (!p3) {
                    exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 15);
                    return;
                }
                value3 = at<s32>(&string, 32);
            }
            auto* singleton5 = exe::SizedStoragePool_GetSingleton(p3);
            exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, p3, value3 + 1, 1);
            exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 15);
            return;
        }
        if (self->field_10 != 0) return;
    }
    else if (self->field_10 != 0) {
        exe::HudPauseScreen_ShowPage(self, 0, 0);
        return;
    }
    exe::HudPauseScreen_Resume(self);
    g_E19660 = 0;
}

// 604190
// to polish: 17 places without a name, block left with break
void HudPauseScreen_OnListboxActivate(HudPauseScreen* self, GuiText* guiText, u32) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    Ref<OptionsMenu> local{};
    String string2{};
    String string3{};
    do {
        if (guiText == self->guiText_138.get()) {
            g_E19660 = 0;
            exe::HudPauseScreen_Resume(advance(self, -8));
        }
        else if (guiText == self->guiText_144.get()) {
            g_E19660 = 2;
            at<u8>(self, -4) = 0;
            auto* frontEndScreen_E0 = g_E198C4->frontEndScreen_E0.get();
            frontEndScreen_E0->field_4 = 1;
            frontEndScreen_E0->field_5 = 1;
            exe::FrontEndScreen_CommitVisibility(frontEndScreen_E0);
            callVirtual(frontEndScreen_E0, 6 /* BaseEnter */);
            exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
        }
        else if (guiText == self->guiText_140.get()) {
            g_E19660 = 3;
            at<u8>(self, -4) = 0;
            auto* object_27 = g_E198B8.get();
            if (!object_27) {
                auto* allocate2 = as<OptionsMenu>(allocate(76u));
                local.address = addressOf(allocate2);
                Object_27* construct{};
                if (!allocate2) {
                    construct = nullptr;
                }
                else {
                    construct = exe::OptionsMenu_Construct(allocate2);
                }
                g_E198B8.address = addressOf(construct);
                callVirtual(construct, 1);
                object_27 = g_E198B8.get();
            }
            g_E19650 = 0;
            callVirtual(object_27, 2);
        }
        else {
            if (guiText == self->guiText_148.get()) {
                exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string2, kText_globals_restartmission_FE_xbox_ingame_qu);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton, 4, &string2, 1, kFunction_PromptResult_RestartFromStart, 0, &string3, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                string2.destroy();
                string3.destroy();
            }
            else {
                if (guiText == self->guiText_154.get()) {
                    auto* hudPauseScreen = advance(self, -8);
                    g_E19660 = 1;
                    self->field_F8 = 0.0f;
                    exe::HudPauseScreen_BuildHintList(hudPauseScreen);
                    self->widgetListenerVtable = 1;
                    callVirtual(hudPauseScreen->widgets.get(), 13 /* SetVisible */, {0});
                    callVirtual(hudPauseScreen->field_18.get(), 13, {1});
                    exe::FrontEndFrame_SelectDefault();
                    callVirtual(hudPauseScreen->cheatList.get(), 24 /* SetActive */, {1});
                    exe::GuiListbox_SelectIndex(hudPauseScreen->cheatList, 0);
                    exe::GuiListbox_SetListener(hudPauseScreen->cheatList, &hudPauseScreen->widgetListenerVtable);
                    callVirtual(hudPauseScreen->cheatList.get(), 32 /* RefreshSelection */, {1});
                    callVirtual(self->field_54.get(), 13, {0});
                    callVirtual(self->field_58.get(), 13, {0});
                    break;
                }
                if (guiText == self->guiText_14C.get()) {
                    exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string3, kText_globals_quit_FE_xbox_ingame_quitting_glo);
                    at<s32>(&string, 8) = 1;
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton2, 4, &string3, 1, kFunction_PromptResult_QuitMission, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                }
                else {
                    if (guiText != self->guiText_150.get()) break;
                    exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string3, kText_globals_exitprogram_globals_areyousure);
                    at<s32>(&string, 8) = 1;
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton3 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton3, 6, &string3, 1, kFunction_PromptResult_SetQuitFlag, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                }
                exe::NativeString_DestroyStorage(&string3);
                exe::NativeString_DestroyStorage(&string2);
            }
            exe::FrontEndPrompt_FocusLastNavigation(exe::MenuPromptScreen_GetSingleton(0));
        }
    } while (false);
    if (self->widgetListenerVtable != 0) {
        auto* guiListbox_24 = self->guiListbox_24.get();
        self->stringListHead = guiListbox_24->firstOfPage;
        const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(guiListbox_24);
        self->stringListSize = selectedIndex;
        auto* sizedStoragePool_118 = self->sizedStoragePool_118.get();
        local.address = self->stringListHead + selectedIndex;
        void* p = &self->field_114;
        string3.characters.address = addressOf(sizedStoragePool_118);
        auto* result = exe::function_5FD220(p, &string2, &local);
        checked::checkIteratorOwner(at<u32>(result, 0), addressOf(p));
        if (result->sizedStoragePool_4.get() != string3.characters.get()) {
            local.address = self->stringListSize + self->stringListHead;
            String string4{};
            auto* result2 = exe::function_5FD220(p, &string4, &local);
            checked::checkIteratorNode(at<u32>(result2, 0), result2->sizedStoragePool_4.address);
            exe::NativeString_CopyConstruct(&string3, result2->sizedStoragePool_4.get() + 16);
            char* p2 = pointer<char>(at<s32>(self->field_120.sizedStoragePool_4.get(), 0));
            auto* length_error_std = &self->field_120;
            bool leave = false;
            for (;;) {
                string2.characters.address = length_error_std->sizedStoragePool_4.address;
                checked::checkIterator(addressOf(length_error_std) == addressOf(length_error_std));
                if (p2 == string2.characters.get()) {
                    leave = true;
                    break;
                }
                checked::checkIterator(u32(addressOf(p2)) != at<u32>(length_error_std, 4));
                if (exe::NativeString_EqualsInsensitive(p2 + 8, &string3)) break;
                checked::checkIterator(u32(addressOf(p2)) != at<u32>(length_error_std, 4));
                p2 = pointer<char>(at<s32>(p2, 0));
            }
            if (!leave) {
                local.address = self->stringListSize + self->stringListHead;
                auto* result3 = exe::function_5FD220(&self->field_114, &string2, &local);
                checked::checkIteratorNode(at<u32>(result3, 0), result3->sizedStoragePool_4.address);
                exe::function_5FE8B0(length_error_std, result3->sizedStoragePool_4.get() + 16);
            }
            else {
                local.address = self->stringListSize + self->stringListHead;
                String string5{};
                auto* result4 = exe::function_5FD220(&self->field_114, &string5, &local);
                checked::checkIteratorNode(at<u32>(result4, 0), result4->sizedStoragePool_4.address);
                auto* sizedStoragePool_4 = length_error_std->sizedStoragePool_4.get();
                local.address = addressOf(exe::NativeRenderResourceAliasNode_AllocateCopy(sizedStoragePool_4, at<s32>(sizedStoragePool_4, 4), result4->sizedStoragePool_4.get() + 16));
                exe::NativeAliasList_GrowCount(length_error_std, 1);
                auto* local2 = local.get();
                at<s32>(sizedStoragePool_4, 4) = addressOf(local2);
                (*local2->field_4.get()).address = addressOf(local2);
            }
            exe::HudPauseScreen_BuildHintList(advance(self, -8));
            self->guiListbox_24->firstOfPage = self->stringListHead;
            exe::GuiListbox_RebuildPage(self->guiListbox_24);
            exe::GuiListbox_SelectIndex(self->guiListbox_24, self->stringListSize);
            callVirtual(self->guiListbox_24.get(), 32 /* RefreshSelection */, {0});
            string3.destroy();
        }
    }
}

// 604890
void HudPauseCheatScreen_Register(HudPauseCheatScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_GUI_pause_cheat));
    self->guiWidget_8.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
}

// 605410
void HudGaugeNeedle_SetValue(HudGaugeNeedle* self, float x1) {
    float x_18 = self->field_18;
    if (x_18 > x1) x_18 = x1;
    self->field_1C = x_18;
    const float x_10 = self->field_10;
    float x = std::fmod(x_18 / self->field_18 * self->field_0 * self->field_14 + x_10, 6.2831855f);
    if (-3.1415927f >= x) {
        x += 6.2831855f;
    }
    else if (x > 3.1415927f) x -= 6.2831855f;
    callVirtual(self->field_4.get(), 17, {x});
}

// 6054C0
void update_phase_widgets(BSP* self, s32 arg1) {
    Math math{};
    math.field_0 = floatOf(arg1);
    auto* order = self->order.get();
    self->field_20 = math.field_0;
    if (order) {
        const float x = math.field_0 / self->field_18;
        math.field_0 = (x + x) * 3.1415927f + self->count;
        exe::Math_WrapAngleInPlace_Provisional(&math);
        const float x2 = self->model == 0 ? math.field_0 : -0.0f - math.field_0;
        math.field_0 = x2;
        callVirtual(order, 17, {math.field_0});
    }
    auto* child_8 = self->field_8.get();
    if (!child_8) return;
    const float x3 = self->field_20 / self->field_1C;
    math.field_0 = (x3 + x3) * 3.1415927f + self->count;
    exe::Math_WrapAngleInPlace_Provisional(&math);
    const float x4 = self->model == 0 ? math.field_0 : -0.0f - math.field_0;
    math.field_0 = x4;
    callVirtual(child_8, 17, {math.field_0});
}

// 60D430
void PleaseWaitScreen_Register(PleaseWaitScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_PleaseWait));
    self->background0c.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_Background_Icon));
    auto* childByName = exe::GuiWidget_FindChildByName(self->background0c, &string2, 1);
    auto* characters = string2.characters.get();
    self->progress.address = addressOf(childByName);
    if (characters) {
        Object_14* object = pointer<Object_14>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
    }
    self->field_10 = -1.0f;
}

// 60D570
void PleaseWaitScreen_RenderFrameNow() {
    auto* object_40 = g_E19698.get();
    if (object_40 && object_40->field_5 != 0) {
        Object_39 local2{};
        local2.field_8 = 0;
        local2.field_C = 0;
        local2.field_10 = 0;
        exe::function_4D6790(&local2.field_4, &object_40->field_8);
        local2.field_0 = g_E18D48->field_1C;
        exe::function_4D6790(&local2.field_4, &local2);
        Object_38 local{};
        local.field_10 = 0.1f;
        exe::function_4D35D0(&local, &local2.field_4);
        auto* orCreate = exe::GuiManager_GetOrCreate(0);
        exe::GuiManager_UpdatePageList(orCreate, local.field_0, local.field_4, local.field_8, local.field_C, local.field_10);
        exe::Game_TryBeginRenderFrame(g_E188A8);
        exe::Game_Render(g_E188A8, 0);
        exe::Game_FinishRenderFrame(g_E188A8);
        const s32 value_8 = local2.field_8;
        if (value_8 != 0) exe::free(value_8);
    }
}

// 60D650
void PleaseWaitScreen_WorkerFrame(PleaseWaitScreen* self) {
    Object_42 local2{};
    local2.field_8 = 0;
    local2.field_C = 0;
    local2.field_10 = 0;
    local2.pleaseWaitScreen_0.address = addressOf(self);
    exe::function_4D6790(&local2.field_4, &local2);
    Object_38 local{};
    local.field_10 = 0.1f;
    exe::function_4D35D0(&local, &local2.field_4);
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_UpdatePageList(orCreate, local.field_0, local.field_4, local.field_8, local.field_C, local.field_10);
    const s32 value_8 = local2.field_8;
    if (value_8 != 0) exe::free(value_8);
}

// 60D980
void HudScoringScreen_Exit(HudScoringScreen* self) {
    exe::GuiListbox_ClearRows(self->guiListbox_18);
    auto* mainMenuCommandBar = g_E1930C.get();
    auto* p = &mainMenuCommandBar->shown;
    if (mainMenuCommandBar->shown != 0) callVirtual(mainMenuCommandBar, 7);
    mainMenuCommandBar->active = 0;
    *p = 0;
    exe::FrontEndScreen_CommitVisibility(mainMenuCommandBar);
    auto* child_3C = self->field_3C.get();
    if (child_3C) {
        callVirtual(child_3C, 1, {1});
        self->field_3C.address = 0;
    }
    auto* child_40 = self->field_40.get();
    if (child_40) {
        callVirtual(child_40, 1, {1});
        self->field_40.address = 0;
    }
}

// 60DBC0
// to be polished: plain form, because: plain form asked for
void enter_60DBC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    edi = ecx;
    ecx = memory<u32>(game::exe::var::theGame);
    word10 = 0x46u;
    ebx = edx;
    enter(c, entry - 0x10, game::exe::fn::input::actionRepeats, game::exe::fn::camera::BSP_HudScoringScreen_ListboxInputFilter + 0x14);  // FrontEnd_ActionEdgeOrRepeat
    memory<u8>(edi) = u8(u8(eax));
    ecx = memory<u32>(game::exe::var::theGame);
    word10 = 0x47u;
    enter(c, entry - 0x10, game::exe::fn::input::actionRepeats, game::exe::fn::camera::BSP_HudScoringScreen_ListboxInputFilter + 0x23);  // FrontEnd_ActionEdgeOrRepeat
    memory<u8>(ebx) = u8(u8(eax));
    ecx = memory<u32>(game::exe::var::theGame);
    word10 = 0x4Au;
    enter(c, entry - 0x10, game::exe::fn::input::actionRepeats, game::exe::fn::camera::BSP_HudScoringScreen_ListboxInputFilter + 0x32);  // FrontEnd_ActionEdgeOrRepeat
    ecx = arg1;
    memory<u8>(ecx) = u8(u8(eax));
    esi = memory<u32>(game::exe::var::inputDevices);
    eax = memory<u32>(esi + 0x94);
    esi += 0x90u;
    if (eax == 0) goto at60DC80;
    edx = memory<u32>(esi + 8);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (zero) goto at60DC80;
    if (eax == 0) goto at60DC26;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at60DC2B;
at60DC26:
    enter(c, entry - 0xC, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_HudScoringScreen_ListboxInputFilter + 0x6B);  // LIBCRT_unmatched_00bf6713
at60DC2B:
    edx = memory<u32>(esi + 4);
    esi = memory<u32>(edx);
    if (esi == 0) goto at60DC80;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x24);
    word10 = 0xAu;
    ecx = esi;
    enter(c, entry - 0x10, edx, game::exe::fn::camera::BSP_HudScoringScreen_ListboxInputFilter + 0x7F);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69D0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at60DC52;
    eax = 1;
    goto at60DC54;
at60DC52:
    eax = 0;
at60DC54:
    memory<u8>(edi) = u8(memory<u8>(edi) | u8(eax));
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x24);
    word10 = 0xAu;
    ecx = esi;
    enter(c, entry - 0x10, edx, game::exe::fn::camera::BSP_HudScoringScreen_ListboxInputFilter + 0xA1);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at60DC7C;
    edi = wordC;
    eax = 1;
    memory<u8>(ebx) = u8(memory<u8>(ebx) | u8(eax));
    esi = word8;
    ebx = word4;
    c.esp = entry + 8; return;
at60DC7C:
    eax = 0;
    memory<u8>(ebx) = u8(memory<u8>(ebx) | u8(eax));
at60DC80:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

// 60DD10
void HudScoringScreen_Close(HudScoringScreen* self) {
    self->headerGroup10 = 0;
    if (g_E188A8->sessionMode != 0) {
        exe::MultiMenu_PopRequestInterface(g_E198B4);
        exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
        return;
    }
    auto* frontEndScreen_D8 = g_E198C4->frontEndScreen_D8.get();
    frontEndScreen_D8->field_4 = 1;
    frontEndScreen_D8->field_5 = 1;
    exe::FrontEndScreen_CommitVisibility(frontEndScreen_D8);
    callVirtual(frontEndScreen_D8, 6 /* BaseEnter */);
    exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
}

// ---- functions whose arguments come in registers
void enter_604890(Cpu& c) { enterPrivate(c, 0, [&] { return HudPauseCheatScreen_Register(incoming<HudPauseCheatScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_60D430(Cpu& c) { enterPrivate(c, 0, [&] { return PleaseWaitScreen_Register(incoming<PleaseWaitScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudPauseScreen_Update), "auto_menu", "HudPauseScreen_Update", GAME_MEMBER(HudPauseScreen_Update)},
    {EXE_ROW(fn::menu::HudPauseScreen_OnListboxActivate), "auto_menu", "HudPauseScreen_OnListboxActivate", GAME_MEMBER(HudPauseScreen_OnListboxActivate)},
    {s32(game::exe::fn::hud::BSP_HudPauseCheatScreen_Register), "auto_menu", "HudPauseCheatScreen_Register", enter_604890},
    {EXE_ROW(fn::hud::BSP_HudGaugeNeedle_SetValue), "auto_menu", "HudGaugeNeedle_SetValue", GAME_MEMBER(HudGaugeNeedle_SetValue)},
    {EXE_ROW(fn::menu::update_phase_widgets), "auto_menu", "update_phase_widgets", GAME_MEMBER(update_phase_widgets)},
    {s32(game::exe::fn::other::BSP_PleaseWaitScreen_Register), "auto_menu", "PleaseWaitScreen_Register", enter_60D430},
    {EXE_ROW(fn::render::BSP_PleaseWaitScreen_RenderFrameNow), "auto_menu", "PleaseWaitScreen_RenderFrameNow", GAME_STDCALL(PleaseWaitScreen_RenderFrameNow)},
    {EXE_ROW(fn::hud::waitWorker), "auto_menu", "PleaseWaitScreen_WorkerFrame", GAME_MEMBER(PleaseWaitScreen_WorkerFrame)},
    {EXE_ROW(fn::menu::HudScoringScreen_Exit), "auto_menu", "HudScoringScreen_Exit", GAME_MEMBER(HudScoringScreen_Exit)},
    {s32(game::exe::fn::camera::BSP_HudScoringScreen_ListboxInputFilter), "auto_menu", "HudScoringScreen_ListboxInputFilter", enter_60DBC0},
    {EXE_ROW(fn::hud::BSP_HudScoringScreen_Close), "auto_menu", "HudScoringScreen_Close", GAME_MEMBER(HudScoringScreen_Close)},
};
extern "C" const x32::Fn k3a_00605410 = GAME_MEMBER(HudGaugeNeedle_SetValue); extern "C" void k3_00605410(x32::Cpu& c) { k3a_00605410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0060D570 = GAME_STDCALL(PleaseWaitScreen_RenderFrameNow); extern "C" void k3_0060D570(x32::Cpu& c) { k3a_0060D570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0060DD10 = GAME_MEMBER(HudScoringScreen_Close); extern "C" void k3_0060DD10(x32::Cpu& c) { k3a_0060DD10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
