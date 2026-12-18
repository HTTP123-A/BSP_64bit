// mmodload_src.h - B11 [mmodload]: where the DLL reads an .mmod from (claude2 b11_mmod_replace, 09/12/2026).
// CHUA THU trong game. Implementation: bottom of mmodload_core.cpp (the native CMakeLists already compiles that file,
// so the merge needs no CMake change). Evidence for the name rule: HOOK_NOTES.md section 3.
//
// The exe never opens "bullets/us100.mmod" as a loose path: BSP_VFS_ResolveOrderedCandidates (0xBDDC80) tries
//   1. the name itself (after '\' -> '/'),
//   2. every extension prefix registered for the extension (0xBDDAA0 / 0xBDC680): prefix + path + "." + ext.
//      BSP_Application_RegisterResourceSearchPaths 0x738360 registers exactly one for .mmod: 0x7398AB "models\" (0xCFEEC4)
//      with "mmod" (0xCFEEBC) through BSP_VFS_RegisterExtensionPrefix 0xBE1480,
//   3. (no search group is registered for "mmod") every prefix + base name + "." + ext,
// each candidate through BSP_VFS_ResolveInMounts 0xBDD6E0 (all mounts, priority order). B11 SHADOW read the name as a
// loose path relative to the exe, so the 27 + 9 names without "models/" (bullets/..., sky\skybox.mmod,
// structures\vizen_lebego_dolgok\..., gui/atlacconyil.mmod) were "nofile" although they exist as loose files under
// models\ (the KK installer removed mpak\ and bsp.mpkg; the same entries are "models/bullets/..." in the Steam packs).
//
// Source modes ([mmodload] source=):
//   vfs  (default) bspvfs::Vfs (MOD\migrate\vfs, the B12 library): game folder as a DirectoryArchive (priority 10, loose
//        files win), <game>\mpak\**\*.mpak (priority 0), <game>\bsp.mpkg (priority 5, key read from the exe), and an
//        optional extra pack folder (priority -1). Mounted by a background thread at Install; a load that arrives
//        earlier waits up to vfs_wait_ms, then counts as "not ready" (shadow: skipped, replace: exe parses).
//   file B11 behaviour (CreateFile on <root>\candidate) but with the same candidate order: loose files only.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace mmodload {

struct SrcConfig {
    int mode = 1;                          // 0 file, 1 vfs
    std::wstring root;                     // game folder (exe folder)
    std::wstring exePath;                  // MPKG key (VA 0xE144F0)
    int mountDir = 1;                      // root as DirectoryArchive (priority 10)
    int mountMpak = 1;                     // root\mpak\**\*.mpak (priority 0), when the folder exists
    int mountMpkg = 1;                     // root\bsp.mpkg (priority 5), when the file exists
    std::wstring extraMpak;                // more *.mpak (priority -1), e.g. the Steam packs; empty = none
    std::string ext = "mmod";              // extension the prefixes apply to (exe compares it without case)
    std::vector<std::string> prefixes{"models/"};   // exe: "models\" (0xCFEEC4)
    uint32_t waitMs = 10000;               // vfs: how long a load waits for the mount thread
};

enum SrcErr { SRC_OK = 0, SRC_NOT_READY, SRC_NOT_FOUND, SRC_TOO_BIG, SRC_READ_FAIL };
struct SrcResult {
    SrcErr err = SRC_NOT_FOUND;
    std::string resolved;                  // candidate that was found
    int cand = -1;                         // index of that candidate (0 = the name itself)
    int kind = -1;                         // -1 loose file (source=file), 0 mpak, 1 mpkg, 2 directory (bspvfs::Archive::Kind)
    uint64_t size = 0;
    unsigned long winErr = 0;              // source=file: last CreateFile error
};

// exe order (0xBDDC80), duplicates removed; out[0] is the name itself with '/' separators
void CandidateNames(const std::string& name, const SrcConfig& c, std::vector<std::string>& out);

class Source {
public:
    ~Source();
    void Configure(const SrcConfig& c);    // before Start / Mount
    bool Mount(std::string* report);       // synchronous mount (vfs); true when at least one mount succeeded
    void Start();                          // vfs: Mount on a background thread; file: nothing to do
    bool WaitReady(uint32_t ms) const;
    bool Ready() const { return ready_ != 0; }
    SrcResult Load(const char* name, uint64_t maxBytes, std::vector<uint8_t>& out) const;
    const SrcConfig& Config() const { return c_; }
    std::string MountReport() const;       // filled by Mount
private:
    static unsigned long __stdcall Thread(void* self);
    SrcConfig c_;
    void* vfs_ = nullptr;                  // bspvfs::Vfs*
    void* event_ = nullptr;                // manual-reset event, set when the mount finished (ok or not)
    volatile long ready_ = 0;
    std::string report_;
};

}  // namespace mmodload
