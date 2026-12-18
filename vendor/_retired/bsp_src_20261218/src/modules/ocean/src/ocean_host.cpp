// ocean_host.cpp - C ABI cho host 64-bit (bsp_ocean_host.h). Kiem: verify\test_host.py (Unicorn chay 0xB9D7B0 +
// 0xBA5030 that tren cung du lieu, so tung byte).
#include "bsp_ocean_host.h"

#include <cstring>
#include <new>
#include <vector>

#include "bsp_half.h"
#include "bsp_ocean.h"

namespace {
struct Cell { float x, h, z; };
inline float abs_neg(float v) { return v > 0.0f ? v : -0.0f - v; }   // COMISS + SUBSS [0xD7A208]
}  // namespace

struct BspoHost {
    std::vector<float> initial, freq, weight;
    float mip6[3] = {0.0f, 0.0f, 0.0f};
    Cell lv[5461];              // bo dem pack (moi host 1 luong; thread_local cham hon ~15 us)
    uint16_t hv[3 * 5461];
};

extern "C" BspoHost* bspo_host_create(const float* initial, const float* freq, const float* weight) {
    BspoHost* h = new (std::nothrow) BspoHost;
    if (h) bspo_host_set_spectrum(h, initial, freq, weight);
    return h;
}

extern "C" void bspo_host_set_spectrum(BspoHost* h, const float* initial, const float* freq, const float* weight) {
    h->initial.assign(initial, initial + BSPO_INITIAL_FLOATS);
    h->freq.assign(freq, freq + BSPO_FREQ_FLOATS);
    h->weight.assign(weight, weight + BSPO_FREQ_FLOATS);
}

extern "C" void bspo_host_advance(BspoHost* h, float time, int fpu, float* height, float* displacement, float* slope) {
    bspo::advance({h->initial.data(), h->freq.data(), h->weight.data()}, time, {height, displacement, slope},
                  fpu ? bspo::Fpu::Pc24 : bspo::Fpu::Pc53, bspo::Impl::Best);
}

extern "C" void bspo_host_set_mip6(BspoHost* h, const float xhz[3]) { std::memcpy(h->mip6, xhz, sizeof h->mip6); }

extern "C" void bspo_host_pack(BspoHost* h, const float* height, const float* disp, uint16_t* out, float* ext,
                               float scale) {
    Cell* const lv = h->lv;
    Cell* level[7];
    unsigned off = 0;
    for (int k = 0; k < 7; ++k) { level[k] = lv + off; off += (64u >> k) * (64u >> k); }
    // 0xB9D7B0 muc 0 (thu tu y, x nhu vong lap exe; i = x + 64 y nen di tuan tu)
    Cell* l0 = level[0];
    for (unsigned i = 0; i < 4096u; ++i) l0[i] = Cell{disp[2 * i], -0.0f - height[2 * i], disp[2 * i + 1]};
    if (ext) {   // cuc dai chay dung thu tu exe (NaN / +-0 phu thuoc thu tu) - giu tren bien cuc bo
        float e0 = ext[0], e1 = ext[1], e2 = ext[2], e3 = ext[3];
        for (unsigned i = 0; i < 4096u; ++i) {
            const Cell c = l0[i];
            const float ah = abs_neg(c.h);
            const float sc = scale * ah;   // = (float)((double)scale * ah): tich 2 float trong double la chinh xac
            e0 = e0 > sc ? e0 : sc;        // NaN: lay gia tri moi
            const float ax = abs_neg(c.x), az = abs_neg(c.z);
            e1 = ax > e1 ? ax : e1;        // NaN: giu cu
            e2 = ah > e2 ? ah : e2;
            e3 = az > e3 ? az : e3;
        }
        ext[0] = e0; ext[1] = e1; ext[2] = e2; ext[3] = e3;
    }
    // 0xB9DA0D..: muc 1..6 (Unicorn chay exe: ca mip 6 1x1 cung duoc tinh), 0xB9A990: (((p0 + p1) + p2) + p3) * 0.25
    for (int k = 0; k < 6; ++k) {
        const unsigned fw = 64u >> k, cw = fw >> 1;
        const Cell* f = level[k];
        Cell* c = level[k + 1];
        for (unsigned y = 0; y < cw; ++y)
            for (unsigned x = 0; x < cw; ++x) {
                const Cell& p0 = f[fw * (2 * y) + 2 * x];
                const Cell& p1 = f[fw * (2 * y) + 2 * x + 1];
                const Cell& p2 = f[fw * (2 * y + 1) + 2 * x];
                const Cell& p3 = f[fw * (2 * y + 1) + 2 * x + 1];
                c[cw * y + x] = Cell{(((p0.x + p1.x) + p2.x) + p3.x) * 0.25f,
                                     (((p0.h + p1.h) + p2.h) + p3.h) * 0.25f,
                                     (((p0.z + p1.z) + p2.z) + p3.z) * 0.25f};
            }
    }
    // 0xBA5030: half4(x, h, z, h); game goi D3DXFloat32To16Array voi n = 4 -> DUONG VO HUONG cua D3DX (n < 8),
    // khac duong SIMD (n >= 8) o diem giua / tran / NaN (B1 may chinh 08/12: kenh dz lech 1 ulp khi dung nham duong SIMD)
    // Ban SSE2 cung ket qua tung bit voi bsp_float_to_half_d3dx_scalar tren 2^32 float (tools\half_fast_check).
    static_assert(sizeof(Cell) == 12, "Cell = 3 float lien nhau");
    uint16_t* const hv = h->hv;
    bsp_float_to_half_d3dx_scalar_sse2(hv, &lv[0].x, 3u * 5461u);
    for (unsigned t = 0; t < 5461u; ++t) {
        out[4 * t + 0] = hv[3 * t + 0];
        out[4 * t + 1] = hv[3 * t + 1];
        out[4 * t + 2] = hv[3 * t + 2];
        out[4 * t + 3] = hv[3 * t + 1];
    }
}

extern "C" void bspo_host_destroy(BspoHost* h) { delete h; }

extern "C" void bspo_host_f32_to_f16(uint16_t* out, const float* in, unsigned n) { bsp_float_to_half_d3dx_array(out, in, n); }
