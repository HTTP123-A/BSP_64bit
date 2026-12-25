// last3_list.h - 597870 MainMenu_BuildMissionListPage as plain C++ ([last3] lua_bind; claude2 last3_1312, 13/12/2026). CHUA THU trong game.
// thiscall(page, int mode) ret 4, ~1080 instructions in the exe. Runs once each time the main menu opens a campaign's mission list
// (callers 598C57..598CE5): not hot. Steps in the exe's order; every child call (strings, widgets, campaign data) is the same exe function
// with the same arguments; the exe's checked-iterator calls (_invalid_parameter) are kept where the exe has them.
#pragma once
#include <cstring>
#include "last3_ui.h"

namespace l3list {
using namespace l3ui;

// step 1: reset the page, remember the mode (E08874)
__forceinline void ResetPage(u32 self, u32 mode) {
    M<u8>(self + 0x56C) = 0;
    M<u32>(::game::exe::var::menu::menuState) = mode;
    M<u32>(self + 0x110) = 0;
    M<float>(self + 0x19C) = 0.0f;
    ExeThis<void>(::game::exe::fn::hud::BSP_GuiScroller_AttachContent, self + 0x1D4, 0u);                // scroller: detach content
    M<u8>(self + 0x1A0) = 0;
    if (ExeThis<u8>(::game::exe::fn::menu::moviePlays, M<u32>(self + 0x33C))) ExeThis<void>(::game::exe::fn::menu::stopMovie, M<u32>(self + 0x33C));
}

// step 2: title and campaign of the mode (4 IJN, 5 USN, 8 training, 6 IJN DLC, 7 USN DLC); returns the page list selector
// (0..4, also 0 for an unknown mode). Sets the campaign index E194D8, the page widget +110h and the two DLC / side flags +564h / +565h.
__forceinline void SetTitle(u32 text) {
    NStr title;
    FromC(title, text);
    l3::ExeFast<void>(::game::exe::fn::app::BSP_FrontEndFrame_Select, 10u, 0u, 0u, A(&title));     // 518D60(10, 0, 0, &title): header text
}
// ---- Training page (B20.9 trainrow 22/12, CHUA THU trong game) ----
// Mode 8 lists group 0 (Challenges) or, when the Single Player row "Training" opened it (row key 6 in rowOfPage1 E194C8: set by
// chooseSinglePlayerRow, by publishMissionSelection for a mission of group 5, kept while the page is open), group 5 (training ranges,
// appended to missionGroups so groups 3 / 4 keep their index). Every other exe function of the menu treats mode 8 alike, both lists too.
// Both use the map widget +320h and the page's map point list of selector 2 (+154h). 58D9E0 (at Enter) clones the icons of +320h from
// group 0 only: here they are made again from the group listed, and the point list is emptied, so step 4 collects the points of these icons.
constexpr u32 kKeyTraining = 6, kGroupChallenges = 0, kGroupTraining = 5, kTrainingSelector = 2;
constexpr u32 kKeyPostWar = 7, kGroupPostWar = 6;          // B20.10 pwrow: row "Post-War Campaign" (key 7) -> page 8 -> group 6 (newmis layer)
__forceinline u32 MissionTreeGroups() { return M<u32>(M<u32>(::game::exe::var::menus::main) + 0x5C); }
__forceinline u32 GroupMissionCount(u32 group) {                 // 0 when the tree has no such group
    const u32 camp = MissionTreeGroups();
    const u32 first = M<u32>(camp + 0x18);
    if (!first || group >= static_cast<u32>(static_cast<int>(M<u32>(camp + 0x1C) - first) / 0x34)) return 0;
    const u32 vec = first + group * 0x34 + 0x24;
    const u32 begin = M<u32>(vec + 4);
    return begin ? static_cast<u32>(static_cast<int>(M<u32>(vec + 8) - begin) / 0x434) : 0;
}
// the group mode 8 lists: 5 only when row "Training" opened the page and the tree has missions in group 5 (else the Challenges list as before)
__forceinline u32 TrainingPageGroup() {
    const u32 key = M<u32>(::game::exe::var::data::rowOfPage1);
    if (key == kKeyTraining && GroupMissionCount(kGroupTraining) != 0) return kGroupTraining;
    if (key == kKeyPostWar && GroupMissionCount(kGroupPostWar) != 0) return kGroupPostWar;
    return kGroupChallenges;
}
// "<prefix><n>_Icon" cloned from the template at +114h (point) / +118h (flag) into +320h at the mission's map place (+6Ch): 58D9E0's group 0 loop
__forceinline void CloneMapIcon(u32 self, u32 templ, u32 prefix, u32 prefixLen, u32 n, u32 mission) {
    const u32 icon = ExeThis<u32>(::game::exe::fn::widget::clone, M<u32>(self + templ), M<u32>(self + 0x320));
    NStr suffix; Lit(suffix, ::game::exe::var::text::Icon, 5);                     // "_Icon"
    NStr name; Lit(name, prefix, prefixLen);
    NStr withNumber, full;
    VCall<void>(icon, 0x2C, Cat(CatInt(A(&name), withNumber, n), full, A(&suffix)));   // AssignNodeName
    ExeThis<void>(::game::exe::fn::widget::setLocalPlace, icon, mission + 0x6C);
}
__forceinline void ShowGroupIcons(u32 self, u32 group) {
    ExeThis<void>(::game::exe::fn::network::fn_AA83F0, M<u32>(self + 0x320));   // GuiWidget_DestroyMarkedChildren: the icons there now (as Exit, 58F560)
    M<u32>(self + 0x330) = 0;                                    // selected map point: it was one of them (Exit clears it too; 5966F0 sets it again)
    const u32 points = self + kTrainingSelector * 16 + 0x134;
    M<u32>(points + 8) = M<u32>(points + 4);                     // no points: step 4 collects them for the new icons
    if (GroupMissionCount(group) == 0) return;
    const u32 vec = MissionTreeGroups();
    const u32 rec = M<u32>(vec + 0x18) + group * 0x34 + 0x24;
    u32 n = 1;
    for (u32 it = M<u32>(rec + 4); it != M<u32>(rec + 8); it += 0x434, ++n) {
        CloneMapIcon(self, 0x114, ::game::exe::var::text::mission_mappoint, 0x11, n, it);   // "mission_mappoint_<n>_Icon"
        CloneMapIcon(self, 0x118, ::game::exe::var::text::mission_mapflag, 0x10, n, it);    // "mission_mapflag_<n>_Icon"
    }
}
// the selected map point (+330h) after the icons were made again: the point icon of the selected mission, as 5966F0 sets it when the row changes
// (findChild("mission_mappoint_<selected + 1>_Icon", 0) in [+110h]); 0 when there is none
__forceinline void SelectMapPoint(u32 self) {
    NStr suffix; Lit(suffix, ::game::exe::var::text::Icon, 5);
    NStr name; Lit(name, ::game::exe::var::text::mission_mappoint, 0x11);
    NStr withNumber, full;
    Cat(CatInt(A(&name), withNumber, M<u32>(::game::exe::var::data::selectedMission) + 1), full, A(&suffix));
    M<u32>(self + 0x330) = ExeThis<u32>(::game::exe::fn::widget::findChild, M<u32>(self + 0x110), A(&full), 0u);
}
// title of the list page: group 5 has its own lockit record (layer trainrow_1222, englishauthentic.lan)
constexpr char kTrainingTitle[] = "FE.main_training_title";
constexpr char kPostWarTitle[] = "FE.main_postwar_title";         // group 6 (newmis layer, englishauthentic.lan)

__forceinline u32 SelectCampaign(u32 self) {
    switch (M<u32>(::game::exe::var::menu::menuState)) {
    case 4:
        SetTitle(::game::exe::var::text::FE_ijn_campaign);                                   // "FE.ijn_campaign"
        ExeThis<void>(::game::exe::fn::app::BSP_FrontEndFrame_SetFlag, 1u);
        M<u32>(::game::exe::var::data::selectedCampaign) = 1;
        M<u32>(self + 0x110) = M<u32>(self + 0x314);
        M<u8>(self + 0x564) = 0;
        M<u8>(self + 0x565) = 0;
        return 0;
    case 5:
        SetTitle(::game::exe::var::text::FE_usn_campaign);                                   // "FE.usn_campaign"
        ExeThis<void>(::game::exe::fn::app::BSP_FrontEndFrame_SetFlag, 0u);
        M<u32>(::game::exe::var::data::selectedCampaign) = 2;
        M<u8>(self + 0x565) = 0;
        M<u8>(self + 0x564) = 1;
        M<u32>(self + 0x110) = M<u32>(self + 0x310);
        return 1;
    case 8: {                                                    // Challenges (group 0), Training (group 5) or Post-War (group 6), see TrainingPageGroup
        const u32 group = TrainingPageGroup();
        SetTitle(group == kGroupTraining ? A(kTrainingTitle) : group == kGroupPostWar ? A(kPostWarTitle) : ::game::exe::var::text::FE_training_grounds);   // "FE.main_training_title" / "FE.training_grounds"
        M<u32>(::game::exe::var::data::selectedCampaign) = group;
        M<u32>(self + 0x110) = M<u32>(self + 0x320);
        ShowGroupIcons(self, group);
        return kTrainingSelector;
    }
    case 6:
        SetTitle(::game::exe::var::text::FE_main_ijn_dlc_title);                                   // "FE.main_ijn_dlc_title"
        ExeThis<void>(::game::exe::fn::app::BSP_FrontEndFrame_SetFlag, 1u);
        M<u32>(::game::exe::var::data::selectedCampaign) = 3;
        M<u32>(self + 0x110) = M<u32>(self + 0x31C);
        M<u8>(self + 0x564) = 0;
        M<u8>(self + 0x565) = 1;
        return 3;
    case 7: {
        NStr title;
        FromC(title, ::game::exe::var::text::FE_main_usn_dlc_title);                               // "FE.main_usn_dlc_title"
        l3::ExeFast<void>(::game::exe::fn::app::BSP_FrontEndFrame_Select, 10u, 0u, 0u, A(&title));
        ExeThis<void>(::game::exe::fn::other::BSP_NativeString_DestroyStorage, A(&title));                   // the exe frees it through 41DD20 here (same allocator calls)
        title.p = 0;                                          // (already freed: the destructor must not free again)
        ExeThis<void>(::game::exe::fn::app::BSP_FrontEndFrame_SetFlag, 0u);
        M<u32>(::game::exe::var::data::selectedCampaign) = 4;
        M<u8>(self + 0x565) = 1;
        M<u8>(self + 0x564) = 1;
        M<u32>(self + 0x110) = M<u32>(self + 0x318);
        return 4;
    }
    default:
        return 0;
    }
}

// step 3: show / hide the page parts, clear the help line, reset the mission list box (+1B8h)
__forceinline void ShowParts(u32 self) {
    VCall<void>(M<u32>(self + 0x324), 0x34, 1u);
    VCall<void>(M<u32>(self + 0x2F0), 0x34, 1u);
    VCall<void>(M<u32>(self + 0x314), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x310), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x320), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x328), 0x34, 1u);
    VCall<void>(M<u32>(self + 0x32C), 0x34, 1u);
    VCall<void>(M<u32>(self + 0x32C), 0x88, 1u, 0u, 1.0f);
    VCall<void>(M<u32>(self + 0x110), 0x34, 1u);
    VCall<void>(M<u32>(self + 0x344), 0x34, 0u);
    {
        NStr empty;
        Lit(empty, ::game::exe::var::strings::empty, 0);                              // ""
        ExeThis<void>(::game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, M<u32>(::game::exe::var::helpBar), A(&empty));
    }
    VCall<void>(M<u32>(self + 0x3DC), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x1B8), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x41C), 0x34, 0u);
    ExeThis<void>(::game::exe::fn::mainMenu::clearObjectiveRows, self);
    ExeThis<void>(::game::exe::fn::hud::BSP_GuiListbox_SetListener, M<u32>(self + 0x1B8), 0u);
    ExeThis<void>(::game::exe::fn::hud::BSP_GuiListbox_ClearRows, M<u32>(self + 0x1B8));
    const int keep = M<int>(::game::exe::var::data::shownSession);                        // a mission chosen before (-1 = none)
    M<int>(::game::exe::var::data::data_E194E0) = keep != -1 ? keep : 0;
    M<int>(::game::exe::var::data::selectedMission) = keep != -1 ? keep : 0;
}

