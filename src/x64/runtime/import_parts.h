// import_parts.h - which part of the frame (frame_scope.h) a call of the game into Windows belongs to. rt.cpp puts a thunk round these shims when it
// binds the imports, so the one table holds for Windows and Linux and no shim knows of it. Only runtime/rt.cpp includes this.
// Not here on purpose: what cannot take long and is called all the time (clocks, heap, Interlocked..). A critical section is timed where it has to wait (imp_kernel32.cpp).
#pragma once
#include "frame_owner.h"
#include "guest.h"
#include <utility>
namespace x32::whose {
enum Kind : uint8_t { Plain, OpenA, OpenW, ReadCall, Overlapped, CloseCall, WaitCall };
struct ImportPart { const char* dll; const char* name; Part part; Kind kind; };   // name null: every import of the dll
constexpr ImportPart kImports[] = {
    {"fmodex", nullptr, Sound, Plain}, {"fmod_event", nullptr, Sound, Plain},
    {"user32", nullptr, Window, Plain}, {"dinput8", nullptr, Window, Plain}, {"xinput1_3", nullptr, Window, Plain},
    {"kernel32", "Sleep", Nap, WaitCall}, {"kernel32", "SwitchToThread", Nap, WaitCall}, {"kernel32", "WaitForSingleObject", Threads, WaitCall}, {"kernel32", "WaitForMultipleObjects", Threads, WaitCall},
    {"kernel32", "CreateFileA", File, OpenA}, {"kernel32", "CreateFileW", File, OpenW}, {"kernel32", "ReadFile", File, ReadCall}, {"kernel32", "GetOverlappedResult", File, Overlapped},
    {"kernel32", "CloseHandle", File, CloseCall}, {"kernel32", "WriteFile", File, Plain}, {"kernel32", "FlushFileBuffers", File, Plain}, {"kernel32", "SetEndOfFile", File, Plain},
    {"kernel32", "GetFileAttributesA", File, Plain}, {"kernel32", "GetFileAttributesExA", File, Plain}, {"kernel32", "GetFileSize", File, Plain}, {"kernel32", "GetFileSizeEx", File, Plain},
    {"kernel32", "FindFirstFileA", File, Plain}, {"kernel32", "FindNextFileA", File, Plain}, {"kernel32", "FindClose", File, Plain}, {"kernel32", "DeleteFileA", File, Plain},
    {"kernel32", "MoveFileA", File, Plain}, {"kernel32", "CreateDirectoryA", File, Plain}, {"kernel32", "GetDiskFreeSpaceExA", File, Plain},
};
struct Shim { Fn next; Part part; Kind kind; };
inline void shim_call(Cpu& c, const Shim& s) {
    Meter* const m = t_meter;
    switch (s.kind) {
    case OpenA: case OpenW: {                                              // the name is kept for the reads that follow, whoever opens
        char path[kName] = ""; const u32 at = m32(c.esp + 4);
        if (at && s.kind == OpenA) copy_tail(path, gp<char>(at), strlen(gp<char>(at)));
        else if (at) { const auto* w = gp<char16_t>(at); size_t n = 0; while (w[n]) ++n; const size_t from = n < kName ? 0 : n - (kName - 1); for (size_t i = from; i < n; ++i) path[i - from] = w[i] < 128 ? static_cast<char>(w[i]) : '?'; path[n - from] = 0; }
        if (!m) { s.next(c); file_named(c.eax, path); return; }
        const Scope in(s.part); const uint64_t t = m->since; s.next(c); file_took(*m, stamp() - t, 0, path, 0); file_named(c.eax, path); return;
    }
    case ReadCall: case Overlapped: {
        if (!m) break;
        const u32 handle = m32(c.esp + 4), bytes = s.kind == ReadCall ? m32(c.esp + 12) : 0;
        const Scope in(s.part); const uint64_t t = m->since; s.next(c); file_took(*m, stamp() - t, handle, nullptr, bytes); return;
    }
    case CloseCall: file_gone(m32(c.esp + 4)); break;                      // before the close: afterwards the number may belong to the next file
    case WaitCall: { if (!m) break; const Wait in(s.part, m32(c.esp)); s.next(c); return; }
    default: break;
    }
    if (!m) { s.next(c); return; }
    const Scope in(s.part); s.next(c);
}
inline Shim g_shims[512];
template <u32 N> void shim_thunk(Cpu& c) { shim_call(c, g_shims[N]); }
template <u32... N> inline Fn shim_at(u32 k, std::integer_sequence<u32, N...>) { static constexpr Fn t[] = {shim_thunk<N>...}; return t[k]; }
// fn, or a thunk round it
inline Fn round_import(const char* dll, const char* name, Fn fn) {
    static u32 used;
    for (const ImportPart& p : kImports) if (!strcmp(p.dll, dll) && (!p.name || !strcmp(p.name, name))) {
        if (used == 512) return fn;                                        // rt.cpp says how many there are
        g_shims[used] = {fn, p.part, p.kind}; return shim_at(used++, std::make_integer_sequence<u32, 512>{});
    }
    return fn;
}
}
