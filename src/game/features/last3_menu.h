// last3_menu.h - 58C010 MainMenu_BuildMissionDetailPage as plain C++ ([last3] menu_page; claude2 last3_1312, 13/12/2026). CHUA THU trong game.
// thiscall(page) ret 0, ~1000 instructions in the exe. Runs once each time the main menu opens the detail page of the selected mission:
// not hot. Steps in the exe's order; every child call is the same exe function with the same arguments; the exe's checked-iterator
// calls (_invalid_parameter) are kept where the exe has them.
#pragma once
#include "last3_ui.h"

namespace l3menu {
using namespace l3ui;

// step 1: header text, campaign index E194D8 and selected mission E194DC from the campaign object
__forceinline void ReadCampaign(u32 self) {
    l3::ExeFast<void>(::game::exe::fn::app::BSP_FrontEndFrame_Select, 10u, 0u, 0u, ExeThis<u32>(::game::exe::fn::script::BSP_MainMenu_GetSelectedMission, self) + 8);
    VCall<void>(M<u32>(self + 0x32C), 0x88, 0u, 0u, 1.0f);
    const u32 game = M<u32>(::game::exe::var::menus::main);
    M<u32>(::game::exe::var::data::selectedCampaign) = M<u32>(M<u32>(game + 0x5C) + 0x10);
    const u32 mission = ExeThis<u32>(::game::exe::fn::script::BSP_MissionTreeScreen_GetSelectedMission, M<u32>(game + 0x5C));
    M<u32>(::game::exe::var::data::selectedMission) = ExeThis<u32>(::game::exe::fn::script::BSP_MissionTreeScreen_MissionIndexOf, M<u32>(M<u32>(::game::exe::var::menus::main) + 0x5C), mission);
}

// step 2: page widget (+110h) and the two side flags of campaign 1..4; returns the map point list selector, -1 = no such campaign
__forceinline int SelectCampaignPage(u32 self) {
    switch (M<u32>(::game::exe::var::data::selectedCampaign)) {
    case 1:
        M<u32>(self + 0x110) = M<u32>(self + 0x314);
        M<u8>(self + 0x565) = 0;
        M<u8>(self + 0x564) = 0;
        return 0;
    case 2: {
        const u32 page = M<u32>(self + 0x310);
        M<u8>(self + 0x565) = 0;
        M<u8>(self + 0x564) = 1;
        M<u32>(self + 0x110) = page;
        return 1;
    }
    case 3:
        M<u32>(self + 0x110) = M<u32>(self + 0x31C);
        M<u8>(self + 0x565) = 1;
        M<u8>(self + 0x564) = 0;
        return 3;
    case 4: {
        const u32 page = M<u32>(self + 0x318);
        M<u8>(self + 0x565) = 1;
        M<u8>(self + 0x564) = 1;
        M<u32>(self + 0x110) = page;
        return 4;
    }
    default:                                                  // 0 Challenges, 5 Training (B20.9 trainrow): mode 8 plays at once, no detail page
        return -1;
    }
}

// step 3: the selected mission's map point icon -> +330h ("_Icon" and the prefix through 41E870 here, find flag 0)
__forceinline void FindSelectedPoint(u32 self) {
    NStr icon; FromC(icon, ::game::exe::var::text::Icon);                         // "_Icon"
    NStr name; FromC(name, ::game::exe::var::text::mission_mappoint);                         // "mission_mappoint_"
    NStr withNumber, full;
    Cat(CatInt(A(&name), withNumber, M<u32>(::game::exe::var::data::selectedMission) + 1), full, A(&icon));
    M<u32>(self + 0x330) = ExeThis<u32>(::game::exe::fn::widget::findChild, M<u32>(self + 0x110), A(&full), 0u);
}

// step 4: per mission: map flag (shown when done, bright when selected), map point (state 0..3: selected / bonus), points collected once
__forceinline void ShowMission(u32 self, u32 list, bool noPoints, u32 mission, u32 n) {
    const u32 done = ExeThis<u32>(::game::exe::fn::script::BSP_MissionRecord_IsCompleted, mission);
    const u32 flagIcon = FindNumberedIcon(self, ::game::exe::var::text::mission_mapflag, 0x10, n, 1);   // "mission_mapflag_<n>_Icon", no null check in the exe
    VCall<void>(flagIcon, 0x34, static_cast<u32>(static_cast<u8>(done)));
    const float alpha = M<u32>(::game::exe::var::data::selectedMission) + 1 == n ? M<float>(::game::exe::var::rdata::rdata_D7A24C) : M<float>(::game::exe::var::rdata::rdata_CE7804);   // 1.0 / 0.4
    VCall<void>(flagIcon, 0x4C, alpha);
    const u32 pointIcon = FindNumberedIcon(self, ::game::exe::var::text::mission_mappoint, 0x11, n, 1);  // "mission_mappoint_<n>_Icon"
    VCall<void>(pointIcon, 0x34, 1u);
    const bool selected = n == M<u32>(::game::exe::var::data::selectedMission) + 1;
    const bool bonus = M<u8>(mission + 0x360) != 0;
    const u32 state = selected ? (bonus ? 3u : 1u) : (bonus ? 2u : 0u);
    VCall<void>(pointIcon, 0x88, state, 0u, 1.0f);
    if (noPoints) AddMapPoint(self, list, pointIcon);
}

// step 5: which page parts are visible (campaign pages by the two side flags), mission text, briefing scroller
__forceinline void ShowParts(u32 self) {
    VCall<void>(M<u32>(self + 0x2F0), 0x34, 1u);
    VCall<void>(M<u32>(self + 0x328), 0x34, 1u);
    VCall<void>(M<u32>(self + 0x32C), 0x34, 1u);
    VCall<void>(M<u32>(self + 0x314), 0x34, static_cast<u32>(!M<u8>(self + 0x564) && !M<u8>(self + 0x565)));
    VCall<void>(M<u32>(self + 0x310), 0x34, static_cast<u32>(M<u8>(self + 0x564) && !M<u8>(self + 0x565)));
    VCall<void>(M<u32>(self + 0x31C), 0x34, static_cast<u32>(!M<u8>(self + 0x564) && M<u8>(self + 0x565)));
    VCall<void>(M<u32>(self + 0x318), 0x34, static_cast<u32>(M<u8>(self + 0x564) && M<u8>(self + 0x565)));
    VCall<void>(M<u32>(self + 0x320), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x324), 0x34, 0u);
    if (M<u32>(self + 0x2EC)) VCall<void>(M<u32>(self + 0x2EC), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x244), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x248), 0x34, 0u);
    ExeThis<void>(::game::exe::fn::mainMenu::clearObjectiveRows, self);
    VCall<void>(M<u32>(self + 0x344), 0x34, 1u);
    if (M<u32>(ExeThis<u32>(::game::exe::fn::script::BSP_MainMenu_GetSelectedMission, self) + 0x30)) {
        const u32 info = ExeThis<u32>(::game::exe::fn::script::BSP_MainMenu_GetSelectedMission, self);
        ExeThis<void>(::game::exe::fn::widget::setTextSource, M<u32>(self + 0x3B8), info + 0x30, 1u);   // mission description
    } else {
        ExeThis<void>(::game::exe::fn::widget::setText, M<u32>(self + 0x3B8), ::game::exe::var::strings::empty, 1u);    // ""
    }
    const u32 scroller = self + 0x354;
    ExeThis<void>(::game::exe::fn::hud::BSP_GuiScroller_AttachContent, scroller, 0u);
    const double textHeight = ExeThis<double>(::game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, M<u32>(self + 0x3B8));
    const u32 box = ExeThis<u32>(::game::exe::fn::hud::BSP_GuiWidget_GetSize, M<u32>(self + 0x3B0));
    double diff = textHeight - static_cast<double>(M<float>(box + 4));
    if (X87Single()) diff = static_cast<float>(diff);         // at 24 bit the fsubr rounds to float before the fadd
    const float range = static_cast<float>(diff + M<double>(::game::exe::var::rdata::rdata_CEED60));   // + 1/90
    ExeThis<void>(::game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, scroller, range);
    ExeThis<void>(::game::exe::fn::hud::BSP_GuiMovie_SetSource, M<u32>(self + 0x33C), ExeThis<u32>(::game::exe::fn::script::BSP_MainMenu_GetSelectedMission, self) + 0x40, 1u);
    ExeThis<void>(::game::exe::fn::guiMovie::start, M<u32>(self + 0x33C));
}

