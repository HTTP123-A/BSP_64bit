// twin.cpp - see twin.h. The runtime both sides stand on: memory at the game's addresses, x32::call with written-down answers, the comparison.
#include "twin.h"
#include "../../call_check.h"
#include <algorithm>
#include <cstdarg>
#include <cstdlib>
#include <map>
#include <set>
#if defined(_WIN32)
#define NOMINMAX
#include <windows.h>
#else
#include <pthread.h>
#include <signal.h>
#include <sys/mman.h>
#include <unistd.h>
#endif
struct TwinLift { x32::u32 va; x32::Fn fn; }; extern const TwinLift twin_lifts[]; extern const int twin_lift_count;      // written by run.py
struct TwinMark { x32::u32 label; int fall; bool seen; }; extern TwinMark twin_marks[]; extern const int twin_mark_count;
#include "../twin_rows.h"
#include "../../../runtime/x87_finish.h"
namespace x32 {
__declspec(thread) u32 g_fs = 0;
double slow_add(double a, double b) { const double s = a + b, t = s - a; return fin(s, (a - (s - t)) + (b - t)); }
double slow_mul(double a, double b) { const double s = a * b; return fin(s, std::fma(a, b, -s)); }
double slow_div(double a, double b) { const double s = a / b, e = std::fma(-s, b, a); return fin(s, b < 0 ? -e : e); }
double slow_sqrt(double a) { const double s = std::sqrt(a); return fin(s, std::fma(-s, s, a)); }
void glog(const char* f, ...) { va_list a; va_start(a, f); std::vprintf(f, a); va_end(a); std::puts(""); }
Rep::Rep(u32 v, const char* m, const char* n, Fn f) : va(v), module(m), name(n), fn(f), next(nullptr) {}
bool rep_own(Rep* r) { rows()[r->va] = r; return true; }
bool rep_on(const char*, u32) { return true; }
static Cpu g_cpu;
Cpu* cur() { return &g_cpu; }
}  // namespace x32
namespace twin {
namespace {
constexpr u32 kImage = 0x400000, kImageEnd = 0x1261000, kData = 0xE08000, kDataEnd = 0x10A0000;      // .data and .bss are compared as well
constexpr u32 kArena = 0x30000000, kArenaBytes = 0x100000, kStackBytes = 0x40000, kStack = kArena + kArenaBytes, kFs = kArena + kArenaBytes + kStackBytes, kEnd = kFs + 0x1000;
constexpr u32 kMadeUp = 0x7E000000, kReturnTo = 0xC0DE;
u64 g_random = 1; int g_bad = 0, g_shown = 0; u32 g_used = 0; const char* g_test = ""; int g_round = 0; u64 g_cases = 0;
struct Range { u32 at, bytes; float share; };
std::vector<Range> g_floats, g_ignored, g_areas; std::set<u32> g_mapped; std::map<u32, Callee> g_callees; std::set<u32> g_through; std::map<u32, u32> g_same; std::map<u32, std::string> g_excused; u32 g_made = 0;
struct Seen { std::vector<u32> words; std::vector<std::pair<int, std::vector<u8>>> blocks; std::vector<bool> isFloat; std::string who; u32 va; };
std::vector<Seen> g_log; bool g_stop = false; const char* g_side = "";
uintptr_t g_hostLow = 0, g_hostHigh = 0;
u64 next() { g_random ^= g_random << 13; g_random ^= g_random >> 7; g_random ^= g_random << 17; return g_random * 0x2545F4914F6CDD1Dull; }
void fault(const char* f, ...) {
    ++g_bad; if (++g_shown > 12) return;
    std::printf("FAIL %s round %d: ", g_test, g_round); va_list a; va_start(a, f); std::vprintf(f, a); va_end(a); std::puts(""); std::fflush(stdout);
}
bool alike(float a, float b, float share) {
    if (std::isnan(a) || std::isnan(b)) return std::isnan(a) && std::isnan(b);
    if (a == b) return true;
    return std::fabs(double(a) - b) <= share * std::max({1e-3, std::fabs(double(a)), std::fabs(double(b))});
}
bool onStack(u32 w) { return (w >= kStack && w < kFs) || (w >= g_hostLow && w < g_hostHigh); }
u64 mix(u64 a) { a = (a ^ (a >> 33)) * 0xFF51AFD7ED558CCDull; a = (a ^ (a >> 33)) * 0xC4CEB9FE1A85EC53ull; return a ^ (a >> 33); }
void answer(Cpu& c, u32 va, const Callee& f) {
    Seen s; s.who = f.name; s.va = va; std::string spec = f.words; std::vector<std::string> t; size_t at = 0;
    while ((at = spec.find_first_not_of(" |", at)) != spec.npos) { const size_t e = std::min(spec.find_first_of(" |", at), spec.size()); t.push_back(spec.substr(at, e - at)); at = e; }
    if (static_cast<int>(t.size()) != 2 + f.stack) { std::printf("the words of %s (\"%s\") are not ecx, edx and %d stack words\n", f.name, f.words, f.stack); std::exit(3); }
    for (size_t i = 0; i < t.size(); ++i) {
        const u32 w = i == 0 ? c.ecx : i == 1 ? c.edx : argument(c, static_cast<int>(i) - 2); const char kind = t[i][0]; const int n = std::atoi(t[i].c_str() + 1);
        if (kind == 'x') { s.words.push_back(0); s.isFloat.push_back(false); continue; }
        if (kind == 'b') { s.words.push_back(w & 0xFF); s.isFloat.push_back(false); continue; }
        if (kind == 'p' || kind == 'q' || kind == 'o') {
            s.words.push_back(onStack(w) ? 0x57ACC : w); s.isFloat.push_back(false);
            if (kind != 'o') { std::vector<u8> b(n); if (w >= 0x10000) memcpy(b.data(), &m8(w), n); s.blocks.push_back({kind == 'q', b}); }
            continue;
        }
        if (kind == 'i' && onStack(w)) { std::printf("%s side: %s word %zu is a stack address: give it as pN, qN or oN\n", g_side, f.name, i); g_stop = true; }
        s.words.push_back(w); s.isFloat.push_back(kind == 'f');
    }
    const u64 h = mix(mix(va) + g_log.size() * 7919 + g_round * 104729ull); g_log.push_back(s);
    Answer r{static_cast<u32>(h), static_cast<double>(static_cast<float>((h >> 32) % 4001) / 1000.0f - 2.0f)};
    if (onStack(r.eax)) r.eax ^= 0x80000000u;                              // made up, it must not look like a pointer to a local
    if (f.gives == Gives::Al && !f.act) r.eax = (r.eax & ~0xFFu) | (h >> 40 & 1);
    if (f.act) f.act(c, r);
    if (!f.logged) g_log.pop_back();
    c.eax = f.gives == Gives::Nothing || f.gives == Gives::Float ? static_cast<u32>(0xEA000000u | (h >> 20 & 0xFFFF)) : f.gives == Gives::Al ? (0xEA0000u | (r.eax & 0xFF)) : r.eax;
    c.ecx = 0xEC000000u | (h >> 12 & 0xFFFF); c.edx = 0xED000000u | (h >> 28 & 0xFFFF);       // nobody may count on them
    if (f.gives == Gives::Float) { c.top = (c.top - 1) & 7; c.st[c.top] = r.st0; }
    c.esp += 4 + (f.pops == Pops::All ? 4 * f.stack : 0);
}
// .data and .bss are 2.6 MB, a case writes to a few words of them: only the pages that were written to since the round began are kept, put back and compared.
// Linux: the pages are read-only at the start of a round and the first write into one marks it (crash() below). Windows: all pages count as written.
constexpr u32 kPage = 4096, kPages = (kDataEnd - kData) / kPage; static_assert(kPages * kPage == kDataEnd - kData);
std::vector<u8> g_clean; std::vector<bool> g_written(kPages, true); std::vector<u32> g_writtenPages;      // the image's own content; which pages, and the same as a list
u8* page(u32 i) { return &m8(kData + i * kPage); }
bool markPage(uintptr_t at) {                                              // a write into the data: true = it may go on
    if (at < kData || at >= kDataEnd || g_written[(at - kData) / kPage]) return false;
    const u32 i = static_cast<u32>(at - kData) / kPage; g_written[i] = true; g_writtenPages.push_back(i);
#if !defined(_WIN32)
    mprotect(page(i), kPage, PROT_READ | PROT_WRITE);
#endif
    return true;
}
void cleanData() {                                                         // the start of a round
    for (u32 i : g_writtenPages) {
        memcpy(page(i), &g_clean[i * kPage], kPage);
#if !defined(_WIN32)
        g_written[i] = false; mprotect(page(i), kPage, PROT_READ);
#endif
    }
#if !defined(_WIN32)
    g_writtenPages.clear();
#endif
}
struct State {
    std::vector<u8> arena; std::map<u32, std::vector<u8>> data; std::vector<std::vector<u8>> areas;        // data: the written pages
    const u8* pageOf(u32 i) const { const auto p = data.find(i); return p == data.end() ? &g_clean[i * kPage] : p->second.data(); }
};
void keep(State& s) {
    s.arena.assign(&m8(kArena), &m8(kArena) + g_used); if (s.data.size() > g_writtenPages.size()) s.data.clear();
    for (auto p = s.data.begin(); p != s.data.end();) p = g_written[p->first] ? std::next(p) : s.data.erase(p);
    for (u32 i : g_writtenPages) s.data[i].assign(page(i), page(i) + kPage);
    s.areas.resize(g_areas.size()); for (size_t i = 0; i < g_areas.size(); ++i) s.areas[i].assign(&m8(g_areas[i].at), &m8(g_areas[i].at) + g_areas[i].bytes);
}
void put(const State& s) {
    memcpy(&m8(kArena), s.arena.data(), s.arena.size()); for (u32 i : g_writtenPages) memcpy(page(i), s.pageOf(i), kPage);
    for (size_t i = 0; i < s.areas.size(); ++i) memcpy(&m8(g_areas[i].at), s.areas[i].data(), s.areas[i].size());
}
void compare(const char* name, const u8* a, const u8* b, u32 at, size_t n) {
    if (!memcmp(a, b, n)) return;
    int shown = 0;
    for (size_t i = 0; i + 4 <= n; i += 4) {
        if (!memcmp(a + i, b + i, 4)) continue;
        const u32 w = at + static_cast<u32>(i); bool ok = false;
        for (const Range& r : g_ignored) ok |= w >= r.at && w < r.at + r.bytes;
        float x, y; memcpy(&x, a + i, 4); memcpy(&y, b + i, 4);
        for (const Range& r : g_floats) if (w >= r.at && w < r.at + r.bytes) ok |= alike(x, y, r.share);
        u32 p, q; memcpy(&p, a + i, 4); memcpy(&q, b + i, 4);
        if (!ok && ++shown <= 4) fault("%s: memory %08X (arena+%X): exe %08X (%g), ours %08X (%g)", name, w, w - kArena, p, x, q, y);
    }
}
void compareStates(const char* name, const State& exe, const State& ours) {
    compare(name, exe.arena.data(), ours.arena.data(), kArena, exe.arena.size());
    for (u32 i : g_writtenPages) compare(name, exe.pageOf(i), ours.pageOf(i), kData + i * kPage, kPage);
    for (size_t i = 0; i < g_areas.size(); ++i) compare(name, exe.areas[i].data(), ours.areas[i].data(), g_areas[i].at, exe.areas[i].size());
}
void compareCalls(const char* name, const std::vector<Seen>& exe, const std::vector<Seen>& ours) {
    for (size_t i = 0; i < std::max(exe.size(), ours.size()); ++i) {
        const Seen *a = i < exe.size() ? &exe[i] : nullptr, *b = i < ours.size() ? &ours[i] : nullptr;
        if (!a || !b || a->va != b->va) { fault("%s: call %zu: exe %s, ours %s", name, i, a ? a->who.c_str() : "none", b ? b->who.c_str() : "none"); break; }
        for (size_t k = 0; k < a->words.size(); ++k) {
            float x, y; memcpy(&x, &a->words[k], 4); memcpy(&y, &b->words[k], 4);
            if (a->words[k] != b->words[k] && !(a->isFloat[k] && alike(x, y, looseness))) fault("%s: call %zu %s, word %zu: exe %08X (%g), ours %08X (%g)", name, i, a->who.c_str(), k, a->words[k], x, b->words[k], y);
        }
        for (size_t k = 0; k < a->blocks.size(); ++k) for (size_t j = 0; j < a->blocks[k].second.size(); j += a->blocks[k].first ? 4 : 1) {
            const u8 *p = a->blocks[k].second.data() + j, *q = b->blocks[k].second.data() + j; float x = 0, y = 0;
            if (a->blocks[k].first) { memcpy(&x, p, 4); memcpy(&y, q, 4); }
            if (a->blocks[k].first ? !alike(x, y, looseness) : *p != *q) { fault("%s: call %zu %s, pointed block %zu byte %zu: exe %02X (%g), ours %02X (%g)", name, i, a->who.c_str(), k, j, *p, x, *q, y); break; }
        }
    }
}
x32::Fn lifted(u32 va) { for (int i = 0; i < twin_lift_count; ++i) if (twin_lifts[i].va == va) return twin_lifts[i].fn; return nullptr; }
}  // namespace
u32 number(u32 below) { return below ? static_cast<u32>(next() % below) : 0; }
float real(float low, float high) { return low + (high - low) * static_cast<float>(next() >> 40) / 16777216.0f; }
bool chance(float share) { return real(0, 1) < share; }
u32 bits(float v) { u32 w; memcpy(&w, &v, 4); return w; }
u32 arena(u32 bytes) { const u32 at = kArena + g_used; g_used += (bytes + 31) & ~15u; if (g_used > kArenaBytes) { std::puts("the arena is full"); std::exit(3); } return at; }
void fill(u32 address, u32 bytes) { for (u32 i = 0; i < bytes; ++i) m8(address + i) = static_cast<u8>(next()); }
u32 table(std::initializer_list<u32> f) { const u32 at = arena(4 * static_cast<u32>(f.size())); u32 i = 0; for (u32 v : f) m32(at + 4 * i++) = v; return at; }
// what the exe's function takes from the stack itself (its ret); -1 = not in the table. A stand-in of another shape hides a wrong call of ours: our calls put esp back themselves
// (24.12: both zeros of geometry(model, 0) and part(mesh, 0) given to the first; the test said the same, the game read a chance word)
struct Taken { u32 address; u16 bytes; };
const Taken kTaken[] = {
#include "../../../tests/argcount/argcount.inc"
};
int takenBy(u32 va) { const auto e = std::lower_bound(std::begin(kTaken), std::end(kTaken), va, [](const Taken& a, u32 b) { return a.address < b; }); return e != std::end(kTaken) && e->address == va ? e->bytes : -1; }
void callee(u32 va, Callee f) {
    const int taken = takenBy(va), said = f.pops == Pops::All ? 4 * f.stack : 0;
    if (static std::set<u32> told; taken >= 0 && taken != said && told.insert(va).second) { std::printf("FAIL callee(%06X, \"%s\"): the test says %d stack words taken by it, the exe's function takes %d\n", va, f.name, said / 4, taken / 4); ++g_bad; }
    g_callees[va] = std::move(f);
}
// every call of our C++ (x32::call_check): as many words as the function takes
void countWords(unsigned va, unsigned, int words) {
    const auto f = g_callees.find(va); const int wanted = f != g_callees.end() ? f->second.stack : g_through.count(va) && takenBy(va) > 0 ? takenBy(va) / 4 : words;
    if (f != g_callees.end() && f->second.pops == Pops::None) return;      // the caller takes them away: some take more or fewer by their text (log)
    if (words != wanted && !x32::spare_word_is_known(va, words)) fault("ours gives %06X %s %d stack words, it takes %d", va, f != g_callees.end() ? f->second.name : "", words, wanted);
}
u32 madeUp(Callee f) { const u32 va = kMadeUp + 16 * ++g_made; g_callees[va] = std::move(f); return va; }
void through(u32 va) { if (!lifted(va)) { std::printf("through(%06X): put it into the lifted: line\n", va); std::exit(3); } g_through.insert(va); }
float looseness = 1e-5f;
void floats(u32 a, u32 n, float share) { g_floats.push_back({a, 4 * n, share < 0 ? looseness : share}); }
void ignore(u32 a, u32 n) { g_ignored.push_back({a, n, 0}); }
void unreached(u32 label, const char* why) { g_excused[label] = why; }
void sameAs(u32 va, u32 other) { g_same[va] = other; }
static Test* g_tests;
Test::Test(const char* n, void (*r)()) : name(n), run(r), next(g_tests) { g_tests = this; }
bool both(const Function& f, u32 ecx, u32 edx, std::initializer_list<u32> stack) {
    if (static_cast<int>(stack.size()) != f.stack) { std::printf("%s takes %d stack words\n", f.name, f.stack); std::exit(3); }
    const x32::Fn exe = lifted(f.va); const auto row = x32::rows().find(f.va); const int before = g_bad;
    if (!exe || row == x32::rows().end()) { std::printf("%06X %s: %s\n", f.va, f.name, exe ? "no row in our modules" : "no lifted body: put it into the lifted: line"); std::exit(3); }
    static State start, after[2]; keep(start); ++g_cases;
    for (const u16 cw : {u16(0x007F), u16(0x027F)}) {
        std::vector<Seen> log[2]; u32 eax[2] = {}, high[2] = {}; double st0[2] = {};
        for (int side = 0; side < 2; ++side) {
            put(start); g_side = side ? "our" : "the exe's"; g_log.clear(); g_stop = false; memset(&m8(kStack), 0xCC, kStackBytes); x32::g_fs = kFs; m32(kFs) = 0xFFFFFFFFu;
            Cpu& c = x32::g_cpu; memset(static_cast<void*>(&c), 0, sizeof c); c.df = 1; c.cw = cw; c.esp = kStack + kStackBytes - 0x1000;
            u32 at = c.esp; m32(at) = kReturnTo; for (u32 w : stack) m32(at += 4) = w;
            c.eax = 0xA0A0A0A0; c.ecx = ecx; c.edx = edx; c.ebx = 0xB0B0B0B0; c.ebp = 0xB1B1B1B1; c.esi = 0xB2B2B2B2; c.edi = 0xB3B3B3B3;
            const u32 esp = c.esp + 4 + (f.pops == Pops::All ? 4 * f.stack : 0);
            (side ? row->second->fn : exe)(c);
            if (g_stop) { ++g_bad; return false; }
            if (c.esp != esp) fault("%s: %s side left esp %+d", f.name, g_side, s32(c.esp - esp));
            if (c.ebx != 0xB0B0B0B0 || c.ebp != 0xB1B1B1B1 || c.esi != 0xB2B2B2B2 || c.edi != 0xB3B3B3B3) fault("%s: %s side lost ebx/ebp/esi/edi", f.name, g_side);
            if (m32(kFs) != 0xFFFFFFFFu) fault("%s: %s side left the exception list", f.name, g_side);
            if (c.top != (f.gives == Gives::Float ? 7u : 0u)) fault("%s: %s side left x87 top %u", f.name, g_side, c.top);
            eax[side] = c.eax; high[side] = c.edx; st0[side] = c.st[c.top & 7]; log[side] = g_log; keep(after[side]);
        }
        if ((f.gives == Gives::Eax || f.gives == Gives::EdxEax) && eax[0] != eax[1]) fault("%s: eax: exe %08X, ours %08X", f.name, eax[0], eax[1]);
        if (f.gives == Gives::EdxEax && high[0] != high[1]) fault("%s: edx: exe %08X, ours %08X", f.name, high[0], high[1]);
        if (f.gives == Gives::Al && (eax[0] ^ eax[1]) & 0xFF) fault("%s: al: exe %02X, ours %02X", f.name, eax[0] & 0xFF, eax[1] & 0xFF);
        if (f.gives == Gives::Float && !alike(float(st0[0]), float(st0[1]), looseness)) fault("%s: result: exe %g, ours %g", f.name, st0[0], st0[1]);
        compareCalls(f.name, log[0], log[1]);
        compareStates(f.name, after[0], after[1]);
    }
    put(start); return g_bad == before;
}
bool bothInTurn(const char* name, const std::function<void(const Step&)>& script) {
    static State start, after[2]; const int before = g_bad; keep(start); ++g_cases;
    for (const u16 cw : {u16(0x007F), u16(0x027F)}) {
        std::vector<Seen> log[2]; std::vector<u32> results[2];
        for (int side = 0; side < 2; ++side) {
            put(start); g_side = side ? "our" : "the exe's"; g_log.clear(); g_stop = false; memset(&m8(kStack), 0xCC, kStackBytes); x32::g_fs = kFs; m32(kFs) = 0xFFFFFFFFu;
            Cpu& c = x32::g_cpu; memset(static_cast<void*>(&c), 0, sizeof c); c.df = 1; c.cw = cw; c.esp = kStack + kStackBytes - 0x1000; int steps = 0;
            script([&](const Function& f, u32 ecx, std::initializer_list<u32> stack) {
                const x32::Fn exe = lifted(f.va); const auto row = x32::rows().find(f.va);
                if (!exe || row == x32::rows().end() || static_cast<int>(stack.size()) != f.stack) { std::printf("%06X %s: no lifted body, no row or not %d stack words\n", f.va, f.name, f.stack); std::exit(3); }
                const u32 top = c.esp; c.esp -= 4 + 4 * f.stack; u32 at = c.esp; m32(at) = kReturnTo; for (u32 w : stack) m32(at += 4) = w;
                const u32 esp = c.esp + 4 + (f.pops == Pops::All ? 4 * f.stack : 0);
                c.eax = 0xA0A0A0A0; c.ecx = ecx; c.edx = 0; c.ebx = 0xB0B0B0B0; c.ebp = 0xB1B1B1B1; c.esi = 0xB2B2B2B2; c.edi = 0xB3B3B3B3;
                (side ? row->second->fn : exe)(c); ++steps;
                if (c.esp != esp) fault("%s step %d %s: %s side left esp %+d", name, steps, f.name, g_side, s32(c.esp - esp));
                if (c.ebx != 0xB0B0B0B0 || c.ebp != 0xB1B1B1B1 || c.esi != 0xB2B2B2B2 || c.edi != 0xB3B3B3B3) fault("%s step %d %s: %s side lost ebx/ebp/esi/edi", name, steps, f.name, g_side);
                c.esp = top; results[side].push_back(f.gives == Gives::Eax ? c.eax : f.gives == Gives::Al ? c.eax & 0xFF : 0); return results[side].back();
            });
            if (g_stop) { ++g_bad; return false; }
            log[side] = std::move(g_log); g_log.clear(); keep(after[side]);
        }
        for (size_t i = 0; i < std::max(results[0].size(), results[1].size()); ++i) {
            const u32 a = i < results[0].size() ? results[0][i] : 0, b = i < results[1].size() ? results[1][i] : 0;
            if (a != b) { fault("%s step %zu: eax: exe %08X, ours %08X", name, i + 1, a, b); break; }
        }
        compareCalls(name, log[0], log[1]);
        compareStates(name, after[0], after[1]);
    }
    put(start); return g_bad == before;
}
}  // namespace twin
namespace x32 {
void call(Cpu& c, u32 va) {
    using namespace twin;
    if (const auto same = g_same.find(va); same != g_same.end()) va = same->second;
    if (g_through.count(va)) { lifted(va)(c); return; }
    const auto i = g_callees.find(va); if (i != g_callees.end()) { answer(c, va, i->second); return; }
    std::printf("FAIL %s round %d: %s side calls %08X (from %08X), which the test does not know\n", g_test, g_round, g_side, va, m32(c.esp)); std::exit(1);
}
Fn find(u32 va) { return twin::lifted(va); }
void trap(Cpu&, u32 va) { std::printf("the lifter does not know the instruction at %08X\n", va); std::exit(3); }
}  // namespace x32
using namespace twin;
#if defined(_WIN32)
static DWORD g_thread;                                                     // the one that runs the test
static LONG CALLBACK crash(EXCEPTION_POINTERS* e) {
    const EXCEPTION_RECORD* r = e->ExceptionRecord; const bool divide = r->ExceptionCode == EXCEPTION_INT_DIVIDE_BY_ZERO; if (r->ExceptionCode != EXCEPTION_ACCESS_VIOLATION && !divide) return EXCEPTION_CONTINUE_SEARCH;
    char name[MAX_PATH] = "no module"; HMODULE m = nullptr;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, static_cast<const char*>(r->ExceptionAddress), &m)) GetModuleFileNameA(m, name, MAX_PATH);
    // neither side starts threads. Another program can put one into every process of the PC (an overlay); it faults here when its DLL is gone again (24.12)
    if (!m && GetCurrentThreadId() != g_thread) { std::printf("note: a thread that another program put into this process ran into %p, where no module is: ended\n", r->ExceptionAddress); std::fflush(stdout); ExitThread(0); }
    if (divide) { std::printf("FAIL %s round %d: %s side divides by 0; code at %p (%s)\n", g_test, g_round, g_side, r->ExceptionAddress, name); std::fflush(stdout); ExitProcess(1); }
    std::printf("FAIL %s round %d: %s side %s %llX; code at %p (%s+%llX)%s\n", g_test, g_round, g_side, r->ExceptionInformation[0] == 8 ? "runs into" : r->ExceptionInformation[0] ? "writes to" : "reads", (unsigned long long)r->ExceptionInformation[1],
                r->ExceptionAddress, name, m ? static_cast<const char*>(r->ExceptionAddress) - reinterpret_cast<const char*>(m) : 0ll, GetCurrentThreadId() == g_thread ? "" : ", in ANOTHER THREAD of this process"); std::fflush(stdout); ExitProcess(1);
}
#else
static void crash(int, siginfo_t* i, void*) { if (markPage(reinterpret_cast<uintptr_t>(i->si_addr))) return; std::printf("FAIL %s round %d: %s side touches %p\n", g_test, g_round, g_side, i->si_addr); std::fflush(stdout); _exit(1); }
#endif
#include "../twin_memory.h"
u32 twin::bigArea(u32 at, u32 bytes) {
    if (g_mapped.insert(at).second && !take(at, bytes)) { std::printf("bigArea(%08X): the addresses are taken\n", at); std::exit(77); }
    memset(&m8(at), 0, bytes); g_areas.push_back({at, bytes, 0}); return at;
}
static bool firstOnly() { return std::getenv("TWIN_FIRST") != nullptr; }    // run.py --plant: one wrong case is enough
static int run(const char* imagePath, int rounds, u64 seed, const char* only) {
    limits(); x32::call_check = countWords; FILE* f = std::fopen(imagePath, "rb"); if (!f) { std::printf("no image %s\n", imagePath); return 3; }
    std::vector<u8> image; std::fseek(f, 0, SEEK_END); image.resize(std::ftell(f)); std::rewind(f); if (std::fread(image.data(), 1, image.size(), f) != image.size()) return 3; std::fclose(f);
    const auto word = [&](size_t at) { u32 w; memcpy(&w, &image[at], 4); return w; };
    const u32 pe = word(0x3C); u32 sections = word(pe + 6) & 0xFFFF, first = pe + 24 + (word(pe + 20) & 0xFFFF);
    for (u32 i = 0; i < sections; ++i) { const u32 h = first + 40 * i, bytes = std::min(word(h + 8), word(h + 16)), to = kImage + word(h + 12); if (to + bytes <= kImageEnd) memcpy(&m8(to), &image[word(h + 20)], bytes); }
    std::vector<Test*> all; for (Test* t = g_tests; t; t = t->next) all.insert(all.begin(), t);
    g_clean.assign(&m8(kData), &m8(kData) + (kDataEnd - kData)); for (u32 i = 0; i < kPages; ++i) g_writtenPages.push_back(i);
    for (Test* t : all) {
        if (*only && std::string(only) != t->name) continue;
        g_test = t->name; g_random = seed * 0x9E3779B97F4A7C15ull + 1; g_cases = 0; g_shown = 0; const int before = g_bad;
        for (g_round = 0; g_round < rounds; ++g_round) {
            memset(&m8(kArena), 0, kArenaBytes); cleanData();
            g_used = 0; g_callees.clear(); g_through.clear(); g_same.clear(); g_floats.clear(); g_ignored.clear(); g_areas.clear(); g_made = 0; t->run();
            if (g_bad - before > (firstOnly() ? 0 : 40)) break;
        }
        std::printf("%-44s %8llu cases %s\n", t->name, (unsigned long long)g_cases, g_bad == before ? "equal" : "DIFFERENT"); std::fflush(stdout);
        if (g_bad && firstOnly()) return 1;
    }
    int missed = 0;
    if (!*only) for (int i = 0; i < twin_mark_count; ++i) if (!twin_marks[i].seen && !g_excused.count(twin_marks[i].label)) { ++missed; if (missed <= 40) std::printf("FAIL branch not reached: %s%08X\n", twin_marks[i].fall ? "the branch to it was always taken: " : "", twin_marks[i].label); }
    int seen = 0; for (int i = 0; i < twin_mark_count; ++i) seen += twin_marks[i].seen;
    std::printf("branches of the translation: %d of %d reached, %zu excused\n", seen, twin_mark_count, g_excused.size());
    for (const auto& [label, why] : g_excused) std::printf("  excused %08X: %s\n", label, why.c_str());
    std::printf("TWIN %s\n", g_bad || missed ? "FAILED" : "PASS"); return g_bad || missed ? 1 : 0;
}
int main(int n, char** v) {
    if (!take(kImage, kImageEnd - kImage) || !take(kArena, kEnd - kArena)) { std::puts("BUSY the game's addresses are taken in this process"); return 77; }
#if defined(_WIN32)
    g_thread = GetCurrentThreadId(); AddVectoredExceptionHandler(1, crash); return run(v[1], std::atoi(v[2]), std::strtoull(v[3], nullptr, 10), n > 4 ? v[4] : "");
#else
    // our C++ hands addresses of its locals to the game: its stack must lie below 4 GB
    constexpr u32 kHost = 0x50000000, kHostBytes = 0x800000; if (!take(kHost, kHostBytes)) return 77; g_hostLow = kHost; g_hostHigh = kHost + kHostBytes;
    static struct sigaction a; a.sa_sigaction = crash; a.sa_flags = SA_SIGINFO; sigaction(SIGSEGV, &a, nullptr); sigaction(SIGFPE, &a, nullptr);
    static struct Args { int n; char** v; int r; } args{n, v, 0}; pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstack(&at, reinterpret_cast<void*>(uintptr_t(kHost)), kHostBytes); pthread_t t;
    if (pthread_create(&t, &at, [](void* p) -> void* { auto* q = static_cast<Args*>(p); q->r = run(q->v[1], std::atoi(q->v[2]), std::strtoull(q->v[3], nullptr, 10), q->n > 4 ? q->v[4] : ""); return nullptr; }, &args)) return 3;
    pthread_join(t, nullptr); return args.r;
#endif
}
