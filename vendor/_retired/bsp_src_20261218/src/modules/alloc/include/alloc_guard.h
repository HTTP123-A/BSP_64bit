#pragma once
#include <windows.h>
#include <cstdint>
#include <cstring>

namespace bspalloc {
// Serialized by the hook. All slots, including their descriptors, fit the one reservation.
class GuardArena {
    struct Slot {
        unsigned char* ptr;
        unsigned size;
        void* allocSite;
        void* freeSite;
        unsigned next;
        bool released, damaged;
    };
    struct Seen { void* site; Seen* next; };
    static constexpr unsigned none = ~0u;
    unsigned char *base = nullptr, *data = nullptr;
    Slot* slots = nullptr;
    Seen* seen = nullptr;
    unsigned page = 0, stride = 0, capacity = 0, used = 0, metaBytes = 0;
    unsigned first = none, last = none, queued = 0, delay = 0;
    bool pages = false, left = false, warned = false;
    using Logger = void (*)(const char*, ...);
    Logger log = nullptr;

    void* fallback() {
        ++exhausted;
        if (!warned) log("ALLOC GUARD reservation or commit exhausted: using normal allocator");
        warned = true;
        return nullptr;
    }
    bool firstMismatch(void* site) {
        for (Seen* s = seen; s; s = s->next) if (s->site == site) return false;
        auto* s = static_cast<Seen*>(HeapAlloc(GetProcessHeap(), 0, sizeof(Seen)));
        if (s) { s->site = site; s->next = seen; seen = s; }
        return true;
    }
    void check(Slot& s, void* caller) {
        for (int i = 0; i < 16; ++i) {
            if (s.ptr[i-16] == 0xAD && s.ptr[s.size+i] == 0xDA) continue;
            if (!s.damaged || caller)
                log("ALLOC GUARD redzone block=%p size=%u alloc=%p release=%p", s.ptr, s.size, s.allocSite, caller);
            if (!s.damaged) ++redzoneBad;
            s.damaged = true;
            break;
        }
    }
    // guard=2: a released block is poisoned 0xFD; a write after free shows up when the slot is reused.
    void checkPoison(Slot& s, void* site) {
        for (unsigned i = 0; i < s.size; ++i) {
            if (s.ptr[i] == 0xFD) continue;
            ++useAfterFree;
            log("ALLOC GUARD write after free block=%p size=%u at+%u alloc=%p release=%p reuse=%p",
                s.ptr, s.size, i, s.allocSite, s.freeSite, site);
            break;
        }
    }
public:
    // exhausted: reservation/commit fallbacks (their frees later count as foreign); oversize: > 160 B, not guarded by design
    unsigned long long blocks = 0, foreign = 0, mismatch = 0, doubles = 0, redzoneBad = 0,
                       exhausted = 0, oversize = 0, interior = 0, useAfterFree = 0;
    void init(int mode, bool alignLeft, unsigned quarantine, unsigned mb, Logger logger) {
        log = logger; pages = mode == 1; left = alignLeft; delay = quarantine;
        SYSTEM_INFO si; GetSystemInfo(&si); page = si.dwPageSize;
        stride = pages ? 2 * page : 192; // max request 150 + two redzones
        size_t bytes = size_t(mb) << 20;
        if (mb > 4095 || bytes <= 2 * page) { fallback(); return; }
        capacity = unsigned((bytes - 2 * page) / (stride + sizeof(Slot)));
        base = static_cast<unsigned char*>(VirtualAlloc(nullptr, bytes, MEM_RESERVE, PAGE_NOACCESS));
        if (!base) { capacity = 0; fallback(); return; }
        slots = reinterpret_cast<Slot*>(base);
        data = base + ((capacity*sizeof(Slot) + page-1) & ~(size_t(page)-1)) + page;
    }
    void* alloc(unsigned size, void* site) {
        if (size > 160) { ++oversize; return nullptr; }   // DX11 (a): not an exhaustion
        bool reuse = queued > delay;
        unsigned index = reuse ? first : used;
        if (index >= capacity) return fallback();
        if (!reuse && (index+1)*sizeof(Slot) > metaBytes) {
            if (!VirtualAlloc(base + metaBytes, page, MEM_COMMIT, PAGE_READWRITE)) return fallback();
            metaBytes += page;
        }
        unsigned char* start = data + size_t(index)*stride;
        if ((pages || !reuse) && !VirtualAlloc(start, pages ? page : stride, MEM_COMMIT, PAGE_READWRITE)) return fallback();
        Slot& s = slots[index];
        if (reuse && !pages && s.ptr) checkPoison(s, site);
        if (reuse) { first = s.next; if (--queued == 0) last = none; }
        else ++used;
        unsigned aligned = size ? (size+7)&~7u : 8;
        auto* ptr = pages ? (left ? start : start + page - aligned) : start+16;
        s = {ptr, size, site, nullptr, none, false, false};
        if (!pages) { memset(ptr-16, 0xAD, 16); memset(ptr+size, 0xDA, 16); }
        ++blocks;
        return ptr;
    }
    bool release(void* ptr, unsigned size, void* caller) {
        uintptr_t off = uintptr_t(ptr) - uintptr_t(data);
        if (!data || uintptr_t(ptr) < uintptr_t(data) || off/stride >= used) {
            ++foreign; return false;
        }
        if (slots[off/stride].ptr != ptr) {
            // DX11 (b): inside our arena but not a block start (interior or stale pointer). Never hand it to
            // the exe's free, which would corrupt its pool: log and swallow.
            Slot& h = slots[off/stride];
            ++interior;
            log("ALLOC GUARD interior release ptr=%p slot=%p size=%u alloc=%p release=%p caller=%p",
                ptr, h.ptr, h.size, h.allocSite, h.freeSite, caller);
            return true;
        }
        unsigned i = unsigned(off/stride);
        Slot& s = slots[i];
        if (s.released) {
            ++doubles;
            log("ALLOC GUARD double release block=%p first=%p again=%p", ptr, s.freeSite, caller);
            return true;
        }
        if (size != s.size) {
            ++mismatch;
            if (firstMismatch(caller)) log("ALLOC GUARD size mismatch block=%p allocated=%u released=%u caller=%p", ptr, s.size, size, caller);
        }
        if (!pages) { check(s, caller); memset(s.ptr, 0xFD, s.size); }   // DX11 (c)
        s.released = true; s.freeSite = caller;
        // Decommit makes the page inaccessible and drops commit charge. Never recycle on failure.
        if (pages && !VirtualFree(data + size_t(i)*stride, page, MEM_DECOMMIT)) {
            log("ALLOC GUARD decommit failed block=%p error=%lu", ptr, GetLastError());
            return true;
        }
        if (last == none) first = i;
        else slots[last].next = i;
        last = i; ++queued;
        return true;
    }
    void sweep() {
        if (!pages) for (unsigned i=0; i<used; ++i) if (!slots[i].released) check(slots[i], nullptr);
    }
    ~GuardArena() {
        if (base) VirtualFree(base, 0, MEM_RELEASE);
        while (seen) { Seen* next = seen->next; HeapFree(GetProcessHeap(), 0, seen); seen = next; }
    }
};
}
