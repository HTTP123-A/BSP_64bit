// cases_streams.cpp - streams.cpp: whole stories of a FILE, and the parts with every kind of flags.
#include "files.h"
using namespace crt_twin;
namespace {
constexpr u32 kFixed = var::crt::standardStreams, kSlots = var::data::data_109EEB8;
void startStreams() { startFiles(); someFiles(); const u32 n = oneOf<u32>({20, 21, 24, 24}), table = arena(4 * n); word(kSlots) = table; word(var::data::data_109FEC0) = n; for (u32 i = 0; i < 20; ++i) word(table + 4 * i) = kFixed + 32 * i; }
std::string modeText() {
    std::string s = oneOf<std::string>({"r", "r", "r", "w", "a", " r", "x", "", "rb", "rt", "r+", "w+b"}); const u32 n = number(4); for (u32 i = 0; i < n; ++i) s += "+btcnSRTDN  +bq"[number(chance(0.9) ? 14 : 15)];
    if (chance(0.3)) s += oneOf<std::string>({",ccs=UTF-8", ", ccs=utf-8", ",ccs=UTF-16LE", ",ccs=UNICODE", ",ccs=unicode ", ",ccs=UTF-8 x", ",css=UTF-8", ",", ",ccs=UTF-9", ",ccs=utf-16le", ",ccs= UTF-8"}); return s;
}
u32 openStream() { const u32 name = chance(0.02) ? 0 : text(chance(0.03) ? "" : fileName()), mode = chance(0.02) ? 0 : text(modeText()); return chance(0.6) ? compare({0xBF838E, "open"}, {name, mode}) : compare({0xBF82CA, "openShared"}, {name, mode, oneOf<u32>({16, 32, 48, 64, 128})}); }
// as if the program had written into the buffer
void writeInto(u32 s) {
    if (!word(s + 8)) { word(s + 8) = compare({0xC0481A, "allocateWaiting"}, {4096}); if (!word(s + 8)) return; word(s + 12) |= 8; word(s + 24) = 4096; }
    const u32 n = number(20); for (u32 i = 0; i < n; ++i) m8(word(s + 8) + i) = static_cast<u8>("ab\nc"[number(4)]); word(s) = word(s + 8) + n; word(s + 4) = 0; word(s + 12) = (word(s + 12) & ~0x11u) | 2;
}
}
TWIN(stream_story) {
    startStreams(); const u32 to = arena(12000);
    for (int o = 0; o < 2; ++o) {
        if (chance(0.3)) failSome(); u32 s = openStream(); if (!s) s = openStream(); if (!s) continue;
        for (int i = 0; i < 8; ++i) {
            if (chance(0.08)) failSome(); if (chance(0.1) && (word(s + 12) & 0x82)) writeInto(s);
            const u32 size = oneOf<u32>({0, 1, 1, 2, 7, 100, 512, 4096}), count = oneOf<u32>({0, 1, 3, 10, 0xFFFFFFFF}), want = size && count > 0xFFFFFFFF / size ? 0 : size * count, room = chance(0.6) ? 0xFFFFFFFF : chance(0.7) ? 12000 : number(300);
            if (want > 11000 && room > 12000) continue;
            switch (number(6)) {
            case 0: case 1: compare({0xBFB3ED, "read"}, {to, room, size, count, s}); break;
            case 2: compare({0xBFB1CC, "readUnlocked"}, {to, room, size, count, s}); break;
            case 3: compare({0xBFB49E, "position"}, {s}); break;
            case 4: compare({0xBFB72B, "seek"}, {s, number(300) - 20, chance(0.95) ? number(3) : 3}); break;
            default: if (chance(0.5)) compare({0xBFB6A4, "seekUnlocked"}, {s, number(300) - 20, number(3)}); else compare({0xC15E03, "fillBuffer"}, {s});
            }
        }
        if (chance(0.1)) word(s + 28) = compare({0xC0481A, "allocateWaiting"}, {12}); if (chance(0.1)) failNext("CloseHandle"); if (chance(0.05)) failNext("write");
        if (chance(0.8)) compare({0xBF8081, "close"}, {s}); else compare({0xBF800F, "closeUnlocked"}, {s});
    }
}
TWIN(stream_flags) {                                                                          // one function with any flags
    startStreams(); u32 s = 0; for (int i = 0; i < 5 && !s; ++i) s = compare({0xBF838E, "open"}, {text(oneOf<std::string>({"a.txt", "b.txt"})), text(oneOf<std::string>({"r", "rb", "r+", "r+b"}))}); if (!s) return;
    if (chance(0.7)) compare({0xC15E03, "fillBuffer"}, {s}); if (chance(0.3)) writeInto(s);
    for (u32 b : {1u, 2u, 0x80u, 0x10u, 0x20u, 0x40u, 0x400u, 0x2000u}) if (chance(0.15)) word(s + 12) ^= b; if (word(s + 8) && !(word(s + 12) & 0x10C)) word(s + 12) |= 0x100; if (chance(0.1)) word(s + 4) = 0xFFFFFFFF; if (word(s + 8) && chance(0.15)) word(s + 24) = chance(0.7) ? 512 : 0; if (chance(0.2)) failSome();
    switch (number(8)) {
    case 0: compare({0xC15E03, "fillBuffer"}, {chance(0.05) ? 0 : s}); break;
    case 1: if (chance(0.2)) word(s + 12) &= ~0x83u; compare({0xBFB49E, "position"}, {chance(0.05) ? 0 : s}); break;
    case 2: compare({0xBFB6A4, "seekUnlocked"}, {s, number(20), number(3)}); break;
    case 3: compare({0xBFCC8D, "flush"}, {s}); break;
    case 4: compare({0xBF8081, "close"}, {chance(0.1) ? 0 : s}); break;
    case 5: compare({0xBF800F, "closeUnlocked"}, {chance(0.1) ? 0 : s}); break;
    case 6: compare({0xC0D27B, "freeBuffer", Pops::None, Gives::Nothing}, {s}); break;
    default: compare({0xBFB1CC, "readUnlocked"}, {arena(4200), oneOf<u32>({0xFFFFFFFF, 4200, 3, 0}), 1, number(4200), s});
    }
}
TWIN(position_in_text) {
    startStreams(); std::string big; const u32 n = 100 + number(600); for (u32 i = 0; i < n; ++i) big += oneOf<std::string>({"line\r\n", "x", "\r\n", "word "}); if (chance(0.2)) big += "\x1A"; putFile("big", big);
    const u32 s = compare({0xBF838E, "open"}, {text("big"), text(oneOf<std::string>({"r", "rt", "r+", "rb"}))}), to = arena(5000); if (!s) return;
    for (int i = 0; i < 4; ++i) {
        if (chance(0.1)) word(s + 12) ^= 0x400; if (chance(0.7)) compare({0xBFB72B, "seek"}, {s, number(300), 0}); compare({0xBFB3ED, "read"}, {to, 0xFFFFFFFF, 1, oneOf<u32>({1, 2, 40, 511, 512, 700, 4097}), s}); if (chance(0.3)) failNext("SetFilePointer", number(4));
        compare({0xBFB49E, "position"}, {s}); windows.failures.clear();
    }
}
TWIN(stream_arguments) {
    startStreams(); const u32 to = arena(64), s = kFixed + 32 * 5; std::memset(&m8(to), 0xEE, 64);
    compare({0xBFB3ED, "read"}, {to, oneOf<u32>({0xFFFFFFFF, 64}), 1, 4, 0}); compare({0xBFB1CC, "readUnlocked"}, {chance(0.5) ? to : 0, oneOf<u32>({0xFFFFFFFF, 64}), 4, chance(0.5) ? 0x50000000u : 3u, chance(0.5) ? 0 : s}); compare({0xBFB72B, "seek"}, {chance(0.5) ? 0 : s, 0, 1 + number(4)});
    compare({0xC0D24E, "fileOf"}, {chance(0.2) ? 0 : s}); compare({0xBFE3F8, "standardStreams"}, {}); compare({0xBF800F, "closeUnlocked"}, {0});
}
TWIN(stream_without_room) {                                                                  // a buffer of no bytes: everything goes straight to the destination
    startStreams(); const u32 to = arena(12000), s = compare({0xBF838E, "open"}, {text("a.txt"), text("rb")}); compare({0xBFB49E, "position"}, {0}); if (!s) return;
    word(s + 8) = word(s) = arena(16); word(s + 12) |= 0x100; word(s + 24) = 0; compare({0xBFB1CC, "readUnlocked"}, {to, 0xFFFFFFFF, 1, oneOf<u32>({1, 100, 5000, 0x90000000}), s});
}
TWIN(give_buffer) { startStreams(); const u32 s = kFixed + 32 * 5; if (chance(0.4)) failNext("memory"); compare({0xC17718, "giveBuffer", Pops::None, Gives::Nothing}, {s}); }
TWIN(stream_locks) {
    startStreams(); const u32 i = number(20), s = kFixed + 32 * i, own = arena(56);
    compare({0xBFE4CF, "lockStream", Pops::None, Gives::Nothing}, {s}); compare({0xBFE539, "unlockStream", Pops::None, Gives::Nothing}, {s}); compare({0xBFE4CF, "lockStream", Pops::None, Gives::Nothing}, {own}); compare({0xBFE539, "unlockStream", Pops::None, Gives::Nothing}, {own});
    compare({0xBFE50B, "lockStreamOfSlot", Pops::None, Gives::Nothing}, {i, s}); compare({0xBFE50B, "lockStreamOfSlot", Pops::None, Gives::Nothing}, {20 + number(3), own});
}
TWIN(take_stream) {
    startStreams(); const u32 busy = oneOf<u32>({3, 4, 8, 20}); for (u32 i = 0; i < 20; ++i) word(kFixed + 32 * i + 12) = i < busy ? oneOf<u32>({1, 2, 0x80, 0x8000}) : oneOf<u32>({0, 0x20});
    for (int i = 0; i < 6; ++i) {
        static u32 lost; lost = kFixed + 32 * (busy + i); if (chance(0.25) && busy + i < 20) race(number(3), [] { m32(lost + 12) |= 1; }); if (chance(0.15)) failNext("memory"); if (chance(0.15)) failNext("section");
        const u32 s = compare({0xC0DA94, "takeStream"}, {}); if (s) { word(s + 12) |= 1; compare({0xBFE539, "unlockStream", Pops::None, Gives::Nothing}, {s}); }
    }
}