// step 4: one list entry per mission of the campaign: entry text (mission name, or the locked text [E08870]), map flag icon, map point
__forceinline void AddMissionEntry(u32 self, u32 list, bool noPoints, u32 mission, u32 n) {
    const u8 unlocked = ExeThis<u8>(::game::exe::fn::scene::Profile_TestUnlockRequirements, M<u32>(::game::exe::var::theGame) + 0x650, mission + 0x78);
    const u32 done = ExeThis<u32>(::game::exe::fn::script::BSP_MissionRecord_IsCompleted, mission);      // low byte used (the exe pushes the whole word once, see the icon below)
    const u32 entry = ExeThis<u32>(::game::exe::fn::widget::clone, M<u32>(self + 0x238), 0u);
    if (unlocked) {
        ExeThis<void>(::game::exe::fn::widget::setTextSource, entry, mission + 8, 1u);
    } else {
        const u32 text = M<u32>(::game::exe::var::data::data_E08870);
        NStr locked;
        Lit(locked, text, static_cast<u32>(strlen(reinterpret_cast<const char*>(static_cast<uintptr_t>(text)))));
        ExeThis<void>(::game::exe::fn::widget::setTextSource, entry, A(&locked), 1u);
    }
    M<u8>(entry + 0x77) = unlocked == 0;
    M<u32>(entry + 0xD8) = n - 1;
    ExeThis<void>(::game::exe::fn::guiListbox::insertRow, M<u32>(self + 0x1B8), entry, 0u, 0u);
    const u32 flagIcon = FindNumberedIcon(self, ::game::exe::var::text::mission_mapflag, 0x10, n, 1);   // "mission_mapflag_<n>_Icon"
    if (flagIcon) VCall<void>(flagIcon, 0x34, static_cast<u32>(static_cast<u8>(done)));
    const u32 pointIcon = FindNumberedIcon(self, ::game::exe::var::text::mission_mappoint, 0x11, n, 1);  // "mission_mappoint_<n>_Icon"
    if (!pointIcon) return;
    VCall<void>(pointIcon, 0x34, 1u);
    if (noPoints) AddMapPoint(self, list, pointIcon);
    if (static_cast<u8>(done) && M<int>(::game::exe::var::data::shownSession) == -1) {
        M<u32>(::game::exe::var::data::data_E194E0) = n;
        M<u32>(::game::exe::var::data::selectedMission) = n;
    }
}

