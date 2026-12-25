// cases_files_bits.cpp - own/files/bit_stream_read.cpp and bit_stream_write.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/files/bit_stream_read.cpp own/files/bit_stream_write.cpp
// helpers: 41DD40
// lifted: 428BB0 428C70 428C80 428CB0 428E30 428D10 428D30 428D70 428E50 428E90 428DF0 428DA0 429F20 4293F0 428F50 428FF0 429010 429030 429120 429070 429090 4290B0 429140 429180 4290D0 429AC0 4295C0 428B80 428EC0 429540
#include "world.h"
using namespace twin;

// ---- a stream {bytes, size, place, bit}: the bytes behind its end are chance, so a look at them is seen
constexpr u32 kTo = 0x140;
struct Made { u32 stream, bytes, from; };                                  // from = number of the next bit
static void putBits(const Made& m, u32 at, u32 value, u32 count) { for (u32 i = 0; i < count; ++i) { u8& b = m8(m.bytes + (at + i) / 8); const u8 mask = static_cast<u8>(1 << (at + i) % 8); b = (value >> i & 1) ? b | mask : b & ~mask; } }
static Made stream(u32 bits, bool endsThere = chance()) {                  // bits = how many are taken
    const u32 before = number(30), bytes = (before + bits + 7) / 8, s = arena(16), block = arena(bytes + 40); fill(block, bytes + 40);
    m32(s) = block; m32(s + 4) = bytes + (endsThere ? 0 : number(20)); m32(s + 8) = block + before / 8; m32(s + 12) = before % 8;
    return {s, block, before};
}
static u32 target(u32 bytes = 16) { const u32 at = arena(bytes); fill(at, bytes); return at; }
static u32 anyBits(u32 most) { return oneOf<u32>({number(most + 1), number(most + 1), number(most + 1), most, 1, 8}); }
static void take(u32 va, const char* name, u32 bits) { both({va, name, 2, Pops::All, Gives::Nothing}, stream(bits).stream, 0, {target(), bits}); }

TWIN(readBits) {
    through(0x428BB0); const u32 bits = oneOf<u32>({0, 1, 7, 8, 9, 16, number(40), number(40), number(200)});
    both({0x428BB0, "readBits", 2, Pops::All, Gives::Nothing}, stream(bits).stream, 0, {target(40), bits});
}
TWIN(readNumbers) {
    through(0x428BB0); const u32 b = 1 + number(8), w = 1 + number(16), d = 1 + number(32);
    take(0x428C70, "readByte", b); take(0x428C80, "readSignedByte", b); take(0x428C80, "readSignedByte", 9 + number(8));
    take(0x428CB0, "readWord", w); take(0x428E30, "readWord", w); take(0x428D10, "readDword", d); take(0x428D30, "readSignedDword", d); take(0x428D30, "readSignedDword", 32);
    both({0x428D70, "readFlag", 1, Pops::All, Gives::Nothing}, stream(1).stream, 0, {target()});
    both({0x428E90, "readQword", 1, Pops::All, Gives::Eax}, stream(64).stream, 0, {target()});
    const u32 count = oneOf<u32>({0, 1, 2, number(9)}); both({0x428E50, "readWords", 3, Pops::All, Gives::Nothing}, stream(count * w).stream, 0, {target(40), count, w});
}
// behind the end of the packet there are zeros: only our side
TWIN(shortPacket) {
    through(0x428BB0); const u32 there = number(33), bits = there + 1 + number(64 - there); const Made m = stream(there, true); const u32 to = target(), sent = (m32(m.stream + 4) * 8) - m.from;
    if (bits <= sent) return;
    oursAlone({0x428BB0, "readBits", 2, Pops::All, Gives::Nothing}, m.stream, {to, bits}, [=](u32) {
        bool good = true; for (u32 i = 0; i < (bits + 7) / 8 * 8; ++i) { const u32 at = m.from + i; good &= (m8(to + i / 8) >> i % 8 & 1) == (i < sent && i < bits ? m8(m.bytes + at / 8) >> at % 8 & 1 : 0); }
        expect(good, "what the packet does not hold is 0"); expect(m32(m.stream + 8) == m.bytes + (m.from + bits) / 8 && m32(m.stream + 12) == (m.from + bits) % 8, "the place goes on");
    });
}
static Made textStream(u32& length) { length = oneOf<u32>({0, 1, 255, number(30), number(256)}); const Made m = stream(8 + 8 * length); putBits(m, m.from, length, 8); return m; }
TWIN(readTexts) {
    memory(); through(0x428BB0); u32 length; Made m = textStream(length); both({0x428DF0, "readTextInto", 1, Pops::All, Gives::Nothing}, m.stream, 0, {target(kTo)});
    m = textStream(length); both({0x428DA0, "readNewText", 1, Pops::All, Gives::Nothing}, m.stream, 0, {target()});
    m = textStream(length); if (chance()) for (u32 i = 0; i < length; ++i) putBits(m, m.from + 8 + 8 * i, 'a' + i % 26, 8);                                               // without this it mostly ends early
    if (length && chance(0.2f)) putBits(m, m.from + 8, 0, 8);
    both({0x429F20, "readString", 1, Pops::All, Gives::Nothing}, m.stream, 0, {newString(someText())});
}
// {to, zero flag, signed, range, bits}
// no range is infinite or not a number: which NaN comes out would then be up to the compiler
static u32 range() { return oneOf<u32>({0x7F7FFFFF, 0x7F7FFFFF, bits(1.0f), bits(3.14159274f), bits(real(0.01f, 5000)), 0x7F7FFFFE}); }
static u32 bitsOfFloat(bool isSigned) { return oneOf<u32>({32, 8, 16, 1 + number(31), isSigned ? 2u : 1u, 1}); }
TWIN(readFloat) {
    unreached(0x4294A9, "less than 32 bits are never below 0 without a sign");
    through(0x428BB0);
    for (int i = 0; i < 4; ++i) {
        const bool flag = chance(), isSigned = chance(); const u32 n = bitsOfFloat(isSigned); const Made m = stream(n + flag); if (flag && chance(0.7f)) putBits(m, m.from, 0, 1);
        if (chance(0.2f)) putBits(m, m.from + flag, oneOf<u32>({0, 0xFFFFFFFF, 1, 0x7F800000}), n);
        both({0x4293F0, "readFloat", 5, Pops::All, Gives::Nothing}, m.stream, 0, {target(), flag, isSigned, range(), n});
    }
}

