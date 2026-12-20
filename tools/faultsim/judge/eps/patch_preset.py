# patch_preset.py SRC_DIR (ora_fs31 -> ora_fs32), LUA-S00 19.12: ORA_PRESET="ADDR|=MASK,ADDR=VALUE,..." (hex): at the end of new_case (after world + vary_globals + shapes),
# these dwords of the guest's global data are forced, on the start state both sides share. First user: gate/lua_static_prove.py. The lua_cpp wrappers of the exe build a temp String "luakod"
# on their FIRST call only (guard bit of a function-local static: 'test byte [G],1 / jne skip / or [G],1 / ... mov [S],0'); the judge fills G with made-up bits, so in about half of the cases
# the exe runs that path and our C++ (no such static) does not. ORA_PRESET="G|=1" starts every case as if the wrapper had run before: the first-call path is skipped on the exe side, and
# the row must then be EQUAL (everything that is NOT the artifact is compared). Not a waiver: a row that differs for another reason still differs with the preset.
# The preset is NOT applied while explore() / boundary() search cases (g_search_): they look for cases that reach every branch of the row, and with the first-call branch closed they
# would fill cases with other made-up words (a pool block of 0x8AD4A0 bytes on the exe side only). The cases they keep are then run with the preset.
# Second artifact, same tool: every String of the game takes its pool through 419CC0, which builds the pool singleton (operator new of 0x8AD4A0 = 9098400 bytes, 419D1A) when the
# global 1090AA8 is 0. The judge's normal start state has the singleton (0D001FF0); explore's changes zero that word in some cases, and then only the exe takes a block of 9098400 bytes
# ('pool: only the exe takes a block of 9098400 bytes'), no matter what the row does. ORA_PRESET="1090AA8?=0D001FF0" gives such a case the singleton the game always has.
# Without ORA_PRESET nothing changes (o4fs31 behaviour). Unparsable text aborts the judge at the first case (no silent ignore).
import sys
d = sys.argv[1]
def patch(fn, pairs):
    p = d + '/' + fn; t = open(p).read()
    for old, new in pairs:
        assert t.count(old) == 1, (fn, old[:70], t.count(old)); t = t.replace(old, new)
    open(p, 'w').write(t)
patch('cmp.cpp', [
 ('static void vary_globals(u32 va, u64 seed) {',
  '''static int g_search_ = 0;   // > 0 while explore() / boundary() look for cases: they search the function's own branches, the preset must not steer them (it closes one on purpose; explore then fills the case with other made-up words and the exe/C++ pools differ for that)
static void preset_words_() {   // fs32: ORA_PRESET="ADDR|=MASK,ADDR=VALUE" (hex), see patch_preset.py
    static const char* ps = getenv("ORA_PRESET"); if (!ps || !*ps || g_search_) return; std::string s = ps; size_t i = 0;
    while (i < s.size()) { size_t j = s.find(',', i); if (j == std::string::npos) j = s.size(); std::string t = s.substr(i, j - i); i = j + 1; if (t.empty()) continue;
        const size_t o = t.find("|="), z = t.find("?="), e = t.find('='); const bool orr = o != std::string::npos && o + 1 == e, zero = z != std::string::npos && z + 1 == e; if (e == std::string::npos) { fprintf(stderr, "ORA_PRESET: cannot parse '%s'\\n", t.c_str()); exit(2); }
        char* end = nullptr; const unsigned long a = strtoul(t.c_str(), &end, 16); const unsigned long v = strtoul(t.c_str() + e + 1, nullptr, 16); if (end != t.c_str() + (orr ? o : zero ? z : e) || a < 0x400000 || a > 0x2000000) { fprintf(stderr, "ORA_PRESET: bad address in '%s'\\n", t.c_str()); exit(2); }
        touch((u32)a, 4); if (orr) m32((u32)a) |= (u32)v; else if (zero) { if (!m32((u32)a)) m32((u32)a) = (u32)v; } else m32((u32)a) = (u32)v; }
}
static void vary_globals(u32 va, u64 seed) {'''),
 ('static void explore(u32 va, Setup setup, u64 base) {', 'static void explore(u32 va, Setup setup, u64 base) { struct SG_ { SG_() { ++g_search_; } ~SG_() { --g_search_; } } sg_;'),
 ('static void boundary(u32 va, Setup setup, u64 base) {', 'static void boundary(u32 va, Setup setup, u64 base) { struct SG_ { SG_() { ++g_search_; } ~SG_() { --g_search_; } } sg_;'),
 ('shape::make(va, seed, c); if (g_flip) c.cw ^= 0x200; }', 'shape::make(va, seed, c); preset_words_(); if (g_flip) c.cw ^= 0x200; }'),
])
