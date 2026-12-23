// word_watch.cpp - the run time of the word watch (own/shared/word_watch.h). Compiled and linked only by player.py --word-watch, and without the compiler's own checks (it would call itself).
// It stands in for the compiler's library: the program is not linked with that one. A check costs a call, two compares and a look into a 1 MB table unless the page holds a moved word.
#define NOMINMAX
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <intrin.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include "../clean/own/shared/word_watch.h"
#pragma optimize("gt", on)

namespace {
using u8 = unsigned char; using u32 = std::uint32_t; using u64 = std::uint64_t;
constexpr u32 kPage = 12, kSites = 1 << 16;
u8 pages[1u << (32 - kPage)];                                          // 1: the page holds moved words
u8* marks;                                                           // one bit for each byte below 4 GB; its memory comes with the first mark of a page
struct Shell { const game::watch::Layout* layout; };
std::map<u32, std::vector<Shell>>* shells;                           // by address
std::map<const game::watch::Layout*, u32>* made;
SRWLOCK lock = SRWLOCK_INIT;
thread_local int paused;
thread_local bool telling;
struct Lent { u32 from, to; };
thread_local Lent lent[8];                                                // the shells lent to the exe in the meetings this thread is in
thread_local int lending;
bool inLent(u32 at, u32 bytes) { for (int i = 0; i < lending && i < 8; ++i) if (at >= lent[i].from && at + bytes <= lent[i].to) return true; return false; }
struct Site { volatile LONG64 code; volatile LONG count, behind; LONG told; };
Site sites[kSites];                                                   // each place in the code is told once
// A function that writes the old place and reads it back at once (to copy it on into the owner) reads its own value, not a stale one. A read is not
// counted behind when this thread wrote those bytes from the same stack frame less than a millisecond before, no shallower frame touched a moved word
// since (the function had not returned), and the owner still holds what it held at the write. A read in a later frame of the game is counted.
struct Wrote { u32 shell, offset, bytes; u64 frame, when; unsigned char owner[16]; };
thread_local Wrote wrote[4];
thread_local u32 wroteNext;
u64 fresh;                                                           // one millisecond on the performance counter
u64 now() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return static_cast<u64>(t.QuadPart); }
bool ownValue(const game::watch::Layout* layout, u32 shell, u32 offset, u32 bytes, u64 frame) {
    unsigned char owner[16];
    for (const Wrote& w : wrote)
        if (w.bytes && w.frame == frame && w.shell == shell && offset >= w.offset && offset + bytes <= w.offset + w.bytes && now() - w.when <= fresh)
            return layout->owned(shell, w.offset, w.bytes, owner) == 1 && !std::memcmp(owner, w.owner, w.bytes);
    return false;
}
HANDLE out;

