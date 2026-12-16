// snapshot.cpp - the Linux host loads a world snapshot of the game (LINUX_TEST_HOST.md §6): the pages of one moment of a real mission at their own
// guest addresses, so that the game's code (exe on one side, ours on the other) runs on the real state instead of on objects a test makes up.
//
//   Input : SNP1 of capture_calls.cpp (boot\capture_calls.txt: snapshot=1 snapshot_after=N; reader tools/faultsim/capture/snapread.py), or a full-memory
//           minidump made into SNP1 by linux/tools/dump2snap.py. Plain, .gz or .zst (read through gzip / zstd).
//   Pages : image data 0xE08000..0x10A0000 over the oracle's (its start-up values of the CRT kept, as ori::load_dump keeps them); every other region in
//           its 64 KB granules, mapped with MAP_FIXED_NOREPLACE where nothing lies yet. What falls on the oracle's own memory (TEB, stubs, stack, heap,
//           arena, the program at 0x70000000..0x7F000000) cannot be taken: counted as lost, and named, so a case that needs it is known to be blind.
//   Cases : every page is tracked by the oracle (write protected; a write keeps the old page): ori::cool() at the start of a case puts back
//           everything a case wrote, so each case, exe or ours, starts from the snapshot itself.
#include "snapshot.h"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>
#include <sys/mman.h>
#include <vector>

