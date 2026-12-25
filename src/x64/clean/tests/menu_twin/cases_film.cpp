// cases_film.cpp - own/menu/film/film.cpp and film_player.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/menu/film/film.cpp own/menu/film/film_player.cpp
// helpers: 41DD40 41E870
// lifted: A4CEE0 A4C700 A4C710 A4C720 A4C730 A4C740 A4C8F0 A4C900 A4C910 A4C760 A4CC10 A4CC70 A4CB90 A4CB60 A4CD30 A4CBD0 A4CCC0 A4C980 A4C8B0 A4C920 A4CA00 A4CA40 A4D040 A4D0F0 A4D2F0 A4C750 A4D090 A4D140 A4D1B0 A4C660 A4C770 737730 A4C850 A4C9F0 A4CB40 A4C940 A4D0A0 A4C820 A4C7F0 A4C830 A4C840 A4C810 A4C7E0 4F8CF0 4F8BE0 4F8940 4F8A20 4F8C60 4CC3F0 4CD390 89A390
#include "world.h"
#include "../../clean.h"
using namespace twin;

// ---- binkw32.dll: the calls and what they are given; the clock of a film of this round
constexpr u32 kFilmBytes = 0x28;
static u32 g_shownPath;
static void bink() {
    const auto place = [](u32 slot, Callee f) { m32(slot) = madeUp(std::move(f)); };
    const u32 rate = oneOf<u32>({15, 24, 25, 30, 2997, 1, 7, 0, 0x7FFFFFFF, 0x80000000, 0xC0000000}), divisor = oneOf<u32>({1, 100, 3, 1001, 0, 0x80000000, 0x40000001}), frame = number(5000);
    place(0xCE23B8, {"BinkGetRealtime", "x x i o56 i", 3, Gives::Nothing, [=](Cpu& c, Answer&) { const u32 to = argument(c, 1); for (u32 i = 0; i < 14; ++i) m32(to + 4 * i) = 0x11110000 + i; m32(to) = frame; m32(to + 4) = rate; m32(to + 8) = divisor; }});
    place(0xCE23B4, {"BinkGoto", "x x i i i", 3, Gives::Nothing}); place(0xCE23BC, {"BinkPause", "x x i i", 2, Gives::Nothing}); place(0xCE23CC, {"BinkClose", "x x i", 1, Gives::Nothing});
    place(0xCE23C8, {"BinkSetVolume", "x x i i i", 3, Gives::Nothing}); place(0xCE23C0, {"BinkSetSoundTrack", "x x i p4", 2, Gives::Nothing}); place(0xCE23A4, {"BinkDoFrame", "x x i", 1, Gives::Nothing});
    place(0xCE23A8, {"BinkCopyToBuffer", "x x i i i i i i i", 7, Gives::Nothing}); place(0xCE23AC, {"BinkNextFrame", "x x i", 1, Gives::Nothing});
    g_shownPath = arena(80);
    place(0xCE23C4, {"BinkOpen", "x x i i", 2, Gives::Eax, [path = g_shownPath, opens = chance(0.8f)](Cpu& c, Answer& r) { std::strncpy(reinterpret_cast<char*>(&m8(path)), reinterpret_cast<const char*>(&m8(argument(c, 0))), 79); if (!opens) r.eax = 0; }});
    place(0xCE2220, {"InterlockedDecrement", "x x p4", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = --m32(argument(c, 0)); }, Pops::All, false});
    callee(0x4254B0, {"log", "x x i i", 2, Gives::Nothing, {}, Pops::None});
    callee(0xA4CF30, {"endFilm", "i x", 0, Gives::Nothing}); callee(0xA4C880, {"deleteDrawn", "i x b", 1, Gives::Eax});
}
static float someVolume() { return chance(0.4f) ? oneOf({0.0f, -0.0f, 1.0f, 1.0000001f, 0.99999994f, 0.186789438f, 0.466800958f, 0.89549309f /* the exe's rounding to 24 bits changes the whole number of these three */, -1e-8f, -5.0f, 70.0f, 0.5f}) : real(-0.2f, 1.2f); }
static u32 openFilm() { const u32 b = arena(16); m32(b) = 1 + number(4096); m32(b + 4) = 1 + number(4096); m32(b + 8) = 1 + number(9); m32(b + 12) = 1 + number(m32(b + 8)); return b; }                                               // width, height, count, frame
static u32 fillFilm(u32 film) {
    fill(film, 0x20); m32(film) = table({0x00DEAD00, madeUp({"film.setLoudness", "i x f", 1, Gives::Nothing}), 0x00DEAD02, 0x00DEAD03, 0x00DEAD04, 0x00DEAD05, madeUp({"film.seek", "i x i", 1, Gives::Nothing})});
    m32(film + 4) = chance(0.8f) ? openFilm() : 0; for (u32 i = 8; i < 11; ++i) m8(film + i) = chance() ? number(256) : 0;
    for (u32 i = 0xC; i < 0x18; i += 4) mf(film + i) = real(0, 1); mf(film + 0x18) = real(0, 100); mf(film + 0x1C) = chance(0.6f) ? oneOf({0.0f, -0.0f}) : real(0.01f, 0.1f);
    putString(film + 0x20, someText()); return film;
}
static u32 aloneFilm() { memory(); bink(); return fillFilm(arena(kFilmBytes)); }

