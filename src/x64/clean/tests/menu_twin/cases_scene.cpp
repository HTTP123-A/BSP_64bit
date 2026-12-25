// cases_scene.cpp - own/menu/film/scene_actions.cpp and scene_tracks.cpp (cut scenes) against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/menu/film/scene_actions.cpp own/menu/film/scene_tracks.cpp
// helpers: 41DD40 41E870 425850 435C40 455520 455540 4555D0 455680 4599A0 459FE0 459F40 455E30
// lifted: 465850 4658D0 465950 465A40 465B60 465C40 465C70 465CA0 465CD0 465DB0 465E40 465FC0 466020 466050 466080 466170 4661C0 4661F0 466220 466250 466280 4662B0 4662E0 466310 464350 464390 4643D0 4643E0 464870 4648F0 4649B0 4649F0 464A30 464AB0 464C40 464D70 464D80 464DC0 464E00 464EE0 4650F0 465D00 4660B0 4656D0 4661A0 4560E0 4561E0 456290 458A70 45A210 45B100 45B220 45BD00 45BD90 45C560 45C5B0 45C690 45D840 45D8A0 45DB40 45DCA0 45DDA0 45EFB0
#include "world.h"
#include "../../clean.h"
using namespace twin;
constexpr Pops kAll = Pops::All; constexpr Gives kNone = Gives::Nothing, kEax = Gives::Eax;

static const bool neverTaken = [] {
    for (u32 at : {0x456101u, 0x456106u, 0x456120u, 0x456136u, 0x456176u, 0x45618Cu, 0x4561B0u, 0x4561C6u, 0x456211u, 0x456216u, 0x45622Cu, 0x456242u, 0x456260u, 0x456276u, 0x45A232u, 0x45A277u, 0x45A2E2u, 0x45A2F0u,
                   0x45B28Cu, 0x45B291u, 0x45B2A6u, 0x45B2BCu, 0x45B2E6u, 0x45B2FCu, 0x45C589u, 0x45C58Eu, 0x45C5D9u, 0x45C5DEu, 0x45C6C3u, 0x45C6EDu, 0x45C6C8u, 0x45C6F2u,
                   0x45DCDBu, 0x45DCE0u, 0x45DD4Cu, 0x45DD51u, 0x45DDCAu, 0x45DDCFu, 0x45DDFAu, 0x45DE07u})
        unreached(at, "a check of the C++ library: the cursor has a list and is not at its end, the index is below the size");
    for (u32 at : {0x4658B3u, 0x465930u, 0x4659F9u, 0x465BD5u, 0x465C08u, 0x466106u, 0x45DBA3u, 0x45DC2Bu}) unreached(at, "copies the text of a string that has just been emptied: it has none");
    for (u32 at : {0x46615Au, 0x45DBF9u, 0x45DC7Cu}) unreached(at, "gives back the text of a string that is empty: it has none");
    for (u32 at : {0x45F05Fu, 0x45F0A2u}) unreached(at, "operator new gives no null: it throws");
    unreached(0x45DE2E, "moves the tracks behind the last one to the front: there are none");
    for (u32 at : {0x45B3C0u, 0x45B3D2u}) unreached(at, "empties a list a second time");
    return true;
}();

