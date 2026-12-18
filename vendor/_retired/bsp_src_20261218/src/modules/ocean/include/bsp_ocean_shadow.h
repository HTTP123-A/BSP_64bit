// bsp_ocean_shadow.h - ghi log/dump so shadow cho hook O1 (README muc 5.6). Header-only, C++17.
// Doc bang MOD\migrate\ocean\verify\shadow_report.py. Khong phu thuoc game; dung duoc o x86 va x64.
//
// Dong log (1 dong / lan goi, hoac lay mau):
//   OCEANSH,1,call,qpc_us,tid,time_hex,time,cw,enabled,mode,diff_h,diff_d,diff_s,maxabs_h,maxabs_d,maxabs_s,us_orig,us_lib
//   time_hex = bit float cua time (8 hex), cw = fnstcw x87 (4 hex), mode = shadow|replace|orig
// Dump (khi co lech, gioi han so file): header 64 byte + float[8450 initial, 4096 freq, 4096 weight,
//   3*8192 goc (height, disp, slope), 3*8192 thu vien] = 263 240 byte.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace bspo {
namespace shadow {

#pragma pack(push, 1)
struct DumpHeader {           // 64 byte, giong nhau x86/x64
    char magic[4];            // "OCSD"
    uint32_t version;         // 1
    uint32_t call;
    uint32_t cwX87;           // fnstcw (vd 0x007F = PC24)
    uint32_t mxcsr;
    float time;
    uint32_t enabled;         // byte 0xE130B4
    uint32_t impl;            // bspo::Impl da dung
    uint8_t reserved[32];
};
#pragma pack(pop)
static_assert(sizeof(DumpHeader) == 64, "DumpHeader 64 byte");

constexpr int kInit = 8450, kGrid = 8192, kCell = 4096;

struct Diff {
    uint32_t count = 0;       // so float khac bit
    float maxAbs = 0.0f;      // |goc - lib| lon nhat trong cac float khac bit
};

inline Diff diff(const float* a, const float* b, int n) {
    Diff d;
    for (int i = 0; i < n; ++i) {
        if (std::memcmp(a + i, b + i, 4) != 0) {
            ++d.count;
            const float e = std::fabs(a[i] - b[i]);
            if (e > d.maxAbs || e != e) d.maxAbs = e;
        }
    }
    return d;
}

// Ghi 1 dong vao buf (khong co '\n'); tra ve so ky tu. mode: "shadow", "replace", "orig".
inline int format_line(char* buf, size_t n, uint32_t call, uint64_t qpcUs, uint32_t tid, float time,
                       uint32_t cwX87, uint32_t enabled, const char* mode, const Diff dh, const Diff dd,
                       const Diff ds, float usOrig, float usLib) {
    uint32_t bits;
    std::memcpy(&bits, &time, 4);
    return std::snprintf(buf, n, "OCEANSH,1,%u,%llu,%u,%08X,%.9g,%04X,%u,%s,%u,%u,%u,%.9g,%.9g,%.9g,%.2f,%.2f",
                         call, static_cast<unsigned long long>(qpcUs), tid, bits, static_cast<double>(time),
                         cwX87 & 0xFFFF, enabled, mode, dh.count, dd.count, ds.count,
                         static_cast<double>(dh.maxAbs), static_cast<double>(dd.maxAbs),
                         static_cast<double>(ds.maxAbs), static_cast<double>(usOrig), static_cast<double>(usLib));
}

// orig/lib: 3 con tro (height, disp, slope) moi cai kGrid float.
inline bool write_dump(const char* path, uint32_t call, uint32_t cwX87, uint32_t mxcsr, float time, uint32_t enabled,
                       uint32_t impl, const float* initial, const float* freq, const float* weight,
                       const float* const orig[3], const float* const lib[3]) {
    FILE* f = std::fopen(path, "wb");
    if (!f) return false;
    DumpHeader h{};
    std::memcpy(h.magic, "OCSD", 4);
    h.version = 1;
    h.call = call;
    h.cwX87 = cwX87;
    h.mxcsr = mxcsr;
    h.time = time;
    h.enabled = enabled;
    h.impl = impl;
    bool ok = std::fwrite(&h, sizeof h, 1, f) == 1;
    ok = ok && std::fwrite(initial, 4, kInit, f) == static_cast<size_t>(kInit);
    ok = ok && std::fwrite(freq, 4, kCell, f) == static_cast<size_t>(kCell);
    ok = ok && std::fwrite(weight, 4, kCell, f) == static_cast<size_t>(kCell);
    for (int i = 0; i < 3; ++i) ok = ok && std::fwrite(orig[i], 4, kGrid, f) == static_cast<size_t>(kGrid);
    for (int i = 0; i < 3; ++i) ok = ok && std::fwrite(lib[i], 4, kGrid, f) == static_cast<size_t>(kGrid);
    std::fclose(f);
    return ok;
}

}  // namespace shadow
}  // namespace bspo
