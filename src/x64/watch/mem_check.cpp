// mem_check.cpp - the run time of the checked-memory test build (tools/build/player.py --checked, memguard 23.12). Compiled and linked only there,
// without the compiler's own checks (it would call itself). The compiler (cl /fsanitize=kernel-address) puts a call in front of every load and store
// of the program: the translated exe (game_core: m8 .. md of x32lift.h), the generated C++ and our own C++ alike.
// Each call looks at one byte of a table with one entry per 64 KB of the low 4 GB (host addresses above 4 GB pass at once):
//   kOk      committed memory (guest heap and pages, the exe image, the program, host memory below 4 GB): nothing more
//   kNull    0 .. FFFFh: a null pointer (plus an offset below 64 KB)
//   kGiven   pages of the guest reservation that gpages() has not given out or has taken back (runtime/mem.cpp tells us): freed / never allocated
//   unknown  asked once with VirtualQuery: committed -> kOk; free or only reserved -> a wild address
// A bad access is written to memcheck.log beside the program and to guest64.log (through the hook runtime/mem.cpp sets): what (null / freed / wild),
// read or write, bytes, the address, the code place, its caller and the caller's caller (module + offset, names from boot.map with
// tools/native64/mem_check.py), the last guest return address. One line per code place and kind, at most G64_MEMCHECK_LINES (default 200).
// Then the call returns and the access runs as in every other build: a fault stays a fault, nothing is skipped or repaired here.
#define NOMINMAX
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <intrin.h>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#pragma optimize("gt", on)

namespace {
using u8 = unsigned char; using u32 = std::uint32_t; using u64 = std::uint64_t;
enum : u8 { kUnknown = 0, kOk = 1, kNull = 2, kGiven = 3 };
constexpr u32 kGranule = 16, kSites = 1 << 15;
volatile u8 state[1u << (32 - kGranule)];                              // 64 KB
bool reservation[1u << (32 - kGranule)];                               // granules of the guest reservation (mem.cpp reserve_pages)
struct Site { volatile LONG64 code; };
Site sites[kSites];                                                    // each code place and kind is told once
volatile LONG lines, limit = -1;
thread_local int telling;
SRWLOCK lock = SRWLOCK_INIT;
HANDLE out;
void (*guestLog)(const char*);                                         // x32::glog, set by runtime/mem.cpp
u32 (*guestWhere)();                                                   // the last guest return address on the guest stack of this thread

void write(const char* line) {
    DWORD n;
    if (!out) {
        char path[MAX_PATH]; GetModuleFileNameA(nullptr, path, sizeof path);
        if (char* end = std::strrchr(path, '\\')) std::snprintf(end + 1, path + sizeof path - end - 1, "memcheck.log");
        out = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, 0, nullptr);
        char head[160]; const int k = std::snprintf(head, sizeof head, "base %llX\n", reinterpret_cast<u64>(GetModuleHandleA(nullptr)));
        WriteFile(out, head, k, &n, nullptr);
    }
    WriteFile(out, line, static_cast<DWORD>(std::strlen(line)), &n, nullptr); WriteFile(out, "\n", 1, &n, nullptr);
}
// module+offset of a code address (the program itself: "boot+offset", the name comes from the map)
void place(char* to, size_t room, const void* code) {
    HMODULE m = nullptr;
    if (code && GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, static_cast<const char*>(code), &m) && m) {
        char name[MAX_PATH]; GetModuleFileNameA(m, name, sizeof name); const char* base = std::strrchr(name, '\\'); base = base ? base + 1 : name;
        std::snprintf(to, room, "%s+%llX", m == GetModuleHandleA(nullptr) ? "boot" : base, reinterpret_cast<u64>(code) - reinterpret_cast<u64>(m));
    } else std::snprintf(to, room, "%p", code);
}
const char* kindOf(u64 at, u8 s, const MEMORY_BASIC_INFORMATION* m) {
    if (s == kNull) return "null";
    if (s == kGiven) return "freed";                                   // guest pages not given out (gpages_free took them back, or never given)
    if (m && m->State == MEM_RESERVE) return "unmapped";               // reserved by someone, not committed: the access faults
    (void)at; return "wild";                                           // nothing there at all
}
__declspec(noinline) void bad(u64 at, u64 bytes, bool writes, void* code, const char* kind) {
    if (telling) return;
    const LONG64 key = static_cast<LONG64>(reinterpret_cast<u64>(code) << 2 | (writes ? 2 : 0) | (kind[0] == 'n'));
    for (u32 i = static_cast<u32>(static_cast<u64>(key) * 0x9E3779B97F4A7C15ull >> 49);; i = (i + 1) % kSites) {
        const LONG64 old = InterlockedCompareExchange64(&sites[i].code, key, 0);
        if (old == key) return;                                        // this place was told
        if (old == 0) break;
    }
    if (limit < 0) { const char* q = std::getenv("G64_MEMCHECK_LINES"); limit = q ? std::atoi(q) : 200; }
    const LONG n = InterlockedIncrement(&lines);
    if (n > limit) { if (n == limit + 1) { ++telling; AcquireSRWLockExclusive(&lock); write("MEMCHECK: more bad places, not told (G64_MEMCHECK_LINES)"); ReleaseSRWLockExclusive(&lock); --telling; } return; }
    ++telling;
    void* st[12] = {}; const USHORT k = RtlCaptureStackBackTrace(1, 12, st, nullptr);   // the checked function's own place (code) is on this list: its callers follow it
    USHORT i = 0; while (i < k && st[i] != code) ++i;
    char a[96], b[96], c[96]; place(a, sizeof a, code); place(b, sizeof b, i + 1 < k ? st[i + 1] : nullptr); place(c, sizeof c, i + 2 < k ? st[i + 2] : nullptr);
    const u32 guest = guestWhere ? guestWhere() : 0;
    char line[512];
    std::snprintf(line, sizeof line, "MEMCHECK %s %s %llu bytes at %08llX code %s caller %s %s guest %08X thread %lu", kind, writes ? "write" : "read",
                  bytes, at, a, b, c, guest, GetCurrentThreadId());
    AcquireSRWLockExclusive(&lock); write(line); ReleaseSRWLockExclusive(&lock);
    if (guestLog) guestLog(line);
    --telling;
}
__declspec(noinline) void slow(u64 at, u64 bytes, bool writes, void* code) {
    const u32 g = static_cast<u32>(at >> kGranule);
    u8 s = state[g];
    if (s == kUnknown) {
        if (g == 0) s = state[g] = kNull;
        else {
            MEMORY_BASIC_INFORMATION m{};
            if (VirtualQuery(reinterpret_cast<void*>(at), &m, sizeof m) && m.State == MEM_COMMIT) {
                if (!reservation[g]) state[g] = kOk;                       // guest reservation granules: only mem.cpp says kOk (it takes them back)
                return;
            }
            if (reservation[g]) s = kGiven;
            else return bad(at, bytes, writes, code, kindOf(at, kUnknown, &m));
        }
    }
    if (s == kOk) return;
    bad(at, bytes, writes, code, kindOf(at, s, nullptr));
}
LONG CALLBACK moreMap(EXCEPTION_POINTERS* e);
void NTAPI begin(void*, DWORD reason, void*);
}  // namespace

