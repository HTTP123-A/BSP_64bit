// cases_soundsys.cpp - own/sound/sound_system_step.cpp and own/sound/sound_resource_cache.cpp against the frozen translation
// modules: own/sound/sound_system_step.cpp own/sound/sound_resource_cache.cpp
// lifted: A7E630 A84680 A842E0 A843A0 A85560 A85790 A82C60 4134F0
// eax is compared where a function answers something (A84680 and A843A0: the record). The others leave in it what their last call or comparison left, and
// no caller looks: A7E630 <- A87BF0, a step without a result; A842E0 <- A84380, A84450, A845A0, A84740, A84C90, A84D20, A85560 and an unwind handler;
// A85560 <- A85790; A85790 <- A85AC0 and A82C60 <- A82E80, the deletes, which answer the object.
#include "twin.h"
#include <cmath>
#include <cstring>
#include <limits>
#include <utility>
using namespace twin;

static u32 tableOf(u32 slots, std::initializer_list<std::pair<u32, u32>> known) {
    const u32 no = madeUp({"another slot", "x x"}), at = arena(4 * slots);
    for (u32 i = 0; i < slots; ++i) m32(at + 4 * i) = no;
    for (const auto& [slot, function] : known) m32(at + 4 * slot) = function;
    return at;
}
static u8 yes() { return oneOf<u8>({1, 0x80, 0xFF}); }

