// world.cpp - see world.h.
#include "world.h"
#include "../../call_check.h"
#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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
struct TwinMark { x32::u32 label; int fall; x32::u32 owner; bool seen; }; extern TwinMark twin_marks[]; extern const int twin_mark_count;
#include "../twin_rows.h"
namespace x32 {
__declspec(thread) u32 g_fs = 0;
double slow_add(double a, double b) { return a + b; } double slow_mul(double a, double b) { return a * b; }              // no function here works at 24 bits
double slow_div(double a, double b) { return a / b; } double slow_sqrt(double a) { return std::sqrt(a); }
void glog(const char* f, ...) { va_list a; va_start(a, f); std::vprintf(f, a); va_end(a); std::puts(""); }
Rep::Rep(u32 v, const char* m, const char* n, Fn f) : va(v), module(m), name(n), fn(f), next(nullptr) {}
bool rep_own(Rep* r) { rows()[r->va] = r; return true; }
bool rep_on(const char*, u32) { return true; }
static Cpu g_cpu;
Cpu* cur() { return &g_cpu; }
void run_resume(Cpu& c, u32 owner, void (*body)(Cpu&, u32)) {                                 // runtime/rt.cpp
    const u32 esp0 = c.esp; u32 va = 0;
    for (;;) try { body(c, va); return; } catch (const Resume& r) { if (r.owner != owner || r.frame > esp0) throw; va = r.va; }
}
}  // namespace x32
namespace crt_twin {
Windows windows;
namespace {
constexpr u32 kImage = 0x400000, kImageEnd = 0x1261000, kDataPart[2][2] = {{0xE15000, 0xE17000}, {0x109D000, 0x10A0000}};      // the library's own data; nobody may write to the rest of .data (0xE08000..): see protect()
constexpr u32 kArena = 0x30000000, kArenaBytes = 0x40000, kHeap = kArena + kArenaBytes, kHeapBytes = 0xC0000, kStack = kHeap + kHeapBytes, kStackBytes = 0x40000;
constexpr u32 kFs = kStack + kStackBytes, kEnd = kFs + 0x1000, kFake = 0x7E000000, kReturnTo = 0xC0DE, kNoFrame = 0xFFFFFFFF, kFilled = 0x8000;
struct Stub { const char* name; int words; Pops pops; std::function<u32(Call&)> answer; bool quiet; };
struct Seen { std::string name; std::vector<u32> words; };
struct Thrown {};
struct Range { u32 at, bytes; };
u64 g_random = 1; int g_bad = 0, g_shown = 0, g_round = 0, g_side = 0; u32 g_used = 0, g_reserve = 0, g_made = 0; const char *g_test = "", *g_function = ""; u64 g_cases = 0; u32 g_calls = 0; bool g_threw = false, g_ended = false;
std::map<u32, Stub> g_stubs; std::map<u32, std::string> g_excused; std::vector<Range> g_ignored; std::vector<Seen> g_log; uintptr_t g_hostLow = 0, g_hostHigh = 0;
u64 next() { g_random ^= g_random << 13; g_random ^= g_random >> 7; g_random ^= g_random << 17; return g_random * 0x2545F4914F6CDD1Dull; }
void fault(const char* f, ...) {
    ++g_bad; if (++g_shown > 12) return;
    std::printf("FAIL %s round %d: ", g_test, g_round); va_list a; va_start(a, f); std::vprintf(f, a); va_end(a); std::puts(""); std::fflush(stdout);
    static const bool first = std::getenv("TWIN_FIRST") != nullptr; if (first) std::_Exit(1);      // a planted fault: caught is caught
}
bool onStack(u32 w) { return (w >= kStack && w < kFs) || (w >= g_hostLow && w < g_hostHigh); }
x32::Fn lifted(u32 va) { for (int i = 0; i < twin_lift_count; ++i) if (twin_lifts[i].va == va) return twin_lifts[i].fn; return nullptr; }
struct State { std::vector<u8> arena, heap, data[2]; Windows w; };
u32 heapUsed() { return std::max<u32>(windows.heapAt, 16); }
void keep(State& s) { s.arena.assign(&m8(kArena), &m8(kArena) + g_used); s.heap.assign(&m8(kHeap), &m8(kHeap) + heapUsed()); for (int i = 0; i < 2; ++i) s.data[i].assign(&m8(kDataPart[i][0]), &m8(kDataPart[i][0]) + (kDataPart[i][1] - kDataPart[i][0])); s.w = windows; }
void put(const State& s) {
    const u32 used = std::max<u32>(heapUsed(), static_cast<u32>(s.heap.size())); std::memset(&m8(kHeap), 0, used);
    std::memcpy(&m8(kArena), s.arena.data(), s.arena.size()); std::memcpy(&m8(kHeap), s.heap.data(), s.heap.size()); for (int i = 0; i < 2; ++i) std::memcpy(&m8(kDataPart[i][0]), s.data[i].data(), s.data[i].size()); windows = s.w;
}
void same(const char* name, const std::vector<u8>& a, const std::vector<u8>& b, u32 at) {
    if (a.size() != b.size()) { fault("%s: %08X..: the exe used %zu bytes, we %zu", name, at, a.size(), b.size()); return; }
    if (a == b) return;
    int shown = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i] == b[i]) continue;
        const u32 w = at + static_cast<u32>(i);
        if (std::any_of(g_ignored.begin(), g_ignored.end(), [w](const Range& r) { return w >= r.at && w < r.at + r.bytes; })) continue;
        if (++shown <= 4) fault("%s: byte %08X: exe %02X, ours %02X", name, w, a[i], b[i]);
    }
}
// ---- the small Windows
constexpr u32 kFailed = 0xFFFFFFFF;
bool fails(const char* name) {
    const auto i = windows.failures.find(name); if (i == windows.failures.end()) return false;
    bool now = false; std::vector<u32> left; for (u32 n : i->second) if (n == 0) now = true; else left.push_back(n - 1);
    if (left.empty()) windows.failures.erase(i); else i->second = left; return now;
}
std::string textAt(u32 at) { return at ? std::string(reinterpret_cast<const char*>(&m8(at))) : std::string(); }
u32 heapTake(u32 bytes, bool zero) {
    if (fails("memory")) return 0;
    const u32 at = kHeap + windows.heapAt, room = (bytes + 31) & ~15u; if (bytes > kHeapBytes || windows.heapAt + room > kHeapBytes) return 0;
    windows.heapAt += room; std::memset(&m8(at), zero ? 0 : 0xCD, bytes); windows.heap[at] = bytes; return at;
}
void heapGive(u32 at) {
    const auto i = windows.heap.find(at); if (i == windows.heap.end()) { fault("%s side frees %08X, which is no block", g_side ? "our" : "the exe's", at); return; }
    std::memset(&m8(at), 0xDD, i->second); windows.heap.erase(i);
}
bool isLead(u32 page, u8 c) { return page == 932 && ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)); }
u16 upperOf(u16 c, bool up) { if (up) return (c >= 'a' && c <= 'z') || (c >= 0xE0 && c <= 0xFE && c != 0xF7) ? c - 32 : c; return (c >= 'A' && c <= 'Z') || (c >= 0xC0 && c <= 0xDE && c != 0xD7) ? c + 32 : c; }
u16 kindOfWide(u16 c) { return static_cast<u16>((upperOf(c, false) != c ? 1 : 0) | (upperOf(c, true) != c ? 2 : 0) | (c >= '0' && c <= '9' ? 4 : 0) | (c == ' ' ? 8 : 0) | (c > 32 && c < 256 ? 0x200 : 0)); }
std::vector<u16> widen(u32 page, const u8* p, s32 n, bool strict, bool& bad) {
    std::vector<u16> out; bad = false;
    for (s32 i = 0; i < n; ++i) {
        const u8 c = p[i];
        if (page == 65001 && c >= 0x80) {
            const int more = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0; u32 v = more == 3 ? c & 7 : more == 2 ? c & 15 : c & 31;
            if (!more || i + more >= n) { bad = true; out.push_back(0xFFFD); continue; }
            for (int k = 1; k <= more; ++k) v = v << 6 | (p[i + k] & 63);
            i += more; if (v > 0xFFFF) { out.push_back(static_cast<u16>(0xD7C0 + (v >> 10))); out.push_back(static_cast<u16>(0xDC00 | (v & 1023))); } else out.push_back(static_cast<u16>(v));
        } else if (isLead(page, c) && i + 1 < n) { out.push_back(static_cast<u16>(0x3000 + (c - 0x81) * 256 + p[i + 1])); ++i; }
        else { if (isLead(page, c)) bad = true; out.push_back(c); }
    }
    if (!strict) bad = false;
    return out;
}
s32 lengthOf(const u8* p, s32 n) { return n >= 0 ? n : static_cast<s32>(std::strlen(reinterpret_cast<const char*>(p))) + 1; }
u32 bad(u32 error, u32 answer) { windows.lastError = error; return answer; }
u32 import(u32 slot, const char* name, int words, std::function<u32(Call&)> f, bool quiet = false) { const u32 va = m32(slot); g_stubs[va] = {name, words, Pops::All, std::move(f), quiet}; return va; }
u32 fake(const char* name, int words, std::function<u32(Call&)> f, bool quiet = false) { const u32 va = kFake + 0x8000 + 16 * ++g_made; g_stubs[va] = {name, words, Pops::All, std::move(f), quiet}; return va; }
void startWindows() {
    windows = {};
    u32 slot = 0;
    for (u32 s = 0xCE2000; s < 0xCE2A00; s += 4) m32(s) = kFake + 16 * ++slot;               // every import has an address of its own
    import(0xCE2218, "Enter", 1, [](Call&) { return 0u; });
    import(0xCE2210, "Leave", 1, [](Call&) { return 0u; });
    import(0xCE220C, "InitializeCriticalSection", 1, [](Call&) { return 0u; });
    import(0xCE2214, "DeleteCriticalSection", 1, [](Call&) { return 0u; });
    import(0xCE2230, "Sleep", 1, [](Call&) { return 0u; });
    import(0xCE2258, "GetLastError", 0, [](Call&) { return windows.lastError; }, true);
    import(0xCE22BC, "SetLastError", 1, [](Call& k) { return bad(k.word(0), 0); }, true);
    import(0xCE223C, "GetCurrentThreadId", 0, [](Call&) { return 0x1234u; });
    import(0xCE221C, "Increment", 1, [](Call& k) { return ++m32(k.word(0)); });
    import(0xCE2220, "Decrement", 1, [](Call& k) { return --m32(k.word(0)); });
    import(0xCE20E8, "GetProcessHeap", 0, [](Call&) { return 0x4EA9u; });
    import(0xCE20F8, "HeapAlloc", 3, [](Call& k) { return heapTake(k.word(2), (k.word(1) & 8) != 0); });
    import(0xCE20FC, "HeapFree", 3, [](Call& k) { heapGive(k.word(2)); return 1u; });
    import(0xCE20A8, "HeapSize", 3, [](Call& k) { const auto i = windows.heap.find(k.word(2)); return i == windows.heap.end() ? kFailed : i->second; });
    // files
    import(0xCE2260, "CreateFile", 7, [](Call& k) -> u32 {
        const std::string name = textAt(k.word(0)); const u32 access = k.word(1), how = k.word(4); auto i = windows.files.find(name);
        if (fails("CreateFile")) return bad(32, kFailed);
        if (i != windows.files.end() && i->second.readOnly && (access & 0xC0000000) != 0x80000000) return bad(5, kFailed);
        if (name == "WRITEONLY" && (access & 0x80000000)) return bad(5, kFailed);
        if ((how == 3 || how == 5) && i == windows.files.end()) return bad(2, kFailed);
        if (how == 1 && i != windows.files.end()) return bad(80, kFailed);
        File& f = windows.files[name]; if (how == 2 || how == 5) f.bytes.clear();
        const u32 h = windows.nextHandle += 4; windows.open[h] = {name, 0, access, name == "CON" ? 2u : name == "PIPE" ? 3u : 1u}; return h; });
    import(0xCE225C, "CloseHandle", 1, [](Call& k) -> u32 { if (fails("CloseHandle") || !windows.open.erase(k.word(0))) return bad(6, 0); return 1; });
    import(0xCE2094, "GetFileType", 1, [](Call& k) -> u32 { if (fails("GetFileType")) return bad(chance(0.5) ? 6 : 0, 0); const auto i = windows.open.find(k.word(0)); return i == windows.open.end() ? bad(6, 0) : i->second.type; });
    import(0xCE2208, "ReadFile", 5, [](Call& k) -> u32 {
        m32(k.word(3)) = 0; const auto i = windows.open.find(k.word(0)); if (i == windows.open.end()) return bad(6, 0);
        if (fails("ReadFile")) return bad(23, 0); if (fails("ReadDenied")) return bad(5, 0); if (fails("ReadBroken")) return bad(109, 0); if (fails("ReadNoError")) return bad(0, 0);
        if (!(i->second.access & 0x80000000)) return bad(5, 0);
        const std::vector<u8>& b = windows.files[i->second.name].bytes; u32 n = k.word(2); const u32 have = i->second.at < b.size() ? static_cast<u32>(b.size()) - i->second.at : 0;
        if (n <= 2 && onStack(k.word(1))) std::memset(&m8(k.word(1)), 0, n);                  // half a UTF-16 unit at the end of a file: the exe would go on with a byte of its stack
        if (fails("ReadShort")) n = std::max<u32>(1, n / 2);
        n = std::min(n, have); if (n) std::memcpy(&m8(k.word(1)), &b[i->second.at], n); i->second.at += n; m32(k.word(3)) = fails("ReadTooMuch") ? k.word(2) + 1 : n; return 1; });
    import(0xCE2074, "SetFilePointer", 4, [](Call& k) -> u32 {
        if (fails("SetFilePointer")) return bad(6, kFailed); const auto i = windows.open.find(k.word(0)); if (i == windows.open.end()) return bad(6, kFailed);
        const long long high = k.word(2) ? static_cast<long long>(static_cast<s32>(m32(k.word(2)))) : (static_cast<s32>(k.word(1)) < 0 ? -1 : 0);
        const long long from = k.word(3) == 0 ? 0 : k.word(3) == 1 ? i->second.at : static_cast<long long>(windows.files[i->second.name].bytes.size());
        const long long to = from + static_cast<long long>(static_cast<u64>(high) << 32 | k.word(1));
        if (to < 0) return bad(131, kFailed); i->second.at = static_cast<u32>(to); if (k.word(2)) m32(k.word(2)) = static_cast<u32>(to >> 32); windows.lastError = 0; return static_cast<u32>(to); });
    import(0xCE21A8, "SetStdHandle", 2, [](Call&) { return 1u; });
    import(0xCE2098, "SetHandleCount", 1, [](Call& k) { return k.word(0); });
    // thread slots, modules
    import(0xCE20B8, "TlsAlloc", 0, [](Call&) -> u32 { if (fails("TlsAlloc")) return kFailed; windows.slots.push_back(0); return static_cast<u32>(windows.slots.size()) - 1; });
    import(0xCE20BC, "TlsGetValue", 1, [](Call& k) { windows.lastError = 0; return k.word(0) < windows.slots.size() ? windows.slots[k.word(0)] : 0u; }, true);
    import(0xCE20B4, "TlsSetValue", 2, [](Call& k) -> u32 { if (fails("TlsSetValue") || k.word(0) >= windows.slots.size()) return 0; windows.slots[k.word(0)] = k.word(1); return 1; });
    import(0xCE20B0, "TlsFree", 1, [](Call& k) -> u32 { if (k.word(0) < windows.slots.size()) windows.slots[k.word(0)] = 0; return 1; });
    static u32 flsAlloc, flsGet, flsSet, flsFree, encode, decode, hasFeature; g_made = 0;
    flsAlloc = fake("FlsAlloc", 1, [](Call&) -> u32 { if (fails("FlsAlloc")) return kFailed; windows.fiberSlots.push_back(0); return static_cast<u32>(windows.fiberSlots.size()) - 1; });
    flsGet = fake("FlsGetValue", 1, [](Call& k) { windows.lastError = 0; return k.word(0) < windows.fiberSlots.size() ? windows.fiberSlots[k.word(0)] : 0u; }, true);
    flsSet = fake("FlsSetValue", 2, [](Call& k) -> u32 { if (fails("FlsSetValue") || k.word(0) >= windows.fiberSlots.size()) return 0; windows.fiberSlots[k.word(0)] = k.word(1); return 1; });
    flsFree = fake("FlsFree", 1, [](Call&) { return 1u; });
    encode = fake("EncodePointer", 1, [](Call& k) { return k.word(0) ^ 0x5A5A5A5A; }); decode = fake("DecodePointer", 1, [](Call& k) { return k.word(0) ^ 0x5A5A5A5A; });
    hasFeature = fake("IsProcessorFeaturePresent", 1, [](Call& k) { return k.word(0) == 0 ? 0u : 1u; });
    import(0xCE215C, "GetModuleHandle", 1, [](Call& k) { return !windows.kernel || fails("GetModuleHandle") ? 0u : k.word(0) ? 0x75000000u : 0x400000u; });
    import(0xCE20F4, "GetProcAddress", 2, [](Call& k) -> u32 {
        const std::string n = textAt(k.word(1)); if (fails("GetProcAddress")) return 0;
        if (n == "IsProcessorFeaturePresent") return hasFeature; if (n == "EncodePointer") return windows.encodes ? encode : 0; if (n == "DecodePointer") return windows.encodes ? decode : 0;
        if (!windows.fibers) return 0; return n == "FlsAlloc" ? flsAlloc : n == "FlsGetValue" ? flsGet : n == "FlsSetValue" ? flsSet : n == "FlsFree" ? flsFree : 0; });
    // code pages: 1252 (as Latin-1), 932 (lead bytes), 65001
    import(0xCE20A0, "GetOEMCP", 0, [](Call&) { return windows.oem; }); import(0xCE20A4, "GetACP", 0, [](Call&) { return windows.ansi; });
    import(0xCE209C, "IsValidCodePage", 1, [](Call& k) { return k.word(0) == 7 || (k.word(0) && fails("IsValidCodePage")) ? 0u : 1u; });
    import(0xCE20C0, "GetCPInfo", 2, [](Call& k) -> u32 {
        if (fails("GetCPInfo")) return bad(87, 0); u8* p = &m8(k.word(1)); std::memset(p, 0, 20); const u32 page = k.word(0); const bool two = page == 932 || page == 1361 || page == 10001; m32(k.word(1)) = two ? 2 : 1; p[4] = '?';
        if (page == 932) { p[6] = 0x81; p[7] = 0x9F; p[8] = 0xE0; p[9] = 0xFC; } if (page == 1361 || (page == 10001 && chance(0.8))) { p[6] = 0x84; p[7] = 0xD3; p[8] = 0xF9; p[9] = 0xE0; } return 1; });
    import(0xCE2268, "MultiByteToWideChar", 6, [](Call& k) -> u32 {
        if (fails("MultiByteToWideChar")) return bad(1113, 0); bool wrong; const u8* p = &m8(k.word(2)); const auto v = widen(k.word(0), p, lengthOf(p, static_cast<s32>(k.word(3))), (k.word(1) & 8) != 0, wrong);
        if (wrong) return bad(1113, 0); if (!k.word(5)) return static_cast<u32>(v.size()); if (v.size() > k.word(5)) return bad(122, 0); std::memcpy(&m8(k.word(4)), v.data(), v.size() * 2); return static_cast<u32>(v.size()); });
    import(0xCE2240, "WideCharToMultiByte", 8, [](Call& k) -> u32 {
        if (fails("WideCharToMultiByte")) return bad(1113, 0); std::vector<u8> out; const u16* p = &m16(k.word(2)); s32 n = static_cast<s32>(k.word(3)); if (n < 0) { n = 0; while (p[n++]) {} }
        for (s32 i = 0; i < n; ++i) if (k.word(0) == 932 && p[i] >= 0x3000) { out.push_back(static_cast<u8>(0x81 + (p[i] - 0x3000) / 256)); out.push_back(static_cast<u8>(p[i])); } else out.push_back(static_cast<u8>(p[i]));
        if (!k.word(5)) return static_cast<u32>(out.size()); if (out.size() > k.word(5)) return bad(122, 0); std::memcpy(&m8(k.word(4)), out.data(), out.size()); return static_cast<u32>(out.size()); });
    const auto map = [](Call& k, auto* unit) -> u32 {
        using U = std::remove_reference_t<decltype(*unit)>; const bool isWide = sizeof(U) == 2;
        if (isWide && !windows.wideFunctions) return bad(120, 0); if (fails(isWide ? "LCMapStringW" : "LCMapStringA")) return bad(87, 0);
        const U* p = reinterpret_cast<const U*>(&m8(k.word(2))); s32 n = static_cast<s32>(k.word(3)); if (n < 0) { n = 0; while (p[n++]) {} }
        const bool sort = (k.word(1) & 0x400) != 0; const u32 need = sort ? n * 2 + 1 : n; if (!k.word(5)) return need; if (need > k.word(5)) return bad(122, 0);
        if (sort) { for (u32 i = 0; i < need; ++i) m8(k.word(4) + i) = static_cast<u8>(i * 7 + (i / 2 < static_cast<u32>(n) ? p[i / 2] : 0)); return need; }
        for (s32 i = 0; i < n; ++i) reinterpret_cast<U*>(&m8(k.word(4)))[i] = static_cast<U>(upperOf(static_cast<u16>(p[i]), (k.word(1) & 0x200) != 0)); return need; };
    import(0xCE20C4, "LCMapStringW", 6, [map](Call& k) { return map(k, static_cast<u16*>(nullptr)); });
    import(0xCE20C8, "LCMapStringA", 6, [map](Call& k) { return map(k, static_cast<u8*>(nullptr)); });
    import(0xCE2190, "GetStringTypeW", 4, [](Call& k) -> u32 { if (!windows.wideFunctions) return bad(120, 0); if (fails("GetStringTypeW")) return bad(87, 0); for (u32 i = 0; i < k.word(2); ++i) m16(k.word(3) + 2 * i) = kindOfWide(m16(k.word(1) + 2 * i)); return 1; });
    import(0xCE218C, "GetStringTypeA", 5, [](Call& k) -> u32 { if (fails("GetStringTypeA")) return 0; for (u32 i = 0; i < k.word(3); ++i) m16(k.word(4) + 2 * i) = kindOfWide(m8(k.word(2) + i)); return 1; });
    import(0xCE2180, "GetLocaleInfoA", 4, [](Call& k) -> u32 { if (fails("GetLocaleInfoA")) return 0; std::memcpy(&m8(k.word(2)), k.word(0) == 1041 ? "932" : "1252", k.word(0) == 1041 ? 4 : 5); return 4; });
    // the start
    import(0xCE2100, "GetSystemTimeAsFileTime", 1, [](Call& k) { m32(k.word(0)) = 0x89ABCDEF; m32(k.word(0) + 4) = 0x01DC1234; return 0u; });
    import(0xCE222C, "SetUnhandledExceptionFilter", 1, [](Call&) { return 0u; });
    import(0xCE20EC, "GetCommandLine", 0, [](Call&) { return 0x30000040u; });
    // the heap of the library: malloc, free, realloc and the lock maker belong to other rows and are answered here
    stub(0xBF9F1A, "malloc", 1, Pops::None, [](Call& k) { return heapTake(k.word(0), false); });
    stub(0xBF9DC8, "free", 1, Pops::None, [](Call& k) { if (k.word(0)) heapGive(k.word(0)); return 0u; });
    stub(0xBFDCEC, "realloc", 2, Pops::None, [](Call& k) -> u32 {
        const u32 old = k.word(0); if (!k.word(1)) { heapGive(old); return 0; } const u32 at = heapTake(k.word(1), false); if (!at) return 0;
        if (old) { std::memcpy(&m8(at), &m8(old), std::min(windows.heap[old], k.word(1))); heapGive(old); } return at; });
    stub(0xC17653, "makeSection", 2, Pops::None, [](Call& k) -> u32 { if (fails("section")) return 0; m32(k.word(0)) = 0x5EC7; return 1; });
    stub(0xBFFB8B, "errno", 0, Pops::None, [](Call&) { return kArena + 0u; }, true);          // the first words of the arena: errno, _doserrno
    stub(0xBFFB9E, "_doserrno", 0, Pops::None, [](Call&) { return kArena + 4u; }, true);
    stub(0xBF7680, "copy", 3, Pops::None, [](Call& k) { std::memcpy(&m8(k.word(0)), &m8(k.word(1)), k.word(2)); return k.word(0); }, true);      // the SSE2 half of memcpy: no lifted body
    stub(0xBFFBB1, "_dosmaperr", 1, Pops::None, [](Call& k) -> u32 {
        const u32 error = k.word(0); m32(kArena + 4) = error; m32(k.c.esp -= 4) = error; m32(k.c.esp -= 4) = kReturnTo; x32::call(k.c, 0xBFFB50); k.c.esp += 4; m32(kArena) = k.c.eax; return k.c.eax; });
    stub(0xBF66EF, "_invalid_parameter", 5, Pops::None);
    stub(0xBF65BB, "_invoke_watson", 5, Pops::None);
    stub(0xBFBA09, "_amsg_exit", 1, Pops::None);
}
}  // namespace
u32 number(u32 below) { return below ? static_cast<u32>(next() % below) : 0; }
bool chance(double share) { return static_cast<double>(next() >> 40) / 16777216.0 < share; }
u32 arena(u32 bytes) { const u32 at = kArena + g_used; g_used += (bytes + 31) & ~15u; if (g_used > kArenaBytes) { std::puts("the arena is full"); std::exit(3); } return at; }
u32 text(const std::string& s) { const u32 at = arena(static_cast<u32>(s.size()) + 1); std::memcpy(&m8(at), s.data(), s.size()); return at; }
u32 wide(const std::u16string& s) { const u32 at = arena(static_cast<u32>(s.size()) * 2 + 2); std::memcpy(&m8(at), s.data(), s.size() * 2); return at; }
void stub(u32 va, const char* name, int words, Pops pops, std::function<u32(Call&)> answer, bool quiet) { g_stubs[va] = {name, words, pops, std::move(answer), quiet}; }
void note(const char* name, std::initializer_list<u32> words) { Seen s{name, {}}; for (u32 w : words) s.words.push_back(onStack(w) ? 0x57ACC : w); g_log.push_back(s); }
void unstub(u32 va) { g_stubs.erase(va); }
void ignore(u32 at, u32 bytes) { g_ignored.push_back({at, bytes}); }
void unreached(u32 label, const char* why) { g_excused[label] = why; }
bool threw() { return g_threw; }
u32 stackBytes(u32 bytes) { g_reserve += (bytes + 15) & ~15u; const u32 at = kStack + kStackBytes - 0x1000 - g_reserve; std::memset(&m8(at), 0, bytes); return at; }
void throwNow(Cpu& c) {                                                                       // what RtlUnwind does for the frames of the exe that are still laid
    const u32 record = kStack + 0x100; m32(record) = 0xE06D7363; m32(record + 4) = 2;         // EXCEPTION_UNWINDING
    c.esp -= 0x200;
    while (m32(kFs) != kNoFrame) {
        const u32 frame = m32(kFs), stack = c.esp; const Cpu before = c;
        for (u32 w : {0u, 0u, frame, record}) m32(c.esp -= 4) = w;
        m32(c.esp -= 4) = kReturnTo; x32::call(c, m32(frame + 4)); c = before; c.esp = stack; m32(kFs) = m32(frame);
    }
    throw Thrown{};
}
void endNow(Cpu&) { g_ended = true; m32(kFs) = kNoFrame; throw Thrown{}; }                      // what C++ still cleans up on the way does not count: call()
static Test* g_tests;
Test::Test(const char* n, void (*r)()) : name(n), run(r), next(g_tests) { g_tests = this; }
u32 compare(const Function& f, std::initializer_list<u32> stack, const Registers& r) {
    const x32::Fn exe = lifted(f.va); const auto row = x32::rows().find(f.va);
    if (!exe || row == x32::rows().end()) { std::printf("%06X %s: %s\n", f.va, f.name, exe ? "no row of ours" : "no lifted body: put it into the lifted: line"); std::exit(3); }
    static State start, after[2]; std::vector<Seen> log[2]; Cpu end[2]; bool thrown[2] = {}; m32(kArena) = 7777; m32(kArena + 4) = 8888; keep(start); ++g_cases;      // errno, _doserrno: nobody's number, so a missing write shows
    g_function = f.name;
    const std::vector<u8> parent(&m8(kStack + kStackBytes - 0x1000 - g_reserve), &m8(kStack + kStackBytes - 0x1000)); std::vector<u8> parentAfter[2]; const u64 random = g_random;
    const bool allRegisters = f.gives == Gives::AllRegisters || f.gives == Gives::Stack; std::vector<u32> laid[2];      // Stack: the exception list, then the words from esp up to the frames of the parents
    for (int side = 0; side < 2; ++side) {
        if (side) put(start);
        g_random = random; g_side = side; g_calls = 0; g_ended = false; g_log.clear(); std::memset(&m8(kStack + kStackBytes - 0x1000 - g_reserve - kFilled), side ? 0xCC : 0xCD, kFilled); x32::g_fs = kFs; m32(kFs) = kNoFrame;
        std::memcpy(&m8(kStack + kStackBytes - 0x1000 - g_reserve), parent.data(), parent.size());
        Cpu& c = x32::g_cpu; std::memset(static_cast<void*>(&c), 0, sizeof c); c.df = 1; c.cw = r.cw; c.sw = 1; c.esp = kStack + kStackBytes - 0x1000 - g_reserve - 4 * static_cast<u32>(stack.size()) - 4;
        const u32 entry = c.esp; u32 at = entry; m32(at) = kReturnTo; for (u32 w : stack) m32(at += 4) = w;
        c.eax = r.eax; c.ecx = r.ecx; c.edx = r.edx; c.ebx = r.ebx; c.ebp = r.ebp; c.esi = r.esi; c.edi = r.edi;
        try { (side ? row->second->fn : exe)(c); } catch (const Thrown&) { thrown[side] = true; }
        end[side] = c; log[side] = g_log; keep(after[side]); const char* who = side ? "our" : "the exe's";
        parentAfter[side].assign(&m8(kStack + kStackBytes - 0x1000 - g_reserve), &m8(kStack + kStackBytes - 0x1000));
        if (f.gives == Gives::Stack) {
            laid[side].push_back(m32(kFs)); for (u32 w = c.esp; w < kStack + kStackBytes - 0x1000 - g_reserve; w += 4) laid[side].push_back(m32(w) == (side ? 0xCCCCCCCC : 0xCDCDCDCD) ? 0 : m32(w));      // 0: not written
        } else if (m32(kFs) != kNoFrame) fault("%s: %s side left the exception list", f.name, who);
        if (thrown[side] || allRegisters) continue;
        if (const u32 esp = entry + 4 + (f.pops == Pops::All ? 4 * static_cast<u32>(stack.size()) : 0); c.esp != esp) fault("%s: %s side left esp %+d", f.name, who, s32(c.esp - esp));
        if (c.ebx != r.ebx || c.ebp != r.ebp || c.esi != r.esi || c.edi != r.edi) fault("%s: %s side lost ebx/ebp/esi/edi", f.name, who);
    }
    g_threw = thrown[0]; const int before = g_bad;
    if (thrown[0] != thrown[1]) fault("%s: only %s threw", f.name, thrown[0] ? "the exe" : "ours");
    else if (!thrown[0]) {
        const Cpu &a = end[0], &b = end[1];
        const u32 mask = f.gives == Gives::Nothing ? 0 : f.gives == Gives::Al ? 0xFF : ~0u;
        if ((a.eax ^ b.eax) & mask) fault("%s: eax: exe %08X, ours %08X", f.name, a.eax, b.eax);
        if ((f.gives == Gives::EaxEdx || allRegisters) && a.edx != b.edx) fault("%s: edx: exe %08X, ours %08X", f.name, a.edx, b.edx);
        if (allRegisters && (a.ecx != b.ecx || a.esp != b.esp || a.ebx != b.ebx || a.ebp != b.ebp || a.esi != b.esi || a.edi != b.edi)) fault("%s: registers: esp %08X / %08X, ecx %08X / %08X", f.name, a.esp, b.esp, a.ecx, b.ecx);
        for (size_t i = 0; i < laid[0].size() && i < laid[1].size(); ++i) if (laid[0][i] != laid[1][i]) fault("%s: %s %zu: exe %08X, ours %08X", f.name, i ? "word of the stack" : "head of the exception list", i, laid[0][i], laid[1][i]);
        if (a.cw != b.cw || a.top != b.top || (f.clearsStatus && a.sw != b.sw)) fault("%s: x87: cw %04X / %04X, top %u / %u, sw %04X / %04X", f.name, a.cw, b.cw, a.top, b.top, a.sw, b.sw);
    }
    for (size_t i = 0; i < std::max(log[0].size(), log[1].size()); ++i) {
        const Seen *a = i < log[0].size() ? &log[0][i] : nullptr, *b = i < log[1].size() ? &log[1][i] : nullptr;
        if (!a || !b || a->name != b->name) { fault("%s: call %zu: exe %s, ours %s", f.name, i, a ? a->name.c_str() : "none", b ? b->name.c_str() : "none"); break; }
        for (size_t k = 0; k < a->words.size(); ++k) if (a->words[k] != b->words[k]) { fault("%s: call %zu %s, word %zu: exe %08X, ours %08X", f.name, i, a->name.c_str(), k, a->words[k], b->words[k]); break; }
    }
    same(f.name, parentAfter[0], parentAfter[1], kStack + kStackBytes - 0x1000 - g_reserve);
    if (after[0].w.heap != after[1].w.heap) fault("%s: other blocks are left on the heap", f.name);
    if (after[0].w.lastError != after[1].w.lastError) fault("%s: last error: exe %u, ours %u", f.name, after[0].w.lastError, after[1].w.lastError);
    same(f.name, after[0].arena, after[1].arena, kArena); same(f.name, after[0].heap, after[1].heap, kHeap); for (int i = 0; i < 2; ++i) same(f.name, after[0].data[i], after[1].data[i], kDataPart[i][0]);
    static const bool tells = std::getenv("TWIN_LOG") != nullptr;                              // the calls of both sides of a case that differs
    if (tells && g_bad != before) { std::printf("  %s(", f.name); for (u32 w : stack) std::printf(" %X", w); std::puts(")"); for (int side = 0; side < 2; ++side) for (const Seen& s : log[side]) { std::printf("  %s %s", side ? "ours" : "exe ", s.name.c_str()); for (u32 w : s.words) std::printf(" %X", w); std::puts(""); } }
    put(after[0]); g_function = "the case itself"; return end[0].eax;
}
}  // namespace crt_twin
using namespace crt_twin;
static void trace() {                                                                         // code addresses on the guest stack: who called
    std::printf("  guest stack:"); int shown = 0; for (u32 at = x32::g_cpu.esp & ~3u; at >= kStack && at < kFs && shown < 16; at += 4) if (m32(at) > 0x401000 && m32(at) < 0xCE2000) { std::printf(" %06X", m32(at)); ++shown; }
    std::puts(""); std::fflush(stdout);
}
namespace x32 {
void call(Cpu& c, u32 va) {
    using namespace crt_twin;
    if (g_ended) { c.esp += 4; return; }
    if (++g_calls > 1000000) { std::printf("FAIL %s round %d: %s side does not end in %s\n", g_test, g_round, g_side ? "our" : "the exe's", g_function); trace(); std::_Exit(1); }
    if (const auto i = g_stubs.find(va); i != g_stubs.end()) {
        const Stub s = i->second; Call k{c};
        if (!s.quiet) { Seen seen{s.name, {}}; for (int w = 0; w < s.words; ++w) seen.words.push_back(onStack(k.word(w)) ? 0x57ACC : k.word(w)); g_log.push_back(seen); }
        const u32 answer = s.answer ? s.answer(k) : 0;
        c.eax = answer; if (!s.quiet) { c.ecx = 0xEC000000; c.edx = 0xED000000; } c.esp += 4 + (s.pops == Pops::All ? 4 * s.words : 0); return;
    }
    if (g_side) if (const auto r = rows().find(va); r != rows().end()) { r->second->fn(c); return; }
    if (const Fn f = lifted(va)) { f(c); return; }
    std::printf("FAIL %s round %d: %s side calls %08X (from %08X), which the test does not know\n", g_test, g_round, g_side ? "our" : "the exe's", va, m32(c.esp)); std::fflush(stdout); std::_Exit(1);
}
Fn find(u32 va) { return crt_twin::lifted(va); }
void trap(Cpu&, u32 va) { std::printf("FAIL the lifter does not know the instruction at %08X\n", va); std::_Exit(3); }
}  // namespace x32
using namespace crt_twin;
#if defined(_WIN32)
static DWORD g_mainThread;
static LONG CALLBACK crash(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    if (GetCurrentThreadId() != g_mainThread) return EXCEPTION_CONTINUE_SEARCH;                // a thread of somebody else (Ctrl C of a console)
    std::printf("FAIL %s round %d: %s side touches %llX in %s\n", g_test, g_round, g_side ? "our" : "the exe's", (unsigned long long)e->ExceptionRecord->ExceptionInformation[1], g_function); trace(); ExitProcess(1);
}
static void protect(u32 at, u32 end) { DWORD old; VirtualProtect(reinterpret_cast<void*>(uintptr_t(at)), end - at, PAGE_READONLY, &old); }
#else
static void crash(int, siginfo_t* i, void*) { std::printf("FAIL %s round %d: %s side touches %p in %s\n", g_test, g_round, g_side ? "our" : "the exe's", i->si_addr, g_function); trace(); _exit(1); }
static void protect(u32 at, u32 end) { mprotect(reinterpret_cast<void*>(uintptr_t(at)), end - at, PROT_READ); }
#endif
#include "../twin_memory.h"
static int run(const char* imagePath, int rounds, u64 seed, const char* only) {
    limits(); FILE* f = std::fopen(imagePath, "rb"); if (!f) { std::printf("no image %s\n", imagePath); return 3; }
    std::vector<u8> image; std::fseek(f, 0, SEEK_END); image.resize(std::ftell(f)); std::rewind(f); if (std::fread(image.data(), 1, image.size(), f) != image.size()) return 3; std::fclose(f);
    const auto word = [&](size_t at) { u32 w; std::memcpy(&w, &image[at], 4); return w; };
    const u32 pe = word(0x3C), sections = word(pe + 6) & 0xFFFF, first = pe + 24 + (word(pe + 20) & 0xFFFF); std::memcpy(&m8(kImage), image.data(), 0x1000);
    for (u32 i = 0; i < sections; ++i) { const u32 h = first + 40 * i, bytes = std::min(word(h + 8), word(h + 16)), to = kImage + word(h + 12); if (to + bytes <= kImageEnd) std::memcpy(&m8(to), &image[word(h + 20)], bytes); }
    protect(0xE08000, kDataPart[0][0]); protect(kDataPart[0][1], kDataPart[1][0]);
    std::vector<Test*> all; for (Test* t = g_tests; t; t = t->next) all.insert(all.begin(), t);
    static State clean; g_used = kArenaBytes; keep(clean);
    for (Test* t : all) {
        if (*only && std::string(only) != t->name) continue;
        g_test = t->name; g_random = seed * 0x9E3779B97F4A7C15ull + 1; g_cases = 0; g_shown = 0; const int before = g_bad;
        for (g_round = 0; g_round < rounds; ++g_round) {
            const u32 used = heapUsed(); put(clean); std::memset(&m8(kHeap), 0, used); g_used = 0; g_reserve = 0; g_stubs.clear(); g_ignored.clear(); ignore(0xE16830, 16); arena(16);            // the note for a debugger about the last handler that ran: addresses of the exe's frames
            startWindows(); t->run();
            if (g_bad - before > 40) break;
        }
        std::printf("%-44s %8llu cases %s\n", t->name, (unsigned long long)g_cases, g_bad == before ? "equal" : "DIFFERENT"); std::fflush(stdout);
    }
    int missed = 0; std::map<u32, std::string> open;                                          // "@label": the branch to it was always taken
    if (!*only) for (int i = 0; i < twin_mark_count; ++i) if (const TwinMark& m = twin_marks[i]; !m.seen && !g_excused.count(m.label)) { char one[24]; std::snprintf(one, sizeof one, " %s%06X", m.fall ? "@" : "", m.label); open[m.owner] += one; ++missed; }
    for (const auto& [owner, labels] : open) std::printf("FAIL not reached in %06X:%s\n", owner, labels.c_str());
    int seen = 0; for (int i = 0; i < twin_mark_count; ++i) seen += twin_marks[i].seen;
    std::printf("branches of the translation: %d of %d reached, %zu excused\n", seen, twin_mark_count, g_excused.size());
    for (const auto& [label, why] : g_excused) std::printf("  excused %08X: %s\n", label, why.c_str());
    std::printf("TWIN %s\n", g_bad || missed ? "FAILED" : "PASS"); return g_bad || missed ? 1 : 0;
}
int main(int n, char** v) {
    if (!take(kImage, kImageEnd - kImage) || !take(kArena, kEnd - kArena)) { std::puts("BUSY the game's addresses are taken in this process"); return 77; }
#if defined(_WIN32)
    g_mainThread = GetCurrentThreadId(); AddVectoredExceptionHandler(1, crash); return run(v[1], std::atoi(v[2]), std::strtoull(v[3], nullptr, 10), n > 4 ? v[4] : "");
#else
    constexpr u32 kHost = 0x50000000, kHostBytes = 0x800000; if (!take(kHost, kHostBytes)) return 77; g_hostLow = kHost; g_hostHigh = kHost + kHostBytes;      // our C++ hands addresses of its locals out: below 4 GB
    static struct sigaction a; a.sa_sigaction = crash; a.sa_flags = SA_SIGINFO; sigaction(SIGSEGV, &a, nullptr);
    static struct Args { int n; char** v; int r; } args{n, v, 0}; pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstack(&at, reinterpret_cast<void*>(uintptr_t(kHost)), kHostBytes); pthread_t t;
    if (pthread_create(&t, &at, [](void* p) -> void* { auto* q = static_cast<Args*>(p); q->r = run(q->v[1], std::atoi(q->v[2]), std::strtoull(q->v[3], nullptr, 10), q->n > 4 ? q->v[4] : ""); return nullptr; }, &args)) return 3;
    pthread_join(t, nullptr); return args.r;
#endif
}