// ---- the halves. The Film may lie further back than in the finished object, as in a class built on these: then the shift says by how much
struct Object { u32 at, film, file, picture; };                           // file, picture = what their functions are called with
static u32 places(u32 toFilm) { const u32 p = arena(8); m32(p + 4) = toFilm; return p; }
static u32 texture(bool lastUse = chance()) {
    const u32 surface = arena(8), t = arena(8); m32(surface + 4) = 1 + number(2); m32(t + 4) = lastUse ? 1 : 2;
    const auto rows = [](std::initializer_list<std::pair<u32, Callee>> own) { const u32 at = arena(4 * 40); for (u32 i = 0; i < 40; ++i) m32(at + 4 * i) = 0x00DEAD40 + i; for (auto& [i, f] : own) m32(at + 4 * i) = madeUp(f); return at; };
    m32(surface) = rows({{0, {"surface.delete", "i x", 0, Gives::Nothing}}, {11, {"surface.lock", "i x o8 i i", 3, Gives::Nothing, [](Cpu& c, Answer&) { m32(argument(c, 0)) = 0x1400; m32(argument(c, 0) + 4) = 0x60000010; }}}});
    m32(t) = rows({{0, {"texture.delete", "i x", 0, Gives::Nothing}}, {12, {"texture.surface", "i x i i", 2, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = surface; }}}, {14, {"texture.unlock", "i x i", 1, Gives::Nothing}}});
    return t;
}
static Object drawn() {
    memory(); bink(); const u32 shift = chance() ? 0 : 4 * (1 + number(8)), o = arena(0x80); fill(o, 0x80); const u32 film = fillFilm(o + 0x10 + shift);
    m32(o) = places(0x10 + shift); m32(o + 4) = places(0xC + shift); m32(o + 8) = chance(0.7f) ? texture() : 0; m32(film - 4) = shift; return {o, film, o + 8, o + 0x10};
}
static Object half(u32 toFilm) {                                          // 8 = FileAlone, C = PictureAlone
    memory(); bink(); const u32 shift = chance() ? 0 : 4 * (1 + number(8)), o = arena(0x80); fill(o, 0x80); const u32 film = fillFilm(o + toFilm + shift);
    m32(o) = places(toFilm + shift); if (toFilm == 0xC) m32(o + 4) = chance(0.7f) ? texture() : 0; m32(film - 4) = shift; return {o, film, o + 8, o + 0xC};
}
static const bool noNull = [] { for (u32 at : {0x73776Cu, 0x73777Fu, 0x4CD40Cu}) unreached(at, "operator new gives no null: it throws"); return true; }();
constexpr Pops kAll = Pops::All; constexpr Gives kNone = Gives::Nothing, kEax = Gives::Eax, kAl = Gives::Al;