struct Locked { Locked() { AcquireSRWLockExclusive(&lock); } ~Locked() { ReleaseSRWLockExclusive(&lock); } };
// (by Windows itself: at the end of the program the files of the C library are closed already)
void tell(const char* form, ...) {
    char line[400]; DWORD n;
    if (!out) {
        char path[MAX_PATH]; GetModuleFileNameA(nullptr, path, sizeof path);
        if (char* end = std::strrchr(path, '\\')) std::snprintf(end + 1, path + sizeof path - end - 1, "word_watch.log");
        out = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, 0, nullptr);
        WriteFile(out, line, std::snprintf(line, sizeof line, "base %llX\n", reinterpret_cast<u64>(GetModuleHandleA(nullptr))), &n, nullptr);
    }
    va_list all; va_start(all, form); const int size = std::vsnprintf(line, sizeof line, form, all); va_end(all);
    WriteFile(out, line, size, &n, nullptr);
}
bool marked(u32 at, u32 bytes) {
    for (u32 i = 0; i < bytes; ++i) if (pages[(at + i) >> kPage] && (marks[(at + i) >> 3] >> ((at + i) & 7) & 1)) return true;
    return false;
}
// The nearest shell in front that holds the byte.
const game::watch::Layout* find(u32 at, u32 bytes, u32& shell) {
    Locked locked;
    for (auto it = shells->upper_bound(at); it != shells->begin();) {
        --it;
        for (const Shell& s : it->second)
            for (const auto& w : s.layout->words) if (at + bytes > it->first + w.offset && at < it->first + w.offset + w.bytes) { shell = it->first; return s.layout; }
        if (at - it->first > 0x10000) break;
    }
    return nullptr;
}
__declspec(noinline) void touched(u64 address, u64 bytes, bool writes, void* code, void* where) {
    const u32 at = static_cast<u32>(address);
    if (paused || telling || inLent(at, static_cast<u32>(bytes)) || !marked(at, static_cast<u32>(bytes))) return;
    const u64 frame = reinterpret_cast<u64>(where);
    for (Wrote& w : wrote) if (w.bytes && frame > w.frame) w.bytes = 0;   // a shallower frame: the writer has returned
    const LONG64 key = static_cast<LONG64>(reinterpret_cast<u64>(code) << 1 | writes);
    u32 i = static_cast<u32>(static_cast<u64>(key) * 0x9E3779B97F4A7C15ull >> 48);
    LONG n = 0;
    for (;; i = (i + 1) % kSites) {
        const LONG64 old = InterlockedCompareExchange64(&sites[i].code, key, 0);
        if (old == 0 || old == key) { n = InterlockedIncrement(&sites[i].count); break; }
    }
    const bool compare = !writes && (n <= 1000 || n % 64 == 0);          // a hot reader is compared now and then only
    if (n != 1 && !compare && !writes) return;
    telling = true; ++paused;
    u32 shell = 0;
    const game::watch::Layout* layout = find(at, static_cast<u32>(bytes), shell);
    if (writes && layout && layout->owned && at >= shell && bytes <= 16) {
        Wrote& w = wrote[wroteNext++ % 4];
        w = {shell, at - shell, static_cast<u32>(bytes), frame, now(), {}};
        if (layout->owned(shell, w.offset, w.bytes, w.owner) != 1) w.bytes = 0;
    }
    const bool behind = compare && layout && layout->differs && at >= shell && layout->differs(shell, at - shell, static_cast<u32>(bytes)) == 1
        && !(layout->owned && ownValue(layout, shell, at - shell, static_cast<u32>(bytes), frame));
    if (behind) InterlockedIncrement(&sites[i].behind);
    if (n == 1) {
        Locked locked;
        tell("%s %s %X %llu code %llX\n", writes ? "write" : "read", layout ? layout->type : "?", at - shell, bytes, reinterpret_cast<u64>(code));
    }
    --paused; telling = false;
}
// How often each place did it, as far as it changed since the last time: every ten seconds (the game may be ended from outside) and at a normal end. The reader of the log takes the last number.
void tellCounts() {
    ++paused; telling = true;
    for (Site& s : sites) {
        const LONG n = s.count;
        if (!s.code || n == s.told) continue;
        tell("count %s %llX %ld %ld\n", s.code & 1 ? "write" : "read", static_cast<u64>(s.code) >> 1, n, s.behind);
        s.told = n;
    }
    telling = false; --paused;
}
DWORD WINAPI counter(void*) {
    for (;;) { Sleep(10000); Locked locked; tellCounts(); }
}
void setMarks(u32 from, u32 bytes, bool on) {
    for (u32 i = from; i < from + bytes; ++i) {
        if (on && !pages[i >> kPage]) { VirtualAlloc(marks + (i >> 3 & ~511u), 512, MEM_COMMIT, PAGE_READWRITE); pages[i >> kPage] = 1; }
        if (on) marks[i >> 3] |= static_cast<u8>(1 << (i & 7)); else if (pages[i >> kPage]) marks[i >> 3] &= static_cast<u8>(~(1 << (i & 7)));
    }
}

// The compiler also notes the bytes around arrays on the stack in a map of its own (one byte for eight). Nobody reads it here; it only needs memory behind it.
constexpr u64 kMapBytes = 1ull << 44;
u64 mapStart;
LONG CALLBACK moreMap(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || e->ExceptionRecord->NumberParameters < 2) return EXCEPTION_CONTINUE_SEARCH;
    const u64 at = e->ExceptionRecord->ExceptionInformation[1];
    if (at - mapStart >= kMapBytes) return EXCEPTION_CONTINUE_SEARCH;
    return VirtualAlloc(reinterpret_cast<void*>(at & ~0xFFFFull), 0x10000, MEM_COMMIT, PAGE_READWRITE) ? EXCEPTION_CONTINUE_EXECUTION : EXCEPTION_CONTINUE_SEARCH;
}
void NTAPI begin(void*, DWORD reason, void*);
}  // namespace

