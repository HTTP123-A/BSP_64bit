// fault sim C (real data): the start state of zlib compress() 0xBC9610 (ecx = dest, edx = &destLen, [1] = src, [2] = srcLen) as the save/profile archive
// (BSP_SaveStorage_CompressPendingBlock 0xBD48F0) calls it at the quit: REAL bytes (game files listed in $FS_DATA/list.txt), source and destination in
// guarded heap blocks (gmalloc: red zones with ORA_GUARD=1), destination of compressBound size like the game. With --all every lane C row of the deflate tree
// runs on the C++ side, under the guarded heap: an overrun of pending_buf, window, head/prev or the destination is caught where the made-up states never reach.
#include "setup.h"
#include <fstream>
#include <iterator>
static std::vector<std::vector<char>>& zfiles() {
    static std::vector<std::vector<char>> F; static bool done = false; if (done) return F; done = true; const char* d = getenv("FS_DATA"); if (!d) return F;
    std::ifstream l(std::string(d) + "/list.txt"); std::string n; while (l >> n) { std::ifstream f(std::string(d) + "/" + n, std::ios::binary); std::vector<char> b((std::istreambuf_iterator<char>(f)), {}); if (!b.empty()) F.push_back(std::move(b)); }
    return F; }
SETUP(0xBC9610) {
    auto& F = zfiles(); if (F.empty()) return; const auto& f = F[random((u32)F.size())]; const u32 sz = (u32)f.size(), k = random(10);
    const u32 most = k < 5 ? 4096u : k < 8 ? 70000u : 300000u; u32 len = 1 + random(std::min(sz, most)); if (len > sz) len = sz; const u32 off = random(sz - len + 1);
    const u32 src = x32::gmalloc(len, false); std::memcpy((void*)(uintptr_t)src, f.data() + off, len);
    const u32 bound = len + (len >> 12) + (len >> 14) + 11 + 13;          // compressBound (0xBC9630) + the archive's own room
    const u32 dst = x32::gmalloc(bound, false), dl = x32::gmalloc(4, true); set(dl, bound);
    c.ecx = dst; c.edx = dl; arg(1) = src; arg(2) = len;
}
