// cases_channels.cpp - own/sound/sound_channels.cpp against the frozen translation
// modules: own/sound/sound_channels.cpp
// lifted: A8A480 A7AF10 A79990 A89C40 A89C70 872F40
#include "twin.h"
#include <cmath>
using namespace twin;
namespace {
constexpr u32 kSystem = 0xF8BBD8, kOutOfMemory = 43, kBoost = 0x4, kMasterGroup = 0x140;
constexpr u32 kChanged = 0x14, kStopped = 0x15, kPaused = 0x1C, kPitch = 0x20, kGroupVolume = 0x28, kHeld = 0x38, kHoldTime = 0x3C, kLevel = 0x40, kClass = 0x44, kType = 0x48, kSample = 0x4C,
              kHandle = 0x54, kSilent = 0x59, kPosition = 0x5C, kVelocity = 0x68, kMoved = 0x74, kBand = 0x78, kGroup = 0x7C;
u8 yes(float share) { return chance(share) ? oneOf<u8>({1, 1, 2, 0x80, 0xFF}) : 0; }
u32 newSystem() { const u32 s = arena(0x144); fill(s, 0x144); mf(s + kBoost) = real(0.5f, 3); m32(s + kMasterGroup) = 1 + number(1 << 20); return s; }
u32 newClass() { const u32 g = arena(0x20); fill(g, 0x20); m8(g + 0xC) = yes(0.3f); return g; }
u32 newSample() {                                                         // its options stand at +8, their first word is the kind
    const u32 s = arena(0x7C), data = arena(0x24); fill(s, 0x7C); fill(data, 0x24);
    m32(s + 8) = chance(0.75f) ? 1 : oneOf<u32>({0, 2}); m32(s + 0x78) = data; mf(data + 0x20) = real(8000, 48000); return s;
}
float someLevel() { return chance(0.3f) ? 1.0f : oneOf({0.0f, 0.99999994f, real(0, 1), 1.0000001f}); }
// what a step of the channel works on. A call may change what the exe reads again behind it: other(n) = what call number n of the exe finds
struct Bench {
    u32 channel, seconds, systems[2], samples[2], groups[2], changes, levels[3], silent, seen;
    bool changesNow(int n) const { return changes >> n & 1; }
    void newHandle(int n) const { if (changesNow(n)) m32(channel + kHandle) = 0x5000 + n; }
    void otherSystem(int n) const { if (changesNow(n)) m32(kSystem) = systems[m32(kSystem) == systems[0]]; }
};
Bench newBench() {
    Bench b{}; const u32 ch = b.channel = arena(0x80); fill(ch, 0x80);
    const float dt = chance(0.1f) ? 0.0f : real(0.001f, 0.1f); b.seconds = bits(dt);
    b.changes = chance(0.4f) ? 0 : number(1 << 16) << 4 | number(16); b.seen = arena(8);
    for (u32& s : b.systems) s = newSystem();
    for (u32& s : b.samples) s = newSample();
    for (u32& g : b.groups) g = newClass();
    b.levels[0] = bits(someLevel()); b.levels[1] = bits(someLevel()); b.levels[2] = bits(someLevel()); b.silent = yes(0.5f);
    m32(kSystem) = b.systems[0];
    m8(ch + kChanged) = yes(0.7f); m8(ch + kStopped) = yes(0.08f); m8(ch + kPaused) = yes(0.3f); m8(ch + kHeld) = yes(0.4f); m8(ch + kMoved) = yes(0.5f);
    mf(ch + kPitch) = real(0.5f, 2); m32(ch + kLevel) = b.levels[0]; m32(ch + kClass) = b.groups[0]; m32(ch + kSample) = b.samples[0];
    mf(ch + kHoldTime) = oneOf({0.0f, -1.0f, dt, std::nextafter(dt, 1.0f), std::nextafter(dt, 0.0f), dt + 0.5f, dt * 0.5f, 1e-30f});
    m32(ch + kHandle) = chance(0.3f) ? 0 : 0x4000 + number(0x1000); m8(ch + 0x58) = yes(0.5f); m8(ch + kSilent) = yes(0.5f);
    for (u32 at = kPosition; at < kMoved; at += 4) mf(ch + at) = real(-3000, 3000);
    const u32 no = madeUp({"another slot", "x x"});
    m32(ch) = table({no, no, no, no, no, madeUp({"isAudible", "i x", 0, Gives::Al}), no, no, no, no, no, no, no, no});
    floats(ch + kHoldTime, 1);
    const u32 dtBits = b.seconds;
    callee(0xA7A2E0, {"advanceFade", "i x i", 1, Gives::Nothing, [=](Cpu&, Answer&) {
        if (b.changesNow(0)) { m8(ch + kChanged) = 1; mf(ch + kHoldTime) = 2 * mf(ch + kHoldTime) + (dtBits ? 0.0f : 0.25f); }
    }});
    callee(0xA7A4C0, {"createPaused", "i x", 0, Gives::Nothing, [=](Cpu&, Answer&) { m32(ch + kHandle) = 0x6000; b.otherSystem(1); }});
    callee(0xC2DE48, {"setFrequency", "x x i f", 2, Gives::Eax, [=](Cpu&, Answer&) { b.newHandle(2); }});
    callee(0xA7AAA0, {"mixedVolume", "i x", 0, Gives::Float, [=](Cpu&, Answer&) { b.newHandle(3); b.otherSystem(3); }});
    callee(0xC2DE42, {"setVolume", "x x i f", 2, Gives::Eax, [=](Cpu&, Answer&) { b.newHandle(4); if (b.changesNow(4)) m32(ch + kSample) = b.samples[1]; }});
    callee(0xA81860, {"options", "i x", 0, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = c.ecx + 8; b.newHandle(5); if (b.changesNow(5)) m32(ch + kLevel) = b.levels[1]; }});
    const u32 levelResult = chance() ? kOutOfMemory : oneOf<u32>({0, 42, 44}), mixResult = chance() ? kOutOfMemory : oneOf<u32>({0, 42, 44});
    callee(0xC2DE3C, {"set3DLevel", "x x i i", 2, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = levelResult; b.newHandle(6); if (b.changesNow(6)) m32(ch + kLevel) = b.levels[2]; }});
    callee(0xC2DDF4, {"setSpeakerMix", "x x i f f f f f f f f", 9, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = mixResult; m8(ch + kChanged) = 2; b.newHandle(7); b.otherSystem(7); }});
    callee(0xC2DDEE, {"getMemoryUse", "x x o4 o4", 2, Gives::Eax, [](Cpu& c, Answer&) { m32(argument(c, 0)) = 0x111; m32(argument(c, 1)) = 0x222; }});
    callee(0xA7A460, {"logMemoryUse", "i x i", 1, Gives::Nothing});
    callee(0xC2DE36, {"setPaused", "x x i i", 2, Gives::Eax, [=](Cpu&, Answer&) { b.newHandle(8); if (b.changesNow(8)) m8(ch + kSilent) = b.silent; }});
    callee(0xC2DE1E, {"getAudibility", "x x i o4", 2, Gives::Eax, [=](Cpu& c, Answer&) { mf(argument(c, 1)) = 0.25f; if (b.changesNow(9)) m8(ch + kSilent) = b.silent; }});
    return b;
}
}  // namespace