// step 6: preload the mission's briefing dialog: "sound/messages/" + <language> + "/streamed_dialogs/" + <mission name>
__forceinline void PreloadBriefing(u32 self) {
    NStr language; FromC(language, ExeThis<u32>(::game::exe::fn::sound::BSP_GameSettings_GetVoiceLanguageName, ::game::exe::var::settingsObject));
    NStr dialogs; Lit(dialogs, ::game::exe::var::text::streamed_dialogs, 0x12);               // "/streamed_dialogs/"
    NStr messages; Lit(messages, ::game::exe::var::text::sound_messages, 0xF);              // "sound/messages/"
    NStr a, b, path;
    const u32 withLanguage = Cat(A(&messages), a, A(&language));
    const u32 withDialogs = Cat(withLanguage, b, A(&dialogs));
    const u32 info = ExeThis<u32>(::game::exe::fn::script::BSP_MainMenu_GetSelectedMission, self);
    const u32 full = Cat(withDialogs, path, info + 0x48);
    const u32 loader = ExeThis<u32>(::game::exe::fn::menu::fileStore, ExeCdecl<u32>(::game::exe::fn::menu::files));
    ExeThis<void>(::game::exe::fn::files::BSP_FileStore_RequestFile, loader, full, ::game::exe::fn::files::BSP_MainMenu_RemoveFileStoreFile);
}