// ---- the world of a scene
constexpr u32 kGame = 0xE188A8, kView = 0xE198C4;
static const char* text(u32 at) { return at ? reinterpret_cast<const char*>(&m8(at)) : ""; }
static int compared(const char* a, const char* b) { for (;; ++a, ++b) { const int x = std::tolower(static_cast<unsigned char>(*a)), y = std::tolower(static_cast<unsigned char>(*b)); if (x != y || !x) return x - y; } }
static u32 g_game, g_view, g_scene;
static void world() {
    memory(0x20000); widgets();
    g_game = arena(0x1A00); g_view = arena(0x100); g_scene = arena(0x78); fill(g_scene, 0x78); m32(kGame) = g_game; m32(kView) = g_view; m32(g_game + 0x38) = g_scene; m32(g_game + 0x19FC) = arena(4);
    for (u32 at : {0x84u, 0xA0u, 0xA4u}) m32(g_view + at) = arena(0x80);
    mf(g_scene) = 1; mf(g_scene + 4) = real(0, 200);
    callee(0xBF7FBF, {"stricmp", "x x x x", 2, kEax, [](Cpu& c, Answer& r) { r.eax = static_cast<u32>(compared(text(argument(c, 0)), text(argument(c, 1)))); }, Pops::None, false});
    for (u32 va : {0x425850u, 0x435C40u, 0x455520u, 0x455540u, 0x4555D0u, 0x455680u, 0x4599A0u, 0x459FE0u, 0x459F40u, 0x455E30u}) through(va);
    callee(0x414DB0, {"refreshWorld", "i x", 0, kNone, [](Cpu& c, Answer&) { m8(c.ecx + 0xC8) = 1; }});
}
static u32 g_kinds;                                                       // bit k: the objects of this round are of kind k
static u32 actor() {
    const u32 a = arena(0x1300), functions = arena(4 * 110); fill(a, 0x200); fill(a + 0x700, 0x300); fill(a + 0x1200, 0x100); for (u32 i = 0; i < 110; ++i) m32(functions + 4 * i) = 0x00DEAE00 + i;
    m32(a) = functions; m8(a + 0xC8) = chance(); for (u32 at = 0xFC; at < 0x108; at += 4) mf(a + at) = real(-9000, 9000);
    for (u32 at : {0x5Du, 0x5Eu, 0x9C0u, 0x9C8u}) m8(a + at) = chance(0.3f) ? 1 + number(255) : 0;
    m32(functions + 4 * 6) = madeUp({"node", "i x", 0, kEax}); m32(functions + 4 * 43) = madeUp({"setParent", "i x i", 1, kNone}); m32(functions + 4 * 101) = madeUp({"fail", "i x p8 i", 2, kNone});
    m32(functions + 4 * 23) = madeUp({"isKindOf", "i x i", 1, Gives::Al, [kinds = g_kinds](Cpu& c, Answer& r) { r.eax = (r.eax & ~0xFFu) | (kinds >> (argument(c, 0) & 31) & 1); }});
    return a;
}
static u32 fillAction(u32 a, const char* word) {
    fill(a, 0x48); mf(a + 4) = oneOf({0.0f, 1.0f, 2.5f, real(0, 100)}); for (u32 at : {8u, 0x18u}) putString(a + at, someText()); putString(a + 0x2C, word); m32(a + 0x14) = 0; m32(a + 0x44) = 0;
    mf(a + 0x20) = oneOf({0.0f, -0.0f, -1.5f, 0.2f, 0.4f, real(0, 3)}); for (u32 at : {0x24u, 0x28u, 0x34u, 0x38u, 0x3Cu}) mf(a + at) = real(-50, 50);
    m32(a) = table({madeUp({"act", "i x i", 1, kNone}), madeUp({"stop", "i x", 0, kNone})}); return a;
}
static u32 action(const char* word) { return fillAction(arena(0x48), word); }

// ---- making
TWIN(making) {
    world(); for (u32 va : {0x465850u, 0x4658D0u, 0x465B60u}) through(va);
    const u32 raw = arena(0x48);
    for (u32 va : {0x465B60u, 0x465C40u, 0x465C70u, 0x465CA0u, 0x465CD0u, 0x465DB0u, 0x465E40u, 0x465FC0u, 0x466020u, 0x466050u, 0x466080u, 0x466170u, 0x4661C0u, 0x4661F0u, 0x466220u, 0x466250u, 0x466280u, 0x4662B0u, 0x4662E0u, 0x466310u})
        { fill(raw, 0x48); both({va, "newAction", 1, kAll, kEax}, raw, 0, {bits(real(0, 100))}); }
    for (u32 va : {0x465850u, 0x4658D0u}) { fill(raw, 0x38); both({va, "constructKey", 1, kAll, kEax}, raw, 0, {bits(real(0, 100))}); }
    const auto f = [] { return bits(chance(0.2f) ? oneOf({0.0f, 50.0f, 1e-7f, 49.99999f}) : real(-9000, 9000)); };
    fill(raw, 0x38); both({0x465950, "constructKeyAt", 4, kAll, kEax}, raw, 0, {f(), f(), f(), f()});
    fill(raw, 0x38); const u32 name = newString(someText()); both({0x465A40, "constructWholeKey", 14, kAll, kEax}, raw, 0, {f(), f(), f(), f(), f(), f(), f(), f(), f(), f(), number(5), f(), m32(name), m32(name + 4)});
}