// eax of the two updates: slot 12 of the class table. Its caller A7E630 loads eax anew behind the call; the callers of A7AF10 by address
// (A7B520, A7B5D0, A7B690) are themselves slot 12 and end right behind it
TWIN(updateChannel) {
    const Bench b = newBench();
    both({0xA7AF10, "SoundChannel_Update", 2, Pops::All, Gives::Nothing}, b.channel, 0, {b.seconds, arena(0x5C)});
}

TWIN(updatePlacedChannel) {
    const Bench b = newBench(); const u32 ch = b.channel, listener = arena(0x5C); fill(listener, 0x50);
    for (u32 at = 0x50; at < 0x5C; at += 4) mf(listener + at) = real(-3000, 3000);
    m32(ch + kBand) = number(5); m32(ch + kType) = number(40); m32(ch + kGroup) = chance(0.3f) ? 0 : 0x7000 + number(4);
    const auto volume = [] { return oneOf({0.0f, 1.0f, 1.0f, -0.0f, 0.5f, 0.99999994f}); };
    mf(ch + kGroupVolume) = volume(); const float laterVolume = volume(); const bool setGroupChangesIt = chance();
    const u32 band = number(5), type = 100 + number(40), group = chance(0.35f) ? 0 : chance() ? 0x7000 + number(4) : m32(b.systems[number(2)] + kMasterGroup);   // the master group: the new channel has it already
    callee(0x419440, {"length", "q12 x", 0, Gives::Float, [=](Cpu&, Answer&) { b.otherSystem(10); }});
    callee(0xA79A40, {"distanceBand", "i x f", 1, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = band; b.otherSystem(11); if (b.changesNow(11)) m32(ch + kBand) ^= 1; }});
    callee(0xA7EC60, {"typeForBand", "i x i i", 2, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = type; m32(b.seen) = m32(ch + kBand); b.otherSystem(12); }});
    callee(0xA7BA40, {"groupForType", "i x i", 1, Gives::Eax, [=](Cpu& c, Answer& a) {
        a.eax = group; b.newHandle(13); if (b.changesNow(13)) mf(ch + kGroupVolume) = laterVolume;
        m32(b.seen + 4) = c.ebx;                                          // the exe keeps its caller's ebx here
    }});
    callee(0xC2DF4A, {"setGroup", "x x i i", 2, Gives::Eax, [=](Cpu&, Answer&) { b.newHandle(14); if (setGroupChangesIt) mf(ch + kGroupVolume) = laterVolume; }});
    callee(0xC2DF44, {"set3DAttributes", "x x i p12 p12", 3, Gives::Eax, [=](Cpu&, Answer&) { b.newHandle(15); m8(ch + kMoved) = 3; if (b.changesNow(15)) m32(ch + kClass) = b.groups[1]; }});
    both({0xA8A480, "SpatialSoundChannel_Update", 2, Pops::All, Gives::Nothing}, ch, 0, {b.seconds, listener});
}