TWIN(state) {
    memory(); const u32 raw = arena(kFilmBytes); fill(raw, kFilmBytes); both({0xA4CEE0, "constructFilm", 0, kAll, kEax}, raw, 0, {});
    const u32 film = aloneFilm(); both({0xA4C700, "isOver", 0, kAll, kAl}, film, 0, {}); both({0xA4C710, "setOver", 1, kAll, kNone}, film, 0, {number(256)}); both({0xA4C720, "setRepeats", 1, kAll, kNone}, film, 0, {number(256)});
    both({0xA4C730, "nothing1", 1, kAll, kNone}, film, 0, {1}); both({0xA4C740, "nothing", 0, kAll, kNone}, film, 0, {}); both({0xA4C8F0, "nothing1", 1, kAll, kNone}, film, 0, {1});
    both({0xA4C900, "noTexture", 0, kAll, kEax}, film, 0, {}); both({0xA4C910, "noTexture1", 1, kAll, kEax}, film, 0, {1}); both({0xA4C760, "never", 0, kAll, kAl}, film, 0, {});
}
TWIN(clock) {
    const u32 film = aloneFilm(); through(0xA4CC10);
    if (m32(film + 4)) both({0xA4CC10, "askSecondsPerFrame", 0, kAll, kNone}, film, 0, {});
    both({0xA4CC70, "seek", 1, kAll, kNone}, film, 0, {oneOf<u32>({0, 1, 17, number(100000), 0x7FFFFFFF, 0x80000000})});
}
TWIN(runAndPause) {
    const u32 film = aloneFilm();
    both({0xA4CB90, "run", 1, kAll, kNone}, film, 0, {oneOf<u32>({0, 1, 0x100, 0x80})}); both({0xA4CB60, "pause", 1, kAll, kNone}, film, 0, {oneOf<u32>({0, 1, 0x100, 0x80})}); both({0xA4CD30, "close", 0, kAll, kNone}, film, 0, {});
}
TWIN(volume) {
    const Object o = drawn();
    both({0xA4CBD0, "setVolumeAtOnce", 1, kAll, kNone}, o.film, 0, {bits(someVolume())}); both({0xA4CCC0, "setLoudnessOfAllTracks", 1, kAll, kNone}, o.film, 0, {bits(someVolume())}); both({0xA4C980, "setLoudness", 1, kAll, kNone}, o.file, 0, {bits(someVolume())});
    through(0xA4C980); both({0xA4C850, "setLoudness of a DrawnFilm", 1, kAll, kNone}, o.film, 0, {bits(someVolume())});
    const Object f = half(8); through(0xA4C980); both({0xA4C9F0, "setLoudness of a FileAlone", 1, kAll, kNone}, f.film, 0, {bits(someVolume())});
}
static void fileSystem() {
    m32(0x109CEEC) = arena(4); callee(0xBDD600, {"findFile", "i x p8", 1, Gives::Nothing, [change = chance(0.3f)](Cpu& c, Answer&) { const u32 s = argument(c, 0); if (change && m32(s)) m8(m32(s + 4)) = 'Z'; }});
    callee(0xA4CFB0, {"beginOpen", "i x p8 i i", 3, Gives::Nothing});
}
TWIN(open) {
    Object o = drawn(); fileSystem(); u32 name = newString(someText()); both({0xA4CA40, "open", 3, kAll, kAl}, o.file, 0, {name, number(2), number(2)});
    o = half(8); fileSystem(); through(0xA4CA40); name = newString(someText()); both({0xA4CB40, "open of a FileAlone", 3, kAll, kAl}, o.film, 0, {name, number(2), number(2)});
}
TWIN(file) {
    Object o = half(8); through(0xA4CEE0); through(0xA4C920);
    both({0xA4C920, "destructFile", 0, kAll, kNone}, o.file, 0, {}); both({0xA4CA00, "deleteFile", 1, kAll, kEax}, o.file, 0, {number(4)}); both({0xA4C8B0, "constructFile", 1, kAll, kEax}, o.at, 0, {0});
    const u32 raw = arena(0x30); fill(raw, 0x30); both({0xA4C8B0, "constructFile", 1, kAll, kEax}, raw, 0, {1});
    o = half(8); through(0xA4CA00); both({0xA4C940, "deleteFile of a FileAlone", 1, kAll, kEax}, o.film, 0, {number(4)});
}
TWIN(picture) {
    Object o = half(0xC); through(0xA4CEE0);
    both({0xA4C750, "textureOf", 1, kAll, kEax}, o.picture, 0, {0}); both({0xA4D090, "setTexture", 1, kAll, kNone}, o.picture, 0, {texture()});
    both({0xA4D0F0, "destructPicture", 0, kAll, kNone}, o.picture, 0, {}); both({0xA4D040, "constructPicture", 1, kAll, kEax}, o.at, 0, {0});
    const u32 raw = arena(0x34); fill(raw, 0x34); both({0xA4D040, "constructPicture", 1, kAll, kEax}, raw, 0, {1});
    o = half(0xC); both({0xA4D2F0, "deletePicture", 1, kAll, kEax}, o.picture, 0, {number(4)});
    o = half(0xC); through(0xA4D2F0); both({0xA4D0A0, "deletePicture of a PictureAlone", 1, kAll, kEax}, o.film, 0, {number(4)});
}
static void renderer() {
    const u32 r = arena(4), t = arena(4 * 40), made = texture(); for (u32 i = 0; i < 40; ++i) m32(t + 4 * i) = 0x00DEAD80 + i; m32(r) = t; m32(0xF8D394) = r;
    m32(t + 4 * 34) = madeUp({"renderer.createTexture", "i x i i i i i", 5, Gives::Eax, [=, works = chance(0.8f)](Cpu&, Answer& a) { a.eax = works ? made : 0; }});
}
TWIN(frames) {
    for (const bool shifted : {false, true}) {
        const Object o = drawn(); renderer(); for (u32 va : {0xA4D140u, 0xA4D1B0u, 0xA4C750u, 0xA4D090u, 0xA4C760u}) through(va);
        if (m32(o.film + 4)) both({shifted ? 0xA4C7F0u : 0xA4D1B0u, "decode", 0, kAll, kNone}, shifted ? o.film : o.picture, 0, {});
        both({shifted ? 0xA4C830u : 0xA4D140u, "makeTexture", 0, kAll, kEax}, shifted ? o.film : o.picture, 0, {});
        if (!shifted) continue;
        both({0xA4C810, "textureOf of a film", 1, kAll, kEax}, o.film, 0, {0}); both({0xA4C840, "setTexture of a film", 1, kAll, kNone}, o.film, 0, {texture()}); both({0xA4C7E0, "never of a film", 0, kAll, kAl}, o.film, 0, {});
        both({0xA4C820, "deleteDrawn of a DrawnFilm", 1, kAll, kEax}, o.film, 0, {number(4)});
    }
}
TWIN(drawnFilm) {
    const Object o = drawn(); for (u32 va : {0xA4CEE0u, 0xA4C8B0u, 0xA4D040u, 0xA4D0F0u, 0xA4C920u, 0xA4C660u}) through(va);
    both({0xA4C770, "destructDrawn", 0, kAll, kNone}, o.picture, 0, {}); both({0xA4C660, "constructDrawn", 1, kAll, kEax}, o.at, 0, {0});
    const u32 raw = arena(0x38); fill(raw, 0x38); both({0xA4C660, "constructDrawn", 1, kAll, kEax}, raw, 0, {1}); both({0x737730, "newFilm", 1, kAll, kEax}, 0, 0, {7});
}

