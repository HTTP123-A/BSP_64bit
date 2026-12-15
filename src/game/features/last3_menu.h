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
    l3::ExeFast<void>(0x518D60, 10u, 0u, 0u, ExeThis<u32>(0x5806A0, self) + 8);
    VCall<void>(M<u32>(self + 0x32C), 0x88, 0u, 0u, 1.0f);
    const u32 game = M<u32>(0xE198AC);
    M<u32>(0xE194D8) = M<u32>(M<u32>(game + 0x5C) + 0x10);
    const u32 mission = ExeThis<u32>(0x5C3870, M<u32>(game + 0x5C));
    M<u32>(0xE194DC) = ExeThis<u32>(0x5C3850, M<u32>(M<u32>(0xE198AC) + 0x5C), mission);
}

// step 2: page widget (+110h) and the two side flags of campaign 1..4; returns the map point list selector, -1 = no such campaign
__forceinline int SelectCampaignPage(u32 self) {
    switch (M<u32>(0xE194D8)) {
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
    default:
        return -1;
    }
}

// step 3: the selected mission's map point icon -> +330h ("_Icon" and the prefix through 41E870 here, find flag 0)
__forceinline void FindSelectedPoint(u32 self) {
    NStr icon; FromC(icon, 0xCED1BC);                         // "_Icon"
    NStr name; FromC(name, 0xCEFBA4);                         // "mission_mappoint_"
    NStr withNumber, full;
    Cat(CatInt(A(&name), withNumber, M<u32>(0xE194DC) + 1), full, A(&icon));
    M<u32>(self + 0x330) = ExeThis<u32>(0xAA7E00, M<u32>(self + 0x110), A(&full), 0u);
}

// step 4: per mission: map flag (shown when done, bright when selected), map point (state 0..3: selected / bonus), points collected once
__forceinline void ShowMission(u32 self, u32 list, bool noPoints, u32 mission, u32 n) {
    const u32 done = ExeThis<u32>(0x5C2F70, mission);
    const u32 flagIcon = FindNumberedIcon(self, 0xCEFB90, 0x10, n, 1);   // "mission_mapflag_<n>_Icon", no null check in the exe
    VCall<void>(flagIcon, 0x34, static_cast<u32>(static_cast<u8>(done)));
    const float alpha = M<u32>(0xE194DC) + 1 == n ? M<float>(0xD7A24C) : M<float>(0xCE7804);   // 1.0 / 0.4
    VCall<void>(flagIcon, 0x4C, alpha);
    const u32 pointIcon = FindNumberedIcon(self, 0xCEFBA4, 0x11, n, 1);  // "mission_mappoint_<n>_Icon"
    VCall<void>(pointIcon, 0x34, 1u);
    const bool selected = n == M<u32>(0xE194DC) + 1;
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
    ExeThis<void>(0x583E50, self);
    VCall<void>(M<u32>(self + 0x344), 0x34, 1u);
    if (M<u32>(ExeThis<u32>(0x5806A0, self) + 0x30)) {
        const u32 info = ExeThis<u32>(0x5806A0, self);
        ExeThis<void>(0xABAED0, M<u32>(self + 0x3B8), info + 0x30, 1u);   // mission description
    } else {
        ExeThis<void>(0xABBE50, M<u32>(self + 0x3B8), 0xCE3A0Cu, 1u);    // ""
    }
    const u32 scroller = self + 0x354;
    ExeThis<void>(0x683790, scroller, 0u);
    const double textHeight = ExeThis<double>(0xAB6BD0, M<u32>(self + 0x3B8));
    const u32 box = ExeThis<u32>(0xAA6740, M<u32>(self + 0x3B0));
    double diff = textHeight - static_cast<double>(M<float>(box + 4));
    if (X87Single()) diff = static_cast<float>(diff);         // at 24 bit the fsubr rounds to float before the fadd
    const float range = static_cast<float>(diff + M<double>(0xCEED60));   // + 1/90
    ExeThis<void>(0x6834A0, scroller, range);
    ExeThis<void>(0xAAE320, M<u32>(self + 0x33C), ExeThis<u32>(0x5806A0, self) + 0x40, 1u);
    ExeThis<void>(0xAB0EB0, M<u32>(self + 0x33C));
}