// step 5: clamp the selected mission E194DC into the campaign's missions (only when no mission was chosen before)
__forceinline void ClampSelection(u32 list) {
    if (M<int>(::game::exe::var::data::shownSession) != -1) return;
    const u32 first = M<u32>(list + 4);
    if (!first || M<u32>(::game::exe::var::data::selectedMission) >= static_cast<u32>(static_cast<int>(M<u32>(list + 8) - first) / 12)) {
        M<u32>(::game::exe::var::data::selectedMission) -= 1;
        M<u32>(::game::exe::var::data::data_E194E0) -= 1;
    }
    const u32 camp = M<u32>(M<u32>(::game::exe::var::menus::main) + 0x5C);
    const u32 idx = M<u32>(::game::exe::var::data::selectedCampaign);
    const u32 recs = M<u32>(camp + 0x18);
    if (!recs || idx >= static_cast<u32>(static_cast<int>(M<u32>(camp + 0x1C) - recs) / 0x34)) InvalidParameter();
    const u32 vec = M<u32>(camp + 0x18) + idx * 0x34 + 0x24;
    const u32 begin = M<u32>(vec + 4);
    const int sel = M<int>(::game::exe::var::data::selectedMission);
    int last = (begin ? static_cast<int>(M<u32>(vec + 8) - begin) / 0x434 : 0) - 1;
    if (sel < 0) last = 0;
    else if (sel <= last) last = sel;
    M<int>(::game::exe::var::data::selectedMission) = last;
}