// step 7: the "back" / "continue" button bar (54B530), list box hidden, help line cleared, list box placed
__forceinline void ButtonBar() {
    NStr none0; Lit(none0, ::game::exe::var::strings::empty, 0);
    NStr back; Lit(back, ::game::exe::var::text::globals_back, 0xC);                      // "globals.back"
    NStr none1; Lit(none1, ::game::exe::var::strings::empty, 0);
    NStr none2; Lit(none2, ::game::exe::var::strings::empty, 0);
    NStr cont; Lit(cont, ::game::exe::var::text::globals_continue, 0x10);                     // "globals.continue"
    ExeThis<void>(::game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, M<u32>(::game::exe::var::helpBar), static_cast<u32>(-0x5E), A(&cont), 0u, 0u, A(&none2), 1u, 0u, A(&none1), 1u,
                  static_cast<u32>(-0x5D), A(&back), 2u, 0u, A(&none0), 1u);
}
__forceinline void PlaceListBox(u32 self) {
    VCall<void>(M<u32>(self + 0x3DC), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x1B8), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x41C), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x1B8), 0x34, 0u);
    ExeThis<void>(::game::exe::fn::hud::BSP_GuiListbox_ClearRows, M<u32>(self + 0x1B8));
    {
        NStr empty; Lit(empty, ::game::exe::var::strings::empty, 0);
        ExeThis<void>(::game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, M<u32>(::game::exe::var::helpBar), A(&empty));
    }
    M<u8>(M<u32>(self + 0x1B8) + 0x149) = 1;
    M<u8>(M<u32>(self + 0x1B8) + 0x14A) = 1;
    float at[3];
    at[0] = static_cast<float>(static_cast<double>(M<float>(self + 0x558)) + 0.0);   // fld, fldz, fadd: -0 becomes +0
    at[1] = static_cast<float>(static_cast<double>(M<float>(self + 0x55C)) + 0.0);
    at[2] = static_cast<float>(0.0 + static_cast<double>(M<float>(self + 0x560)));
    ExeThis<void>(::game::exe::fn::widget::setPlace, M<u32>(self + 0x1B8), A(&at[0]));
    ExeThis<void>(::game::exe::fn::menu::setListener, M<u32>(self + 0x1B8), self + 0x40, 0u);
}
}  // namespace l3menu

// 58C010 thiscall MainMenu_BuildMissionDetailPage(page) ret 0
__declspec(safebuffers) inline void __fastcall l3_58c010(l3::u32 self) {
    using namespace l3menu;
    ReadCampaign(self);
    const int sel = SelectCampaignPage(self);
    if (sel < 0) return;                                      // campaign index not 1..4: the exe stops here too
    FindSelectedPoint(self);

    const u32 list = self + static_cast<u32>(sel) * 16 + 0x134;
    const bool noPoints = PointCount(list) == 0;
    {
        const u32 vec = ExeThis<u32>(::game::exe::fn::menu::fn_580650, self) + 0x24;   // the selected campaign's record (its mission vector)
        u32 it = M<u32>(vec + 4);
        if (it > M<u32>(vec + 8)) InvalidParameter();
        for (u32 n = 1; MissionLoopGoesOn(vec, it); ++n) {
            ShowMission(self, list, noPoints, it, n);
            it = NextMission(vec, it);
        }
    }
    ShowParts(self);
    if (!M<u32>(self + 0x570)) PreloadBriefing(self);
    M<u32>(::game::exe::var::menu::menuState) = 9;
    ButtonBar();
    PlaceListBox(self);
}

// mode 2: the page is built by the exe code (UI side effects: the body cannot also run); checked: the campaign index and selection
// come from the campaign object as the body reads them, and the page widget +110h is the one the body would pick
inline void l3_check_58c010(l3::Frame& f) {
    using l3::M; using l3::u32;
    const u32 self = f.ecx;
    const u32 camp = M<u32>(M<u32>(::game::exe::var::menus::main) + 0x5C);
    const u32 idx = M<u32>(camp + 0x10);
    const u32 page110 = M<u32>(self + 0x110);
    l3::OldThis<void>(l3::L3_58C010, f.ecx, f.edx);
    static const u32 kPage[5] = {0, 0x314, 0x310, 0x31C, 0x318};
    bool ok = M<u32>(::game::exe::var::data::selectedCampaign) == idx;
    if (ok && idx >= 1 && idx <= 4) ok = M<u32>(self + 0x110) == M<u32>(self + kPage[idx]) && M<u32>(::game::exe::var::menu::menuState) == 9;
    else if (ok) ok = M<u32>(self + 0x110) == page110;
    f.ok = ok;
}
