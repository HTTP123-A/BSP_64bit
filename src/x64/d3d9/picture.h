// picture.h - the picture files of d3dx.cpp, decoded without the rest of the facade (so a test program can use it): DDS (copied as it is, odd RGB
// layouts made A8R8G8B8), TGA, and PNG / JPG / BMP (some .dds files of the menus are PNG or JPG inside). Windows: the Windows codec (WIC), as before.
// Linux (L4): PNG through the system's libpng16 and JPG through libjpeg (8, libjpeg-turbo), both loaded at run time (dlopen: the program starts and
// runs without them, those pictures then fail and the first says so); BMP (uncompressed 8 / 24 / 32 bits) decoded here. The rules of WIC are kept:
// 32-bit BGRA rows; format X8R8G8B8 where WIC's own pixel format is 24-bit RGB/BGR, 32-bit BGR or 8-bit gray (then alpha is 255), else A8R8G8B8.
// Checked against WIC on every picture of the game (tests/d3d9/pic_dump.cpp).
#pragma once
#include "formats.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>
namespace x32 { typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; void glog(const char* fmt, ...); }
namespace x32::gfx {
static inline u32 low_bit(u32 m) { u32 b = 0; while (b < 31 && !(m >> b & 1)) ++b; return b; }
struct Image { u32 w = 0, h = 0, d = 1, mips = 1, faces = 1, fmt = 0, said = 0, type = D3DRTYPE_TEXTURE, file = 0; std::vector<const u8*> lv; std::vector<std::vector<u8>> own; };   // lv[face * mips + level]: rows packed, slices one after another. said = format in the image info, where it differs from what we make
struct Size { u32 row, rows; u64 bytes; };                                 // memreview: bytes in 64 bits, 16384 x 16384 x 16 is 0 in 32
static inline Size size_of(u32 f, u32 w, u32 h, u32 d) { u32 n, k; format_bytes((D3DFORMAT)f, n, k); const u32 row = (w + k - 1) / k * n, rows = (h + k - 1) / k; return {row, rows, (u64)row * rows * d}; }
static inline u32 sub(u32 v, u32 l) { return std::max(1u, v >> l); }
// any RGB layout -> A8R8G8B8, alpha 255 where the picture has none
static inline std::vector<u8> to_argb(const u8* p, u32 count, u32 bpp, const u32 m[4]) {
    std::vector<u8> o(count * 4); u32 sh[4]{}, mx[4]{}; for (u32 i = 0; i < 4; ++i) if (m[i]) { const u32 b = low_bit(m[i]); sh[i] = b; mx[i] = m[i] >> b; } static const u32 AT[4] = {2, 1, 0, 3};
    for (u32 k = 0; k < count; ++k, p += bpp / 8) { u32 v = 0; memcpy(&v, p, bpp / 8); for (u32 i = 0; i < 4; ++i) o[k * 4 + AT[i]] = m[i] ? (u8)(((v & m[i]) >> sh[i]) * 255ull / mx[i]) : i == 3 ? 255 : 0; } return o;
}
static inline bool dds(const u8* p, u32 n, Image& im, bool argb) {         // argb = the caller wants A8R8G8B8
    if (n < 128) return false; const u32* h = (const u32*)p; const u32 flags = h[20], four = h[21], bpp = h[22], *m = h + 23, caps2 = h[28]; im.file = 4; im.h = h[3]; im.w = h[4]; im.mips = std::max(1u, h[7]); if (!im.w || !im.h || im.w > 16384 || im.h > 16384 || im.mips > 15) return false;
    if (caps2 & 0x200) { im.faces = 6; im.type = D3DRTYPE_CUBETEXTURE; } else if (caps2 & 0x200000) { im.d = std::max(1u, h[6]); im.type = D3DRTYPE_VOLUMETEXTURE; } if (im.d > 2048) return false;   // the largest a graphics card takes
    const u32 am = flags & 1 ? m[3] : 0; auto is = [&](u32 b, u32 r, u32 g, u32 bl, u32 a) { return bpp == b && m[0] == r && m[1] == g && m[2] == bl && am == a; }; u32 raw = 0; bool conv = false;
    if (flags & 4) im.fmt = four; else if (flags & 0x20000) im.fmt = bpp == 8 ? D3DFMT_L8 : flags & 1 ? D3DFMT_A8L8 : D3DFMT_L16; else if (flags & 2 && !(flags & 0x40)) im.fmt = D3DFMT_A8;
    else if (flags & 0x40) { im.fmt = is(32, 0xFF0000, 0xFF00, 0xFF, 0xFF000000) ? D3DFMT_A8R8G8B8 : is(32, 0xFF0000, 0xFF00, 0xFF, 0) ? D3DFMT_X8R8G8B8 : is(16, 0xF800, 0x7E0, 0x1F, 0) ? D3DFMT_R5G6B5 : is(16, 0x7C00, 0x3E0, 0x1F, 0x8000) ? D3DFMT_A1R5G5B5 : is(16, 0x7C00, 0x3E0, 0x1F, 0) ? D3DFMT_X1R5G5B5 :
            is(16, 0xF00, 0xF0, 0xF, 0xF000) ? D3DFMT_A4R4G4B4 : is(24, 0xFF0000, 0xFF00, 0xFF, 0) ? D3DFMT_R8G8B8 : is(32, 0xFF, 0xFF00, 0xFF0000, 0xFF000000) ? D3DFMT_A8B8G8R8 : is(32, 0xFF, 0xFF00, 0xFF0000, 0) ? D3DFMT_X8B8G8R8 : 0; if (im.fmt == 0 && bpp != 16 && bpp != 24 && bpp != 32) return false;
        raw = bpp; conv = argb ? im.fmt != D3DFMT_A8R8G8B8 : !im.fmt || im.fmt == D3DFMT_R8G8B8 || im.fmt == D3DFMT_A8B8G8R8 || im.fmt == D3DFMT_X8B8G8R8; }
    if (!im.fmt && !raw) return false; if (four == MAKEFOURCC('D', 'X', '1', '0') && flags & 4) return false;
    const u32 masks[4] = {m[0], m[1], m[2], am}; u32 at = 128; for (u32 f = 0; f < im.faces; ++f) for (u32 l = 0; l < im.mips; ++l) {
        const u32 w = sub(im.w, l), hh = sub(im.h, l), d = sub(im.d, l); const u64 b = conv ? (u64)w * hh * d * (raw / 8) : size_of(im.fmt, w, hh, d).bytes;
        if (b > n - at) { if (f || !l) return false; im.mips = l; glog("d3dx: DDS %ux%u is cut off after %u levels", im.w, im.h, l); break; }      // a file that ends early keeps the levels it has
        if (conv) { im.own.push_back(to_argb(p + at, w * hh * d, raw, masks)); im.lv.push_back(im.own.back().data()); } else im.lv.push_back(p + at); at += (u32)b; }
    im.said = im.fmt ? im.fmt : (u32)D3DFMT_A8R8G8B8; if (conv) im.fmt = argb || am ? D3DFMT_A8R8G8B8 : D3DFMT_X8R8G8B8; return true;
}
static inline bool tga(const u8* p, u32 n, Image& im) {
    if (n < 18 || p[1] > 1) return false; const u32 type = p[2], bpp = p[16], w = p[12] | p[13] << 8, h = p[14] | p[15] << 8, b = bpp / 8; if ((type != 2 && type != 10) || (bpp != 24 && bpp != 32) || !w || !h) return false;
    if (w > 16384 || h > 16384 || (u64)w * h > (type == 2 ? n / b : (u64)n * 128 / (b + 1))) return false;                    // memreview: the limit of dds(), and a file too short for its picture (a packet of 1 + b bytes is 128 pixels at most)
    u32 at = 18 + p[0] + (p[1] ? (p[5] | p[6] << 8) * ((p[7] + 7) / 8) : 0); std::vector<u8> o(w * h * 4); const u32 count = w * h; u32 k = 0;
    auto px = [&](u32 i, const u8* s) { const u32 y = i / w, yy = p[17] & 0x20 ? y : h - 1 - y, x = p[17] & 0x10 ? w - 1 - i % w : i % w; u8* t = &o[(yy * w + x) * 4]; t[0] = s[0]; t[1] = s[1]; t[2] = s[2]; t[3] = b == 4 ? s[3] : 255; };
    while (k < count && at < n) {
        if (type == 2) { if (at + b > n) break; px(k++, p + at); at += b; continue; }
        const u32 c = p[at++], run = (c & 127) + 1; for (u32 i = 0; i < run && k < count && at + b <= n; ++i) { px(k++, p + at); if (!(c & 128)) at += b; } if (c & 128) at += b;
    }
    if (k < count) return false; im.file = 2; im.w = w; im.h = h; im.said = b == 3 ? D3DFMT_R8G8B8 : 0; im.fmt = b == 4 ? D3DFMT_A8R8G8B8 : D3DFMT_X8R8G8B8; im.own.push_back(std::move(o)); im.lv = {im.own[0].data()}; return true;
}
#ifdef _WIN32
}
#include <wincodec.h>
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")
namespace x32::gfx {
static inline bool codec(const u8* p, u32 n, Image& im) {                  // PNG, JPG, BMP: some .dds files of the menus are PNG or JPG inside
    im.file = p[0] == 0x89 ? 3 : p[0] == 0xFF ? 1 : 0; const HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED); bool ok = false; IWICImagingFactory* f = nullptr; IWICStream* s = nullptr; IWICBitmapDecoder* d = nullptr; IWICBitmapFrameDecode* fr = nullptr; IWICFormatConverter* cv = nullptr; GUID pf{}; UINT w = 0, h = 0;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f))) && SUCCEEDED(f->CreateStream(&s)) && SUCCEEDED(s->InitializeFromMemory((BYTE*)p, n)) && SUCCEEDED(f->CreateDecoderFromStream(s, nullptr, WICDecodeMetadataCacheOnDemand, &d)) && SUCCEEDED(d->GetFrame(0, &fr)) &&
        SUCCEEDED(fr->GetPixelFormat(&pf)) && SUCCEEDED(f->CreateFormatConverter(&cv)) && SUCCEEDED(cv->Initialize(fr, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) && SUCCEEDED(cv->GetSize(&w, &h)) && w && h) {
        std::vector<u8> o((size_t)w * h * 4); ok = SUCCEEDED(cv->CopyPixels(nullptr, w * 4, (UINT)o.size(), o.data())); im.w = w; im.h = h; im.own.push_back(std::move(o)); im.lv = {im.own[0].data()};
        im.fmt = pf == GUID_WICPixelFormat24bppBGR || pf == GUID_WICPixelFormat24bppRGB || pf == GUID_WICPixelFormat32bppBGR || pf == GUID_WICPixelFormat8bppGray ? D3DFMT_X8R8G8B8 : D3DFMT_A8R8G8B8;
    }
    for (IUnknown* u : {(IUnknown*)cv, (IUnknown*)fr, (IUnknown*)d, (IUnknown*)s, (IUnknown*)f}) if (u) u->Release(); if (SUCCEEDED(co)) CoUninitialize(); return ok;
}
#else
}
#include <dlfcn.h>
#include <csetjmp>
#include <cstdio>
#include <png.h>
#include <jpeglib.h>
namespace x32::gfx {
namespace picl {
inline void absent(const char* what) { static int said; if (!said++) glog("d3dx: %s: PNG/JPG pictures cannot be read on this system", what); }
inline void* lib(const char* const* names) { for (const char* const* n = names; *n; ++n) if (void* h = dlopen(*n, RTLD_NOW | RTLD_LOCAL)) return h; return nullptr; }
// PNG: libpng's simplified API, straight BGRA, 8 bits a channel. WIC's own format is 24-bit for RGB 8-bit and 8-bit gray: those come as X8R8G8B8, alpha 255
inline bool png(const u8* p, u32 n, Image& im) {
    static const char* const names[] = {"libpng16.so.16", "libpng16.so", nullptr}; static void* h = lib(names);
    static auto begin = h ? (int (*)(png_imagep, png_const_voidp, size_t))dlsym(h, "png_image_begin_read_from_memory") : nullptr;
    static auto finish = h ? (int (*)(png_imagep, png_const_colorp, void*, png_int_32, void*))dlsym(h, "png_image_finish_read") : nullptr;
    static auto done = h ? (void (*)(png_imagep))dlsym(h, "png_image_free") : nullptr;
    if (!begin || !finish || !done) { absent("no libpng16.so.16"); return false; }
    if (n < 33) return false; const u32 depth = p[24], type = p[25];                   // IHDR: bit depth, colour type
    png_image pi; memset(&pi, 0, sizeof pi); pi.version = PNG_IMAGE_VERSION; if (!begin(&pi, p, n)) return false;
    pi.format = PNG_FORMAT_BGRA; std::vector<u8> o((size_t)pi.width * pi.height * 4); const bool ok = finish(&pi, nullptr, o.data(), (png_int_32)pi.width * 4, nullptr) != 0; done(&pi); if (!ok) return false;
    const bool x8 = depth == 8 && (type == 2 || type == 0); if (x8) for (size_t i = 3; i < o.size(); i += 4) o[i] = 255;
    im.w = pi.width; im.h = pi.height; im.fmt = x8 ? D3DFMT_X8R8G8B8 : D3DFMT_A8R8G8B8; im.own.push_back(std::move(o)); im.lv = {im.own[0].data()}; return true;
}
// JPG: libjpeg 8 (libjpeg-turbo), BGRA out, the integer IDCT and the smooth upsampling as libjpeg's defaults (WIC's JPEG decoder is of the same
// family; a few levels of difference are possible and the check allows them). Colour and gray: X8R8G8B8; CMYK: A8R8G8B8
struct JErr { jpeg_error_mgr pub; jmp_buf jump; };
inline void jexit(j_common_ptr c) { longjmp(((JErr*)c->err)->jump, 1); }
inline void jquiet(j_common_ptr, int) {}
inline bool jpg(const u8* p, u32 n, Image& im) {
    static const char* const names[] = {"libjpeg.so.8", "libjpeg.so", nullptr}; static void* h = lib(names);
#define PICL_J(f) static auto f##_ = h ? (decltype(&::f))dlsym(h, #f) : nullptr;
    PICL_J(jpeg_std_error) PICL_J(jpeg_CreateDecompress) PICL_J(jpeg_mem_src) PICL_J(jpeg_read_header) PICL_J(jpeg_start_decompress) PICL_J(jpeg_read_scanlines) PICL_J(jpeg_finish_decompress) PICL_J(jpeg_destroy_decompress)
#undef PICL_J
    if (!jpeg_std_error_ || !jpeg_CreateDecompress_ || !jpeg_mem_src_ || !jpeg_read_header_ || !jpeg_start_decompress_ || !jpeg_read_scanlines_ || !jpeg_finish_decompress_ || !jpeg_destroy_decompress_) { absent("no libjpeg.so.8"); return false; }
    jpeg_decompress_struct c; JErr e; c.err = jpeg_std_error_(&e.pub); e.pub.error_exit = jexit; e.pub.emit_message = jquiet; std::vector<u8> o; volatile bool made = false;
    if (setjmp(e.jump)) { if (made) jpeg_destroy_decompress_(&c); return false; }
    jpeg_CreateDecompress_(&c, JPEG_LIB_VERSION, sizeof c); made = true; jpeg_mem_src_(&c, (unsigned char*)p, n);
    if (jpeg_read_header_(&c, TRUE) != JPEG_HEADER_OK) { jpeg_destroy_decompress_(&c); return false; }
    const bool cmyk = c.num_components == 4; c.out_color_space = cmyk ? JCS_CMYK : JCS_EXT_BGRA; c.dct_method = JDCT_ISLOW; jpeg_start_decompress_(&c);
    o.resize((size_t)c.output_width * c.output_height * 4);
    while (c.output_scanline < c.output_height) { JSAMPROW row = o.data() + (size_t)c.output_scanline * c.output_width * 4; jpeg_read_scanlines_(&c, &row, 1); }
    if (cmyk) for (size_t i = 0; i < o.size(); i += 4) { const u32 C = o[i], M = o[i + 1], Y = o[i + 2], K = o[i + 3]; o[i] = (u8)(Y * K / 255); o[i + 1] = (u8)(M * K / 255); o[i + 2] = (u8)(C * K / 255); o[i + 3] = 255; }   // Adobe's inverted CMYK
    im.w = c.output_width; im.h = c.output_height; im.fmt = cmyk ? D3DFMT_A8R8G8B8 : D3DFMT_X8R8G8B8; jpeg_finish_decompress_(&c); jpeg_destroy_decompress_(&c); im.own.push_back(std::move(o)); im.lv = {im.own[0].data()}; return true;
}
// BMP: BITMAPINFOHEADER and later, uncompressed (BI_RGB, and BI_BITFIELDS with the 5/6/5 or 8/8/8 masks), 8 bits with palette, 16, 24, 32 bits; rows bottom-up or top-down.
// WIC: 24 and 32 bits are X8R8G8B8 (the fourth byte of 32 bits is not alpha), palette and 16 bits are A8R8G8B8 with alpha 255
inline bool bmp(const u8* p, u32 n, Image& im) {
    if (n < 54) return false; u32 off, hs, comp, bpp, used; s32 w, h; memcpy(&off, p + 10, 4); memcpy(&hs, p + 14, 4); memcpy(&w, p + 18, 4); memcpy(&h, p + 22, 4); bpp = p[28] | p[29] << 8; memcpy(&comp, p + 30, 4); memcpy(&used, p + 46, 4);
    if (hs < 40 || w <= 0 || h == 0 || w > 16384 || std::abs(h) > 16384 || (comp != 0 && comp != 3) || (bpp != 8 && bpp != 16 && bpp != 24 && bpp != 32)) return false;
    u32 m[3] = {bpp == 16 ? 0x7C00u : 0xFF0000u, bpp == 16 ? 0x3E0u : 0xFF00u, bpp == 16 ? 0x1Fu : 0xFFu}; if (comp == 3) { if (14 + hs + (hs == 40 ? 12 : 0) > n) return false; memcpy(m, p + (hs == 40 ? 54 : 54), 12); }
    const u32 W = (u32)w, H = (u32)std::abs(h), row = (W * bpp + 31) / 32 * 4; if (off > n || (u64)row * H > n - off) return false; const u8* pal = p + 14 + hs; if (!used) used = bpp == 8 ? 256 : 0;
    std::vector<u8> o((size_t)W * H * 4); u32 sh[3], mx[3]; for (int i = 0; i < 3; ++i) { sh[i] = low_bit(m[i]); mx[i] = m[i] >> sh[i]; if (!mx[i]) return false; }
    for (u32 y = 0; y < H; ++y) {
        const u8* s = p + off + (size_t)(h > 0 ? H - 1 - y : y) * row; u8* t = &o[(size_t)y * W * 4];
        for (u32 x = 0; x < W; ++x, t += 4) {
            if (bpp == 8) { const u32 i = s[x]; if (i < used && 14 + hs + 4 * i + 3 < n) { t[0] = pal[4 * i]; t[1] = pal[4 * i + 1]; t[2] = pal[4 * i + 2]; } else t[0] = t[1] = t[2] = 0; }
            else if (bpp == 24 && comp == 0) { t[0] = s[3 * x]; t[1] = s[3 * x + 1]; t[2] = s[3 * x + 2]; }
            else { u32 v = 0; memcpy(&v, s + x * (bpp / 8), bpp / 8); for (int i = 0; i < 3; ++i) t[2 - i] = (u8)(((v & m[i]) >> sh[i]) * 255ull / mx[i]); }
            t[3] = 255;
        }
    }
    im.w = W; im.h = H; im.fmt = (bpp == 24 || bpp == 32) ? D3DFMT_X8R8G8B8 : D3DFMT_A8R8G8B8; im.own.push_back(std::move(o)); im.lv = {im.own[0].data()}; return true;
}
}
static inline bool codec(const u8* p, u32 n, Image& im) {
    im.file = p[0] == 0x89 ? 3 : p[0] == 0xFF ? 1 : 0;
    return im.file == 3 ? picl::png(p, n, im) : im.file == 1 ? picl::jpg(p, n, im) : picl::bmp(p, n, im);
}
#endif
// the picture in memory -> im; argb = the caller wants A8R8G8B8 (D3DX's format argument)
static inline bool decode(const u8* p, u32 n, Image& im, bool argb) {
    if (!p || n < 18) return false; if (!memcmp(p, "DDS ", 4)) return dds(p, n, im, argb);
    if (!memcmp(p, "\x89PNG", 4) || (p[0] == 0xFF && p[1] == 0xD8) || (p[0] == 'B' && p[1] == 'M')) return codec(p, n, im); return tga(p, n, im);
}
}
