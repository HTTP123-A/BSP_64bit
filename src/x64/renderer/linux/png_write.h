// png_write.h (linux_native R3, 21.12.2026) - the DX11 host's PNG files on Linux (Windows writes them with WIC): 8-bit RGBA, deflate
// "stored" blocks (no compression; the pictures are for checks, size does not matter). Input is the host's BGRA rows, alpha already 255.
#pragma once
#include <cstdint>
#include <cstdio>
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
inline bool writeBGRA(const std::string& path, uint32_t w, uint32_t h, const uint8_t* bgra) {
    std::vector<uint8_t> raw; raw.reserve((size_t)(w * 4 + 1) * h);
    for (uint32_t y = 0; y < h; y++) { raw.push_back(0); const uint8_t* r = bgra + (size_t)y * w * 4; for (uint32_t x = 0; x < w; x++) { raw.push_back(r[x * 4 + 2]); raw.push_back(r[x * 4 + 1]); raw.push_back(r[x * 4]); raw.push_back(r[x * 4 + 3]); } }
    std::vector<uint8_t> z = {0x78, 0x01}; uint32_t a = 1, b = 0;
    for (uint8_t c : raw) { a = (a + c) % 65521; b = (b + a) % 65521; }
    for (size_t at = 0; at < raw.size() || at == 0;) {
        const size_t n = std::min<size_t>(65535, raw.size() - at); const bool last = at + n >= raw.size();
        z.push_back(last ? 1 : 0); z.push_back(n & 255); z.push_back(n >> 8); z.push_back(~n & 255); z.push_back((~n >> 8) & 255);
        z.insert(z.end(), raw.begin() + at, raw.begin() + at + n); at += n; if (last) break;
    }
    be32(z, (b << 16) | a);
    std::vector<uint8_t> out = {0x89, 'P', 'N', 'G', 13, 10, 26, 10}, ih;
    be32(ih, w); be32(ih, h); ih.insert(ih.end(), {8, 6, 0, 0, 0});
    chunk(out, "IHDR", ih); chunk(out, "IDAT", z); chunk(out, "IEND", {});
    std::remove(path.c_str());   // a new file, never a write into a hard-linked one (as the Windows path)
    FILE* f = fopen(path.c_str(), "wb"); if (!f) return false;
    const bool ok = fwrite(out.data(), 1, out.size(), f) == out.size(); return fclose(f) == 0 && ok;
}
}  // namespace bsppng