TWIN(hasSilenceChanged) {
    const u32 ch = arena(0x5C); fill(ch, 0x5C); if (chance()) m8(ch + 0x59) = m8(ch + 0x58);
    both({0xA79990, "SoundChannel_DidVirtualStateChange", 0, Pops::All, Gives::Al}, ch, 0, {});       // slot 9: its caller A7E630 tests al
}
TWIN(events) {
    const u32 event = arena(0x90); fill(event, 0x90);
    both({0xA89C40, "SoundEvent_IsNonvirtual", 0, Pops::All, Gives::Al}, event, 0, {});               // slot 5: every caller tests or keeps al
    both({0xA89C70, "SoundEvent_DidVirtualStateChange", 0, Pops::All, Gives::Al}, event, 0, {});
}

TWIN(updateEffectSound) {
    const u32 part = arena(0x20), effects[2] = {arena(0x114), arena(0x114)}, nodes[2] = {arena(0x130), arena(0x130)}, sound = arena(4); fill(part, 0x20);
    const auto place = [](u32 at) { for (int i = 0; i < 3; ++i) mf(at + 4 * i) = real(-3000, 3000); };
    for (int i = 0; i < 2; ++i) { fill(effects[i], 0x114); fill(nodes[i], 0x130); m32(effects[i] + 0x110) = nodes[i]; place(effects[i] + 0x5C); place(nodes[i] + 0x120); }
    m32(part + 0x10) = effects[0]; m32(part + 0x1C) = chance(0.2f) ? 0 : sound;
    const u32 no = madeUp({"another slot", "x x"}), setPlace = madeUp({"setPlace", "i x i i i i i i", 6, Gives::Eax});
    m32(sound) = table({no, no, no, no, no, no, no, no, no, no, no, no, no, setPlace, no});
    const u32 fresh = arena(12), later = arena(12); place(fresh); place(later);
    callee(0xB6DB70, {"refreshWorld", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) {
        for (u32 i = 0; i < 12; i += 4) { m32(c.ecx + 0x120 + i) = m32(fresh + i); m32(effects[0] + 0x5C + i) = m32(later + i); }
        m8(c.ecx + 0x5C) |= 2; m32(part + 0x10) = effects[1]; m32(part + 0x1C) = 0;
    }});
    // eax: slot 10 of the class table of an effect's part; its callers do not read it
    both({0x872F40, "EffectSoundInstance_Update", 2, Pops::All, Gives::Nothing}, part, 0, {bits(real(0, 0.1f)), arena(16)});
}
