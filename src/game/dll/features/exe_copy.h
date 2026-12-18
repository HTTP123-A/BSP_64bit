// exe_copy.h - functions of the exe as a reference that no hook of ours can reach (14/12/2026). x86 only. Used by [world_motion] ships and [dyn_physics] gjk.
// Flight a125g_g: inside the exe's 0x9329C0 two small helpers answered through our hooks, 0x42B260 (fast_leaves) and 0x4142E0 (camera_input), both
// always with 24 bits. So "the exe" was one bit off on every thread whose x87 runs with 53 (548,690 of 574,709 ships). Here the function, everything
// small it calls and the exe patches in it are read from the exe FILE, checked against a table (gencopy.py: ShipCode, DynCode), placed in memory
// of our own and linked to each other. What is no arithmetic they still ask the game for: settings, water height, health, pose refresh, reference
// speed, sqrt / asin of the C runtime, for Dyn the shapes' support functions (virtual).
// One copy per thread, because the WAVEROLL patch keeps its phase and its two sines in global words (0x109FF10, 14, 18): the game computes ships on
// several threads at once, so now and then a ship gets the wave of another one. That is how the 61 ships at 24 bits of that flight differed. In the
// copy these words and the clock the patch reads are the thread's own.
#pragma once
#include <windows.h>
#include <algorithm>
#include <string.h>