// ---- A7E630. Of a sound the test uses +54 (what its functions do to the array while they run) and +58 (the sound they put there)
enum Does : u32 { kReplacedInStep = 0x1, kAddsInStep = 0x2, kReplacedInQuestion1 = 0x4, kReplacedInQuestion2 = 0x8, kReplacedInQuestion3 = 0x10, kAddsInQuestion = 0x20, kReplacedInStop = 0x40 };
static void changeArray(u32 array, u32 sound, u32 replaces, u32 adds) {
    const u32 does = m32(sound + 0x54), spare = m32(sound + 0x58), items = m32(array); u32& count = m32(array + 4);
    if (does & replaces) for (u32 i = 0; i < count; ++i) if (m32(items + 4 * i) == sound) { m32(items + 4 * i) = spare; break; }
    if (does & adds) { m32(sound + 0x54) &= ~adds; m32(items + 4 * count++) = spare; }
}
TWIN(step) {
    const u32 self = arena(0x16C), array = self + 0x8C, camera = arena(0x40), now = arena(16), elsewhere = arena(16);
    fill(self, 0x16C); fill(camera, 0x40); fill(now, 16); m32(self + 0x44) = arena(4); m8(self + 0x69) = chance(0.1f) ? yes() : 0;
    // ---- time and speed. The two limits: a change of 50 m per step, 600 m/s; many rounds stand on them or one bit beside
    const u32 perSecond = oneOf<u32>({10000000, 3579545, 1000}); u32 ticks = perSecond / 60 + number(perSecond / 10);
    float speed[3] = {real(-200, 200), real(-200, 200), real(-200, 200)}, before[3] = {real(-200, 200), real(-200, 200), real(-200, 200)};
    const auto beside = [](float v) { const u32 n = number(3); return n == 0 ? v : std::nextafter(v, n == 1 ? 0.0f : 1e9f); };
    switch (number(5)) {
    case 0:                                                                  // around the longest move, before = 0
    case 1: {
        ticks = perSecond / 10 + number(perSecond); const float seconds = static_cast<float>(static_cast<double>(ticks) / perSecond);
        const float limit = beside(static_cast<float>(50.0 / seconds)); before[0] = before[1] = before[2] = 0; speed[0] = speed[1] = speed[2] = 0;
        const u32 at = number(3);
        if (chance(0.4f)) speed[at] = chance() ? limit : -limit;
        else { speed[number(3)] = chance() ? 0.5f : -0.5f; before[at] = (at == 0 ? limit + 0.5f : limit - 0.5f) * (chance() ? 1.0f : -1.0f); }      // x is taken away, y and z are added
        break;
    }
    case 2: {                                                                // around the highest speed; the limit of the move is far
        ticks = perSecond / 100; before[0] = before[1] = before[2] = 0;
        const s32 x = static_cast<s32>(number(9)) - 4, y = chance() ? -1 - x : static_cast<s32>(number(9)) - 4;      // -1: 24 bits round the sum up to 600
        speed[0] = 300.0f + static_cast<float>(x) / 32768.0f; speed[1] = 300.0f + static_cast<float>(y) / 32768.0f;
        speed[2] = chance() ? 0 : static_cast<float>(number(9)) / 131072.0f;
        for (float& v : speed) if (chance()) v = -v;
        if (chance(0.3f)) std::swap(speed[0], speed[2]);
        break;
    }
    case 3: if (chance(0.3f)) speed[number(3)] = std::numeric_limits<float>::quiet_NaN(); if (chance(0.3f)) ticks = 0; break;
    }
    for (int i = 0; i < 3; ++i) mf(self + 0xB8 + 4 * i) = before[i];
    m32(0x1090AB0) = arena(4); m32(m32(0x1090AB0)) = tableOf(8, {{5, madeUp({"now", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = now; }})}});
    const bool isElsewhere = chance();
    callee(0x530890, {"subtract", "p16 x o16 p16", 2, Gives::Eax, [=](Cpu& c, Answer& a) {      // the answer counts, not the place it was asked into
        a.eax = isElsewhere ? elsewhere : argument(c, 0); if (isElsewhere) memset(&m8(argument(c, 0)), 0x11, 16);
        m32(a.eax) = ticks; m32(a.eax + 4) = 0; m32(a.eax + 8) = perSecond; m32(a.eax + 12) = 0;
    }});
    m32(0xF8BBCC) = 0;
    if (chance(0.7f)) { const u32 dialogs = arena(4); m32(0xF8BBCC) = dialogs; m32(dialogs) = tableOf(4, {{1, madeUp({"step dialogs", "i x f", 1})}}); }
    callee(0xA4C296, {"channels playing", "x x i p4", 2, Gives::Eax, [](Cpu& c, Answer&) { m32(argument(c, 1)) = 7; }});
    through(0x4134F0);                                                       // the copy of the matrix: it makes quiet NaNs of loud ones

    // ---- the sounds
    const auto bit = [](Answer& a) { a.eax = a.eax >> 9 & 1 ? 0x80 : 0; };
    const u32 vtable = tableOf(14, {
        {2, madeUp({"stop", "i x i", 1, Gives::Nothing, [=](Cpu& c, Answer&) { changeArray(array, c.ecx, kReplacedInStop, 0); }})},
        {3, madeUp({"is over", "i x", 0, Gives::Al, [=](Cpu& c, Answer& a) { bit(a); changeArray(array, c.ecx, kReplacedInQuestion2, 0); }})},
        {4, madeUp({"ask FMOD", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) { changeArray(array, c.ecx, kReplacedInQuestion1, kAddsInQuestion); }})},
        {5, madeUp({"has voice", "i x", 0, Gives::Al, [=](Cpu& c, Answer& a) { bit(a); changeArray(array, c.ecx, kReplacedInQuestion3, 0); }})},
        {9, madeUp({"voice changed", "i x", 0, Gives::Al, [=](Cpu&, Answer& a) { bit(a); }})},
        {12, madeUp({"step sound", "i x f i", 2, Gives::Nothing, [=](Cpu& c, Answer&) {
            changeArray(array, c.ecx, kReplacedInStep, kAddsInStep); if (m32(c.ecx + 0x54) & 0x80) memset(&m8(argument(c, 1) + 0x14), 0x22, 0x4C);      // the listener of FMOD was read before
        }})}});
    const auto newSound = [&] {
        const u32 s = arena(0x5C); fill(s, 0x54); m32(s) = vtable; m32(s + 0x18) = oneOf<u32>({4, 5, 5, 6, 6, 6, 100, 0xFFFFFFFF}); m8(s + 0x50) = chance(0.3f) ? yes() : 0; return s;
    };
    const u32 count = number(7), items = arena(4 * 40); m32(array) = items; m32(array + 4) = count;
    for (u32 i = 0; i < count; ++i) { const u32 s = newSound(); m32(items + 4 * i) = s; m32(s + 0x58) = newSound(); m32(s + 0x54) = chance(0.5f) ? 0 : (1u << number(8)); }
    callee(0xA7D680, {"erase, the last one takes the place", "i x p4", 1, Gives::Nothing, [](Cpu& c, Answer&) {
        u32& n = m32(c.ecx + 4); m32(m32(argument(c, 0))) = m32(m32(c.ecx) + 4 * --n);
    }});
    // ---- FMOD's events
    const u32 first = arena(4), second = arena(4); const bool isReplaced = chance(0.2f);
    m32(self + 0x48) = first;
    m32(first) = m32(second) = tableOf(40, {{2, madeUp({"update events", "x x i", 1})},
        {31, madeUp({"set listener", "x x i i p12 p12 p12 p12", 6, Gives::Eax, [=](Cpu&, Answer&) { if (isReplaced) m32(self + 0x48) = second; }})}});
    both({0xA7E630, "SoundSystem_UpdateBase", 4, Pops::All, Gives::Nothing}, self, 0, {camera, bits(speed[0]), bits(speed[1]), bits(speed[2])});
}

