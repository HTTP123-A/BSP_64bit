// cases_files_packed.cpp - own/files/packed_stream.cpp against the frozen translation. zlib and the filling of the window are answered by the test
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/files/packed_stream.cpp
// lifted: BBBDC0 BBBDD0 BBBE50 BBC1C0 BBBE10 BBC060 BBC140 BBC1D0 BBC320
#include "world_files.h"
using namespace twin;

constexpr u32 kPackedBytes = 0x34, kWindow = 200;                          // the real window has 64 KB: only its addresses count
constexpr u32 kSize = 0x18, kPosition = 0x24, kLeft = 0x30, kUnpacked = 0x20;
static u32 packed(u32 size) {                                              // a file of this many bytes; some are read, some wait in the window, the rest is not unpacked yet
    const u32 s = arena(kPackedBytes), w = arena(16), bytes = arena(kWindow); words(s, kPackedBytes); fill(bytes, kWindow); m32(s + 0xC) = stream(); m32(s + 0x10) = number(1 << 28); m32(s + 0x28) = arena(4);
    const u32 position = number(size + 1), waiting = chance(0.3f) ? 0 : std::min(number(kWindow + 1), size - position), place = chance(0.3f) ? 0 : number(kWindow + 1 - waiting);
    m32(w) = bytes; m32(w + 4) = bytes + place + waiting; m32(w + 8) = bytes + kWindow; m32(w + 12) = bytes + place;
    m32(s + kSize) = size; m32(s + kPosition) = position; m32(s + kLeft) = size - position - waiting; m32(s + kUnpacked) = w; return s;
}
static void unpacks() {                                                    // each filling gives other bytes: the number of those that are left says which
    callee(0xBBBF00, {"fillWindow", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) {
        const u32 s = c.ecx, w = m32(s + kUnpacked), left = m32(s + kLeft), n = std::min(left, 1 + left * 7 % kWindow);
        for (u32 i = 0; i < n; ++i) m8(m32(w) + i) = static_cast<u8>(left * 31 + i); m32(w + 4) = m32(w) + n; m32(w + 12) = m32(w); m32(s + kLeft) = left - n; }});
    through(0xBBBE10); callee(0xBC9650, {"inflateReset", "i x", 0, Gives::Eax});
}
static u32 someSize() { return oneOf<u32>({0, 1, 50, kWindow, number(300), number(3000)}); }
TWIN(questions) {
    const u32 s = packed(someSize()), done = arena(4); m32(done) = 5; m32(s + kSize) = word();
    both({0xBBBDC0, "isOpen", 0, Pops::All, Gives::Al}, s, 0, {}); both({0xBBBDD0, "sizeOf", 0, Pops::All, Gives::EdxEax}, s, 0, {}); both({0xBBBE50, "placeOf", 0, Pops::All, Gives::EdxEax}, s, 0, {});
    both({0xBBC1C0, "writeNothing", 3, Pops::All, Gives::Nothing}, s, 0, {s, 4, done}); unpacks(); both({0xBBBE10, "rewind", 0, Pops::All, Gives::Nothing}, s, 0, {});
}
TWIN(moving) {
    unreached(0xBBC121, "a step inside the window ends inside it: neither of the two checks before it can fail");
    unpacks(); const u32 size = someSize(), s = packed(size), from = number(4), position = m32(s + kPosition), wanted = oneOf<u32>({0, position, position - 1, position + 1, position - number(30), size, size + 1, number(size + 20), size - 1});
    both({0xBBC060, "seek", 3, Pops::All, Gives::Nothing}, s, 0, {wanted - (from == 0 ? 0 : from == 1 ? position : size), number(2), from});
    both({0xBBC060, "seek", 3, Pops::All, Gives::Nothing}, packed(size), 0, {number(size + 9), 0, 0});
}
TWIN(reading) {
    memory(); unpacks(); const u32 size = someSize(), s = packed(size), to = arena(3400), left = size - m32(s + kPosition), done = arena(4);
    both({0xBBC140, "read", 3, Pops::All, Gives::Nothing}, s, 0, {to, oneOf<u32>({0, 1, left, left + 1, number(left + 1), number(left + 300)}), chance(0.8f) ? done : 0});
    bothInTurn("read, move, read", [=](const Step& step) {
        constexpr Function kRead{0xBBC140, "read", 3, Pops::All, Gives::Nothing}, kSeek{0xBBC060, "seek", 3, Pops::All, Gives::Nothing};
        step(kRead, s, {to, 20, done}); step(kSeek, s, {0xFFFFFFFB, 0xFFFFFFFF, 1}); step(kRead, s, {to + 20, 100, done}); step(kSeek, s, {0, 0, 0}); step(kRead, s, {to + 200, 60, done});
    });
}
TWIN(beginningAndEnd) {
    for (u32 label : {0xBBC261u, 0xBBC2A3u}) unreached(label, "operator new gives no null: it throws");
    memory(0x20000); counting(); const u32 s = arena(kPackedBytes), a = stream(), file = arena(12); words(s, kPackedBytes); words(file, 12); m32(file) = number(1 << 28);
    callee(0xBC96A0, {"inflateInit2", "i i i i", 2, Gives::Eax, [](Cpu& c, Answer&) { m32(c.ecx + 0x1C) = 0x7777; }}); callee(0xBCACB0, {"inflateEnd", "i x", 0, Gives::Eax}); callee(0xBD30F0, {"counted.end", "i x", 0, Gives::Nothing});
    both({0xBBC1D0, "construct", 4, Pops::All, Gives::Eax}, s, 0, {a, file, 0x4000, 0x10000});
    const u32 old = packed(100), narrow = arena(16); words(narrow, 16); m32(old + 0x1C) = chance(0.2f) ? 0 : narrow; if (chance(0.2f)) m32(old + kUnpacked) = 0; if (chance(0.2f)) m32(old + 0xC) = 0;
    both({0xBBC320, "destroy", 0, Pops::All, Gives::Nothing}, old, 0, {});
}