// ---- the page of the full-screen films
static u32 player() {
    memory(); widgets(); const u32 p = arena(0x34), application = arena(16); fill(p, 0x34); for (u32 at = 0x1C; at <= 0x2C; at += 4) m32(p + at) = widget();
    if (chance(0.2f)) m32(p + 0x20) = 0; m8(p + 0x30) = chance(); m32(0x109CF04) = application; m8(application + 0xD) = chance(); m32(0xE198C4) = chance() ? arena(8) : 0; m32(0xE188A8) = arena(8);
    callee(0x4F71D0, {"beginScreen", "i x", 0, kNone}); callee(0x4F71A0, {"endScreen", "i x", 0, kNone}); callee(0x695870, {"observer.end", "i x", 0, kNone});
    callee(0xAA5840, {"loadPage", "i x p8 i i", 3, kEax, [page = widget()](Cpu&, Answer& r) { r.eax = page; }});
    callee(0xAA7E00, {"findChild", "i x p8 i", 2, kEax, [found = widget()](Cpu&, Answer& r) { r.eax = found; }});
    callee(0xAAE320, {"film.setSource", "i x i i", 2, kNone}); callee(0xAA7910, {"widget.setDepth", "i x f", 1, kNone}); callee(0xAB04A0, {"film.skip", "i x", 0, kNone});
    callee(0x4C43C0, {"actionPressed", "i x i", 1, kAl}); callee(0x4C1E90, {"hintsOwner", "x x", 0, kEax}); callee(0x427190, {"autoTest.step", "i x i", 1, kNone});
    return p;
}
TWIN(filmPlayer) {
    const u32 p = player();
    both({0x4F8A20, "play", 4, kAll, kNone}, p, 0, {newString(someText()), oneOf<u32>({0, 1, 0x100, 0x80}), bits(real(-300, 300)), number(5)});
    both({0x4F8C60, "update", 1, kAll, kNone}, p, 0, {bits(real(0, 1))}); both({0x4F8940, "nothing", 0, kAll, kNone}, p, 0, {});
    both({0x4F8CF0, "initialize", 0, kAll, kNone}, p, 0, {}); both({0x4F8BE0, "destruct", 0, kAll, kNone}, p, 0, {});
}
TWIN(missionFilm) {
    memory(); const u32 game = arena(0x7200), raw = arena(0x24); fill(raw, 0x24); m32(0xE188A8) = game; for (u32 va : {0x4CC3F0u, 0x4CD390u}) through(va);
    if (chance(0.6f)) { const u32 before = newBlock(0x24); fill(before, 0x24); putString(before + 0x14, someText()); m32(game + 0x7188) = before; }
    both({0x4CC3F0, "constructMissionFilm", 1, kAll, kEax}, raw, 0, {newString(someText())}); both({0x4CD390, "orderMissionFilm", 2, kAll, kNone}, game, 0, {newString(someText()), number(256)});
    callee(0x4261A0, {"concat", "p8 x o8 i", 2, kEax, [](Cpu& c, Answer& r) { const u32 to = argument(c, 0); putString(to, "movies/x"); r.eax = to; }});
    callee(0x4D7970, {"endScene", "i x i", 1, kNone});
    both({0x89A390, "playMissionFilm", 0, kAll, kNone}, literal("credits"), oneOf<u32>({0, 1, 0x100, 0x80}), {});
}
