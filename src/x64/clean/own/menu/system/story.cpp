// story.cpp - texts of a mission that fade in and out, hints, the weight of the single parts of a film camera.
#include "../menu.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_story";

// ---- texts of a mission, one after the other
struct WaitingText { u32 table; String text, speaker; u32 arguments; };     // arguments: Lua values for the text, belong to it until it is shown
static_assert(sizeof(WaitingText) == 0x18);
enum class Phase : s32 { kComes, kStays, kGoes };
struct Narrative {
    u32 unknown0;
    List<WaitingText> waiting;
    float unknown10;
    u8 isActive, gap15[3];
    Phase phase;
    float comesFor, staysFor, goesFor, visibility;                        // seconds; visibility 0..1
    String text;                                                          // "Permanent" ?: stays until the mission takes it away
    GAP(34, 3C);
    u8 countsDown, gap3D[3];
    u32 unknown40;
    float countdown, countdownStart;
    String whenDone;                                                      // a function of the mission's script
    u32 arguments;
};
AT_OFFSET(Narrative, text, 0x2C); AT_OFFSET(Narrative, countsDown, 0x3C); AT_OFFSET(Narrative, whenDone, 0x4C); AT_OFFSET(Narrative, arguments, 0x54);

void runWhenDone(Narrative* n) {
    if (n->whenDone.isEmpty()) return;
    const OwnedString function(n->whenDone.view());
    n->whenDone.assign(std::string_view());
    const Word arguments = n->arguments;
    n->arguments = 0;
    call(exe::fn::menu::callLua, ofGame<Ref<void>>(0x1A08), {0, &function, arguments, 0, -1});
    alignas(4) u32 holder = arguments.value;
    call(exe::fn::menu::endArguments, &holder);
}
bool stepCountdown(Narrative* n) {                                        // true = a text of the countdown is shown
    const float left = n->countdown - (global<float>(exe::var::gameTime) - n->countdownStart);
    if (left > 0) {
        call(exe::fn::menu::setCountdown, hudScreen(0x58), {left / n->countdown, left});
        return true;
    }
    n->countsDown = 0;
    call(exe::fn::menu::hideCountdown, hudScreen(0x58));
    runWhenDone(n);
    return false;
}
void stepPhase(Narrative* n, float seconds) {
    switch (n->phase) {
    case Phase::kComes:
        n->visibility += 1 / n->comesFor * seconds;
        if (n->visibility >= 1) n->phase = Phase::kStays;
        break;
    case Phase::kStays:
        if (!sameName(n->text, &global<char>(exe::var::menu::staysForEver))) n->staysFor -= seconds;
        if (n->staysFor <= 0) n->phase = Phase::kGoes;
        n->visibility = 1;
        break;
    case Phase::kGoes: n->visibility -= 1 / n->goesFor * seconds; break;
    }
    n->visibility = std::clamp(n->visibility, 0.0f, 1.0f);
}
bool startWaiting(Narrative* n) {
    if (n->waiting.isEmpty()) return false;
    auto* first = n->waiting.head->next.get();
    callFloat(exe::fn::menu::startText, n, {&first->value.text, &first->value.speaker, first->value.arguments});
    first->value.arguments = 0;
    u32 next[2];
    call(exe::fn::menu::eraseText, &n->waiting, {next, &n->waiting, n->waiting.head->next});
    return true;
}
bool updateNarrative(Narrative* n, float) {                               // true = something is shown
    if (n->isActive && actionPressed(0xE7)) call(exe::fn::menu::endText, n);
    const float seconds = ofGame<float>(0x21F0);
    const bool counts = n->countsDown && stepCountdown(n);
    if (!n->isActive) return startWaiting(n) || counts;
    stepPhase(n, seconds);
    call(exe::fn::menu::textVisibility, hudScreen(0xA4), {n->visibility});
    if (n->visibility > 0) return true;
    if (n->phase != Phase::kGoes) return counts;
    call(exe::fn::menu::endText, n);
    return !n->waiting.isEmpty() || counts;
}