namespace execopy {
struct CopyRange { uint32_t from, to, fnv; };
// Code: range[], rel[] (distances of near calls and jumps), abs[] (addresses inside the ranges), own[] (clock and scratch words), each in order
template <class Code> class Copy {
public:
    // takes the code from the exe file. nullptr = ready; else why not
    const char* Make(const unsigned char* file, size_t size) {
        if (size < 0x1000 || file[0] != 'M') return "the exe file is not readable";
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(file + reinterpret_cast<const IMAGE_DOS_HEADER*>(file)->e_lfanew);
        const auto* sec = IMAGE_FIRST_SECTION(nt);
        if (const char* no = Room()) return no;
        int n = 0;
        for (const auto& r : Code::range) {
            const unsigned char* from = nullptr; const uint32_t len = r.to - r.from, rva = r.from - 0x400000;
            for (int i = 0; i < nt->FileHeader.NumberOfSections; ++i)
                if (rva >= sec[i].VirtualAddress && rva + len <= sec[i].VirtualAddress + sec[i].SizeOfRawData && sec[i].PointerToRawData + sec[i].SizeOfRawData <= size) from = file + sec[i].PointerToRawData + (rva - sec[i].VirtualAddress);
            uint32_t h = 2166136261u; for (uint32_t i = 0; from && i < len; ++i) h = (h ^ from[i]) * 16777619u;
            if (!from || h != r.fnv) return "the exe on disk has other code or other patches in the ship law";
            memcpy(Ptr(to_[n++]), from, len);
        }
        for (const uint32_t va : Code::rel) SetTarget(va, At(Target(va, va)));
        for (const uint32_t va : Code::abs) if (va != ~0u) Word(va) = At(Word(va));
        for (const uint32_t va : Code::own) if (va != ~0u) { uint32_t v; memcpy(&v, Ptr(At(va)), 4); v = data_ + (v == 0x7FFE0008 ? 0 : v - 0x109FF10 + 8); memcpy(Ptr(At(va)), &v, 4); }
        Close();
        return nullptr;
    }
    // the same code for another thread
    const char* Make(const Copy& other) {
        if (!other.ready_) return "no copy to copy from";
        if (const char* no = Room()) return no;
        int n = 0;
        for (const auto& r : Code::range) { memcpy(Ptr(to_[n]), Ptr(other.to_[n]), r.to - r.from); ++n; }
        for (const uint32_t va : Code::rel) SetTarget(va, At(other.Back(other.Target(other.At(va), va))));
        for (const uint32_t va : Code::abs) if (va != ~0u) Word(va) = At(other.Back(Word(va)));
        for (const uint32_t va : Code::own) if (va != ~0u) { uint32_t v; memcpy(&v, Ptr(At(va)), 4); v += data_ - other.data_; memcpy(Ptr(At(va)), &v, 4); }
        Close();
        return nullptr;
    }
    bool Ready() const { return ready_; }
    void SetClock(uint64_t t) { memcpy(Ptr(data_), &t, 8); }
    // where the copy of this exe address is (the address itself when it is not part of the copy)
    uint32_t At(uint32_t va) const {
        int i = 0;
        for (const auto& r : Code::range) { if (va >= r.from && va < r.to) return to_[i] + (va - r.from); ++i; }
        return va;
    }
    // bytes of the running game that differ from the exe file in these ranges (our hooks and patches): how many ranges, fn(first address, bytes)
    template <class Fn> int Changed(Fn&& fn) const {
        int all = 0;
        for (const auto& r : Code::range) {
            uint32_t first = 0; int n = 0;
            for (uint32_t va = r.from; va < r.to; ++va) {
                const uint32_t link = Field(Code::rel, va), own = Field(Code::own, va) | Field(Code::abs, va);
                const bool same = link ? Target(link, link) == Back(Target(At(link), link)) : own ? true : *Ptr(va) == *Ptr(At(va));
                if (!same && !n++) first = va;
            }
            if (n) { ++all; fn(first, n); }
        }
        return all;
    }
private:
    static size_t Round(size_t n) { return (n + 31) & ~size_t{15}; }
    static unsigned char* Ptr(uint32_t a) { return reinterpret_cast<unsigned char*>(static_cast<uintptr_t>(a)); }
    template <size_t N> static uint32_t Field(const uint32_t (&list)[N], uint32_t va) { const uint32_t* p = std::upper_bound(list, list + N, va); return p != list && va - p[-1] < 4 ? p[-1] : 0; }
    // the jump whose distance stands at `at` (exe address va): where it goes
    uint32_t Target(uint32_t at, uint32_t va) const {
        int32_t d; memcpy(&d, Ptr(at == va && !ready_ ? At(va) : at), 4);
        return at + 4 + static_cast<uint32_t>(d);
    }
    uint32_t& Word(uint32_t va) { return *reinterpret_cast<uint32_t*>(Ptr(At(va))); }
    void SetTarget(uint32_t va, uint32_t to) { const uint32_t at = At(va), d = to - (at + 4); memcpy(Ptr(at), &d, 4); }
    uint32_t Back(uint32_t a) const { int i = 0; for (const auto& r : Code::range) { if (a >= to_[i] && a < to_[i] + (r.to - r.from)) return r.from + (a - to_[i]); ++i; } return a; }
    const char* Room() {
        size_t code = 0; for (const auto& r : Code::range) code += Round(r.to - r.from);
        code_ = (code + 4095) & ~size_t{4095};
        unsigned char* const mem = static_cast<unsigned char*>(VirtualAlloc(nullptr, code_ + 4096, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
        if (!mem) return "no memory";
        memset(mem, 0xCC, code_);
        mem_ = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mem)); data_ = mem_ + static_cast<uint32_t>(code_);
        uint32_t at = mem_; int n = 0;
        for (const auto& r : Code::range) { to_[n++] = at; at += static_cast<uint32_t>(Round(r.to - r.from)); }
        return nullptr;
    }
    void Close() { DWORD old; VirtualProtect(Ptr(mem_), code_, PAGE_EXECUTE_READ, &old); FlushInstructionCache(GetCurrentProcess(), Ptr(mem_), code_); ready_ = true; }
    uint32_t mem_ = 0, data_ = 0; size_t code_ = 0;             // data_: clock (8 bytes), phase, two sines
    uint32_t to_[sizeof Code::range / sizeof(CopyRange)]{};
    bool ready_ = false;
};
// name = the exe file; nullptr = the one this process runs
template <class Code> const char* FromFile(Copy<Code>& copy, const wchar_t* name) {
    wchar_t path[MAX_PATH]; GetModuleFileNameW(nullptr, path, MAX_PATH);
    const HANDLE f = CreateFileW(name ? name : path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return "the exe file cannot be opened";
    const DWORD size = GetFileSize(f, nullptr); DWORD got = 0;
    void* const p = VirtualAlloc(nullptr, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    const char* no = p && ReadFile(f, p, size, &got, nullptr) && got == size ? copy.Make(static_cast<const unsigned char*>(p), size) : "the exe file cannot be read";
    CloseHandle(f); if (p) VirtualFree(p, 0, MEM_RELEASE);
    return no;
}
}  // namespace execopy