// ---- texts, lists, FMOD's memory
static u32 g_blocks, g_lines, g_shortens;
static const char* const kNames[] = {"sound/gui/a.fsb", "SOUND/gui/A.fsb", "sound/gui/b.fsb", "x.fev", "y.fev"};
static void setText(u32 at, const char* text) {
    m32(at) = 0; m32(at + 4) = 0; if (!text) return;
    const u32 n = static_cast<u32>(strlen(text)), to = arena(n + 1); memcpy(&m8(to), text, n + 1); m32(at) = n; m32(at + 4) = to;
}
static void setSomeText(u32 at) { setText(at, chance(0.15f) ? nullptr : chance(0.1f) ? "" : oneOf<const char*>({kNames[0], kNames[1], kNames[2], kNames[3], kNames[4]})); }
static int compareText(const u8* a, const u8* b) {
    const auto low = [](u8 c) { return c >= 'A' && c <= 'Z' ? c + 32 : +c; };
    while (*a && low(*a) == low(*b)) { ++a; ++b; }
    return low(*a) - low(*b);
}
static void texts() {
    g_blocks = arena(0x404); m32(g_blocks) = g_blocks + 4; g_lines = arena(0x104); g_shortens = arena(4);
    callee(0x41DD40, {"resize text", "p8 x i i", 2, Gives::Nothing, [](Cpu& c, Answer&) {
        const u32 n = argument(c, 0); m32(c.ecx) = n; m32(c.ecx + 4) = 0;
        if (n) { m32(c.ecx + 4) = m32(g_blocks); m8(m32(g_blocks) + n) = 0; m32(g_blocks) += n + 1; }
        if (m32(g_shortens)) m32(m32(g_shortens)) = 0;                       // the length of the other text is read again
    }});
    callee(0xBF7680, {"memcpy", "x x i i i", 3, Gives::Nothing, [](Cpu& c, Answer&) { memcpy(&m8(argument(c, 0)), &m8(argument(c, 1)), argument(c, 2)); }, Pops::None});
    callee(0xBF7FBF, {"stricmp", "x x i i", 2, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = static_cast<u32>(compareText(&m8(argument(c, 0)), &m8(argument(c, 1))) * 256); }, Pops::None});
    callee(0x419CC0, {"pool", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = g_blocks; }});
    callee(0xBD1510, {"give back", "i x i i i", 3});
    callee(0x4D05E0, {"clear list", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { const u32 head = m32(c.ecx + 4); m32(head) = m32(head + 4) = head; m32(c.ecx + 8) = 0; }});
    callee(0x4D26A0, {"insert range", "i x i i i i i i i", 7});
    callee(0x4D48A0, {"copy list", "i x i", 1, Gives::Eax, [](Cpu& c, Answer&) { m32(c.ecx) = 1; m32(c.ecx + 4) = 2; m32(c.ecx + 8) = 3; }});
    callee(0xBF65AC, {"free", "x x i", 1, Gives::Nothing, {}, Pops::None});
    callee(0xBF6713, {"invalidParameter", "x x"});
    callee(0x4254B0, {"log", "x x i x x", 3, Gives::Nothing, [](Cpu& c, Answer&) {              // two or three words, by the text: written down here
        u32& n = m32(g_lines); for (int i = 0; i < (argument(c, 0) == 0xD0DB14 ? 2 : 3); ++i) m32(g_lines + 4 + 4 * n++) = argument(c, i);
    }, Pops::None});
}
static void memoryAndCounters() {
    m32(0xF8BBD8) = arena(4); m32(0xF8BBE8) = arena(4); m32(0xF8BBE4) = number(1000000);
    callee(0xC2DDEE, {"memory in use", "x x o4 i", 2, Gives::Eax, [](Cpu& c, Answer& a) { m32(argument(c, 0)) = a.eax >> 3; }});
    callee(0xA7A460, {"memory is full", "i x i", 1});
    callee(0xBD30F0, {"end of a counted object", "i x"});
    m32(0xCE2220) = madeUp({"InterlockedDecrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = --m32(argument(c, 0)); }});
}
static u32 fmodAnswer() { return oneOf<u32>({0, 42, 43, 43, 44, 0x12B}); }

// ---- records: path, names {allocator, head, count}, date, resource. node {next, previous, name}
static u32 g_resourceTable;
static void setRecord(u32 record) {
    fill(record, 0x2C); setSomeText(record); const u32 head = arena(16), n = 1 + number(3); m32(record + 0xC) = head; m32(head) = m32(head + 4) = head; m32(record + 0x10) = n;
    fill(head + 8, 8);
    for (u32 i = 0; i < n; ++i) { const u32 node = arena(16), last = m32(head + 4); setSomeText(node + 8); m32(node) = head; m32(node + 4) = last; m32(last) = node; m32(head + 4) = node; }
    const u32 resource = arena(4); m32(resource) = g_resourceTable; m32(record + 0x28) = resource;
}
TWIN(assignRecord) {
    texts(); const u32 from = arena(0x2C), to = arena(0x2C); setRecord(from); setRecord(to);
    if (chance(0.15f)) m32(to + 0xC) = m32(from + 0xC);                      // one ring for both: the first name is read before the list is cleared
    if (chance(0.15f)) m32(g_shortens) = from;
    both({0xA84680, "SoundResourceCacheRecord_Assign", 1, Pops::All, Gives::Eax}, chance(0.15f) ? from : to, 0, {from});
}
TWIN(copyRecord) {
    texts(); const u32 from = arena(0x2C), to = arena(0x2C); setRecord(from); fill(to, 0x2C); if (chance(0.15f)) m32(g_shortens) = from;
    both({0xA843A0, "SoundResourceCacheRecord_CopyConstruct", 1, Pops::All, Gives::Eax}, to, 0, {from});
}
TWIN(endRecord) {
    texts(); const u32 record = arena(0x2C); setRecord(record);
    both({0xA842E0, "SoundResourceCacheRecord_DestroyStorage", 0, Pops::All, Gives::Nothing}, record, 0, {});
}

static u32 newCache() {
    g_resourceTable = tableOf(4, {{3, madeUp({"bytes", "i x", 0, Gives::Eax})}});
    const u32 cache = arena(0x14), n = number(5), records = arena(0x2C * 5); fill(cache, 0x14); m32(cache + 4) = records; m32(cache + 8) = n;
    for (u32 i = 0; i < n; ++i) setRecord(records + 0x2C * i);
    through(0xA84680); through(0xA842E0);                                    // ours are ordinary C++ calls
    callee(0xBEE780, {"normalized copy", "o8 p8", 0, Gives::Eax, [=](Cpu& c, Answer& a) {
        const bool isEmpty = a.eax >> 5 & 1; m32(c.ecx) = a.eax >> 8 & 0xFF; m32(c.ecx + 4) = isEmpty ? 0 : g_blocks; a.eax = c.ecx;
    }});
    if (chance(0.25f)) {                                                     // a broken list: its head changes while its names are compared. The library complains; here the search goes on
        const bool isNext = chance(); const u32 isDone = arena(4);
        callee(0xBF7FBF, {"stricmp, breaks the list", "x x i i", 2, Gives::Eax, [=](Cpu& c, Answer& a) {
            for (u32 r = records; r < records + 0x2C * n && !m32(isDone); r += 0x2C)
                for (u32 end = m32(r + 0xC), node = m32(end); node != end && m32(node) != end; node = m32(node))
                    if (m32(node + 0xC) == argument(c, 0)) { m32(r + 0xC) = isNext ? m32(node) : node; m32(isDone) = 1; break; }
            a.eax = 1;
        }, Pops::None});
    }
    return cache;
}
TWIN(removeByAlias) {
    texts(); const u32 cache = newCache(), alias = arena(8); setSomeText(alias);
    both({0xA85560, "SoundResourceCache_RemoveByAlias", 1, Pops::All, Gives::Nothing}, cache, 0, {alias});
    unreached(0xA8561C, "the exe compares the array element's address with itself: a check of the library that cannot fail");
    unreached(0xA8564B, "one name empty, the other not: excluded before, both lengths are equal");
}
TWIN(endResource) {
    texts(); memoryAndCounters(); const u32 cache = newCache(), self = arena(0x2C); fill(self, 0x2C); setSomeText(self + 0x14); through(0xA85560);
    const u32 project = arena(4), released = fmodAnswer(); m32(project) = tableOf(3, {{0, madeUp({"release project", "x x i", 1, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = released; }})}});
    m32(self + 8) = chance() ? 0 : project; m32(self + 0xC) = chance() ? 0 : arena(4);
    const u32 result = fmodAnswer(); callee(0xC2DEC6, {"release sound", "x x i", 1, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = result; }});
    callee(0xA79910, {"the cache", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = cache; }});
    both({0xA85790, "SoundResource_Destroy", 0, Pops::All, Gives::Nothing}, self, 0, {});
}
TWIN(endSample) {
    texts(); memoryAndCounters(); const u32 self = arena(0x7C), resource = arena(0x2C), other = arena(4); fill(self, 0x7C); fill(resource, 0x2C);
    for (u32 at : {0x50u, 0x58u, 0x60u}) setSomeText(self + at);
    m32(resource) = tableOf(2, {{0, madeUp({"delete resource", "i x"})}}); m32(resource + 4) = 1 + number(3); m32(self + 0x78) = resource; m32(self + 0x68) = 0;
    if (chance(0.7f)) {
        const u32 group = arena(4), results = arena(8); m32(self + 0x68) = group; m32(results) = fmodAnswer(); m32(results + 4) = fmodAnswer();
        m32(group) = tableOf(4, {{2, madeUp({"free event data", "x x i i i", 3, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = m32(results); std::swap(m32(results), m32(results + 4)); }})}});
    } else if (chance(0.3f)) m32(self + 0x78) = 0;
    const bool isGone = chance(0.2f);
    callee(0xA82B70, {"forget sample", "i x i", 1, Gives::Nothing, [=](Cpu&, Answer&) { if (isGone) m32(self + 0x78) = 0; }});
    const auto emptied = [=](Cpu& c, Answer& a) { m32(c.ecx) = other + (a.eax & 0xFF); m32(c.ecx + 4) = 0; };       // the items are read again behind it
    callee(0xA7B3D0, {"resize pointers", "i x i", 1, Gives::Nothing, emptied});
    callee(0x93F950, {"resize parameters", "i x i", 1, Gives::Nothing, emptied});
    callee(0xBF6989, {"free array", "x x i", 1, Gives::Nothing, {}, Pops::None});
    both({0xA82C60, "SoundSample_Destruct", 0, Pops::All, Gives::Nothing}, self, 0, {});
}