// step 6: the map flags' brightness (1.0 for the selected mission, 0.4 for the others)
__forceinline void ShadeMapFlags(u32 self) {
    const u32 vec = CampaignMissionVector();
    u32 it = M<u32>(vec + 4);
    if (it > M<u32>(vec + 8)) InvalidParameter();
    for (u32 n = 1; MissionLoopGoesOn(vec, it); ++n) {
        const u32 flagIcon = FindNumberedIcon(self, ::game::exe::var::text::mission_mapflag, 0x10, n, 1);   // no null check in the exe
        const float alpha = M<u32>(::game::exe::var::data::selectedMission) == n ? M<float>(::game::exe::var::rdata::rdata_D7A24C) : M<float>(::game::exe::var::rdata::rdata_CE7804);   // 1.0 / 0.4
        VCall<void>(flagIcon, 0x4C, alpha);
        it = NextMission(vec, it);
    }
}

// step 7: checkpoint buttons (+2FCh, +300h), their layout, the list box's selection / position
__forceinline void SetCheckpointButton(u32 self, u32 button) {
    const u32 vt = M<u32>(M<u32>(self + button));               // the exe reads the table before the two calls
    const u32 mgr = M<u32>(::game::exe::var::theGame) + 0x650;
    const u32 info = ExeThis<u32>(::game::exe::fn::script::BSP_MainMenu_GetSelectedMission, self);
    const u32 text = ExeThis<u32>(::game::exe::fn::script::hasCheckpointCall, mgr, info);
    reinterpret_cast<void(__fastcall*)(u32, u32, u32)>(static_cast<uintptr_t>(M<u32>(vt + 0x34)))(M<u32>(self + button), 0, text);
}
__forceinline void LayoutButtons(u32 self) {
    {
        const u32 mgr = M<u32>(::game::exe::var::theGame) + 0x650;
        const u32 info = ExeThis<u32>(::game::exe::fn::script::BSP_MainMenu_GetSelectedMission, self);
        const bool dlc = ExeThis<u8>(::game::exe::fn::files::BSP_PlayerProfile_CheckpointVehicleClassValid, mgr, info) != 0;
        ExeThis<void>(::game::exe::fn::widget::setText, M<u32>(self + 0x300), dlc ? ::game::exe::var::text::FE_main_checkpoint : ::game::exe::var::text::FE_main_checkpoint_dlc, 1u);   // "FE.main_checkpoint" / "..._dlc"
    }
    const u32 size = ExeThis<u32>(::game::exe::fn::hud::BSP_GuiWidget_GetSize, M<u32>(self + 0x2FC));
    const float h = M<float>(size + 4);
    const float width = M<float>(M<u32>(self + 0x300) + 0x114);
    const u32 b = M<u32>(self + 0x2FC);
    float pos[3];
    pos[1] = h;
    if (X87Single()) {                                         // fdiv / fadd / fadd each rounded to float
        pos[2] = width / static_cast<float>(M<double>(::game::exe::var::rdata::rdata_CEC380));   // / 960 (exact as a float)
        pos[0] = (pos[2] + M<float>(b + 0x10C)) + M<float>(b + 0x110);
    } else {
        pos[2] = static_cast<float>(static_cast<double>(width) / M<double>(::game::exe::var::rdata::rdata_CEC380));
        pos[0] = static_cast<float>(static_cast<double>(pos[2]) + M<float>(b + 0x10C) + M<float>(b + 0x110));
    }
    VCall<void>(b, 0x58, A(&pos[0]));
}
__forceinline void PlaceListBox(u32 self) {
    ExeThis<void>(::game::exe::fn::listbox::selectRow, M<u32>(self + 0x1B8), M<u32>(::game::exe::var::data::selectedMission));
    ExeThis<void>(::game::exe::fn::hud::BSP_GuiListbox_SetListener, M<u32>(self + 0x1B8), self + 8);
    VCall<void>(M<u32>(self + 0x1B8), 0x80, 1u);
    VCall<void>(M<u32>(self + 0x1B8), 0x60, 1u);
    VCall<void>(M<u32>(self + 0x1B8), 0x34, 1u);
    M<u8>(M<u32>(self + 0x1B8) + 0x149) = 0;
    M<u8>(M<u32>(self + 0x1B8) + 0x14A) = 0;
    float at[3];
    at[0] = static_cast<float>(static_cast<double>(M<float>(self + 0x558)) + 0.0);   // fld, fldz, fadd: -0 becomes +0
    at[1] = static_cast<float>(0.0 + static_cast<double>(M<float>(self + 0x55C)));
    at[2] = X87Single() ? M<float>(self + 0x560) + static_cast<float>(M<double>(::game::exe::var::rdata::rdata_CE47A0))           // + 1000 (exact as a float)
                        : static_cast<float>(static_cast<double>(M<float>(self + 0x560)) + M<double>(::game::exe::var::rdata::rdata_CE47A0));
    ExeThis<void>(::game::exe::fn::widget::setPlace, M<u32>(self + 0x1B8), A(&at[0]));
    ExeThis<void>(::game::exe::fn::menu::setListener, M<u32>(self + 0x1B8), 0u, 0u);
}
}  // namespace l3list

