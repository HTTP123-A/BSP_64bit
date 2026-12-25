// player_text_test.cpp - src/shared/player_text.h and own/weapons/parts/weapon_line.h without the game (MSVC and g++). Built and run by run.py.
// PLANT=n in the build puts a fault in: the test must fail.
#include "../../../../shared/player_text.h"
#include "../../own/weapons/parts/weapon_line.h"
#include <cstdio>
#include <map>
#ifndef PLANT
#define PLANT 0
#endif

static int g_bad = 0;
static void same(const char* what, const std::string& got, const std::string& want) {
    if (got != want) { ++g_bad; std::printf("FAIL %s: \"%s\", wanted \"%s\"\n", what, got.c_str(), want.c_str()); }
}
// what own/menu/localization_resolve_key.cpp does with it, with a table of UTF-16 translations
static std::u16string shown(const std::string& s, const std::map<std::string, std::u16string>& table) {
    const auto look = [&](const std::string& t) { const auto it = table.find(t); return it != table.end() ? it->second : std::u16string(t.begin(), t.end()); };
    const text::Pieces p = text::piecesOf(s.data(), s.size());
    std::u16string format = look(s.substr(0, p.formatLength)), out;
    if constexpr (PLANT == 1) format = std::u16string(s.begin(), s.begin() + static_cast<std::ptrdiff_t>(p.formatLength));   // the translation not used
    text::expand(format.data(), format.size(), p.count, [&](char16_t c) { out += c; },
                 [&](std::size_t k) { if constexpr (PLANT == 2) k = 0; out += look(s.substr(p.from[k], p.length[k])); });
    return out;
}
int main() {
    using text::playerText; using text::inEnglish; using text::looksLikeKey;
    same("key of a text", std::to_string(text::literalKey("a", 1)), std::to_string(0xAF63DC4C8601EC8Cull));   // the published FNV-1a 64 value
    const std::string slot = playerText("Slot %1: rearming, ready in %2", {"3", "2:10"});
    same("bytes", slot, "Slot %1: rearming, ready in %2\x02" "3\x02" "2:10");
    same("English", inEnglish(slot), "Slot 3: rearming, ready in 2:10");
    same("a plain text", inEnglish("Launch 100%"), "Launch 100%");
    same("a percent sign", inEnglish(playerText("%1 at 50% of %2%", {"a", "b"})), "a at 50% of b%");
    same("a number without a value", inEnglish(playerText("%1 %2", {"a"})), "a %2");
    same("the same value twice", inEnglish(playerText("%2 %1 %2", {"a", "b"})), "b a b");
    same("a value is no format", inEnglish(playerText("%1 %2", {"%2", "b"})), "%2 b");
    same("a bar in a value", playerText("%1!", {"ingame.pt|.7"}), "%1!\x02ingame.pt\x03.7");
    same("a bar comes back", inEnglish(playerText("%1!", {"ingame.pt|.7"})), "ingame.pt|.7!");
    same("an empty value", inEnglish(playerText("(%1)%2", {"", "x"})), "()x");
    same("nine values", inEnglish(playerText("%1%2%3%4%5%6%7%8%9", {"1", "2", "3", "4", "5", "6", "7", "8", "9"})), "123456789");
    const std::map<std::string, std::u16string> vi = {{"Slot %1: rearming, ready in %2", u"Còn %2: ô %1 đang nạp lại"}, {"free", u"rảnh"}, {"crew %1", u"kíp %1"}};
    if (shown(slot, vi) != u"Còn 2:10: ô 3 đang nạp lại") { ++g_bad; std::puts("FAIL a translation with the values in another order"); }
    if (shown(playerText("crew %1", {"free"}), vi) != u"kíp rảnh") { ++g_bad; std::puts("FAIL a value with its own translation"); }

    const auto weapon = [](const char* line, std::size_t size = 256) {
        char b[256];
        std::snprintf(b, sizeof b, "%s", line);
        const int longer = weapon_line::apart(b, size);
        if (longer != static_cast<int>(std::strlen(b)) - static_cast<int>(std::strlen(line))) { ++g_bad; std::printf("FAIL length of \"%s\": %d\n", line, longer); }
        return std::string(b);
    };
    for (const char* line : {"WEAPON SELECTED: BOMBS (12) - 1 BOMB 2 AGM 3 AAM", "WEAPON SELECTED: AIM-9 (late) (+)", "WEAPON EMPTY: AGM-84 (0) - PRESS 1/2/3"}) {
        const std::string b = weapon(line);
        same("weapon line in English", inEnglish(b), line);
        if (b.find("%1 (%2)") == std::string::npos || b.compare(0, 4, "WEAP") != 0) { ++g_bad; std::printf("FAIL no format in \"%s\"\n", b.c_str()); }   // WEAP: how the game finds older lines
    }
    same("no name in it", weapon("WEAPON: NO BOMBS ON BOARD"), "WEAPON: NO BOMBS ON BOARD");
    same("no room", weapon("WEAPON SELECTED: BOMBS (12)", 30), "WEAPON SELECTED: BOMBS (12)");
    const auto key = [](std::string s) { return PLANT == 3 ? s[0] == '<' : looksLikeKey(s.data(), s.size()); };
    for (const char* s : {"<missionglobals.mk_okin_dlg_s1b>", "missionglobals.mk_rplate_dlg_pocket", "FE.opt_game", "usn01.obj_p1", "FE.mtree_ww2okin_obj_p1.text"})
        if (!key(s)) { ++g_bad; std::printf("FAIL the name of a text is not seen: %s\n", s); }
    for (const char* s : {"", "<>", ".", "Go to the USS Phoenix!", "U.S.S", "No.2", "20.15", "B20.15", "St.Lo", "Yamato", "Sink her.", "<C Ptr>", "1.5 km", "Lt.Cmdr. Evans", "a.b", "1,234.567", "ended."})
        if (key(s)) { ++g_bad; std::printf("FAIL a text taken for a name: %s\n", s); }
    std::printf("player_text: %s (%d wrong)\n", g_bad ? "FAIL" : "ok", g_bad);
    return g_bad != 0;
}
