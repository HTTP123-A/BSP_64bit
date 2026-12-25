// cases_widgets_film.cpp - own/menu/widgets/film_widget.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp tests/menu_twin/direct_calls.cpp own/shared/strings.cpp own/menu/widgets/film_widget.cpp
// helpers: AAF580 AAF620 AAEC40 AAECA0 AAE130 AAE0C0 AAF0E0 AAF120 BD5680
// lifted: AAFE20 AAD560 AAD9A0 AADF40 AB00C0 AB0220 AB0350 AB0EB0
#include "world_screens.h"
using namespace twin;
static u32 titles(u32 at, u32 bytes, u32 count) {                         // std::vector at `at`: texts, the rest any numbers
    const u32 room = count + number(3), first = room ? newBlock(room * bytes) : 0; if (first) fill(first, room * bytes); for (u32 i = 0; i < count; ++i) putString(first + i * bytes, someText());
    m32(at + 4) = first; m32(at + 8) = first + count * bytes; m32(at + 12) = first + room * bytes; return at;
}
static u32 film(bool withDecoder = true) {
    screens(); for (u32 va : {0xAAF580u, 0xAAF620u, 0xAAEC40u, 0xAAECA0u, 0xAAE130u, 0xAAE0C0u, 0xAAF0E0u, 0xAAF120u}) if (x32::find(va)) through(va);
    textOfExe(0xCE3A0C, ""); m8(0xF8BD94) = 0; mf(0xD7A24C) = 1; const u32 w = arena(0x130), plain = widget(), decoder = arena(8), t = arena(4 * 16); std::memcpy(&m8(w), &m8(plain), 0xEC);
    m32(decoder) = t; m32(decoder + 4) = chance(0.8f) ? 0x5500 : 0; for (u32 i = 0; i < 16; ++i) m32(t + 4 * i) = 0xDEAD00 + i;
    const u32 fails = arena(4); m32(fails) = chance() ? 0 : number(4); m32(t + 12) = madeUp({"film.open", "i x i i i", 3, Gives::Al, [=](Cpu&, Answer& r) { r.eax = m32(fails) == 0; if (m32(fails)) --m32(fails); }});
    m32(t + 16) = madeUp({"film.stop", "i x", 0, Gives::Nothing}); m32(t + 28) = madeUp({"film.setRunning", "i x i", 1, Gives::Nothing}); m32(t + 32) = madeUp({"film.hasEnded", "i x", 0, Gives::Al, [on = chance()](Cpu&, Answer& r) { r.eax = on ? 1 + number(9) : 0; }});
    m32(t + 40) = madeUp({"film.setRepeats", "i x i", 1, Gives::Nothing}); m32(t + 44) = madeUp({"film.next", "i x", 0, Gives::Nothing}); m32(t + 52) = madeUp({"film.first", "i x", 0, Gives::Nothing});
    m32(w + 0xEC) = number(9); m32(w + 0xF0) = withDecoder ? decoder : 0; m32(w + 0xF4) = number(1000); m32(w + 0xF8) = chance(0.7f) ? madeUp({"film.onEnd", "i x", 0, Gives::Nothing}) : 0; putString(w + 0xFC, someText()); m8(w + 0x104) = number(3); m8(w + 0x105) = number(3); m32(w + 0x108) = chance(0.7f) ? widget() : 0;
    titles(w + 0x10C, 20, number(4)); m32(w + 0x11C) = number(5); titles(w + 0x120, 36, number(4)); for (u32 e = m32(w + 0x124); e != m32(w + 0x128); e += 36) m32(e + 0x18) = chance(0.7f) ? widget() : 0;
    slot(30, {"film.makeDecoder", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) { m32(c.ecx + 0xF0) = decoder; }}); callee(0xAAC820, {"film.textures", "i x", 0, Gives::Nothing}); return w;
}
static Function act(u32 va, const char* name, int stack = 0) { return {va, name, stack, Pops::All, Gives::Nothing}; }