// ---- the writer
static void put(u32 va, const char* name, u32 bits) { both({va, name, 2, Pops::All, Gives::Nothing}, stream(bits).stream, 0, {(number(65536) << 16) | number(65536), bits}); }
TWIN(writeBits) {
    through(0x428F50); const u32 bits = oneOf<u32>({0, 1, 7, 8, 9, 16, number(40), number(40), number(200)});
    both({0x428F50, "writeBits", 2, Pops::All, Gives::Nothing}, stream(bits).stream, 0, {target(40), bits});
}
TWIN(writeNumbers) {
    through(0x428F50); const u32 b = anyBits(8), w = anyBits(16), d = anyBits(32);
    put(0x428FF0, "writeByte", b); put(0x429010, "writeSignedByte", b); put(0x429030, "writeSignedWord", w); put(0x429120, "writeWord", w); put(0x429070, "writeDword", d); put(0x429090, "writeSignedDword", d);
    both({0x4290B0, "writeFlag", 1, Pops::All, Gives::Nothing}, stream(1).stream, 0, {oneOf<u32>({0, 1, 2, 0xFF, 0x100, 0xAB00})});
    both({0x429180, "writeQword", 2, Pops::All, Gives::Nothing}, stream(64).stream, 0, {number(0xFFFFFFFF), number(0xFFFFFFFF)});
    const u32 count = oneOf<u32>({0, 1, 2, number(9)}); both({0x429140, "writeWords", 3, Pops::All, Gives::Nothing}, stream(count * w).stream, 0, {target(40), count, w});
}
static const char* longText(u32 n) { static char text[400]; for (u32 i = 0; i < n; ++i) text[i] = static_cast<char>('A' + i % 50); text[n] = 0; return text; }
TWIN(writeTexts) {
    memory(); through(0x428F50); const u32 n = oneOf<u32>({0, 1, 254, 255, 256, 257, number(40), number(380)});
    both({0x4290D0, "writeText", 1, Pops::All, Gives::Nothing}, stream(8 + 8 * 256).stream, 0, {literal(longText(n))});
    both({0x429AC0, "writeString", 1, Pops::All, Gives::Nothing}, stream(8 + 8 * 256).stream, 0, {newString(longText(n))});
}
TWIN(writeFloat) {
    through(0x428F50);
    for (int i = 0; i < 6; ++i) {
        const bool isSigned = chance(); const u32 n = bitsOfFloat(isSigned), r = range(); float full; std::memcpy(&full, &r, 4); if (full > 1e30f) full = 1;
        const float steps = static_cast<float>((1u << ((n - isSigned) & 31)) - 1);
        const u32 value = chance(0.15f) ? oneOf<u32>({0x7FC00000, 0x7F800000, 0xFF800000, bits(1e12f), bits(-1e12f), bits(3e9f), bits(-3e9f), bits(1e25f)})
                        : bits(oneOf<float>({0.0f, -0.0f, full, -full, real(-full, full), real(-full, full), real(-1.2f, 1.2f) * full, (static_cast<float>(number(40)) + 0.5f) / (steps + 1) * full, real(-1e-3f, 1e-3f) * full, 1e-40f}));
        both({0x4295C0, "writeFloat", 5, Pops::All, Gives::Nothing}, stream(33).stream, 0, {value, chance() ? number(256) : 0, isSigned, r, n});
    }
}
TWIN(moveMessage) {
    through(0x428F50); const Made m = stream(200); const u32 back = number(m.from + 1); both({0x428B80, "rewind", 1, Pops::All, Gives::Nothing}, m.stream, 0, {back});
    const u32 count = oneOf<u32>({0, 1, 8, number(60), number(100)});
    both({0x428EC0, "copyBitsOut", 3, Pops::All, Gives::Nothing}, m.stream, 0, {target(40), number(80), count});
    both({0x429540, "appendBits", 2, Pops::All, Gives::Nothing}, stream(count).stream, 0, {target(40), count});
}