// step 6: preload the mission's briefing dialog: "sound/messages/" + <language> + "/streamed_dialogs/" + <mission name>
__forceinline void PreloadBriefing(u32 self) {
    NStr language; FromC(language, ExeThis<u32>(0x8D57A0, 0xF88980u));
    NStr dialogs; Lit(dialogs, 0xCEFBC8, 0x12);               // "/streamed_dialogs/"
    NStr messages; Lit(messages, 0xCEFBB8, 0xF);              // "sound/messages/"
    NStr a, b, path;
    const u32 withLanguage = Cat(A(&messages), a, A(&language));
    const u32 withDialogs = Cat(withLanguage, b, A(&dialogs));
    const u32 info = ExeThis<u32>(0x5806A0, self);
    const u32 full = Cat(withDialogs, path, info + 0x48);
    const u32 loader = ExeThis<u32>(0xBE80B0, ExeCdecl<u32>(0x4FC150));
    ExeThis<void>(0xBE7CD0, loader, full, 0x588460u);
}

// step 7: the "back" / "continue" button bar (54B530), list box hidden, help line cleared, list box placed
__forceinline void ButtonBar() {
    NStr none0; Lit(none0, 0xCE3A0C, 0);
    NStr back; Lit(back, 0xCEB3A8, 0xC);                      // "globals.back"
    NStr none1; Lit(none1, 0xCE3A0C, 0);
    NStr none2; Lit(none2, 0xCE3A0C, 0);
    NStr cont; Lit(cont, 0xCEB460, 0x10);                     // "globals.continue"
    ExeThis<void>(0x54B530, M<u32>(0xE1930C), static_cast<u32>(-0x5E), A(&cont), 0u, 0u, A(&none2), 1u, 0u, A(&none1), 1u,
                  static_cast<u32>(-0x5D), A(&back), 2u, 0u, A(&none0), 1u);
}
__forceinline void PlaceListBox(u32 self) {
    VCall<void>(M<u32>(self + 0x3DC), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x1B8), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x41C), 0x34, 0u);
    VCall<void>(M<u32>(self + 0x1B8), 0x34, 0u);
    ExeThis<void>(0xA9BEC0, M<u32>(self + 0x1B8));
    {
        NStr empty; Lit(empty, 0xCE3A0C, 0);
        ExeThis<void>(0x54A0C0, M<u32>(0xE1930C), A(&empty));
    }
    M<u8>(M<u32>(self + 0x1B8) + 0x149) = 1;
    M<u8>(M<u32>(self + 0x1B8) + 0x14A) = 1;
    float at[3];
    at[0] = static_cast<float>(static_cast<double>(M<float>(self + 0x558)) + 0.0);   // fld, fldz, fadd: -0 becomes +0
    at[1] = static_cast<float>(static_cast<double>(M<float>(self + 0x55C)) + 0.0);
    at[2] = static_cast<float>(0.0 + static_cast<double>(M<float>(self + 0x560)));
    ExeThis<void>(0xAA8240, M<u32>(self + 0x1B8), A(&at[0]));
    ExeThis<void>(0xAA6BC0, M<u32>(self + 0x1B8), self + 0x40, 0u);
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
        const u32 vec = ExeThis<u32>(0x580650, self) + 0x24;   // the selected campaign's record (its mission vector)
        u32 it = M<u32>(vec + 4);
        if (it > M<u32>(vec + 8)) InvalidParameter();
        for (u32 n = 1; MissionLoopGoesOn(vec, it); ++n) {
            ShowMission(self, list, noPoints, it, n);
            it = NextMission(vec, it);
        }
    }
    ShowParts(self);
    if (!M<u32>(self + 0x570)) PreloadBriefing(self);
    M<u32>(0xE08874) = 9;
    ButtonBar();
    PlaceListBox(self);
}

// mode 2: the page is built by the exe code (UI side effects: the body cannot also run); checked: the campaign index and selection
// come from the campaign object as the body reads them, and the page widget +110h is the one the body would pick
inline void l3_check_58c010(l3::Frame& f) {
    using l3::M; using l3::u32;
    const u32 self = f.ecx;
    const u32 camp = M<u32>(M<u32>(0xE198AC) + 0x5C);
    const u32 idx = M<u32>(camp + 0x10);
    const u32 page110 = M<u32>(self + 0x110);
    l3::OldThis<void>(l3::L3_58C010, f.ecx, f.edx);
    static const u32 kPage[5] = {0, 0x314, 0x310, 0x31C, 0x318};
    bool ok = M<u32>(0xE194D8) == idx;
    if (ok && idx >= 1 && idx <= 4) ok = M<u32>(self + 0x110) == M<u32>(self + kPage[idx]) && M<u32>(0xE08874) == 9;
    else if (ok) ok = M<u32>(self + 0x110) == page110;
    f.ok = ok;
}