extern "C" {
u64 __asan_shadow_memory_dynamic_address;
#define CHECK(bytes, writes) \
    { const u64 at = reinterpret_cast<u64>(p); if (at >> 32 || !(pages[at >> kPage] | pages[static_cast<u32>(at + (bytes) - 1) >> kPage])) return; touched(at, bytes, writes, _ReturnAddress(), _AddressOfReturnAddress()); }
#define SIZE(n) \
    void __asan_load##n(const void* p) CHECK(n, false) \
    void __asan_store##n(const void* p) CHECK(n, true) \
    void __asan_load##n##_volatile(const void* p) CHECK(n, false) \
    void __asan_store##n##_volatile(const void* p) CHECK(n, true) \
    void __asan_load##n##_atomic(const void* p) CHECK(n, false) \
    void __asan_store##n##_atomic(const void* p) CHECK(n, true)
SIZE(1) SIZE(2) SIZE(4) SIZE(8) SIZE(16)
static void many(const void* p, size_t bytes, bool writes, void* code, void* where) {
    const u64 at = reinterpret_cast<u64>(p);
    if (at >> 32 || !bytes || bytes >= 1ull << 31 || at + bytes > 1ull << 32) return;
    for (u64 page = at >> kPage; page <= (at + bytes - 1) >> kPage; ++page) if (pages[page]) return touched(at, bytes, writes, code, where);
}
void __asan_loadN(const void* p, size_t n) { many(p, n, false, _ReturnAddress(), _AddressOfReturnAddress()); }
void __asan_storeN(const void* p, size_t n) { many(p, n, true, _ReturnAddress(), _AddressOfReturnAddress()); }
void __asan_loadN_volatile(const void* p, size_t n) { many(p, n, false, _ReturnAddress(), _AddressOfReturnAddress()); }
void __asan_storeN_volatile(const void* p, size_t n) { many(p, n, true, _ReturnAddress(), _AddressOfReturnAddress()); }
void* __asan_memcpy(void* to, const void* from, size_t n) { many(from, n, false, _ReturnAddress(), _AddressOfReturnAddress()); many(to, n, true, _ReturnAddress(), _AddressOfReturnAddress()); return memcpy(to, from, n); }
void* __asan_memmove(void* to, const void* from, size_t n) { many(from, n, false, _ReturnAddress(), _AddressOfReturnAddress()); many(to, n, true, _ReturnAddress(), _AddressOfReturnAddress()); return memmove(to, from, n); }
void* __asan_memset(void* to, int value, size_t n) { many(to, n, true, _ReturnAddress(), _AddressOfReturnAddress()); return memset(to, value, n); }
size_t __asan_wrap_strlen(const char* s) { const size_t n = strlen(s); many(s, n + 1, false, _ReturnAddress(), _AddressOfReturnAddress()); return n; }
size_t __asan_wrap_wcslen(const wchar_t* s) { const size_t n = wcslen(s); many(s, 2 * n + 2, false, _ReturnAddress(), _AddressOfReturnAddress()); return n; }
int __asan_wrap_strcmp(const char* a, const char* b) { many(a, strlen(a) + 1, false, _ReturnAddress(), _AddressOfReturnAddress()); many(b, strlen(b) + 1, false, _ReturnAddress(), _AddressOfReturnAddress()); return strcmp(a, b); }
int __asan_wrap_strncmp(const char* a, const char* b, size_t n) { many(a, strnlen(a, n), false, _ReturnAddress(), _AddressOfReturnAddress()); many(b, strnlen(b, n), false, _ReturnAddress(), _AddressOfReturnAddress()); return strncmp(a, b, n); }
int __asan_wrap_memcmp(const void* a, const void* b, size_t n) { many(a, n, false, _ReturnAddress(), _AddressOfReturnAddress()); many(b, n, false, _ReturnAddress(), _AddressOfReturnAddress()); return memcmp(a, b, n); }
const void* __asan_wrap_memchr(const void* a, int c, size_t n) { many(a, n, false, _ReturnAddress(), _AddressOfReturnAddress()); return memchr(a, c, n); }
char* __asan_wrap_strcpy(char* to, const char* from) { many(from, strlen(from) + 1, false, _ReturnAddress(), _AddressOfReturnAddress()); many(to, strlen(from) + 1, true, _ReturnAddress(), _AddressOfReturnAddress()); return strcpy(to, from); }
char* __asan_wrap_strncpy(char* to, const char* from, size_t n) { many(from, strnlen(from, n), false, _ReturnAddress(), _AddressOfReturnAddress()); many(to, n, true, _ReturnAddress(), _AddressOfReturnAddress()); return strncpy(to, from, n); }
char* __asan_wrap_strcat(char* to, const char* from) { many(from, strlen(from) + 1, false, _ReturnAddress(), _AddressOfReturnAddress()); many(to, strlen(to) + strlen(from) + 1, true, _ReturnAddress(), _AddressOfReturnAddress()); return strcat(to, from); }
wchar_t* __asan_wrap_wcscpy(wchar_t* to, const wchar_t* from) { many(from, 2 * wcslen(from) + 2, false, _ReturnAddress(), _AddressOfReturnAddress()); many(to, 2 * wcslen(from) + 2, true, _ReturnAddress(), _AddressOfReturnAddress()); return wcscpy(to, from); }
wchar_t* __asan_wrap_wcsncpy(wchar_t* to, const wchar_t* from, size_t n) { many(from, 2 * wcsnlen(from, n), false, _ReturnAddress(), _AddressOfReturnAddress()); many(to, 2 * n, true, _ReturnAddress(), _AddressOfReturnAddress()); return wcsncpy(to, from, n); }
wchar_t* __asan_wrap_wcscat(wchar_t* to, const wchar_t* from) { many(from, 2 * wcslen(from) + 2, false, _ReturnAddress(), _AddressOfReturnAddress()); many(to, 2 * (wcslen(to) + wcslen(from)) + 2, true, _ReturnAddress(), _AddressOfReturnAddress()); return wcscat(to, from); }
#define STRINGS(letter, type) \
    void word_watch_movs##letter(type* to, const type* from, size_t n) { many(from, n * sizeof(type), false, _ReturnAddress(), _AddressOfReturnAddress()); many(to, n * sizeof(type), true, _ReturnAddress(), _AddressOfReturnAddress()); __movs##letter(to, from, n); } \
    void word_watch_stos##letter(type* to, type value, size_t n) { many(to, n * sizeof(type), true, _ReturnAddress(), _AddressOfReturnAddress()); __stos##letter(to, value, n); }
STRINGS(b, unsigned char) STRINGS(w, unsigned short) STRINGS(d, unsigned long) STRINGS(q, unsigned long long)   // lp64-ok: Windows only (MSVC __stosd takes its 4-byte unsigned long)
void __asan_set_shadow_00(void*, size_t) {}
void __asan_set_shadow_f5(void*, size_t) {}
void __asan_set_shadow_f8(void*, size_t) {}
void __asan_alloca_poison(void*, size_t) {}
void __asan_allocas_unpoison(void*, void*) {}
void __asan_handle_no_return() {}
void __asan_before_dynamic_init(const void*) {}
void __asan_after_dynamic_init() {}
int __asan_option_detect_stack_use_after_return = 0;

extern const PIMAGE_TLS_CALLBACK bspWordWatchBegin;
#pragma const_seg(push, ".CRT$XLB")
const PIMAGE_TLS_CALLBACK bspWordWatchBegin = begin;                  // before any constructor of the program
#pragma const_seg(pop)
#pragma comment(linker, "/INCLUDE:_tls_used")
#pragma comment(linker, "/INCLUDE:bspWordWatchBegin")
}

