// player_steps.h - what the input script (input_script_linux.cpp) reads of the game's menus, so that a flight can say WHERE it wants to be instead of
// counting key presses: which page is open, which row of a list is selected, whether a question stands on the screen. Reads only; every key still goes
// the player's way (SDL events). R = u32 (*)(u32), a read of guest memory, so that player_steps_test.cpp can run it on a made-up memory.
//   lists: main (every page of the main menu), options (the list of the Options pages), page (the rows of the open Options page), pause, prompt
//   list box (GuiListbox): +0FCh std::list of rows: head +100h, size +104h; +10Ch the selected node (0x00A9C920 walks the same way)
#pragma once
#include <cstdint>
#include <string>
namespace player {
using u32 = uint32_t; using s32 = int32_t;
struct Rows { s32 count = -1, selected = -1; bool ok() const { return count > 0; } };
inline bool valid(u32 p) { return p >= 0x10000 && p < 0xE0000000 && !(p & 3); }
template <class R> u32 at(R read, u32 p, u32 off) { return valid(p) ? read(p + off) : 0; }
// the list as it stands; count -1 = no list there, or one that is being built
template <class R> Rows rows(R read, u32 list) {
    if (!valid(list)) return {};
    const u32 head = read(list + 0x100), size = read(list + 0x104), sel = read(list + 0x10C); Rows r;
    if (!valid(head) || size > 512) return {};
    s32 n = 0; for (u32 e = read(head); e != head; e = read(e), ++n) { if (!valid(e) || n > 512) return {}; if (e == sel) r.selected = n; }
    if (n != (s32)size) return {};
    r.count = n; return r;
}
constexpr u32 kPrompt = 0xE18E6C, kFrontEnd = 0xE198AC, kOptions = 0xE198B8, kInGame = 0xE198C4, kMenuState = 0xE08874, kOptionsPage = 0xE19650;
// a question stands on the screen: one of the seven slots (+60h, 48h each) is in use (+8 = its state) and the buttons are there
template <class R> bool asked(R read) {
    const u32 p = read(kPrompt); if (!valid(p)) return false;
    for (u32 k = 0; k < 7; ++k) if (read(p + 0x60 + k * 0x48 + 8)) return true;
    return false;
}
// a screen that is open (Screen.active, +4). The Options lie over the main menu or the pause menu, whose page and list stay as they were: those count only without them
template <class R> u32 open(R read, u32 screen) { return at(read, screen, 4) & 0xFF ? screen : 0; }
template <class R> u32 options(R read) { return open(read, at(read, read(kOptions), 0x40)); }
template <class R> u32 listOf(R read, const std::string& name) {
    if (name == "options") return at(read, options(read), 0x84);
    if (name == "page") return at(read, options(read), 0x88);
    if ((name == "main" || name == "pause") && options(read)) return 0;
    if (name == "main") return at(read, open(read, at(read, read(kFrontEnd), 0x58)), 0x1B8);        // MainMenuScreen: listener base +8, list +1B0h
    if (name == "pause") return at(read, open(read, at(read, read(kInGame), 0xD8)), 0x13C);
    if (name == "prompt") return asked(read) ? at(read, read(kPrompt), 0x24) : 0;
    return 0;
}
inline bool known(const std::string& l) { return l == "main" || l == "options" || l == "page" || l == "pause" || l == "prompt"; }
// page number: of the main menu (1 top, 2 Single Player, 4..7 campaigns, 8 Training / Challenges / Post-war, 11 library) or of the Options (0 = their list)
template <class R> s32 pageOf(R read, const std::string& screen) { return (s32)read(screen == "options" ? kOptionsPage : kMenuState); }
// the page is there: the right number, its screen open, its list built
template <class R> bool standsAt(R read, const std::string& screen, s32 page) {
    return pageOf(read, screen) == page && rows(read, listOf(read, screen == "options" && page ? "page" : screen)).ok();
}
// the key that brings the selection one row nearer to `want`; "" = it is there. The buttons of a question stand side by side
inline const char* towards(const std::string& list, const Rows& r, s32 want) {
    if (r.selected == want) return "";
    const bool on = r.selected < want;
    return list == "prompt" ? (on ? "Right" : "Left") : (on ? "Down" : "Up");
}
// the row a word means: yes = the first button, no = the last one; else the number, negative = from the end (-1 = the last row)
inline s32 rowWanted(const std::string& word, const Rows& r) {
    if (word == "yes") return 0;
    if (word == "no") return r.count - 1;
    const s32 n = std::stoi(word.empty() ? "0" : word); return n < 0 ? r.count + n : n;
}
}