// ---- what the lines do
TWIN(riding) {
    world(); const u32 who = actor(), other = actor(), a = action(""), track = arena(4), parent = chance(0.7f) ? arena(4) : 0; m32(a + 0x14) = other;
    callee(0x45C690, {"trackOf", "i x i", 1, kEax, [=](Cpu& c, Answer& r) { r.eax = argument(c, 0) == who ? track : parent; }});
    callee(0x458D50, {"track.setParent", "i x f i q12 f", 4, kNone}); callee(0x458A70, {"track.leaveParent", "i x f f", 2, kNone});
    both({0x464870, "setParent", 1, kAll, kNone}, a, 0, {who}); both({0x464350, "leaveParent", 1, kAll, kNone}, a, 0, {who});
    callee(0x45C690, {"trackOf", "i x i", 1, kEax, [=, rides = arena(4)](Cpu& c, Answer& r) { r.eax = argument(c, 0) == who ? 0 : rides; }});                         // an object without a track: the exe works on address 0
    oursAlone({0x464870, "setParent", 1, kAll, kNone}, a, {who}, [](u32) { expect(callsOut() == 2, "without a track nothing is ordered"); });
    oursAlone({0x464350, "leaveParent", 1, kAll, kNone}, a, {who}, [](u32) { expect(callsOut() == 1, "without a track nothing is ordered"); });
}
TWIN(units) {
    g_kinds = number(256); world(); const u32 who = actor(), a = action(oneOf<const char*>({"", "Out", "OUT", "In", "Stay", "stay", "Go", "Auto", "down", "UP", "Up ", "On", "Off", "Enable", "Disable", "Hide", "hIDE", "Show"}));
    if (chance(0.8f)) m32(a + 0x14) = actor();
    for (u32 i = 0; i < 3; ++i) mf(0xF87574 + 4 * i) = real(-5, 5);
    m16(0xF876B8) = number(2);
    callee(0x77D600, {"orderGiven", "i x i p24 i", 3, kNone}); callee(0x7BBBA0, {"releaseOrdnance", "i x", 0, kNone}); callee(0x7B8CE0, {"setGearMode", "i x i i", 2, kNone});
    for (u32 va : {0x4650F0u, 0x465D00u, 0x4648F0u, 0x4649B0u, 0x4649F0u, 0x464A30u, 0x464D70u, 0x464D80u, 0x464DC0u, 0x464EE0u, 0x464390u, 0x4643D0u, 0x4643E0u}) both({va, "act", 1, kAll, kNone}, a, 0, {who});
}
TWIN(picture) {
    world(); const u32 who = actor(), a = action(oneOf<const char*>({"", "CameraPos", "camerapos", "LookAtPos", "CameraAndLookAt", "Camera", "Enable", "Disable", "Binocular", "Periscope", "OFF", "off", "On"}));
    const u32 glasses = m32(g_view + 0x84); for (u32 at : {0x20u, 0x6Cu, 0x70u}) m32(glasses + at) = at != 0x6C && chance(0.1f) ? 0 : widget();
    callee(0x45DCA0, {"cameraTrack", "i x", 0, kEax, [found = chance(0.8f)](Cpu&, Answer& r) { if (!found) r.eax = 0; }}); callee(0x45AF70, {"addShake", "i x f f f f f i", 6, kNone});
    callee(0x5CB0F0, {"showBlackBars", "i x", 0, kNone}); callee(0x5CB130, {"hideBlackBars", "i x", 0, kNone}); callee(0x5B9BA0, {"armBlackoutFade", "i x f f p8", 3, kNone});
    if (chance(0.1f)) m32(g_game + 0x38) = 0;
    for (u32 va : {0x464AB0u, 0x464C40u, 0x464E00u, 0x4660B0u}) both({va, "act", 1, kAll, kNone}, a, 0, {who});
}
TWIN(effect) {
    world(); const u32 who = actor(), a = action(someText()), kind = arena(16), effect = arena(16); fill(effect, 16);
    m32(effect) = table({madeUp({"effect.delete", "i x", 0, kNone})}); m32(effect + 4) = 1 + number(2);
    m32(0xCE2220) = madeUp({"InterlockedDecrement", "x x p4", 1, kEax, [](Cpu& c, Answer& r) { r.eax = --m32(argument(c, 0)); }, Pops::All, false});
    callee(0x871BA0, {"effectByName", "o4 p8 i", 1, kEax, [=](Cpu& c, Answer& r) { m32(c.ecx) = kind; r.eax = c.ecx; }});
    callee(0x8687C0, {"startOnNode", "o4 i i q64 i i i", 5, kEax, [=](Cpu& c, Answer& r) { m32(c.ecx) = effect; r.eax = c.ecx; }});
    callee(0x867790, {"updateParts", "i i f i", 2, kNone}); callee(0x8673B0, {"endEffect", "i x", 0, kNone});
    both({0x4656D0, "startEffect", 1, kAll, kNone}, a, 0, {who}); m32(a + 0x44) = chance() ? effect : 0; both({0x4661A0, "endEffect", 0, kAll, kNone}, a, 0, {});
}

