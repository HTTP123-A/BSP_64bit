#include "exe_call.h"

namespace ori::strings {
static const char* sample() {
    static const char* const words[] = {"", "a", "A", "abAB", "  -1234", " ab a ", "x.aB.x", "1234567890123456"};
    return words[random(8)];
}

// The judge owns the header. The guest constructor gets its bytes from the string pool.
static void put(u32 at, const char* word) {
    exe_call(0x41E870, at, 0, {text(word)});
    keep(at, 8);                                                       // o4fs52: the edit of the odd cases leaves a built header as the constructor made it (no negative length)
    keep(0xE17BF0, 4);                                                 // the shared empty text an empty header falls back to (43E9A0 reads it): the game never writes it
}
static u32 header(const char* word = sample()) {
    const u32 at = empty(8);
    put(at, word);
    return at;
}
static u32 number() { return random(65536) | (random(65536) << 16); }
static u32 integerArgument() {
    static const u32 edges[] = {0, 1, ~0u, 0x80000000u, 0x7fffffffu};
    return random(2) ? number() : edges[random(5)];
}
static u32 real() { return fb((int(random(20001)) - 10000) / 16.0f); }
static void pair(u32 at) { put(at, sample()); put(at + 8, sample()); }
static void builder(u32 at) {
    put(at, sample());
    put(at + 8, random(2) ? "%d" : "%08d");
    put(at + 16, random(2) ? "%.3f" : "%.1f");
}
static u32 wide() {
    const u32 n = random(20), at = empty(2 * n + 2);
    for (u32 i = 0; i < n; ++i) {
        setByte(at + 2 * i, random(5) ? 'a' + random(26) : 0);
        setByte(at + 2 * i + 1, 1 + random(255));
    }
    return at;
}
static void search(u32 at) {
    put(at, sample());
    arg(1) = header();
    arg(2) = random(20) - 1;
}
static void searchSet(u32 at) {
    put(at, sample());
    arg(1) = text(sample());
    arg(2) = random(20) - 1;
}
static void output(u32 at) { put(at, sample()); arg(1) = empty(8); }
static void two(u32 at) { put(at, sample()); arg(1) = random(5) ? header() : at; }
static void chars(u32 at) { put(at, sample()); arg(1) = text(sample()); }

struct Many {
    Many(std::initializer_list<u32> rows, Setup fn) {
        for (u32 row : rows) g_hand = new HandSetup{row, fn, g_hand};
    }
};

// 21.12: every start below names its header as ecx again: the search cases of the judge (explore) may give ecx another object before the start runs (5B69B0 case 41: a made-up header of negative length)
static Many hasAt({0x0043E9A0}, [](Cpu& c, u32 self) { c.ecx = self;
    if (random(2)) return search(self);
    put(self, "a\x80\xff");
    const u32 at = random(5);
    arg(1) = at == 0 ? self : header(at == 1 ? "\x80\xff" : "");
    arg(2) = at;
});
static Many findLast({0x00467CF0}, [](Cpu& c, u32 self) { c.ecx = self; search(self); });
static Many findLastOf({0x004BCB80}, [](Cpu& c, u32 self) { c.ecx = self; searchSet(self); });
static Many findFirstOf({0x005B69B0}, [](Cpu& c, u32 self) { c.ecx = self;
    if (random(2)) return searchSet(self);
    put(self, "a\x80\xff");
    arg(1) = text("\xff");
    arg(2) = random(6) - 1;
});
static Many replaceCharacter({0x004259F0}, [](Cpu& c, u32 self) { c.ecx = self; put(self, sample()); arg(1) = 'a'; arg(2) = 'Z'; arg(3) = random(12) - 1; });
static Many lowercase({0x004BCC00, 0x00425BD0, 0x00419CA0, 0x0041DD20}, [](Cpu& c, u32 self) { c.ecx = self; put(self, sample()); });
static Many equalsText({0x00425850, 0x00584110, 0x00585EB0, 0x0041E350}, [](Cpu& c, u32 self) { c.ecx = self; chars(self); });
static Many equals({0x00435C40, 0x00449AF0, 0x00425E10, 0x00425F40}, [](Cpu& c, u32 self) { c.ecx = self; two(self); });
static Many isBefore({0x00443D00}, [](Cpu&, u32) { arg(1) = header(); arg(2) = header(); });
static Many concat({0x004261A0}, [](Cpu& c, u32 self) { c.ecx = self; output(self); arg(2) = header(); });
static Many concatInteger({0x004263B0}, [](Cpu& c, u32 self) { c.ecx = self; output(self); arg(2) = number(); });
static Many concatFloat({0x006AF2B0}, [](Cpu& c, u32 self) { c.ecx = self; output(self); arg(2) = real(); });
static Many concatPrefix({0x0043C130}, [](Cpu& c, u32) { c.edx = text(sample()); arg(1) = header(); });
static Many substring({0x00469840}, [](Cpu& c, u32 self) { c.ecx = self; output(self); arg(2) = random(12) - 1; arg(3) = 1 + random(18); });
static Many appendInteger({0x004CACA0}, [](Cpu& c, u32 self) { c.ecx = self; put(self, sample()); arg(1) = integerArgument(); });
static Many appendFloat({0x00781740}, [](Cpu& c, u32 self) { c.ecx = self; put(self, sample()); arg(1) = real(); });
static Many erase({0x005558F0}, [](Cpu& c, u32 self) { c.ecx = self; put(self, sample()); arg(1) = random(12) - 1; arg(2) = random(20); });
static Many replaceParts({0x004CAD40}, [](Cpu& c, u32 self) { c.ecx = self; put(self, sample()); arg(1) = header(random(2) ? "a" : "ab"); arg(2) = header(); arg(3) = random(4); });
static Many constructText({0x0041E870}, [](Cpu&, u32) { arg(1) = text(sample()); });
static Many constructCopy({0x00426060}, [](Cpu& c, u32 self) { c.ecx = self; arg(1) = random(5) ? header() : self; });
static Many constructInteger({0x004260B0, 0x00711370}, [](Cpu&, u32) { arg(1) = number(); });
static Many constructFloat({0x0043BDF0}, [](Cpu&, u32) { arg(1) = real(); });
static Many constructWide({0x00436630}, [](Cpu&, u32) { arg(1) = wide(); });
static Many constructBuilder({0x004264A0, 0x00426500}, [](Cpu& c, u32) { c.ecx = empty(24); });
static Many destroyBuilder({0x00425F80}, [](Cpu& c, u32 self) { c.ecx = self; builder(self); });
static Many buildString({0x00BD1A20}, [](Cpu& c, u32 self) { c.ecx = self; builder(self); arg(1) = header(); });
static Many buildText({0x00BD1A60}, [](Cpu& c, u32 self) { c.ecx = self; builder(self); arg(1) = random(5) ? text(sample()) : 0; });
static Many buildInteger({0x00BD1BB0}, [](Cpu& c, u32 self) { c.ecx = self; builder(self); arg(1) = number(); });
static Many buildUnsigned({0x00BD1CA0}, [](Cpu& c, u32 self) { c.ecx = self; builder(self); arg(1) = integerArgument(); });
static Many buildFloat({0x00BD1D90}, [](Cpu& c, u32 self) { c.ecx = self; builder(self); arg(1) = real(); });
static Many initialize({0x00415270}, [](Cpu& c, u32) { c.ecx = object(8); });
static Many resize({0x0041DD40}, [](Cpu& c, u32 self) { c.ecx = self; put(self, sample()); arg(1) = random(33); arg(2) = random(2); });
static Many duplicate({0x00438E40}, [](Cpu& c, u32) { c.ecx = random(5) ? text(sample()) : 0; });
static Many destroyArgument({0x00431F40}, [](Cpu&, u32) { arg(1) = header(); });
static Many destroyAt4({0x004204A0}, [](Cpu&, u32) { arg(1) = empty(12); put(arg(1) + 4, sample()); });
static Many destroyAt8({0x0043BAE0}, [](Cpu& c, u32 self) { c.ecx = self; put(self + 8, sample()); });
static Many destroyArgumentAt8({0x0043D090}, [](Cpu&, u32) { arg(1) = empty(16); put(arg(1) + 8, sample()); });
static Many destroyWideAt8({0x004CE690}, [](Cpu&, u32) {
    const u32 at = empty(16), n = random(16);
    arg(1) = at;
    set(at + 8, n);
    if (n) {
        const u32 pool = exe_call(0x419CC0, 0, 0, {});
        const u32 bytes = exe_call(0xBD1120, pool, 0, {2 * n + 2, 1});
        set(at + 12, bytes);
        for (u32 i = 0; i < 2 * n + 2; ++i) setByte(bytes + i, i < 2 * n && !(i & 1) ? 'x' : 0);
    }
});
static Many destroyPair({0x0061F210}, [](Cpu& c, u32 self) { c.ecx = self; pair(self); });
}