// 597870 thiscall MainMenu_BuildMissionListPage(page, int mode) ret 4
__declspec(safebuffers) inline void __fastcall l3_597870(l3::u32 self, l3::u32, l3::u32 mode) {
    using namespace l3list;
    ResetPage(self, mode);
    const u32 sel = SelectCampaign(self);
    ShowParts(self);

    const u32 list = self + sel * 16 + 0x134;                 // the page's map point list of this campaign
    const bool noPoints = PointCount(list) == 0;               // points are collected only once
    {
        const u32 vec = CampaignMissionVector();
        u32 it = M<u32>(vec + 4);
        if (it > M<u32>(vec + 8)) InvalidParameter();
        for (u32 n = 1; MissionLoopGoesOn(vec, it); ++n) {
            AddMissionEntry(self, list, noPoints, it, n);
            it = NextMission(vec, it);
        }
    }
    ClampSelection(list);
    if (M<u8>(self + 0x1B0)) {
        ExeThis<void>(::game::exe::fn::menu::MainMenuScreen_LayoutMissionRow, self, sel);
        M<u8>(self + 0x1B0) = 0;
    }
    ShadeMapFlags(self);

    ExeThis<void>(::game::exe::fn::script::BSP_MainMenu_UpdateMissionMedal, self);
    {
        const u32 info = ExeThis<u32>(::game::exe::fn::script::BSP_MainMenu_GetSelectedMission, self);
        ExeThis<void>(::game::exe::fn::script::BSP_MissionTree_SelectById, M<u32>(M<u32>(::game::exe::var::menus::main) + 0x5C), info);
    }
    SetCheckpointButton(self, 0x2FC);
    SetCheckpointButton(self, 0x300);
    LayoutButtons(self);
    PlaceListBox(self);
    if (M<u32>(::game::exe::var::menu::menuState) == 8) SelectMapPoint(self);   // B20.9 trainrow: ShowGroupIcons (page 8) cleared it (CHUA THU trong game)
    ExeThis<void>(::game::exe::fn::script::BSP_MainMenuScreen_ReleaseMissionPreview, self);
}

// mode 2: the page is built by the exe code (UI side effects: the body cannot also run); checked: the campaign index the mode selects
// (mode 8 from the row "Training": the exe code lists group 0, so 0 is what this check wants there too; the body lists group 5)
inline void l3_check_597870(l3::Frame& f) {
    using l3::M; using l3::u32;
    const u32 mode = f.a[0];
    const u32 before = M<u32>(::game::exe::var::data::selectedCampaign);
    l3::OldThis<void>(l3::L3_597870, f.ecx, f.edx, mode);
    u32 want = before;
    switch (mode) { case 4: want = 1; break; case 5: want = 2; break; case 8: want = 0; break; case 6: want = 3; break; case 7: want = 4; break; default: break; }
    f.ok = M<u32>(::game::exe::var::data::selectedCampaign) == want && M<u32>(::game::exe::var::menu::menuState) == mode;
}
