// file_table.h - "one table made by BSP.exe" for open / size / time / exists (claude2 finish4_files_1412, 14/12/2026). CHUA THU in game.
// Shared by BOTH sides: x64 BSP.exe builds it (host\file_table_host.cpp, [entry] file_table=1), the x86 DLL reads it
// (dll\features\load_cache.cpp: GetFileAttributesA answers; modules\vfs\hook\vfs_hook.cpp: size / time of a stream without asking Windows).
//
// What it is: BSP.exe lists the game folder ONCE at start (FindFirstFileExW, recursive, plain ASCII names only), sorts nothing, and
// writes one read-only table into a pagefile-backed section "Local\bsp_ftab_<launcherPid>" (name also in the environment variable
// BSP_FTAB). The table never changes after state = kReady; the DLL maps it once (a few MB) and looks names up without locks.
// Folders the game, our DLL or the host write to while the game runs (Volatile() below) are NOT in the table: the DLL asks Windows
// for them, exactly as before. Files the exe creates / deletes / moves in other folders mark that folder "dirty" in the DLL (it asks
// Windows for it from then on).
//
// Names: relative to the game folder, lower case ASCII, '\' separators, no "." / ".." parts, no trailing '\'. Folders are entries too
// (attributes with FILE_ATTRIBUTE_DIRECTORY), so "parent folder missing" (ERROR_PATH_NOT_FOUND) can be told from "file missing".
//
// Layout (all fixed-width, identical for x86 / x64, static_asserted):
//   Header 4096 B | Entry[count] (32 B) | uint32 bucket[bucketCount] (entry index + 1, 0 = empty, linear probe) | names (zero-terminated)
// Rules of the 32/64 border as in vfs_link.h: no pointers / size_t / bool / enum members, store-release of state after everything.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <intrin.h>

#if !defined(_M_IX86) && !defined(_M_X64)
#error "file_table.h: x86 / x64 only (TSO memory order is assumed)"
#endif

