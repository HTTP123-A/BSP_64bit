// caps_dump.cpp - TEST TOOL ONLY (32-bit): asks the Direct3D 9 runtime the 32-bit game uses for caps / formats / identifier and writes d3d9/caps_table.inc,
// the fixed answers of our facade. The 64-bit program itself never loads a d3d9.dll.   caps_dump.exe <d3d9.dll> <out.inc>
#include <windows.h>
#include <d3d9.h>
#include <cstdio>
#include <initializer_list>
#pragma comment(lib,"user32.lib")
int main(int n, char** v) {
    HMODULE m = LoadLibraryA(v[1]); if (!m) { printf("no %s %lu\n", v[1], GetLastError()); return 1; }
    auto f = (IDirect3D9*(WINAPI*)(UINT))GetProcAddress(m, "Direct3DCreate9"); IDirect3D9* d = f(D3D_SDK_VERSION); if (!d) return 2;
    FILE* o = fopen(v[2], "w"); D3DCAPS9 c{}; HRESULT h = d->GetDeviceCaps(0, D3DDEVTYPE_HAL, &c); D3DADAPTER_IDENTIFIER9 id{}; d->GetAdapterIdentifier(0, 0, &id);
    fprintf(o, "// made by tests/d3d9/caps_dump.cpp from the Direct3D 9 runtime of the 32-bit game. Driver '%s' vendor %04X device %04X, %u adapters, identifier %u bytes, caps %08lX\n", id.Driver, id.VendorId, id.DeviceId, d->GetAdapterCount(), (unsigned)sizeof id, h);
    fprintf(o, "static const u32 CAPS[%u] = {", (unsigned)sizeof c / 4); for (unsigned i = 0; i < sizeof c / 4; ++i) fprintf(o, "%s0x%X", i ? "," : "", ((DWORD*)&c)[i]); fprintf(o, "};\n");
    static const DWORD us[] = {0, D3DUSAGE_RENDERTARGET, D3DUSAGE_DEPTHSTENCIL, D3DUSAGE_DYNAMIC, D3DUSAGE_AUTOGENMIPMAP, D3DUSAGE_QUERY_FILTER, D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING, D3DUSAGE_QUERY_VERTEXTEXTURE, D3DUSAGE_QUERY_SRGBREAD, D3DUSAGE_QUERY_SRGBWRITE, D3DUSAGE_QUERY_WRAPANDMIP};
    static const D3DRESOURCETYPE rt[] = {D3DRTYPE_SURFACE, D3DRTYPE_TEXTURE, D3DRTYPE_CUBETEXTURE, D3DRTYPE_VOLUMETEXTURE};
    auto cc = [](const char* s) { return (DWORD)MAKEFOURCC(s[0], s[1], s[2], s[3]); };
    DWORD fm[128]; int k = 0; for (DWORD i = 20; i <= 120; ++i) if ((i <= 36) || i == 40 || i == 41 || (i >= 50 && i <= 52) || (i >= 60 && i <= 64) || i == 67 || (i >= 70 && i <= 85) || (i >= 110 && i <= 118)) fm[k++] = i;
    for (const char* s : {"DXT1", "DXT2", "DXT3", "DXT4", "DXT5", "ATI1", "ATI2", "INTZ", "RAWZ", "DF24", "DF16", "NULL", "ATOC", "SSAA", "RESZ", "R2VB", "NVDB", "UYVY", "YUY2"}) fm[k++] = cc(s);
    fprintf(o, "// format, bits per resource type (surface, texture, cube, volume): bit 0 plain, 1 render target, 2 depth, 3 dynamic, 4 autogen, 5 filter, 6 blending, 7 vertex texture, 8 sRGB read, 9 sRGB write, 10 wrap+mip\nstatic const struct { u32 fmt; u16 ok[4]; } FORMATS[] = {\n");
    for (int i = 0; i < k; ++i) { unsigned b[4]{}; for (int r = 0; r < 4; ++r) for (int u = 0; u < 11; ++u) { const HRESULT q = d->CheckDeviceFormat(0, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, us[u], rt[r], (D3DFORMAT)fm[i]); if (q == D3D_OK) b[r] |= 1u << u; }
        if (b[0] | b[1] | b[2] | b[3]) fprintf(o, "    {0x%lX, {0x%X, 0x%X, 0x%X, 0x%X}},\n", fm[i], b[0], b[1], b[2], b[3]); }
    fprintf(o, "};\n// multisample levels 0..16 that work for X8R8G8B8 (bit n)\n"); unsigned ms = 0; DWORD q; for (int i = 0; i <= 16; ++i) if (d->CheckDeviceMultiSampleType(0, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, TRUE, (D3DMULTISAMPLE_TYPE)i, &q) == D3D_OK) ms |= 1u << i; fprintf(o, "static const u32 MSAA = 0x%X;\n", ms);
    printf("modes %u, first:", d->GetAdapterModeCount(0, D3DFMT_X8R8G8B8)); D3DDISPLAYMODE dm; for (UINT i = 0; i < d->GetAdapterModeCount(0, D3DFMT_X8R8G8B8); ++i) { d->EnumAdapterModes(0, D3DFMT_X8R8G8B8, i, &dm); if (i < 6) printf(" %ux%u@%u/%u", dm.Width, dm.Height, dm.RefreshRate, dm.Format); } printf("\n"); d->GetAdapterDisplayMode(0, &dm); printf("now %ux%u@%u/%u\n%s | %s\n", dm.Width, dm.Height, dm.RefreshRate, dm.Format, id.Description, id.DeviceName); fclose(o); return 0; }
