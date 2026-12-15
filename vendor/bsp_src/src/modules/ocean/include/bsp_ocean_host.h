// bsp_ocean_host.h - C ABI cho host 64-bit (DX11, R9/V5): tu tinh pho bien va tu dong goi texture chieu cao
// y het game, de thay du lieu cua 0xB9D7B0 RefreshGridTiles + 0xBA5030 UploadHeightTexture.
// Link tinh bspocean_s.lib (/MT). Khong phu thuoc game. Moi ham thuan; trang thai nam trong handle.
//
// Texture cua game (field+274h, hoan doi voi +278h moi frame o 0xBA0090): 64x64, 7 mip, D3DFMT_A16B16G16R16F (0x71),
// tao qua renderer vt+88h (doi so cuoi 1). Moi frame 0xBA5030 LockRect(level, &lr, NULL, 0) tung mip 0..6, ghi texel
// (x, y) o pBits + (y*w + x)*8 (KHONG dung Pitch), Unlock.
// Texel = half4(R = dx, G = -h, B = dz, A = -h) qua D3DXFloat32To16Array (bsp_half.h, khop 2^32 float).
//   mip 0: dx, dz = displacement[i].re/.im ; h = height[i].re ; i = x + 64*y (luoi exe, k=0 o chi so 0)
//   mip 1..6: trung binh 2x2 cua mip truoc: (((p(2x,2y) + p(2x+1,2y)) + p(2x,2y+1)) + p(2x+1,2y+1)) * 0.25 (float)
//             (repo decompile ghi "level < 5" la SAI: Unicorn chay byte exe cho thay mip 6 cung duoc tinh)
#pragma once
#include <stdint.h>

#if defined(BSPO_BUILD_DLL)
#define BSPO_HOST_API __declspec(dllexport)
#else
#define BSPO_HOST_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define BSPO_HOST_MIP_TEXELS 5461u   // 64^2 + 32^2 + 16^2 + 8^2 + 4^2 + 2^2 + 1
#define BSPO_GRID_FLOATS 8192u       // 64x64 phuc (re, im)
#define BSPO_INITIAL_FLOATS 8450u    // 65x65 phuc
#define BSPO_FREQ_FLOATS 4096u

typedef struct BspoHost BspoHost;

// Pho cua game: initial (h0, 65x65 phuc), freq, weight (64x64) - y het 3 vector cua sim (+0Ch, +4Ch, +5Ch).
BSPO_HOST_API BspoHost* bspo_host_create(const float* initial, const float* freq, const float* weight);
BSPO_HOST_API void bspo_host_set_spectrum(BspoHost* h, const float* initial, const float* freq, const float* weight);
// fpu: 1 = PC24 (game), 0 = PC53. height bat buoc; displacement / slope NULL duoc (NULL ca hai = chi do cao).
BSPO_HOST_API void bspo_host_advance(BspoHost* h, float time, int fpu, float* height, float* displacement, float* slope);
// Dong goi nhu RefreshGridTiles + UploadHeightTexture. out: BSPO_HOST_MIP_TEXELS*4 half (mip 0 truoc, lien tiep).
// extents (co the NULL): 4 float field+104h..+110h (cuc dai chay, khong reset), cap nhat nhu exe; height_scale = field+B8h.
BSPO_HOST_API void bspo_host_pack(BspoHost* h, const float* height, const float* displacement, uint16_t* out,
                    float* extents, float height_scale);
BSPO_HOST_API void bspo_host_set_mip6(BspoHost* h, const float xhz[3]);   // khong con dung (giu ABI)
BSPO_HOST_API void bspo_host_destroy(BspoHost* h);
// tien ich: float -> half nhu D3DX9_40 (bsp_half.h)
BSPO_HOST_API void bspo_host_f32_to_f16(uint16_t* out, const float* in, unsigned n);

#ifdef __cplusplus
}
#endif