// ---- tracks
static u32 ring(u32 list, u32 valueBytes, u32 count, const std::function<void(u32 value, u32 i)>& fillValue) {                                            // answers the node a cursor may stand on
    const u32 head = newBlock(8 + valueBytes); m32(list + 4) = head; m32(list + 8) = count; u32 last = head, some = head;
    for (u32 i = 0; i < count; ++i) { const u32 n = newBlock(8 + valueBytes); fillValue(n + 8, i); m32(last) = n; m32(n + 4) = last; last = n; if (chance(0.6f)) some = chance() ? n : some; if (i == 0) some = n; }
    m32(last) = head; m32(head + 4) = last; return some;
}
static u32 track(u32 at, bool nulls = false, u32 most = 5) {
    fill(at, 0x1F4); m32(at) = table({madeUp({"track.delete", "i x i", 1, kNone}), madeUp({"track.stopActions", "i x", 0, kNone}), madeUp({"track.rewind", "i x", 0, kNone}), madeUp({"track.update", "i x f", 1, kNone})});
    for (u32 name : {0x120u, 0x15Cu, 0x194u}) putString(at + name, someText());
    ring(at + 0xF4, 0x38, number(4), [](u32 key, u32) { fill(key, 0x38); putString(key + 4, someText()); });
    float time = 0; const u32 next = ring(at + 0x108, 4, number(most), [&](u32 value, u32) { m32(value) = nulls && chance(0.2f) ? 0 : fillAction(newBlock(0x48), someText()); if (m32(value)) { time += oneOf({0.0f, 1.0f, real(0, 3)}); mf(m32(value) + 4) = time; } });
    m32(at + 0x114) = m32(at + 0x118) = 0; m32(at + 0x140) = at + 0x108; m32(at + 0x144) = chance(0.8f) ? next : m32(at + 0x10C); m32(at + 0x11C) = chance(0.9f) ? actor() : 0;
    for (u32 v = at + 0x150; v < at + 0x1D4; v += 4) if (v != at + 0x154 && v != at + 0x15C && v != at + 0x160 && v != at + 0x194 && v != at + 0x198) mf(v) = real(-3000, 3000);
    m32(at + 0x154) = 0; m32(at + 0x14C) = number(4); return at;
}
TWIN(actions) {
    world(); const u32 t = track(arena(0x1F4), false, 7), a = action("");
    both({0x4560E0, "runDueActions", 1, kAll, kNone}, t, 0, {bits(oneOf({0.0f, 1.0f, 2.0f, real(0, 9)}))}); both({0x4561E0, "stopActions", 0, kAll, kNone}, t, 0, {}); both({0x456290, "rewindTrack", 0, kAll, kNone}, t, 0, {});
    mf(a + 4) = oneOf({0.0f, 1.0f, 2.0f, real(0, 9)}); both({0x45A210, "insertAction", 1, kAll, kNone}, t, 0, {a});
}
static void paths() {                                                     // a place for every track and time, all bits used
    callee(0x4581E0, {"placeOnPath", "i x o12 f i", 3, kEax, [](Cpu& c, Answer& r) {
        u32 h = m32(c.esp + 8) * 2654435761u ^ c.ecx * 40503u; const u32 to = argument(c, 0); for (u32 i = 0; i < 3; ++i) { h = h * 1664525u + 1013904223u; mf(to + 4 * i) = static_cast<float>(h >> 8) / 16777216.0f * 6000.0f - 3000.0f; } r.eax = to; }});
}
TWIN(leaving) {
    world(); paths(); const u32 t = track(arena(0x1F4)), parent = arena(4); if (!m32(t + 0x11C)) m32(t + 0x11C) = actor(); m32(t + 0x154) = chance(0.9f) ? parent : 0;
    both({0x458A70, "leaveParent", 2, kAll, kNone}, t, 0, {bits(oneOf({0.0f, 0.1f, real(0, 20)})), bits(chance(0.3f) ? real(0, 0.3f) : real(0, 300))});
}
TWIN(making2) {
    world(); for (u32 va : {0x4658D0u, 0x465850u, 0x45B100u, 0x45B220u, 0x45BD00u}) through(va); callee(0x465610, {"action.destruct", "i x", 0, kNone});
    const u32 raw = arena(0x1F4); fill(raw, 0x1F4); both({0x45B100, "constructTrack", 0, kAll, kEax}, raw, 0, {}); fill(raw, 0x1F4); both({0x45BD00, "constructCameraTrack", 0, kAll, kEax}, raw, 0, {});
    const u32 t = track(raw, true); both({0x45B220, "destroyTrack", 0, kAll, kNone}, t, 0, {});
    callee(0x459020, {"updateTrack", "i x f", 1, kNone}); callee(0x45ACC0, {"updateShakes", "i x", 0, kNone}); both({0x45BD90, "updateCameraTrack", 1, kAll, kNone}, t, 0, {bits(real(0, 99))});
    const u32 name = newString(oneOf<const char*>({"", "CameraPosition 01", "cameraposition 01", "CameraPosition 02", "Yamato"})); both({0x45EFB0, "createTrack", 2, kAll, kEax}, 0, 0, {m32(name), m32(name + 4)});
}
TWIN(names) {
    world(); const u32 t = track(arena(0x1F4)), to = arena(8), name = newString(someText()); fill(to, 8);
    both({0x45D840, "copyActorName", 1, kAll, kEax}, t, 0, {to}); both({0x45D840, "copyActorName onto itself", 1, kAll, kEax}, t, 0, {t + 0x120}); both({0x45D8A0, "setActorName", 2, kAll, kNone}, t, 0, {m32(name), m32(name + 4)});
}

