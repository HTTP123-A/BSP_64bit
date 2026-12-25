// unpack_test.cpp - the tables of the game's own unpacker (zlib 1.2.1, lanec_ocean/xoceanb95750_lc5_01.cpp BCD290): a packed file with one long distance code
// (CVE-2005-2096) asked for a table far larger than the block of the unpacker, 1440 places for both tables.
#include "guest_test.h"
#include <cmath>
#include <random>
#include "../../own/lanec_ocean/xoceanb95750_lc5_01.cpp"
static u32 room; static u32 next, bits;
static void state() { const u32 s = block(0x528 + 1440 * 4); next = s + 0x64; room = s + 0x528; }   // as BC9890 has it
// type 0: lengths of the lengths, 1: letters, 2: distances. used: places the first table took. Answer as inflate_table: 0 = made
static s32 table(u32 type, std::vector<u16> lengths, u32 root, u32 used) {
    Cpu& c = *x32::cur(); const u32 lens = block(u32(lengths.size()) * 2 + 32); for (size_t i = 0; i < lengths.size(); ++i) *x32::gp<u16>(lens + 2 * i) = lengths[i];
    bits = block(4); word(next) = room + 4 * used; word(bits) = root; const u32 work = block(2 * 320), esp = c.esp; c.esp -= 20; word(c.esp + 4) = u32(lengths.size()); word(c.esp + 8) = next; word(c.esp + 12) = bits; word(c.esp + 16) = work; c.ecx = type; c.edx = lens; x32::call(c, 0xBCD290); CHECK(c.esp == esp); c.esp = esp; return s32(c.eax);
}
TEST("one distance code of any length") {
    state(); for (u16 length = 1; length <= 15; ++length) for (const u32 used : {0u, 852u}) { const s32 answer = table(2, {length}, 6, used); CHECK((answer == 0) == (length == 1)); }
    CHECK(table(2, {0, 0, 9, 0}, 6, 852) != 0); CHECK(table(2, {0, 1, 0, 0}, 6, 852) == 0); CHECK(table(1, {15}, 9, 0) != 0); CHECK(table(2, {}, 6, 0) != 0);
}
TEST("whole sets are made as before") {
    state(); std::vector<u16> fixed(288, 8); for (int i = 144; i < 256; ++i) fixed[size_t(i)] = 9; for (int i = 256; i < 280; ++i) fixed[size_t(i)] = 7; CHECK(table(1, fixed, 9, 0) == 0); CHECK(word(next) == room + 4 * 512); CHECK(word(bits) == 9);
    CHECK(table(2, std::vector<u16>(32, 5), 6, 512) == 0); CHECK(word(bits) == 5); CHECK(word(next) == room + 4 * (512 + 32)); CHECK(table(2, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 15}, 6, 852) == 0); CHECK(table(2, {1, 2, 3, 3, 3}, 6, 0) != 0);
}
TEST("the largest table of distances") {
    // 30 distances, the set that takes most places with 6 root bits (592, zlib's examples/enough.c); with 852 places for the letters it does not fit in 1440
    state(); std::mt19937 dice(7); int made = 0;
    for (int run = 0; run < 20000; ++run) {
        std::vector<u16> l; double left = 1; while (l.size() < 30 && left > 0) { const u16 n = u16(1 + dice() % 15); const double part = std::ldexp(1.0, -n); if (part <= left) l.push_back(n), left -= part; else if (left < std::ldexp(1.0, -15)) break; }
        for (u16 n = 1; n <= 15 && left > 0 && l.size() < 30; ++n) while (std::ldexp(1.0, -n) <= left && l.size() < 30) l.push_back(n), left -= std::ldexp(1.0, -n);
        if (left > 0) continue; ++made; if (table(2, l, 6, 852) == 0) CHECK(word(next) <= room + 4 * 1440); guest_test::used = room + 1440 * 4 + 128; }
    CHECK(made > 50); std::vector<u16> most; const int counts[16] = {0, 0, 3, 1, 0, 0, 0, 13, 5, 1, 1, 1, 1, 1, 1, 2}; for (u16 n = 1; n <= 15; ++n) most.insert(most.end(), size_t(counts[n]), n);
    CHECK(most.size() == 30); CHECK(table(2, most, 6, 852) != 0); CHECK(table(2, most, 6, 849) != 0); CHECK(table(2, most, 6, 848) == 0); CHECK(word(next) == room + 4 * 1440); CHECK(table(2, most, 6, 0) == 0);         // those 592: all 4,309,772 complete sets of 30 were counted once, this one takes most
}