namespace ori {
void track(x32::u32 a, x32::u32 n);
void hooks_window(bool open);
void cool();
}
namespace linuxhost {
namespace {
using u32 = unsigned; using u64 = unsigned long long; using u8 = unsigned char;
constexpr u32 kData = 0xE08000, kDataEnd = 0x10A0000, kImageEnd = 0x1270000, kGranule = 0x10000;
struct Area { u32 at, size; const char* name; };
constexpr Area kOracle[] = {{0x05000000, 0x10000, "TEB"}, {0x06000000, 0x40000, "stubs"}, {0x08000000, 0x100000, "stack"}, {0x0D000000, 0x2000000, "heap"},
                            {0x0F800000, 0x400000, "arena"}, {0x0FFF0000, 0x1000, "stop"}, {0x70000000, 0x0F000000, "program"}};
std::set<u32> granules;                                                  // the 64 KB pieces the snapshot brought
const char* oracleArea(u32 a) { for (const Area& r : kOracle) if (a - r.at < r.size) return r.name; return nullptr; }
// the CRT state the oracle made for its own thread at start (rt.cpp load / load_dump): TLS getters, heap handle, locks
constexpr u32 kKeep[] = {0x109DE38, 0x109DE3C, 0x109DE40, 0x109E1BC, 0x109DD84, 0x109DD90, 0xE15B00, 0xE15AFC, 0x109EEA0, 0x109EEA4};
constexpr u32 kLocks = 0xE16478, kLocksSize = 8 * 36;
u8* P(u32 a) { return reinterpret_cast<u8*>(static_cast<uintptr_t>(a)); }
std::FILE* openStream(const std::string& path, bool& piped) {
    const auto ends = [&](const char* e) { return path.size() > std::strlen(e) && path.compare(path.size() - std::strlen(e), std::string::npos, e) == 0; };
    piped = ends(".gz") || ends(".zst");
    if (!piped) return std::fopen(path.c_str(), "rb");
    std::string q = "'"; for (char c : path) { if (c == '\'') q += "'\\''"; else q += c; } q += "'";
    return popen(((ends(".gz") ? "gzip -dc " : "zstd -dcq ") + q).c_str(), "r");
}
}  // namespace

bool loadSnapshot(const std::string& path, SnapshotInfo& info, std::string& error) {
    bool piped = false;
    std::FILE* f = openStream(path, piped);
    if (!f) { error = "cannot open " + path; return false; }
    u32 head[4];
    if (std::fread(head, 4, 4, f) != 4 || head[0] != 0x31504E53u) { error = "not a SNP1 snapshot: " + path; piped ? pclose(f) : std::fclose(f); return false; }
    std::memcpy(&info.missionClock, &head[2], 4); info.pid = head[3];
    ori::hooks_window(true);                                               // image data writable, the oracle's pages as they were at its start
    u32 old[std::size(kKeep)]; for (size_t i = 0; i < std::size(kKeep); ++i) old[i] = *reinterpret_cast<u32*>(P(kKeep[i]));
    std::vector<u8> locks(P(kLocks), P(kLocks) + kLocksSize);
    std::set<u32>& mapped = granules;
    std::vector<u8> buffer;
    bool ok = true;
    for (;;) {
        u32 tag;
        if (std::fread(&tag, 4, 1, f) != 1) { error = "snapshot cut short (no END1)"; ok = false; break; }
        if (tag == 0x31444E45u) break;
        if (tag != 0x31474552u) { error = "bad record in the snapshot"; ok = false; break; }
        u32 r[3];
        if (std::fread(r, 4, 3, f) != 3) { error = "snapshot cut short"; ok = false; break; }
        const u32 base = r[0], length = r[1];
        buffer.resize(length);
        if (length && std::fread(buffer.data(), 1, length, f) != length) { error = "snapshot cut short in a region"; ok = false; break; }
        ++info.regions;
        for (u64 a = base; a < static_cast<u64>(base) + length;) {        // page by page: each one lands, or is counted where it was lost
            const u32 at = static_cast<u32>(a), n = std::min<u32>(0x1000 - (at & 0xFFF), static_cast<u32>(base + static_cast<u64>(length) - a));
            const u8* from = buffer.data() + (a - base);
            a += n;
            if (at < kData || a > 0xE0000000ull) { info.skipped += n; continue; }                                   // image code: the same file on both sides
            if (at < kDataEnd) { std::memcpy(P(at), from, n); info.imageData += n; continue; }
            if (at < kImageEnd) { info.skipped += n; continue; }               // .ultra sections and the like: the oracle's own image
            if (const char* area = oracleArea(at)) { info.lost += n; info.lostIn[area] += n; continue; }
            const u32 granule = at & ~(kGranule - 1);
            if (!mapped.count(granule)) {
                void* q = mmap(P(granule), kGranule, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE | MAP_NORESERVE, -1, 0);
                if (q != P(granule)) { if (q != MAP_FAILED) munmap(q, kGranule); info.lost += n; info.lostIn["taken by the process"] += n; continue; }
                mapped.insert(granule);
            }
            std::memcpy(P(at), from, n);
            info.heap += n;
        }
    }
    piped ? pclose(f) : std::fclose(f);
    for (size_t i = 0; i < std::size(kKeep); ++i) *reinterpret_cast<u32*>(P(kKeep[i])) = old[i];
    std::memcpy(P(kLocks), locks.data(), kLocksSize);
    for (u32 g : mapped) ori::track(g, kGranule);                          // write protected from now on: a case's writes are put back by cool()
    ori::hooks_window(false);                                              // = freeze: this is what every case starts from
    info.granules = static_cast<u32>(mapped.size());
    return ok;
}
void backToSnapshot() { ori::cool(); }

std::vector<u32> findObjects(u32 table, u32 offset, u32 tableThere) {     // objects in the snapshot's own pages: +0 = table and +offset = tableThere
    std::vector<u32> out;
    for (u32 g : granules)
        for (u32 a = g; a < g + kGranule; a += 4)
            if (*reinterpret_cast<const u32*>(P(a)) == table && (!offset || (a + offset < g + kGranule ? *reinterpret_cast<const u32*>(P(a + offset)) == tableThere
                                                                                                     : granules.count((a + offset) & ~(kGranule - 1)) && *reinterpret_cast<const u32*>(P(a + offset)) == tableThere)))
                out.push_back(a);
    return out;
}
bool inSnapshot(u32 a) { return granules.count(a & ~(kGranule - 1)) || (a >= kData && a < kDataEnd); }
}  // namespace linuxhost