// ---- scenes
static u32 g_someActor;
static void tracks(bool nulls = false) {
    const u32 n = number(5), row = arena(4 * 6); g_someActor = actor();
    for (u32 i = 0; i < n; ++i) { const u32 t = m32(row + 4 * i) = nulls && chance(0.2f) ? 0 : track(newBlock(0x1F4), true, 3); if (t && chance(0.4f)) { m32(t + 0x120) = 17; m32(t + 0x124) = textBlock(oneOf<const char*>({"CameraPosition 01", "CAMERAPOSITION 01", "CameraPosition 02"})); } if (t && m32(t + 0x11C)) g_someActor = m32(t + 0x11C); }
    const bool never = n == 0 && chance(); m32(g_scene + 0x68) = never ? 0 : row; m32(g_scene + 0x6C) = never ? 0 : row + 4 * n; m32(g_scene + 0x70) = never ? 0 : row + 24;
}
TWIN(scene) {
    world(); tracks(); through(0x45C560); through(0x45D840);
    both({0x45C690, "trackOf", 1, kAll, kEax}, g_scene, 0, {chance(0.8f) ? g_someActor : 0u}); both({0x45DCA0, "cameraTrack", 0, kAll, kEax}, g_scene, 0, {});
    both({0x45C560, "updateTracks", 0, kAll, kNone}, g_scene, 0, {}); both({0x45C5B0, "rewindScene", 0, kAll, kNone}, g_scene, 0, {});
    callee(0x4CD0F0, {"setCinematic", "i x b b b", 3, kNone}); callee(0x5B9BA0, {"armBlackoutFade", "i x f f p8", 3, kNone}); callee(0x5B9760, {"beginSoundFade", "i x f f p8", 3, kNone}); callee(0x5CB160, {"blackBarsNow", "i x", 0, kNone});
    both({0x45DB40, "startScene", 0, kAll, kNone}, g_scene, 0, {});
}
TWIN(clearing) {
    world(); tracks(true); through(0x45B220); callee(0x465610, {"action.destruct", "i x", 0, kNone}); both({0x45DDA0, "clearScene", 0, kAll, kNone}, g_scene, 0, {});
}