namespace ftab {

constexpr uint32_t kMagic = 0x42415446;          // 'FTAB'
constexpr uint32_t kVersion = 1;
constexpr uint32_t kHeaderBytes = 4096;
constexpr uint32_t kEntryBytes = 32;
constexpr uint32_t kMaxEntries = 1u << 20;        // ~39k files today
constexpr uint32_t kMaxNameBytes = 64u << 20;
constexpr uint32_t kRelMax = 259;                 // longest relative name (bytes, without the zero)
constexpr const char* kEnvName = "BSP_FTAB";      // environment variable with the mapping name (set by BSP.exe only when built)
constexpr const char* kMapPrefix = "Local\\bsp_ftab_";
// Header.state
constexpr uint32_t kBuilding = 0, kReady = 1, kFailed = 3;
// Entry attribute bit for "directory" (same value as FILE_ATTRIBUTE_DIRECTORY, without windows.h)
constexpr uint32_t kAttrDirectory = 0x10;

#pragma pack(push, 1)
struct Header {                           // 4096 B
    uint32_t magic;                       // 0
    uint32_t version;                     // 4
    uint32_t headerBytes;                 // 8
    uint32_t totalBytes;                  // 12   whole mapping
    volatile uint32_t state;              // 16   kBuilding -> kReady (store release, after every other byte) or kFailed
    uint32_t hostPid;                     // 20
    uint32_t count;                       // 24   entries
    uint32_t bucketCount;                 // 28   power of two >= 2 * count
    uint32_t entriesOffset;               // 32
    uint32_t bucketsOffset;               // 36
    uint32_t namesOffset;                 // 40
    uint32_t nameBytes;                   // 44
    uint32_t buildMs;                     // 48   time BSP.exe took to list the folder
    uint32_t files;                       // 52   entries that are files
    uint32_t folders;                     // 56   entries that are folders
    uint32_t skippedNonAscii;             // 60   names left out (non-ASCII, too long)
    uint32_t skippedVolatile;             // 64   folders / root files left out because the game writes there (Volatile)
    uint32_t pad[1007];                   // 68
};
struct Entry {                            // 32 B
    uint32_t nameOffset;                  // 0    from namesOffset
    uint16_t nameBytes;                   // 4    without the zero
    uint16_t pad;                         // 6
    uint32_t attributes;                  // 8    WIN32_FIND_DATA dwFileAttributes
    uint32_t hash;                        // 12   Hash(name)
    uint64_t size;                        // 16   file size (0 for folders)
    uint64_t writeTime;                   // 24   FILETIME ftLastWriteTime (as GetFileInformationByHandle gives it)
};
#pragma pack(pop)
static_assert(sizeof(Header) == kHeaderBytes, "ftab::Header size");
static_assert(sizeof(Entry) == kEntryBytes, "ftab::Entry size");
static_assert(offsetof(Header, state) == 16 && offsetof(Header, count) == 24 && offsetof(Header, bucketCount) == 28 &&
              offsetof(Header, namesOffset) == 40 && offsetof(Header, skippedVolatile) == 64, "ftab::Header layout");
static_assert(offsetof(Entry, attributes) == 8 && offsetof(Entry, hash) == 12 && offsetof(Entry, size) == 16 &&
              offsetof(Entry, writeTime) == 24, "ftab::Entry layout");

inline uint32_t LoadAcquire(const volatile uint32_t* p) { const uint32_t v = *p; _ReadWriteBarrier(); return v; }
inline void StoreRelease(volatile uint32_t* p, uint32_t v) { _ReadWriteBarrier(); *p = v; }

// FNV-1a 32 over the (already normalized) name
inline uint32_t Hash(const char* s, uint32_t n) {
    uint32_t h = 2166136261u;
    for (uint32_t i = 0; i < n; ++i) { h ^= static_cast<uint8_t>(s[i]); h *= 16777619u; }
    return h ? h : 1u;
}

inline bool StartsWith(const char* s, const char* with) { return strncmp(s, with, strlen(with)) == 0; }

// Folders and root files that the game, our DLL or the host write while the game runs (same list as load_cache.cpp Written() had):
// never in the table, always answered by Windows. rel = normalized relative name.
inline bool Volatile(const char* rel) {
    if (rel[0] == '_') return true;
    if (!strchr(rel, '\\')) {
        const char* dot = strrchr(rel, '.');
        if (!dot) return false;
        static const char* const kExt[] = {".log", ".txt", ".tsv", ".csv", ".json", ".jsonl", ".bin", ".dmp", ".png", ".ini", ".cfg", ".dat", ".tmp"};
        for (const char* e : kExt)
            if (!strcmp(dot, e)) return true;
        return false;
    }
    static const char* const kTop[] = {"profiles\\", "analysis\\", "save", "r4_capture\\", "hook_calls", "loading_lists\\", "user_folders\\",
                                       "filestore\\", "persistent_data\\"};
    for (const char* t : kTop)
        if (StartsWith(rel, t)) return true;
    return false;
}
// a top-level folder name (no '\') that is Volatile as a folder ("profiles", "save*", ...): BSP.exe does not descend into it
inline bool VolatileFolder(const char* top) {
    if (top[0] == '_') return true;
    static const char* const kTop[] = {"profiles", "analysis", "r4_capture", "loading_lists", "user_folders", "filestore", "persistent_data"};
    for (const char* t : kTop)
        if (!strcmp(top, t)) return true;
    return StartsWith(top, "save") || StartsWith(top, "hook_calls");
}

inline bool HeaderValid(const Header* h, uint32_t mappedBytes) {
    if (h->magic != kMagic || h->version != kVersion || h->headerBytes != kHeaderBytes || h->totalBytes > mappedBytes) return false;
    if (h->count > kMaxEntries || h->nameBytes > kMaxNameBytes || !h->bucketCount || (h->bucketCount & (h->bucketCount - 1))) return false;
    if (h->bucketCount < h->count) return false;
    const uint64_t eEnd = uint64_t(h->entriesOffset) + uint64_t(h->count) * kEntryBytes;
    const uint64_t bEnd = uint64_t(h->bucketsOffset) + uint64_t(h->bucketCount) * 4u;
    const uint64_t nEnd = uint64_t(h->namesOffset) + h->nameBytes;
    return h->entriesOffset >= kHeaderBytes && eEnd <= h->bucketsOffset && bEnd <= h->namesOffset && nEnd <= h->totalBytes;
}

// Looks a normalized name up. null = not in the table. base = start of the mapping (Header). Reads only; no lock (table is immutable).
inline const Entry* Find(const void* base, const char* rel, uint32_t n) {
    const Header* h = static_cast<const Header*>(base);
    const uint8_t* b = static_cast<const uint8_t*>(base);
    const Entry* e = reinterpret_cast<const Entry*>(b + h->entriesOffset);
    const uint32_t* bucket = reinterpret_cast<const uint32_t*>(b + h->bucketsOffset);
    const char* names = reinterpret_cast<const char*>(b + h->namesOffset);
    const uint32_t hash = Hash(rel, n), mask = h->bucketCount - 1;
    for (uint32_t i = 0; i <= mask; ++i) {
        const uint32_t v = bucket[(hash + i) & mask];
        if (!v) return nullptr;
        if (v > h->count) return nullptr;   // corrupt: treat as "not known"
        const Entry& x = e[v - 1];
        if (x.hash == hash && x.nameBytes == n && x.nameOffset + uint64_t(n) < h->nameBytes && memcmp(names + x.nameOffset, rel, n) == 0)
            return &x;
    }
    return nullptr;
}

// "Local\bsp_ftab_<pid>" without printf
inline void MapName(char* buf, size_t n, uint32_t pid) {
    size_t i = 0; const char* p = kMapPrefix; while (p[i] && i + 1 < n) { buf[i] = p[i]; ++i; }
    char d[12]; int k = 0; uint32_t v = pid; do { d[k++] = static_cast<char>('0' + v % 10); v /= 10; } while (v && k < 11);
    while (k > 0 && i + 1 < n) buf[i++] = d[--k];
    if (n) buf[i < n ? i : n - 1] = 0;
}

}  // namespace ftab