// ---- hints
struct HintPart { String texts[3]; };
struct Hint { String names[10]; u8 unknown50, gap51[3]; HintPart parts[8]; u8 unknown114, unknown115, unknown116, gap117; String unknown118; u32 unknown120, unknown124; };
AT_OFFSET(Hint, parts, 0x54); AT_OFFSET(Hint, unknown118, 0x118); static_assert(sizeof(Hint) == 0x128);
void assign(String& to, const String& from) { if (&to != &from) to.assign(from.view()); }
HintPart* copyPart(HintPart* to, const HintPart* from) { for (int i = 0; i < 3; ++i) assign(to->texts[i], from->texts[i]); return to; }
void destroyPart(HintPart* part) { for (int i = 2; i >= 0; --i) part->texts[i].destroy(); }
Hint* copyHint(Hint* to, const Hint* from) {
    for (int i = 0; i < 10; ++i) assign(to->names[i], from->names[i]);
    to->unknown50 = from->unknown50;
    for (int i = 0; i < 8; ++i) copyPart(&to->parts[i], &from->parts[i]);
    to->unknown114 = from->unknown114; to->unknown115 = from->unknown115; to->unknown116 = from->unknown116;
    assign(to->unknown118, from->unknown118);
    to->unknown120 = from->unknown120; to->unknown124 = from->unknown124;
    return to;
}
void destroyHint(Hint* h) {
    h->unknown118.destroy();
    for (int i = 7; i >= 0; --i) destroyPart(&h->parts[i]);
    for (int i = 9; i >= 0; --i) h->names[i].destroy();
}

// ---- film camera: how much a part counts at a moment, 0..1
float ease(float share) {                                                 // slow at both ends
    if (share < 0) return 0;
    if (share > 1) return 1;
    if (share < 0.5f) return 2 * (share * share);
    const float left = 1 - share;
    return 1 - 2 * (left * left);
}
struct CameraKey { GAP(0, BC); u8 isFull, gapBD[0x17]; float softness; GAP(D8, E4); Ref<void> follower; GAP(E8, F0); float start, length; u32 hasBegun; };
AT_OFFSET(CameraKey, softness, 0xD4); AT_OFFSET(CameraKey, follower, 0xE4); AT_OFFSET(CameraKey, hasBegun, 0xF8);
float weightOf(CameraKey* key, void* camera, float seconds) {
    key->isFull = 0;
    const u8* track = field<Ref<u8>>(camera, 0x74).get();
    const float before = field<float>(track, 0x3B0), now = before + seconds;
    if (key->start > now) return 0;
    u32 state[7];
    std::memcpy(state, track + 0x394, sizeof state);
    if (!key->hasBegun) call(exe::fn::menu::beginKey, key, {camera, seconds});
    if (key->follower) callVirtual(key->follower.get(), 3, {before - key->start, state, seconds});
    call(exe::fn::menu::moveKey, key);
    const float since = now - key->start;
    if (since >= key->length) return 1;
    key->isFull = 0;
    float last = since / key->length, eased = ease(last), more = key->softness;                        // softness 2.3: eased twice, and 0.3 of the way to three times
    for (; more > 1; more -= 1) { last = eased; eased = ease(eased); }
    return (1 - more) * last + eased * more;
}

struct WideString { s32 length; Ref<u16> characters; };
WideString* widen(WideString* to, const char* from) {
    to->length = 0;
    to->characters.address = 0;
    callVia<u32>(k3_004C53E0, ::game::exe::fn::menu::resizeWide, to, {std::strlen(from), 1});
    if (to->characters) for (u16* at = to->characters.get(); (*at = static_cast<u8>(*from)) != 0; ++at) ++from;
    return to;
}

x32::Rep rows[] = {
    MENU_ROW(0x735100, updateNarrative),
    MENU_ROW(0x5FD6F0, copyPart),
    MENU_ROW(0x4C5720, destroyPart),
    MENU_ROW(0x5FDD90, copyHint),
    MENU_ROW(0x4C8F00, destroyHint),
    MENU_STDCALL(0x78FCF0, ease),
    MENU_ROW(0x795C10, weightOf),
    MENU_ROW(0x4C5E60, widen),
};
extern "C" const x32::Fn k3a_004C8F00 = (game::entryOf<x32::CC_THISCALL, &destroyHint>()); extern "C" void k3_004C8F00(x32::Cpu& c) { k3a_004C8F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FDD90 = (game::entryOf<x32::CC_THISCALL, &copyHint>()); extern "C" void k3_005FDD90(x32::Cpu& c) { k3a_005FDD90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078FCF0 = (game::entryOf<x32::CC_STDCALL, &ease>()); extern "C" void k3_0078FCF0(x32::Cpu& c) { k3a_0078FCF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00795C10 = (game::entryOf<x32::CC_THISCALL, &weightOf>()); extern "C" void k3_00795C10(x32::Cpu& c) { k3a_00795C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C5720 = (game::entryOf<x32::CC_THISCALL, &destroyPart>()); extern "C" void k3_004C5720(x32::Cpu& c) { k3a_004C5720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C5E60 = (game::entryOf<x32::CC_THISCALL, &widen>()); extern "C" void k3_004C5E60(x32::Cpu& c) { k3a_004C5E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FD6F0 = (game::entryOf<x32::CC_THISCALL, &copyPart>()); extern "C" void k3_005FD6F0(x32::Cpu& c) { k3a_005FD6F0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