namespace {
void NTAPI begin(void*, DWORD reason, void*) {
    if (reason == DLL_PROCESS_DETACH && out && TryAcquireSRWLockExclusive(&lock)) { tellCounts(); ReleaseSRWLockExclusive(&lock); }
    if (reason != DLL_PROCESS_ATTACH || mapStart) return;
    void* map = VirtualAlloc(nullptr, kMapBytes, MEM_RESERVE, PAGE_READWRITE);
    marks = static_cast<u8*>(VirtualAlloc(nullptr, 1ull << 29, MEM_RESERVE, PAGE_READWRITE));
    if (!map || !marks) ExitProcess(87);
    mapStart = __asan_shadow_memory_dynamic_address = reinterpret_cast<u64>(map);
    LARGE_INTEGER f; QueryPerformanceFrequency(&f); fresh = static_cast<u64>(f.QuadPart) / 1000;
    AddVectoredExceptionHandler(1, moreMap);
}
}  // namespace

extern "C" void word_watch_first() { AddVectoredExceptionHandler(1, moreMap); }   // again, in front of the handler the caller has just added (eh/seh.cpp)

namespace game::watch {
Pause::Pause() { ++paused; }
Pause::~Pause() { --paused; }
Lend::Lend(std::uint32_t shell, std::uint32_t bytes) { if (lending < 8) lent[lending] = {shell, shell + bytes}; ++lending; }
Lend::~Lend() { --lending; }
void mark(std::uint32_t shell, const Layout& layout) {
    Pause pause;
    Locked locked;
    if (!shells) { shells = new std::map<u32, std::vector<Shell>>; made = new std::map<const Layout*, u32>; CloseHandle(CreateThread(nullptr, 0, counter, nullptr, 0, nullptr)); }
    for (const Words& w : layout.words) setMarks(shell + w.offset, w.bytes, true);
    (*shells)[shell].push_back({&layout});
    const u32 n = ++(*made)[&layout];
    if (!(n & (n - 1))) tell("made %s %u\n", layout.type, n);   // a type that never shows here was not tested by this flight
}
void unmark(std::uint32_t shell, const Layout& layout) {
    Pause pause;
    Locked locked;
    if (!shells) return;
    const auto found = shells->find(shell);
    if (found == shells->end()) return;
    std::erase_if(found->second, [&](const Shell& s) { return s.layout == &layout; });
    for (const Words& w : layout.words) setMarks(shell + w.offset, w.bytes, false);
    for (const Shell& s : found->second) for (const Words& w : s.layout->words) setMarks(shell + w.offset, w.bytes, true);
    if (found->second.empty()) shells->erase(found);
}
}  // namespace game::watch
