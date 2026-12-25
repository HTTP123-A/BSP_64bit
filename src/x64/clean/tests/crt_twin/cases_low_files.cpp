// cases_low_files.cpp - low_files.cpp: the table of file numbers, open, read, seek, close, text files.
#include <array>
#include "files.h"
using namespace crt_twin;
namespace {
u32 openFlags() {
    u32 f = oneOf<u32>({0, 0, 0, 1, 2, 2}); if (chance(0.02)) f = 3; if (chance(0.35)) f |= 0x100; if (chance(0.2)) f |= 0x200; if (chance(0.1)) f |= 0x400; if (chance(0.15)) f |= 8;
    for (u32 b : {0x10u, 0x20u, 0x40u, 0x80u, 0x1000u}) if (chance(0.1)) f |= b; return f | oneOf<u32>({0, 0x4000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x40000, 0x44000, 0x24000, 0x14000, 0x30000});
}
u32 share() { return oneOf<u32>({16, 32, 48, 64, 64, 64, 128, 1}); }
u32 anyNumber(u32 good) { return chance(0.93) ? good : oneOf<u32>({0xFFFFFFFE, 0xFFFFFFFF, 1000, 9, 0, 40}); }
}
TWIN(start_low_files) {
    startLibrary(); static u32 given; given = 0; static u32 bytes; bytes = 0;
    if (chance(0.8)) { const u32 n = oneOf<u32>({0, 3, 10, 40, 70, 2100}); bytes = 4 + 5 * n; given = arena(bytes); m32(given) = n; for (u32 i = 0; i < n; ++i) { m8(given + 4 + i) = static_cast<u8>(oneOf<u32>({0, 1, 9, 0x41, 0x81})); m32(given + 4 + n + 4 * i) = oneOf<u32>({0xFFFFFFFF, 0xFFFFFFFE, 0x700 + 4 * number(8)}); } if (chance(0.1)) bytes = 0; if (chance(0.05)) given = 0; }
    for (u32 i = 0; i < 8; ++i) if (chance(0.7)) windows.open[0x700 + 4 * i] = {"x", 0, 0, 1 + number(3)};
    stub(m32(0xCE21C8), "GetStartupInfo", 1, Pops::All, [](Call& k) { std::memset(&m8(k.word(0)), 0, 0x44); m16(k.word(0) + 0x32) = static_cast<u16>(bytes); m32(k.word(0) + 0x34) = given; return 0u; });
    stub(m32(0xCE20AC), "GetStdHandle", 1, Pops::All, [](Call&) { return oneOf<u32>({0, 0xFFFFFFFF, 0x700 + 4 * number(8), 0x700 + 4 * number(8)}); });
    if (chance(0.3)) failNext("memory", number(3)); if (chance(0.3)) failNext("section", number(6)); if (chance(0.2)) failNext("GetFileType", number(4));
    compare({0xC0D36C, "startLowFiles"}, {});
}
TWIN(low_file_story) {
    startFiles(); someFiles(); u32 file = 5;
    for (int o = 0; o < 3; ++o) {
        const u32 to = arena(4), name = chance(0.02) ? 0 : text(fileName()); failSome();
        if (chance(0.6)) compare({0xC1C359, "openLow"}, {chance(0.02) ? 0 : to, name, openFlags(), share(), chance(0.95) ? number(4) << 7 : number(1024)}); else compare({0xC1C25D, "openChecked"}, {name, openFlags(), share(), number(1024), chance(0.02) ? 0 : to, number(2)});
        if (word(to) != 0xFFFFFFFF) file = word(to);
        const u32 buffer = arena(5000);
        for (int i = 0; i < 6; ++i) {
            if (chance(0.1)) failSome(); const u32 f = anyNumber(file); if (chance(0.04)) { static u32 closed; closed = f; if (f < 32) race(0, [] { if (closed < 32) m8(lowFile(closed) + 4) &= 0xFE; }); }
            const u32 n = oneOf<u32>({0, 1, 2, 3, 4, 6, 8, 10, 16, 64, 1000, 4096, 4096, 0x80000000});
            switch (number(8)) {
            case 0: case 1: case 2: compare({0xC164E4, "readLow"}, {f, chance(0.02) ? 0 : buffer, n}); break;
            case 3: compare({0xC15F23, "readUnlocked"}, {f, chance(0.02) ? 0 : buffer, n}); break;
            case 4: compare({0xC16653, "seekLow"}, {f, number(60) - 10, chance(0.9) ? number(3) : 3}); break;
            case 5: compare({0xC165E1, "seekUnlocked"}, {f, number(60) - 10, number(3)}); break;
            case 6: { const u32 far = number(60) - 10; compare({0xC27585, "seekFar", Pops::None, Gives::EaxEdx}, {f, far, chance(0.1) ? 1 : static_cast<u32>(static_cast<s32>(far) >> 31), number(3)}); break; }
            default: compare({0xC27DB1, "handleOf"}, {f});
            }
        }
        if (chance(0.6)) { if (chance(0.2)) failNext("CloseHandle"); const u32 f = anyNumber(file); if (chance(0.7) || f > 63) compare({0xC0D181, "closeLow"}, {f}); else compare({0xC0D0ED, "closeUnlocked"}, {f < 32 ? f : 7}); }
    }
}
TWIN(wide_return_at_the_end) {                                                                // UTF-16, the read ends with a carriage return: every next character and every kind of file by turns, not by chance
    static u32 turn; const u32 t = turn++, next = t % 6, kind = std::array<u32, 3>{0, 8, 0x40}[t / 6 % 3], room = t / 18 % 2 ? 4 : 2;      // 3 = end of the file, 4 and 5 = the look at the next character fails, with and without an error
    startFiles(); std::string s = room == 4 ? std::string("a\0\r\0", 4) : std::string("\r\0", 2); if (next < 3) s += std::string(next == 0 ? "\n\0" : next == 1 ? "b\0" : "\r\0", 2);
    putFile("t", s); const u32 to = arena(4), buffer = arena(16); if (compare({0xC1C359, "openLow"}, {to, text("t"), 0x8000, 64, 0})) return;
    const u32 low = lowFile(word(to)); m8(low + 4) = static_cast<u8>(0x81 | kind); m8(low + 36) = 2; for (u32 k : {5u, 37u, 38u}) m8(low + k) = 10;
    if (next > 3) failNext(next == 4 ? "ReadFile" : "ReadNoError", 1);
    compare({0xC15F23, "readUnlocked"}, {word(to), buffer, room}); compare({0xC15F23, "readUnlocked"}, {word(to), buffer, 4});
}
TWIN(text_ends) {                                                                             // what happens at the end of a read: half pairs, half characters, kept bytes
    startFiles(); const bool isWide = chance(0.4); std::string s; const u32 n = 2 + number(30);
    for (u32 i = 0; i < n; ++i) if (isWide) { s += "\r\n\r\x1A""ab"[number(6)]; s += chance(0.95) ? '\0' : '\n'; } else s += oneOf<std::string>({"\r", "\n", "\r\n", "a", "\xC3\xA9", "\xE2\x82\xAC", "\xF0\x9F\x98\x80", "\x80", "\xE2", "b"});
    putFile("t", s); const u32 to = arena(4), buffer = arena(200); if (compare({0xC1C359, "openLow"}, {to, text("t"), 0x8000, 64, 0})) return; const u32 low = lowFile(word(to));
    m8(low + 4) = static_cast<u8>(0x81 | oneOf<u32>({0, 0, 8, 0x40})); m8(low + 36) = static_cast<u8>(isWide ? 2 : oneOf<u32>({0, 1, 1, 1})); for (u32 k : {5u, 37u, 38u}) m8(low + k) = static_cast<u8>(chance(0.4) ? 'k' : 10); if (m8(low + 5) == 10) m8(low + 37) = 10; if (m8(low + 37) == 10) m8(low + 38) = 10;
    for (int i = 0; i < 6; ++i) { if (chance(0.1)) failNext("ReadNoError", number(3)); if (chance(0.1)) failNext("ReadFile", number(3)); compare({0xC15F23, "readUnlocked"}, {word(to), buffer, oneOf<u32>({1, 2, 2, 4, 4, 6, 8, 10, 12, 14, 30})}); }
}
TWIN(open_for_append) {                                                                       // the mark at the start is read or written, then the file is opened again
    startFiles(); someFiles(); putFile("empty", ""); if (chance(0.5)) failNext(oneOf<const char*>({"write", "CreateFile", "CreateFile", "SetFilePointer", "ReadFile", "CloseHandle"}), number(3)); Registers r; r.eax = arena(4); const u32 need = arena(4);
    compare({0xC1BA4E, "openUnlocked"}, {need, text(oneOf<std::string>({"empty", "empty", "w.txt", "a.txt", "new", "WRITEONLY"})), oneOf<u32>({1, 1, 1, 2}) | oneOf<u32>({0, 8, 8, 0x100, 0x108, 0x300, 0x308}) | oneOf<u32>({0, 0x4000}) | oneOf<u32>({0x10000, 0x20000, 0x40000}), 64, 0x180}, r);
}
TWIN(open_unlocked) {
    startFiles(); someFiles(); failSome(); Registers r; r.eax = arena(4); const u32 need = arena(4);
    compare({0xC1BA4E, "openUnlocked"}, {need, text(fileName()), openFlags(), share(), number(1024)}, r);
}
TWIN(standard_files) {                                                                        // 1 and 2 may be one handle
    startFiles(); windows.open[0x900] = {"a.txt", 0, 0xC0000000, 1}; windows.open[0x904] = {"b.txt", 0, 0xC0000000, 1}; someFiles();
    for (u32 f = 0; f < 3; ++f) { word(lowFile(f)) = chance(0.6) ? 0x900 : 0x904; m8(lowFile(f) + 4) = static_cast<u8>(chance(0.8)); }
    compare({0xC0D0ED, "closeUnlocked"}, {number(3)}); compare({0xC0D0ED, "closeUnlocked"}, {number(3)});
}
TWIN(handles) {
    startFiles();
    for (int i = 0; i < 6; ++i) { const u32 f = oneOf<u32>({0, 1, 2, 3, 4, 31, 32, 0xFFFFFFFF, 0xFFFFFFFE}); if (f < 32 && chance(0.6)) { m8(lowFile(f) + 4) = static_cast<u8>(number(2)); word(lowFile(f)) = chance(0.5) ? 0xFFFFFFFF : 0x900; }
        if (chance(0.5)) compare({0xC27CB3, "setHandle"}, {f, 0x904}); else compare({0xC27D30, "freeHandle"}, {f}); }
}
TWIN(take_number) {
    startFiles(); const u32 full = oneOf<u32>({0, 5, 31, 32, 32}); for (u32 f = 0; f < full; ++f) m8(lowFile(f) + 4) |= 1;
    for (int i = 0; i < 4; ++i) {
        if (chance(0.2)) failNext("memory"); if (chance(0.25)) failNext("section", number(2)); static u32 lost; lost = full + i; if (chance(0.3) && lost < 32) race(1 + number(2), [] { if (lost > 31) return; m8(lowFile(lost) + 4) |= 1; m32(lowFile(lost) + 8) = 1; });
        const u32 f = compare({0xC27EE4, "takeNumber"}, {}); if (f != 0xFFFFFFFF) compare({0xC27EC2, "unlockFile", Pops::None, Gives::Nothing}, {f});
    }
    if (chance(0.05)) { for (u32 b = 0; b < 64; ++b) { const u32 at = number(2) && word(var::crt::lowFileBlocks + 4 * b) ? word(var::crt::lowFileBlocks + 4 * b) : word(var::crt::lowFileBlocks); word(var::crt::lowFileBlocks + 4 * b) = at; for (u32 k = 0; k < 32; ++k) m8(at + 56 * k + 4) |= 1; } compare({0xC27EE4, "takeNumber"}, {}); }
    if (chance(0.1)) { word(var::crt::lockTable + 8 * 11) = 0; failNext("section"); compare({0xC27EE4, "takeNumber"}, {}); }
}
TWIN(lock_file) { startFiles(); const u32 f = number(32); word(lowFile(f) + 8) = number(2); if (chance(0.3)) failNext("section"); static u32 raced; raced = f; if (chance(0.3)) race(0, [] { m32(lowFile(raced) + 8) = 1; }); compare({0xC27E22, "lockFile"}, {f}); }
TWIN(default_mode) { word(var::crt::fileMode) = number(9) << 13; compare({0xC2AFCF, "defaultFileMode"}, {chance(0.8) ? arena(4) : 0}); }