// runtime/mem.cpp (checked builds): the guest reservation, pages given out and taken back, the log and the guest stack
extern "C" void mem_check_reserved(u32 from, u32 bytes) { for (u64 a = from; a < u64(from) + bytes; a += 1u << kGranule) { reservation[a >> kGranule] = true; state[a >> kGranule] = kGiven; } }
extern "C" void mem_check_given(u32 from, u32 bytes, int on) {
    for (u64 a = from & ~0xFFFFu; a < u64(from) + bytes; a += 1u << kGranule) state[a >> kGranule] = on ? kOk : reservation[a >> kGranule] ? kGiven : kUnknown;
}
extern "C" void mem_check_hooks(void (*log)(const char*), u32 (*where)()) { guestLog = log; guestWhere = where; }
extern "C" int mem_check_told() { return static_cast<int>(lines); }

extern "C" {
u64 __asan_shadow_memory_dynamic_address;
#define CHECK(bytes, writes) \
    { const u64 at = reinterpret_cast<u64>(p); if (at >> 32 || state[at >> kGranule] == kOk) return; slow(at, bytes, writes, _ReturnAddress()); }
#define SIZE(n) \
    void __asan_load##n(const void* p) CHECK(n, false) \
    void __asan_store##n(const void* p) CHECK(n, true) \
    void __asan_load##n##_volatile(const void* p) CHECK(n, false) \
    void __asan_store##n##_volatile(const void* p) CHECK(n, true) \
    void __asan_load##n##_atomic(const void* p) CHECK(n, false) \
    void __asan_store##n##_atomic(const void* p) CHECK(n, true)
SIZE(1) SIZE(2) SIZE(4) SIZE(8) SIZE(16)
static void many(const void* p, size_t bytes, bool writes, void* code) {
    const u64 at = reinterpret_cast<u64>(p);
    if (!bytes || at >> 32) return;
    const u64 last = at + bytes - 1 < (1ull << 32) ? at + bytes - 1 : (1ull << 32) - 1;
    for (u64 g = at >> kGranule; g <= last >> kGranule; ++g)
        if (state[g] != kOk) { slow(g == at >> kGranule ? at : g << kGranule, bytes, writes, code); return; }
}
#define HERE _ReturnAddress()
void __asan_loadN(const void* p, size_t n) { many(p, n, false, HERE); }
void __asan_storeN(const void* p, size_t n) { many(p, n, true, HERE); }
void __asan_loadN_volatile(const void* p, size_t n) { many(p, n, false, HERE); }
void __asan_storeN_volatile(const void* p, size_t n) { many(p, n, true, HERE); }
void* __asan_memcpy(void* to, const void* from, size_t n) { many(from, n, false, HERE); many(to, n, true, HERE); return memcpy(to, from, n); }
void* __asan_memmove(void* to, const void* from, size_t n) { many(from, n, false, HERE); many(to, n, true, HERE); return memmove(to, from, n); }
void* __asan_memset(void* to, int value, size_t n) { many(to, n, true, HERE); return memset(to, value, n); }
// the string functions: the pointer is checked before the function reads it (a null string is named here, then strlen faults as before)
size_t __asan_wrap_strlen(const char* s) { many(s, 1, false, HERE); const size_t n = strlen(s); many(s, n + 1, false, HERE); return n; }
size_t __asan_wrap_wcslen(const wchar_t* s) { many(s, 2, false, HERE); const size_t n = wcslen(s); many(s, 2 * n + 2, false, HERE); return n; }
int __asan_wrap_strcmp(const char* a, const char* b) { many(a, 1, false, HERE); many(b, 1, false, HERE); return strcmp(a, b); }
int __asan_wrap_strncmp(const char* a, const char* b, size_t n) { if (n) { many(a, 1, false, HERE); many(b, 1, false, HERE); } return strncmp(a, b, n); }
int __asan_wrap_memcmp(const void* a, const void* b, size_t n) { many(a, n, false, HERE); many(b, n, false, HERE); return memcmp(a, b, n); }
const void* __asan_wrap_memchr(const void* a, int c, size_t n) { many(a, n, false, HERE); return memchr(a, c, n); }
char* __asan_wrap_strcpy(char* to, const char* from) { many(from, 1, false, HERE); const size_t n = strlen(from) + 1; many(from, n, false, HERE); many(to, n, true, HERE); return strcpy(to, from); }
char* __asan_wrap_strncpy(char* to, const char* from, size_t n) { if (n) many(from, 1, false, HERE); many(to, n, true, HERE); return strncpy(to, from, n); }
char* __asan_wrap_strcat(char* to, const char* from) { many(from, 1, false, HERE); many(to, 1, true, HERE); many(to, strlen(to) + strlen(from) + 1, true, HERE); return strcat(to, from); }
wchar_t* __asan_wrap_wcscpy(wchar_t* to, const wchar_t* from) { many(from, 2, false, HERE); const size_t n = 2 * wcslen(from) + 2; many(to, n, true, HERE); return wcscpy(to, from); }
wchar_t* __asan_wrap_wcsncpy(wchar_t* to, const wchar_t* from, size_t n) { if (n) many(from, 2, false, HERE); many(to, 2 * n, true, HERE); return wcsncpy(to, from, n); }
wchar_t* __asan_wrap_wcscat(wchar_t* to, const wchar_t* from) { many(from, 2, false, HERE); many(to, 2, true, HERE); many(to, 2 * (wcslen(to) + wcslen(from)) + 2, true, HERE); return wcscat(to, from); }
#define STRINGS(letter, type) \
    void mem_check_movs##letter(type* to, const type* from, size_t n) { many(from, n * sizeof(type), false, HERE); many(to, n * sizeof(type), true, HERE); __movs##letter(to, from, n); } \
    void mem_check_stos##letter(type* to, type value, size_t n) { many(to, n * sizeof(type), true, HERE); __stos##letter(to, value, n); }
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

extern const PIMAGE_TLS_CALLBACK bspMemCheckBegin;
#pragma const_seg(push, ".CRT$XLB")
const PIMAGE_TLS_CALLBACK bspMemCheckBegin = begin;                   // before any constructor of the program
#pragma const_seg(pop)
#pragma comment(linker, "/INCLUDE:_tls_used")
#pragma comment(linker, "/INCLUDE:bspMemCheckBegin")
}

