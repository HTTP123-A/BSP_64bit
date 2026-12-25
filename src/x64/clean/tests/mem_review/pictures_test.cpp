// flags: -Iclean/tests/mem_review/no_codecs
// pictures_test.cpp - picture files whose sizes do not fit in 32 bits or are more than the file holds (d3d9/picture.h), and the box of a texture upload that is
// larger than its record (d3d9/upload_box.h, used by renderer/src/host_dx11/bsp_r4host.cpp: Windows only, the rest of it is not run here).
#include "guest_test.h"
#include "no_codecs/d3d9_formats.h"
#include "../../../d3d9/picture.h"
#include "../../../d3d9/upload_box.h"
using x32::gfx::Image;
static bool read(std::vector<u8> file, Image& im) { auto* exact = new u8[file.size()]; std::memcpy(exact, file.data(), file.size()); const bool good = x32::gfx::decode(exact, u32(file.size()), im, false); return good; }   // not freed: Image points into it
static std::vector<u8> tga(u32 type, u32 w, u32 h, u32 bits, size_t bytes) { std::vector<u8> f(18 + bytes, 0x81); std::memset(f.data(), 0, 18); f[2] = u8(type); f[12] = u8(w); f[13] = u8(w >> 8); f[14] = u8(h); f[15] = u8(h >> 8); f[16] = u8(bits); return f; }
TEST("a TGA of 4 GB and one that is cut") {
    for (const auto [type, w, h, bytes, good] : {std::tuple{2, 32768, 32768, 64, false}, {10, 32768, 32768, 64, false}, {10, 65535, 65535, 640, false}, {2, 4, 4, 64, true}, {2, 4, 4, 63, false}, {10, 128, 2, 640, true}, {10, 2, 128, 640, true}, {10, 4, 4, 5, false}, {2, 16384, 16384, 64, false}, {2, 20000, 1, 80000, false}, {2, 16384, 1, 65536, true}}) {
        Image im; CHECK(read(tga(u32(type), u32(w), u32(h), 32, size_t(bytes)), im) == good); if (good) CHECK(im.own[0].size() == size_t(w) * h * 4);
    }
}
static std::vector<u8> dds(u32 w, u32 h, u32 d, u32 format, size_t bytes) { std::vector<u8> f(128 + bytes, 7); std::memset(f.data(), 0, 128); auto* x = reinterpret_cast<u32*>(f.data()); x[0] = MAKEFOURCC('D', 'D', 'S', ' '); x[3] = h; x[4] = w; x[6] = d; x[7] = 1; x[20] = 4; x[21] = format; if (d) x[28] = 0x200000; return f; }
TEST("a DDS whose level size is 0 in 32 bits") {
    for (const auto [w, h, d, format, bytes, good] : {std::tuple{16384u, 16384u, 0u, u32(D3DFMT_A32B32G32R32F), 256, false}, {1024u, 1024u, 4096u, u32(D3DFMT_A8R8G8B8), 256, false}, {4096u, 1024u, 1024u, u32(D3DFMT_A8R8G8B8), 256, false}, {4u, 4u, 0u, u32(D3DFMT_A32B32G32R32F), 256, true}, {8u, 4u, 2u, u32(D3DFMT_A8R8G8B8), 256, true}, {1u, 1u, 2048u, u32(D3DFMT_A8R8G8B8), 8192, true}, {1u, 1u, 4096u, u32(D3DFMT_A8R8G8B8), 16384, false}, {4u, 4u, 0u, u32(MAKEFOURCC('D', 'X', 'T', '5')), 16, true}, {4u, 4u, 0u, u32(MAKEFOURCC('D', 'X', 'T', '5')), 15, false}}) {
        Image im; CHECK(read(dds(w, h, d, format, size_t(bytes)), im) == good);
    }
    auto f = dds(16384, 16384, 0, 0, 64); auto* x = reinterpret_cast<u32*>(f.data()); x[20] = 0x40; x[22] = 32; x[23] = 0xFF; x[24] = 0xFF00; x[25] = 0xFF0000; x[28] = 0x200000; x[6] = 1024; Image im; CHECK(!read(f, im));   // a layout that is converted: 2^40 bytes
}
struct Box { u32 left, top, front, right, bottom, back; };
TEST("the box of an upload") {
    for (const auto [w9, w11, blocks] : {std::array{512u, 516u, 128u}, {513u, 516u, 129u}, {1u, 4u, 1u}}) { Box b{0, 0, 0, w11, w11, 1}; keepInRecord(b, blocks * 16, blocks, 16, 4); CHECK(b.right == blocks * 4); CHECK(b.bottom == blocks * 4); (void)w9; }
    Box part{8, 16, 0, 24, 516, 1}; keepInRecord(part, 4 * 8, 10, 8, 4); CHECK(part.right == 24); CHECK(part.bottom == 56); Box plain{3, 5, 0, 10, 9, 1}; keepInRecord(plain, 7 * 4, 4, 4, 1); CHECK(plain.right == 10); CHECK(plain.bottom == 9);
}