TWIN(making) { const u32 w = film(); callee(0xAA9390, {"widget.construct", "i x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = c.ecx; }}); both({0xAAFE20, "construct", 0, Pops::All, Gives::Eax}, w, 0, {}); }
TWIN(layoutFile) {
    textOfExe(0xCF1698, "MovieName"); const u32 w = film(), file = arena(4), t = arena(4 * 5); m32(file) = t; callee(0xAAA710, {"widget.read", "i x i", 1, Gives::Nothing, [wide = oneOf({1.0f, 1.0f, std::nextafter(1.0f, 0.0f), std::nanf("")}), high = oneOf({1.0f, 1.0f, std::nextafter(1.0f, 2.0f), std::nanf("")})](Cpu& c, Answer&) { mf(c.ecx + 0x20) = wide; mf(c.ecx + 0x24) = high; }}); callee(0xAAAED0, {"widget.write", "i x i", 1, Gives::Nothing});
    m32(t + 12) = madeUp({"file.write", "i x i x i x", 4, Gives::Nothing, [](Cpu& c, Answer&) { hearLiteral(argument(c, 1)); hearLiteral(argument(c, 3)); }}); through(0xBD5680);
    callee(0xBF7FBF, {"stricmp", "x x x x", 2, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = static_cast<u32>(strcasecmp(reinterpret_cast<char*>(&m8(argument(c, 0))), reinterpret_cast<char*>(&m8(argument(c, 1))))); }, Pops::None, false});
    if (chance(0.3f)) { m32(w + 0xFC) = 0; m32(w + 0x100) = chance() ? textBlock("") : 0; }
    both(act(0xAAD9A0, "writeFilm", 1), w, 0, {file});
    m32(t + 12) = madeUp({"file.read", "i x i x i i i x", 6, Gives::Nothing, [name = someText()](Cpu& c, Answer&) { hearLiteral(argument(c, 1)); hearLiteral(argument(c, 5)); putString(argument(c, 3), name); }});
    both({0xAAD560, "readFilm", 1, Pops::All, Gives::Al}, w, 0, {file});
}
TWIN(running) {
    textOfExe(0xCF9044, "Error"); textOfExe(0xD5C338, "Movie file not found on installed location!\nPlease, Insert 'Battlestations: Pacific' CD in the Drive !");
    const u32 w = film(chance(0.7f)), patience = arena(4); m32(patience) = number(3); callee(0xAB0520, {"film.loadSubtitles", "i x i", 1, Gives::Nothing}); callee(0xA4CBD0, {"film.setVolume", "i x i", 1, Gives::Nothing}); callee(0xAA87B0, {"widget.update", "i x i", 1, Gives::Nothing}); callee(0xAADBA0, {"film.updateSubtitles", "i x", 0, Gives::Nothing});
    m32(0xCE2348) = madeUp({"MessageBox", "x x i x x i", 4, Gives::Eax, [=](Cpu& c, Answer& r) { hearLiteral(argument(c, 1)); hearLiteral(argument(c, 2)); r.eax = m32(patience) ? 4 : 2; if (m32(patience)) --m32(patience); }});
    both(act(0xAB0EB0, "start"), w, 0, {}); if (m32(w + 0xF0)) both(act(0xAADF40, "update", 1), w, 0, {bits(real(0, 1))});
}
TWIN(subtitles) {
    soundLists({0xAB0103, 0xAB0110, 0xAB0172, 0xAB0177, 0xAB01A8, 0xAB01B5}); const u32 w = film(); both(act(0xAB00C0, "clearSubtitles"), w, 0, {});
}
TWIN(resizing) {
    soundLists({0xAB0293, 0xAB02CF, 0xAB02DC, 0xAB02F1, 0xAB02F6, 0xAB03C3, 0xAB03FF, 0xAB040C, 0xAB0421, 0xAB0426});
    const u32 w = film(), a = newString(someText()), b = newString(someText()); if (chance(0.15f)) m32(w + 0x110) = m32(w + 0x114) = m32(w + 0x118) = 0;
    const auto hear = [](Cpu& c, Answer&) { hearString(argument(c, 3)); }; callee(0xAAF820, {"titles.insert", "i x i i i p18", 4, Gives::Nothing, hear}); callee(0xAAFB20, {"extraTitles.insert", "i x i i i p29", 4, Gives::Nothing, hear});
    both(act(0xAB0220, "resizeSubtitles", 6), w + 0x10C, 0, {number(6), m32(a), m32(a + 4), bits(real(0, 9)), bits(real(0, 9)), number(0x10000)});
    both(act(0xAB0350, "resizeExtraTitles", 10), w + 0x120, 0, {number(6), m32(b), m32(b + 4), bits(real(0, 9)), bits(real(0, 9)), bits(real(0, 9)), bits(real(0, 9)), chance() ? widget() : 0, number(256), bits(real(0, 9))});
}
