// d3dx.cpp - the 14 functions the exe imports from d3dx9_40.dll, written by us. Pictures: DDS (copied as it is), TGA, PNG / JPG / BMP through the Windows codec.
// Difference to d3dx9: a picture whose size is no power of two keeps its size (d3dx9 stretches it to the next one); the exe only uses the size from the image info.
#include "facade.h"
#include <wincodec.h>
#include <algorithm>
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")
namespace x32::gfx {
static const HRESULT BAD_DATA = (HRESULT)0x88760B59;               // D3DXERR_INVALIDDATA
struct Image { u32 w = 0, h = 0, d = 1, mips = 1, faces = 1, fmt = 0, said = 0, type = D3DRTYPE_TEXTURE, file = 0; std::vector<const u8*> lv; std::vector<std::vector<u8>> own; };   // lv[face * mips + level]: rows packed, slices one after another. said = format in the image info, where it differs from what we make
struct Size { u32 row, rows, bytes; };
static Size size_of(u32 f, u32 w, u32 h, u32 d) { u32 n, k; format_size((D3DFORMAT)f, n, k); const u32 row = (w + k - 1) / k * n, rows = (h + k - 1) / k; return {row, rows, row * rows * d}; }
static u32 sub(u32 v, u32 l) { return std::max(1u, v >> l); }
// any RGB layout -> A8R8G8B8, alpha 255 where the picture has none
static std::vector<u8> to_argb(const u8* p, u32 count, u32 bpp, const u32 m[4]) {
    std::vector<u8> o(count * 4); u32 sh[4]{}, mx[4]{}; for (u32 i = 0; i < 4; ++i) if (m[i]) { unsigned long b; _BitScanForward(&b, m[i]); sh[i] = b; mx[i] = m[i] >> b; } static const u32 AT[4] = {2, 1, 0, 3};
    for (u32 k = 0; k < count; ++k, p += bpp / 8) { u32 v = 0; memcpy(&v, p, bpp / 8); for (u32 i = 0; i < 4; ++i) o[k * 4 + AT[i]] = m[i] ? (u8)(((v & m[i]) >> sh[i]) * 255ull / mx[i]) : i == 3 ? 255 : 0; } return o;
}
static bool dds(const u8* p, u32 n, Image& im, bool argb) {         // argb = the caller wants A8R8G8B8
    if (n < 128) return false; const u32* h = (const u32*)p; const u32 flags = h[20], four = h[21], bpp = h[22], *m = h + 23, caps2 = h[28]; im.file = 4; im.h = h[3]; im.w = h[4]; im.mips = std::max(1u, h[7]); if (!im.w || !im.h || im.w > 16384 || im.h > 16384 || im.mips > 15) return false;
    if (caps2 & 0x200) { im.faces = 6; im.type = D3DRTYPE_CUBETEXTURE; } else if (caps2 & 0x200000) { im.d = std::max(1u, h[6]); im.type = D3DRTYPE_VOLUMETEXTURE; }
    const u32 am = flags & 1 ? m[3] : 0; auto is = [&](u32 b, u32 r, u32 g, u32 bl, u32 a) { return bpp == b && m[0] == r && m[1] == g && m[2] == bl && am == a; }; u32 raw = 0; bool conv = false;
    if (flags & 4) im.fmt = four; else if (flags & 0x20000) im.fmt = bpp == 8 ? D3DFMT_L8 : flags & 1 ? D3DFMT_A8L8 : D3DFMT_L16; else if (flags & 2 && !(flags & 0x40)) im.fmt = D3DFMT_A8;
    else if (flags & 0x40) { im.fmt = is(32, 0xFF0000, 0xFF00, 0xFF, 0xFF000000) ? D3DFMT_A8R8G8B8 : is(32, 0xFF0000, 0xFF00, 0xFF, 0) ? D3DFMT_X8R8G8B8 : is(16, 0xF800, 0x7E0, 0x1F, 0) ? D3DFMT_R5G6B5 : is(16, 0x7C00, 0x3E0, 0x1F, 0x8000) ? D3DFMT_A1R5G5B5 : is(16, 0x7C00, 0x3E0, 0x1F, 0) ? D3DFMT_X1R5G5B5 :
            is(16, 0xF00, 0xF0, 0xF, 0xF000) ? D3DFMT_A4R4G4B4 : is(24, 0xFF0000, 0xFF00, 0xFF, 0) ? D3DFMT_R8G8B8 : is(32, 0xFF, 0xFF00, 0xFF0000, 0xFF000000) ? D3DFMT_A8B8G8R8 : is(32, 0xFF, 0xFF00, 0xFF0000, 0) ? D3DFMT_X8B8G8R8 : 0; if (im.fmt == 0 && bpp != 16 && bpp != 24 && bpp != 32) return false;
        raw = bpp; conv = argb ? im.fmt != D3DFMT_A8R8G8B8 : !im.fmt || im.fmt == D3DFMT_R8G8B8 || im.fmt == D3DFMT_A8B8G8R8 || im.fmt == D3DFMT_X8B8G8R8; }
    if (!im.fmt && !raw) return false; if (four == MAKEFOURCC('D', 'X', '1', '0') && flags & 4) return false;
    const u32 masks[4] = {m[0], m[1], m[2], am}; u32 at = 128; for (u32 f = 0; f < im.faces; ++f) for (u32 l = 0; l < im.mips; ++l) {
        const u32 w = sub(im.w, l), hh = sub(im.h, l), d = sub(im.d, l), b = conv ? w * hh * d * (raw / 8) : size_of(im.fmt, w, hh, d).bytes;
        if (b > n - at) { if (f || !l) return false; im.mips = l; glog("d3dx: DDS %ux%u is cut off after %u levels", im.w, im.h, l); break; }      // a file that ends early keeps the levels it has
        if (conv) { im.own.push_back(to_argb(p + at, w * hh * d, raw, masks)); im.lv.push_back(im.own.back().data()); } else im.lv.push_back(p + at); at += b; }
    im.said = im.fmt ? im.fmt : (u32)D3DFMT_A8R8G8B8; if (conv) im.fmt = argb || am ? D3DFMT_A8R8G8B8 : D3DFMT_X8R8G8B8; return true;
}
static bool tga(const u8* p, u32 n, Image& im) {
    if (n < 18 || p[1] > 1) return false; const u32 type = p[2], bpp = p[16], w = p[12] | p[13] << 8, h = p[14] | p[15] << 8, b = bpp / 8; if ((type != 2 && type != 10) || (bpp != 24 && bpp != 32) || !w || !h) return false;
    u32 at = 18 + p[0] + (p[1] ? (p[5] | p[6] << 8) * ((p[7] + 7) / 8) : 0); std::vector<u8> o(w * h * 4); const u32 count = w * h; u32 k = 0;
    auto px = [&](u32 i, const u8* s) { const u32 y = i / w, yy = p[17] & 0x20 ? y : h - 1 - y, x = p[17] & 0x10 ? w - 1 - i % w : i % w; u8* t = &o[(yy * w + x) * 4]; t[0] = s[0]; t[1] = s[1]; t[2] = s[2]; t[3] = b == 4 ? s[3] : 255; };
    while (k < count && at < n) {
        if (type == 2) { if (at + b > n) break; px(k++, p + at); at += b; continue; }
        const u32 c = p[at++], run = (c & 127) + 1; for (u32 i = 0; i < run && k < count && at + b <= n; ++i) { px(k++, p + at); if (!(c & 128)) at += b; } if (c & 128) at += b;
    }
    if (k < count) return false; im.file = 2; im.w = w; im.h = h; im.said = b == 3 ? D3DFMT_R8G8B8 : 0; im.fmt = b == 4 ? D3DFMT_A8R8G8B8 : D3DFMT_X8R8G8B8; im.own.push_back(std::move(o)); im.lv = {im.own[0].data()}; return true;
}
static bool codec(const u8* p, u32 n, Image& im) {                  // PNG, JPG, BMP: some .dds files of the menus are PNG or JPG inside
    im.file = p[0] == 0x89 ? 3 : p[0] == 0xFF ? 1 : 0; const HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED); bool ok = false; IWICImagingFactory* f = nullptr; IWICStream* s = nullptr; IWICBitmapDecoder* d = nullptr; IWICBitmapFrameDecode* fr = nullptr; IWICFormatConverter* cv = nullptr; GUID pf{}; UINT w = 0, h = 0;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f))) && SUCCEEDED(f->CreateStream(&s)) && SUCCEEDED(s->InitializeFromMemory((BYTE*)p, n)) && SUCCEEDED(f->CreateDecoderFromStream(s, nullptr, WICDecodeMetadataCacheOnDemand, &d)) && SUCCEEDED(d->GetFrame(0, &fr)) &&
        SUCCEEDED(fr->GetPixelFormat(&pf)) && SUCCEEDED(f->CreateFormatConverter(&cv)) && SUCCEEDED(cv->Initialize(fr, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) && SUCCEEDED(cv->GetSize(&w, &h)) && w && h) {
        std::vector<u8> o((size_t)w * h * 4); ok = SUCCEEDED(cv->CopyPixels(nullptr, w * 4, (UINT)o.size(), o.data())); im.w = w; im.h = h; im.own.push_back(std::move(o)); im.lv = {im.own[0].data()};
        im.fmt = pf == GUID_WICPixelFormat24bppBGR || pf == GUID_WICPixelFormat24bppRGB || pf == GUID_WICPixelFormat32bppBGR || pf == GUID_WICPixelFormat8bppGray ? D3DFMT_X8R8G8B8 : D3DFMT_A8R8G8B8;
    }
    for (IUnknown* u : {(IUnknown*)cv, (IUnknown*)fr, (IUnknown*)d, (IUnknown*)s, (IUnknown*)f}) if (u) u->Release(); if (SUCCEEDED(co)) CoUninitialize(); return ok;
}
static bool open(u32 data, u32 n, Image& im, bool argb) {
    const u8* p = gp<u8>(data); if (!p || n < 18) return false; if (!memcmp(p, "DDS ", 4)) return dds(p, n, im, argb);
    if (!memcmp(p, "\x89PNG", 4) || (p[0] == 0xFF && p[1] == 0xD8) || (p[0] == 'B' && p[1] == 'M')) return codec(p, n, im); return tga(p, n, im);
}
static std::vector<u8> half(const u8* s, u32 w, u32 h, u32 d) {     // next smaller level of a 32-bit picture: average of 2x2x2
    const u32 W = sub(w, 1), H = sub(h, 1), D = sub(d, 1); std::vector<u8> o(W * H * D * 4);
    for (u32 z = 0; z < D; ++z) for (u32 y = 0; y < H; ++y) for (u32 x = 0; x < W; ++x) for (u32 c = 0; c < 4; ++c) { u32 v = 4; for (u32 i = 0; i < 8; ++i) { const u32 X = std::min(w - 1, x * 2 + (i & 1)), Y = std::min(h - 1, y * 2 + (i >> 1 & 1)), Z = std::min(d - 1, z * 2 + (i >> 2)); v += s[((Z * h + Y) * w + X) * 4 + c]; } o[((z * W + y) * W + x) * 4 + c] = (u8)(v >> 3); }
    return o;
}
// levels wanted: 0 = down to 1x1. Levels the file lacks are computed for 32-bit pictures; block formats get only the levels they have
static HRESULT make(Dev* d, Image& im, u32 first, u32 want, DWORD usage, u32 pool, u32* out) {
    const Kind k = im.type == D3DRTYPE_CUBETEXTURE ? K_CUBE : im.type == D3DRTYPE_VOLUMETEXTURE ? K_VOL3 : K_TEX; const u32 w = sub(im.w, first), h = sub(im.h, first), dp = sub(im.d, first), have = im.mips - first; u32 full = 1; for (u32 m = std::max({w, h, dp}); m > 1; m >>= 1) ++full;
    u32 n = want ? std::min(want, full) : full; const bool rgb = im.fmt == D3DFMT_A8R8G8B8 || im.fmt == D3DFMT_X8R8G8B8; if (n > have && !rgb) n = have;
    std::vector<std::vector<u8>> extra; std::vector<const u8*> src; for (u32 f = 0; f < im.faces; ++f) for (u32 l = 0; l < n; ++l) { if (l < have) src.push_back(im.lv[f * im.mips + first + l]); else { extra.push_back(half(src.back(), sub(w, l - 1), sub(h, l - 1), sub(dp, l - 1))); src.push_back(extra.back().data()); } }
    Lock lock; Tex* t = new_texture(d, k, w, h, dp, n, usage, (D3DFORMAT)im.fmt, (D3DPOOL)pool);
    for (u32 f = 0; f < im.faces; ++f) for (u32 l = 0; l < n; ++l) fill_level(t, f, l, src[f * n + l]);
    *out = handle(t); return D3D_OK;
}
static Dev* device(u32 g) { return (Dev*)object(g, 1u << K_DEV); }
static HRESULT texture(u32 dev, u32 data, u32 n, u32 w, u32 mips, DWORD usage, u32 fmt, u32 pool, u32 type, u32 out) {
    if (!out || !dev) return D3DERR_INVALIDCALL; m32(out) = 0; Image im; if (!open(data, n, im, fmt == D3DFMT_A8R8G8B8) || im.type != type) { glog("d3dx: picture of %u bytes at %08X cannot be read (first bytes %08X)", n, data, data && n >= 4 ? m32(data) : 0); return BAD_DATA; }
    u32 first = 0; if (w && w < 0xFFFFFFF0) while (first + 1 < im.mips && sub(im.w, first) > w) ++first;                       // the exe asks for half the size at lower texture quality: start at the level of that size
    if (fmt == D3DFMT_A8R8G8B8 && im.fmt == D3DFMT_X8R8G8B8) im.fmt = fmt; else if (fmt && fmt != im.fmt) { static int once; if (once++ < 10) glog("d3dx: format %u asked, file has %u: kept", fmt, im.fmt); } return make(device(dev), im, first, mips == 0xFFFFFFFF ? 0 : mips, usage, pool, gp<u32>(out));
}
IMP(d3dx9_40, D3DXCreateTextureFromFileInMemoryEx, 15) { RET32(texture(A(0), A(1), A(2), A(3), A(5), A(6), A(7), A(8), D3DRTYPE_TEXTURE, A(14))); }
IMP(d3dx9_40, D3DXCreateCubeTextureFromFileInMemory, 4) { RET32(texture(A(0), A(1), A(2), 0, 0, 0, 0, D3DPOOL_MANAGED, D3DRTYPE_CUBETEXTURE, A(3))); }
IMP(d3dx9_40, D3DXCreateVolumeTextureFromFileInMemory, 4) { RET32(texture(A(0), A(1), A(2), 0, 0, 0, 0, D3DPOOL_MANAGED, D3DRTYPE_VOLUMETEXTURE, A(3))); }
IMP(d3dx9_40, D3DXGetImageInfoFromFileInMemory, 3) {               // Width, Height, Depth, MipLevels, Format, ResourceType, ImageFileFormat
    Image im; const u32 p = A(0), n = A(1), o = A(2); if (!p || !n) RET32(D3DERR_INVALIDCALL); if (!open(p, n, im, false)) { glog("d3dx: no image info for %u bytes at %08X (first bytes %08X)", n, p, n >= 4 ? m32(p) : 0); RET32(BAD_DATA); }
    const u32 v[7] = {im.w, im.h, im.d, im.mips, im.said ? im.said : im.fmt, im.type, im.file}; if (o) memcpy(gp(o), v, 28); RET32(0);
}
IMP(d3dx9_40, D3DXLoadSurfaceFromSurface, 8) {                     // the exe copies a target into a system surface (screenshots); our bytes exist only for what was filled by the CPU
    Lock l; auto *d = arg<Surf*>(A(0)), *s = arg<Surf*>(A(3)); const RECT *dr = AP(RECT, 2), *sr = AP(RECT, 5); static int once; if (!once++) glog("d3dx: LoadSurfaceFromSurface copies our own bytes only, the rendered picture stays in the renderer"); if (!d || !s) RET32(D3DERR_INVALIDCALL);
    copy(s, sr, d, dr ? dr->left : 0, dr ? dr->top : 0); RET32(0);
}
static u32 refuse(const char* what) { glog("d3dx: %s is not written (developer function or picture file), answer E_FAIL", what); return (u32)E_FAIL; }
IMP(d3dx9_40, D3DXSaveSurfaceToFileA, 5) { RET32(refuse("SaveSurfaceToFile")); }
IMP(d3dx9_40, D3DXSaveTextureToFileA, 4) { RET32(refuse("SaveTextureToFile")); }
IMP(d3dx9_40, D3DXAssembleShader, 7) { if (A(5)) m32(A(5)) = 0; if (A(6)) m32(A(6)) = 0; RET32(refuse("AssembleShader")); }
IMP(d3dx9_40, D3DXCompileShader, 10) { for (u32 i = 7; i < 10; ++i) if (A(i)) m32(A(i)) = 0; RET32(refuse("CompileShader")); }
IMP(d3dx9_40, D3DXDisassembleShader, 4) { if (A(3)) m32(A(3)) = 0; RET32(refuse("DisassembleShader")); }
// ---- numbers, compared with the real d3dx9_40.dll (tests/d3d9): 65504 .. 65535 -> 0x7BFF, 65536 and more -> 0x7C00; when reading, exponent 31 is an ordinary number
static u16 to_half(u32 v) {
    const u32 s = v >> 16 & 0x8000; v &= 0x7FFFFFFF; if (v > 0x7F800000) return (u16)(s | 0x7FFF); if (v >= 0x47800000) return (u16)(s | 0x7C00); if (v > 0x477FE000) return (u16)(s | 0x7BFF); if (v < 0x38800000) { const u32 sh = 113 - (v >> 23); v = sh < 32 ? (0x800000 | (v & 0x7FFFFF)) >> sh : 0; } else v += 0xC8000000; return (u16)(s | ((v + 0xFFF + (v >> 13 & 1)) >> 13 & 0x7FFF));
}
static u32 from_half(u16 h) { const u32 s = (u32)(h & 0x8000) << 16, e = h >> 10 & 31; u32 m = h & 1023; if (e) return s | (e + 112) << 23 | m << 13; if (!m) return s; u32 x = 113; while (!(m & 1024)) { m <<= 1; --x; } return s | x << 23 | (m & 1023) << 13; }
IMP(d3dx9_40, D3DXFloat32To16Array, 3) { u16* o = AP(u16, 0); const u32* i = AP(u32, 1); for (u32 k = 0, n = A(2); k < n; ++k) o[k] = to_half(i[k]); RET32(A(0)); }
IMP(d3dx9_40, D3DXFloat16To32Array, 3) { u32* o = AP(u32, 0); const u16* i = AP(u16, 1); for (u32 k = 0, n = A(2); k < n; ++k) o[k] = from_half(i[k]); RET32(A(0)); }
IMP(d3dx9_40, D3DXMatrixRotationYawPitchRoll, 4) {                 // roll about z, then pitch about x, then yaw about y
    float* m = AP(float, 0); const float y = AF(1), p = AF(2), r = AF(3), sy = sinf(y), cy = cosf(y), sp = sinf(p), cp = cosf(p), sr = sinf(r), cr = cosf(r);
    const float v[16] = {cr * cy + sr * sp * sy, sr * cp, sr * sp * cy - cr * sy, 0, cr * sp * sy - sr * cy, cr * cp, sr * sy + cr * sp * cy, 0, cp * sy, -sp, cp * cy, 0, 0, 0, 0, 1}; memcpy(m, v, 64); RET32(A(0));
}
// ---- ID3DXConstantTable: one guest block: vtable, count, D3DXCONSTANTTABLE_DESC (12 bytes), then a D3DXCONSTANT_DESC (48 bytes) for each constant (its address is the handle), then the table of the shader (names)
static const u32 HEAD = 32; static u32 g_ct;
static void ct_ret(Cpu& c, u32 words, u32 v) { c.eax = v; c.esp += 4 + 4 * words; }
static void ct_add(Cpu& c) { ct_ret(c, 1, (u32)_InterlockedIncrement(gp<volatile long>(m32(c.esp + 4) + 4))); }
static void ct_rel(Cpu& c) { const u32 t = m32(c.esp + 4); const long n = _InterlockedDecrement(gp<volatile long>(t + 4)); if (!n) gfree(t); ct_ret(c, 1, (u32)n); }
static void ct_desc(Cpu& c) { const u32 t = m32(c.esp + 4), o = m32(c.esp + 8); if (o) memcpy(gp(o), gp(t + 8), 12); ct_ret(c, 2, o ? 0 : (u32)D3DERR_INVALIDCALL); }
static void ct_const(Cpu& c) { const u32 k = m32(c.esp + 8), o = m32(c.esp + 12), n = m32(c.esp + 16); if (o && k) memcpy(gp(o), gp(k), 48); if (n) m32(n) = 1; ct_ret(c, 4, k ? 0 : (u32)D3DERR_INVALIDCALL); }
static void ct_get(Cpu& c) { const u32 t = m32(c.esp + 4), parent = m32(c.esp + 8), i = m32(c.esp + 12); ct_ret(c, 3, !parent && i < m32(t + 16) ? t + HEAD + 48 * i : 0); }
static void ct_none(Cpu& c) { gstop(&c, "d3dx: a method of ID3DXConstantTable the exe was never seen to use, called from %08X", m32(c.esp)); }
IMP(d3dx9_40, D3DXGetShaderConstantTable, 2) {
    const u32 code = A(0), out = A(1); if (!code || !out) RET32(D3DERR_INVALIDCALL);
    { Lock l; if (!g_ct) { const u32 v = gmalloc(4 * 29); for (u32 i = 0; i < 29; ++i) m32(v + 4 * i) = i == 1 ? host_fn("ConstantTable::AddRef", ct_add) : i == 2 ? host_fn("ConstantTable::Release", ct_rel) : i == 5 ? host_fn("ConstantTable::GetDesc", ct_desc) : i == 6 ? host_fn("ConstantTable::GetConstantDesc", ct_const) : i == 8 ? host_fn("ConstantTable::GetConstant", ct_get) : host_fn("ConstantTable::other", ct_none); g_ct = v; } }
    const u8* tab = nullptr; u32 bytes = 0; const u32* p = gp<u32>(code) + 1; for (u32 i = 0; i < 262144 && *p != 0xFFFF; ++i) { const u32 t = *p, n = (t & 0xFFFF) == 0xFFFE ? t >> 16 & 0x7FFF : t >> 24 & 15; if ((t & 0xFFFF) == 0xFFFE && n >= 8 && p[1] == MAKEFOURCC('C', 'T', 'A', 'B')) { tab = (const u8*)(p + 2); bytes = (n - 1) * 4; break; } p += 1 + n; }
    const u32* h = (const u32*)tab; u32 n = h ? h[3] : 0; if (!tab) glog("d3dx: shader at %08X has no constant table, an empty one is given", code); if (n && (h[4] > bytes || n > (bytes - h[4]) / 20)) RET32(BAD_DATA);
    const u32 t = gmalloc(HEAD + 48 * n + bytes + 4, true); if (!t) RET32(E_OUTOFMEMORY); const u32 copy_at = t + HEAD + 48 * n, none = copy_at + bytes; if (bytes) memcpy(gp(copy_at), tab, bytes); auto str = [&](u32 off) { return off && off < bytes ? copy_at + off : none; };
    m32(t) = g_ct; m32(t + 4) = 1; m32(t + 8) = h ? str(h[1]) : none; m32(t + 12) = h ? h[2] : 0; m32(t + 16) = n;
    for (u32 i = 0; i < n; ++i) {                                  // D3DXSHADER_CONSTANTINFO: Name, set/index, count/-, TypeInfo, DefaultValue; D3DXSHADER_TYPEINFO: class/type, rows/columns, elements/members, members
        const u8* e = tab + h[4] + 20 * i; u32 w[5]; memcpy(w, e, 20); u16 ty[6]{}; if (w[3] + 12 <= bytes) memcpy(ty, tab + w[3], 12); const u32 comps = (u32)ty[2] * ty[3], el = std::max<u32>(1, ty[4]);
        const u32 d[12] = {str(w[0]), w[1] & 0xFFFF, w[1] >> 16, w[2] & 0xFFFF, ty[0], ty[1], ty[2], ty[3], ty[4], ty[5], comps * el * 4, w[4] && w[4] < bytes ? copy_at + w[4] : 0}; memcpy(gp(t + HEAD + 48 * i), d, 48);
    }
    m32(out) = t; RET32(0);
}
}
