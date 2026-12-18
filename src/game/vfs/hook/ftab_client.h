// ftab_client.h - DLL side of the file table that BSP.exe builds (entry_x64\common\file_table.h). claude2 finish4_files_1412, 14/12/2026.
// CHUA THU in game. Header-only (inline globals): included by dll\features\load_cache.cpp (exists answers, open notes) and by
// modules\vfs\hook\vfs_hook.cpp (size / time / name of a stream without GetFinalPathNameByHandle / GetFileInformationByHandle).
// Switch: BSP.exe [entry] file_table=1 (sets BSP_FTAB). Without it Ready() is false and nothing changes.
//   Dirty folders: the exe created / deleted / moved something there (load_cache Changed()): the table is not used for them any more.
//   Open notes: OnCreateFile (exe import slot) records handle -> relative name + table entry of a read-only OPEN_EXISTING open; the
//   exe's CloseHandle slot forgets it. vfs_hook takes the note when the stream gets its context.
// No allocation, no exceptions (called under the naked Read thunk and from import-slot hooks).
#pragma once
#include <windows.h>
#include <stdint.h>
#include <string.h>
#include "../../../entry_x64/common/file_table.h"

namespace ftabc {

struct Note { uintptr_t handle; uint32_t relBytes; uint64_t size, writeTime; char rel[ftab::kRelMax + 1]; };
constexpr uint32_t kNotes = 256, kDirty = 128;

inline const void* g_base = nullptr;          // mapped table (immutable once ready)
inline volatile long g_tried = 0;
inline SRWLOCK g_lk = SRWLOCK_INIT;            // notes + dirty set
inline Note g_notes[kNotes];
inline uint32_t g_noteNext = 0;
inline uint32_t g_dirty[kDirty];               // Hash() of dirty folder names
inline uint32_t g_dirtyCount = 0;
inline volatile long g_allDirty = 0;           // too many dirty folders, or an odd name changed: table off for exists
inline volatile long g_found, g_absent, g_noted, g_taken, g_dirtyHits;

// Maps the table once (BSP_FTAB). true = ready.
inline bool Ready() {
    if (g_base) return true;
    if (_InterlockedExchange(&g_tried, 1)) return g_base != nullptr;
    char name[96];
    const DWORD n = GetEnvironmentVariableA(ftab::kEnvName, name, sizeof name);
    if (!n || n >= sizeof name) return false;
    HANDLE m = OpenFileMappingA(FILE_MAP_READ, FALSE, name);
    if (!m) return false;
    const void* v = MapViewOfFile(m, FILE_MAP_READ, 0, 0, 0);
    CloseHandle(m);   // the view keeps the section
    if (!v) return false;
    MEMORY_BASIC_INFORMATION mi{};
    const ftab::Header* h = static_cast<const ftab::Header*>(v);
    if (!VirtualQuery(v, &mi, sizeof mi) || ftab::LoadAcquire(&h->state) != ftab::kReady || !ftab::HeaderValid(h, uint32_t(mi.RegionSize))) {
        UnmapViewOfFile(v);
        return false;
    }
    MemoryBarrier();
    g_base = v;
    return true;
}
inline const ftab::Header* Head() { return static_cast<const ftab::Header*>(g_base); }

inline uint32_t FolderHash(const char* rel) {   // hash of the folder part of rel ("" = root)
    const char* slash = strrchr(rel, '\\');
    return ftab::Hash(rel, slash ? uint32_t(slash - rel) : 0u);
}
inline bool Dirty(const char* rel) {
    if (g_allDirty) return true;
    const uint32_t h = FolderHash(rel);
    AcquireSRWLockShared(&g_lk);
    bool d = false;
    for (uint32_t i = 0; i < g_dirtyCount && !d; ++i) d = g_dirty[i] == h;
    ReleaseSRWLockShared(&g_lk);
    if (d) _InterlockedIncrement(&g_dirtyHits);
    return d;
}
// rel = a name (file or folder) whose folder changed; all = an odd name / a folder changed
inline void MarkDirty(const char* rel, bool all) {
    if (all || !rel) { _InterlockedExchange(&g_allDirty, 1); return; }
    const uint32_t h = FolderHash(rel);
    AcquireSRWLockExclusive(&g_lk);
    bool have = false;
    for (uint32_t i = 0; i < g_dirtyCount && !have; ++i) have = g_dirty[i] == h;
    if (!have) { if (g_dirtyCount < kDirty) g_dirty[g_dirtyCount++] = h; else _InterlockedExchange(&g_allDirty, 1); }
    ReleaseSRWLockExclusive(&g_lk);
}

// Exists answer for a normalized relative name. false = the table cannot say (not ready / dirty / volatile): ask the old way.
inline bool Attributes(const char* rel, DWORD* attributes, DWORD* error) {
    if (!Ready() || ftab::Volatile(rel) || Dirty(rel)) return false;
    const uint32_t n = uint32_t(strlen(rel));
    if (const ftab::Entry* e = ftab::Find(g_base, rel, n)) { *attributes = e->attributes; *error = 0; _InterlockedIncrement(&g_found); return true; }
    const char* slash = strrchr(rel, '\\');
    const bool parentKnown = !slash || ftab::Find(g_base, rel, uint32_t(slash - rel)) != nullptr;
    *attributes = INVALID_FILE_ATTRIBUTES;
    *error = parentKnown ? ERROR_FILE_NOT_FOUND : ERROR_PATH_NOT_FOUND;
    _InterlockedIncrement(&g_absent);
    return true;
}

inline void Forget(HANDLE h) {
    AcquireSRWLockExclusive(&g_lk);
    for (Note& x : g_notes)
        if (x.handle == uintptr_t(h)) x.handle = 0;
    ReleaseSRWLockExclusive(&g_lk);
}
// the exe opened rel (read-only, OPEN_EXISTING) as h. Always forgets an older note of the same handle value first.
inline void NoteOpen(HANDLE h, const char* rel) {
    if (!h || h == INVALID_HANDLE_VALUE) return;
    Forget(h);
    if (!rel || !Ready() || ftab::Volatile(rel) || Dirty(rel)) return;
    const uint32_t n = uint32_t(strlen(rel));
    if (n > ftab::kRelMax) return;
    const ftab::Entry* e = ftab::Find(g_base, rel, n);
    if (!e || (e->attributes & ftab::kAttrDirectory)) return;
    AcquireSRWLockExclusive(&g_lk);
    Note& x = g_notes[g_noteNext++ % kNotes];
    x.handle = uintptr_t(h); x.relBytes = n; x.size = e->size; x.writeTime = e->writeTime;
    memcpy(x.rel, rel, n + 1);
    ReleaseSRWLockExclusive(&g_lk);
    _InterlockedIncrement(&g_noted);
}
// the stream of handle h gets its context: name + size + time from the table (true), or false (old way: ask Windows)
inline bool TakeOpen(HANDLE h, char (&rel)[ftab::kRelMax + 1], uint32_t* relBytes, uint64_t* size, uint64_t* writeTime) {
    if (!g_base) return false;
    bool ok = false;
    AcquireSRWLockShared(&g_lk);
    for (const Note& x : g_notes)
        if (x.handle == uintptr_t(h)) {
            memcpy(rel, x.rel, x.relBytes + 1); *relBytes = x.relBytes; *size = x.size; *writeTime = x.writeTime;
            ok = true;
            break;
        }
    ReleaseSRWLockShared(&g_lk);
    if (ok) _InterlockedIncrement(&g_taken);
    return ok;
}

}  // namespace ftabc
