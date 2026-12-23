// pic_dump.cpp (linux_p L4, 22.12.2026) - every picture file of the game through d3d9/picture.h (the decoder of the facade's d3dx), one line each:
// what the game would get (size, levels, faces, format, the format named in the image info, kind of file) and an FNV-1a hash of all decoded bytes,
// for argb=0 and argb=1 (D3DX asked for no format / for A8R8G8B8). Windows: WIC decodes PNG / JPG / BMP (the goldens, made by this program on the
// main PC, not by the game). Linux: libpng / libjpeg / our BMP. d3d9/linux/pic_check.py compares the two lists; pictures decoded by a codec are
// also written raw (BGRA) so that JPG can be compared with a tolerance. Four BMP files made here (8 / 24 / 32 bits, both row orders) go too.
//   pic_dump <game folder> OUT.tsv RAWDIR         Windows and Linux: walks the folder
//   pic_dump - OUT.tsv RAWDIR                     reads a tar stream (ustar / GNU long names / pax) from stdin: the game is not copied to Linux
// PIC_PLANT=tga (a fault put in on purpose): one byte of every TGA picture changed after decoding; the check must catch it.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>                                               // Linux: DXVK-native's (numbers and structs only)
#include <d3d9.h>
#include "../../d3d9/picture.h"
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>
namespace x32 { void glog(const char* f, ...) { va_list a; va_start(a, f); vfprintf(stderr, f, a); va_end(a); fputc('\n', stderr); } }
using namespace x32; using namespace x32::gfx; namespace fs = std::filesystem;
static FILE* g_out; static std::string g_raw; static bool g_plant; static unsigned g_files, g_bad;
static unsigned long long fnv(unsigned long long h, const u8* p, size_t n) { for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 1099511628211ull; return h; }
static bool picture(const std::string& name) {
    const size_t d = name.rfind('.'); if (d == std::string::npos) return false; std::string e = name.substr(d); for (auto& c : e) c = (char)tolower((unsigned char)c);
    return e == ".dds" || e == ".tga" || e == ".png" || e == ".jpg" || e == ".jpeg" || e == ".bmp";
}
static void one(const std::string& rel, const u8* p, size_t n) {
    ++g_files;
    for (int argb = 0; argb < 2; ++argb) {
        Image im; const bool ok = decode(p, (u32)n, im, argb != 0); unsigned long long h = 1469598103934665603ull; size_t bytes = 0;
        if (ok) {
            const bool packed = im.own.size() == 1 && im.lv.size() == 1 && memcmp(p, "DDS ", 4);   // TGA / codec: one 32-bit level
            if (packed) { std::vector<u8>& o = im.own[0]; if (g_plant && im.file == 2 && !o.empty()) o[o.size() / 2] ^= 1; h = fnv(h, o.data(), o.size()); bytes = o.size(); }
            else for (u32 f = 0; f < im.faces; ++f) for (u32 l = 0; l < im.mips; ++l) {
                const Size s = size_of(im.fmt, sub(im.w, l), sub(im.h, l), sub(im.d, l));
                if (f * im.mips + l < im.lv.size()) { h = fnv(h, im.lv[f * im.mips + l], s.bytes); bytes += s.bytes; }
            }
            if (argb == 0 && packed && im.file != 2 && !g_raw.empty()) {   // codec pictures: raw BGRA for the tolerance compare
                std::string f = rel; for (auto& c : f) if (c == '/' || c == '\\' || c == ':') c = '_'; if (FILE* r = fopen((g_raw + "/" + f + ".raw").c_str(), "wb")) { fwrite(im.own[0].data(), 1, im.own[0].size(), r); fclose(r); }
            }
        } else ++g_bad;
        fprintf(g_out, "%s\t%d\t%d\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%zu\t%016llx\n", rel.c_str(), argb, ok ? 1 : 0, im.w, im.h, im.d, im.mips, im.faces, im.fmt, im.said, im.type, im.file, bytes, h);
    }
}
static std::vector<u8> bmp(u32 bpp, bool topDown) {                // a 37 x 21 picture with a pattern, 8 (palette) / 24 / 32 bits
    const u32 W = 37, H = 21, row = (W * bpp + 31) / 32 * 4, pal = bpp == 8 ? 1024 : 0, off = 54 + pal, size = off + row * H; std::vector<u8> b(size);
    auto put = [&](u32 at, u32 v, u32 n) { memcpy(&b[at], &v, n); };
    b[0] = 'B'; b[1] = 'M'; put(2, size, 4); put(10, off, 4); put(14, 40, 4); put(18, W, 4); put(22, topDown ? (u32)-(s32)H : H, 4); put(26, 1, 2); put(28, bpp, 2); put(34, row * H, 4);
    for (u32 i = 0; i < pal / 4; ++i) { b[54 + 4 * i] = (u8)(i * 7); b[55 + 4 * i] = (u8)(255 - i); b[56 + 4 * i] = (u8)(i * 3 + 1); }
    for (u32 y = 0; y < H; ++y) for (u32 x = 0; x < W; ++x) { u8* t = &b[off + y * row + x * (bpp / 8)]; const u8 v[4] = {(u8)(x * 7 + y), (u8)(y * 11), (u8)(x ^ y * 5), (u8)(x * y)}; memcpy(t, v, bpp / 8); }
    return b;
}
// ---- tar stream
static bool read_all(std::vector<u8>& b, size_t n) { b.resize(n); size_t got = 0; while (got < n) { const size_t k = fread(b.data() + got, 1, n - got, stdin); if (!k) return false; got += k; } return true; }
static void tar_stream() {
    std::vector<u8> head, data; std::string longName;
    while (read_all(head, 512)) {
        if (!head[0]) break; char sz[13]{}; memcpy(sz, &head[124], 12); const size_t n = strtoull(sz, nullptr, 8), pad = (n + 511) / 512 * 512; const char type = (char)head[156];
        std::string name(reinterpret_cast<char*>(&head[0]), strnlen(reinterpret_cast<char*>(&head[0]), 100)); if (head[345]) name = std::string(reinterpret_cast<char*>(&head[345]), strnlen(reinterpret_cast<char*>(&head[345]), 155)) + "/" + name;
        if (!read_all(data, pad)) break;
        if (type == 'L') { longName.assign(reinterpret_cast<char*>(data.data()), strnlen(reinterpret_cast<char*>(data.data()), n)); continue; }
        if (type == 'x') { const std::string t(reinterpret_cast<char*>(data.data()), n); const size_t a = t.find(" path="); if (a != std::string::npos) longName = t.substr(a + 6, t.find('\n', a) - a - 6); continue; }
        if (!longName.empty()) { name = longName; longName.clear(); }
        if ((type == '0' || type == 0) && picture(name)) { if (name.rfind("./", 0) == 0) name = name.substr(2); one(name, data.data(), n); }
    }
}
int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "pic_dump <game folder>|- OUT.tsv [RAWDIR]\n"); return 2; }
    g_out = fopen(argv[2], "w"); if (!g_out) return 2; if (argc > 3) { g_raw = argv[3]; fs::create_directories(g_raw); } g_plant = getenv("PIC_PLANT") && !strcmp(getenv("PIC_PLANT"), "tga");
    for (u32 bpp : {8u, 24u, 32u}) for (bool td : {false, true}) { const auto b = bmp(bpp, td); one("synthetic/bmp" + std::to_string(bpp) + (td ? "_top" : "") + ".bmp", b.data(), b.size()); }
    if (!strcmp(argv[1], "-")) tar_stream();
    else {
        std::vector<fs::path> all; for (auto& e : fs::recursive_directory_iterator(argv[1])) if (e.is_regular_file() && picture(e.path().string())) all.push_back(e.path());
        std::sort(all.begin(), all.end());
        for (auto& p : all) {
            FILE* f = nullptr;
#ifdef _WIN32
            f = _wfopen(p.c_str(), L"rb");
#else
            f = fopen(p.c_str(), "rb");
#endif
            if (!f) continue; std::vector<u8> b((size_t)fs::file_size(p)); const size_t k = fread(b.data(), 1, b.size(), f); fclose(f); b.resize(k);
            const std::u8string u = fs::relative(p, argv[1]).generic_u8string(); const std::string rel(u.begin(), u.end()); one(rel, b.data(), b.size());   // UTF-8 names, as tar gives them on Linux
        }
    }
    fclose(g_out); printf("pic_dump: %u files, %u decodes failed\n", g_files, g_bad); return 0;
}
