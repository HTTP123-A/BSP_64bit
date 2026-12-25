// png_write.h (linux_native R3, 21.12.2026) - the DX11 host's PNG files on Linux (Windows writes them with WIC): 8-bit RGBA. Input is the host's BGRA rows,
// alpha already 255. lxparity 24.12: the player's screenshot key writes with this too, and "stored" blocks made every picture 8 MB at 1080p and 33 MB at 4K,
// many times the Windows file. Now rows are filtered and packed by the system's zlib (libz.so.1, looked up at run time: no link dependency; dpkg itself
// needs it, so every Ubuntu has it). Without it the old stored blocks: a bigger file, the same picture.
#pragma once
#include <cstdint>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <dlfcn.h>
#include <string>
#include <vector>
namespace bsppng {
inline uint32_t crc(const uint8_t* p, size_t n, uint32_t c = 0xFFFFFFFFu) {
    static uint32_t t[256]; static bool init = false;
    if (!init) { for (uint32_t i = 0; i < 256; i++) { uint32_t k = i; for (int j = 0; j < 8; j++) k = k & 1 ? 0xEDB88320u ^ (k >> 1) : k >> 1; t[i] = k; } init = true; }
    for (size_t i = 0; i < n; i++) c = t[(c ^ p[i]) & 255] ^ (c >> 8);
    return c;
}
inline void be32(std::vector<uint8_t>& v, uint32_t x) { v.push_back(x >> 24); v.push_back(x >> 16); v.push_back(x >> 8); v.push_back(x); }
inline void chunk(std::vector<uint8_t>& out, const char* type, const std::vector<uint8_t>& d) {
    be32(out, (uint32_t)d.size()); std::vector<uint8_t> td(type, type + 4); td.insert(td.end(), d.begin(), d.end());
    out.insert(out.end(), td.begin(), td.end()); be32(out, crc(td.data(), td.size()) ^ 0xFFFFFFFFu);
}
inline bool pack(const std::vector<uint8_t>& raw, std::vector<uint8_t>& z) {   // zlib stream with real compression; false = no zlib here
    // zlib's uLong is size_t on 64-bit Linux
    using Bound = size_t (*)(size_t); using Compress = int (*)(uint8_t*, size_t*, const uint8_t*, size_t, int);
    static void* const lib = dlopen("libz.so.1", RTLD_NOW | RTLD_LOCAL); if (!lib) return false;
    const auto bound = (Bound)dlsym(lib, "compressBound"); const auto compress = (Compress)dlsym(lib, "compress2"); if (!bound || !compress) return false;
    size_t n = bound(raw.size()); z.resize(n); if (compress(z.data(), &n, raw.data(), raw.size(), 4) != 0) { z.clear(); return false; }
    z.resize(n); return true;
}
inline void stored(const std::vector<uint8_t>& raw, std::vector<uint8_t>& z) {
    z = {0x78, 0x01}; uint32_t a = 1, b = 0;
    for (uint8_t c : raw) { a = (a + c) % 65521; b = (b + a) % 65521; }
    for (size_t at = 0; at < raw.size() || at == 0;) {
        const size_t n = std::min<size_t>(65535, raw.size() - at); const bool last = at + n >= raw.size();
        z.push_back(last ? 1 : 0); z.push_back(n & 255); z.push_back(n >> 8); z.push_back(~n & 255); z.push_back((~n >> 8) & 255);
        z.insert(z.end(), raw.begin() + at, raw.begin() + at + n); at += n; if (last) break;
    }
    be32(z, (b << 16) | a);
}
// one row with the PNG filter that leaves the smallest differences (none is never better for a drawn picture): 1 left, 2 above, 4 Paeth
inline void filtered(std::vector<uint8_t>& raw, const uint8_t* row, const uint8_t* up, size_t n) {
    static thread_local std::vector<uint8_t> t[3]; int best = 0; uint64_t low = ~0ull;
    for (int k = 0; k < 3; k++) {
        t[k].resize(n); uint8_t* o = t[k].data(); uint64_t sum = 0;
        for (size_t i = 0; i < n; i++) {
            const int l = i >= 4 ? row[i - 4] : 0, u = up[i], c = i >= 4 ? up[i - 4] : 0; int p = k == 0 ? l : u;
            if (k == 2) { const int pa = std::abs(u - c), pb = std::abs(l - c), pc = std::abs(l + u - 2 * c); p = pa <= pb && pa <= pc ? l : pb <= pc ? u : c; }
            o[i] = (uint8_t)(row[i] - p); sum += (uint64_t)std::abs((int)(int8_t)o[i]);
        }
        if (sum < low) { low = sum; best = k; }
    }
    static const uint8_t kind[3] = {1, 2, 4}; raw.push_back(kind[best]); raw.insert(raw.end(), t[best].begin(), t[best].end());
}
inline bool writeBGRA(const std::string& path, uint32_t w, uint32_t h, const uint8_t* bgra) {
    const size_t n = (size_t)w * 4; std::vector<uint8_t> raw, row(n), up(n, 0), z; raw.reserve((n + 1) * h);
    for (uint32_t y = 0; y < h; y++) {
        const uint8_t* r = bgra + (size_t)y * n; for (uint32_t x = 0; x < w; x++) { row[x * 4] = r[x * 4 + 2]; row[x * 4 + 1] = r[x * 4 + 1]; row[x * 4 + 2] = r[x * 4]; row[x * 4 + 3] = r[x * 4 + 3]; }
        filtered(raw, row.data(), up.data(), n); row.swap(up);
    }
    if (!pack(raw, z)) stored(raw, z);
    std::vector<uint8_t> out = {0x89, 'P', 'N', 'G', 13, 10, 26, 10}, ih;
    be32(ih, w); be32(ih, h); ih.insert(ih.end(), {8, 6, 0, 0, 0});
    chunk(out, "IHDR", ih); chunk(out, "IDAT", z); chunk(out, "IEND", {});
    std::remove(path.c_str());   // a new file, never a write into a hard-linked one (as the Windows path)
    FILE* f = fopen(path.c_str(), "wb"); if (!f) return false;
    const bool ok = fwrite(out.data(), 1, out.size(), f) == out.size(); return fclose(f) == 0 && ok;
}
}  // namespace bsppng