namespace {
// The compiler also notes the bytes around arrays on the stack in a map of its own (one byte for eight). Nobody reads it here; it only needs memory behind it.
constexpr u64 kMapBytes = 1ull << 44;
u64 mapStart;
LONG CALLBACK moreMap(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || e->ExceptionRecord->NumberParameters < 2) return EXCEPTION_CONTINUE_SEARCH;
    const u64 at = e->ExceptionRecord->ExceptionInformation[1];
    if (at - mapStart >= kMapBytes) return EXCEPTION_CONTINUE_SEARCH;
    return VirtualAlloc(reinterpret_cast<void*>(at & ~0xFFFFull), 0x10000, MEM_COMMIT, PAGE_READWRITE) ? EXCEPTION_CONTINUE_EXECUTION : EXCEPTION_CONTINUE_SEARCH;
}
void NTAPI begin(void*, DWORD reason, void*) {
    if (reason != DLL_PROCESS_ATTACH || mapStart) return;
    void* map = VirtualAlloc(nullptr, kMapBytes, MEM_RESERVE, PAGE_READWRITE);
    if (!map) ExitProcess(87);
    mapStart = __asan_shadow_memory_dynamic_address = reinterpret_cast<u64>(map);
    state[0] = kNull;
    AddVectoredExceptionHandler(1, moreMap);
}
}  // namespace

extern "C" void mem_check_first() { AddVectoredExceptionHandler(1, moreMap); }   // again, in front of the handler the caller has just added (eh/seh.cpp)
