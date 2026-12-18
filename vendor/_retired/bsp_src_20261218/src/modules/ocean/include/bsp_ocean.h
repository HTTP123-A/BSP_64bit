// bsp_ocean.h - mo phong bien cua Battlestations Pacific, viet lai tu cum ham exe
// 0xB94CA0..0xB960B3 (Phillips, FFT 32/64, luoi 64x64, Advance). C++17, khong phu thuoc game.
//
// Khop byte voi exe (kiem bang Unicorn + chay native ma exe, xem README.md):
//   Fpu::Pc53 = x87 precision 53 bit (Windows mac dinh 0x027F) va 64 bit (0x037F)
//   Fpu::Pc24 = x87 precision 24 bit (D3D9 tao device khong FPU_PRESERVE, game goc)
//
// Bo nho: so phuc = 2 float lien nhau (re, im), giong exe.
#pragma once
#include <cstddef>

#if defined(_WIN32) && defined(BSPO_BUILD_DLL)
#define BSPO_API __declspec(dllexport)
#else
#define BSPO_API
#endif

namespace bspo {

enum class Fpu : int { Pc53 = 0, Pc24 = 1 };
// Scalar = ban tham chieu (de doc), Sse2 = 128 bit, Avx2 = 256 bit, Best = tu chon theo CPU.
enum class Impl : int { Scalar = 0, Sse2 = 1, Avx2 = 2, Best = 3 };

struct PhillipsParams {      // offset trong doi tuong exe
    float windX, windY;      // +0x6C, +0x70
    float len1, len2;        // +0x78 (1/(k*len1)^2), +0x7C ((k*len2)^2)
    float amplitude;         // +0x80
    float dirExp;            // +0x84 (mu cua |cos goc gio|)
};

struct SpectrumIn {
    const float* initial;    // 65x65 phuc (+0x10): h0 co ca bien doi xung
    const float* frequency;  // 64x64 float (+0x50): omega(k)
    const float* weight;     // 64x64 float (+0x60): he so chop (choppy)
};

struct SpectrumOut {         // moi mang 64x64 phuc
    float* height;           // +0x20: sau IFFT = do cao (phan thuc)
    float* displacement;     // +0x30: sau IFFT = dich ngang (re = x, im = y)
    float* slope;            // +0x40: de nguyen mien tan so (exe khong IFFT)
};

// 0xB94CA0 OceanSpectrum_PhillipsTerm
float phillips(const PhillipsParams& p, float kx, float ky, Fpu fpu = Fpu::Pc53);
// 0xB94E90 (strideFloats = 2, mot hang 32 phuc) / 0xB950B0 (strideFloats = 64, mot cot luoi 32x32)
// FFT nguoc khong chuan hoa (= ifft * 32), tai cho.
void fft32(float* pairs, int strideFloats, Fpu fpu = Fpu::Pc53);
// 0xB952D0 OceanFft_Transform: dir = +1 -> fft/64, dir = -1 -> ifft*64. re/im tach rieng.
void fft64(int dir, float* re, float* im, Fpu fpu = Fpu::Pc53);
// 0xB95AA0 OceanSpectrum_InverseFft: 64 hang roi 64 cot, tai cho tren 64x64 phuc.
void grid64(int dir, float* pairs, Fpu fpu = Fpu::Pc53, Impl impl = Impl::Best);
// 0xB95D30 OceanSpectrum_Advance (khi byte 0xE130B4 != 0): dung pho tai thoi diem time,
// roi grid64(-1) cho height va displacement.
void advance(const SpectrumIn& in, float time, const SpectrumOut& out,
             Fpu fpu = Fpu::Pc53, Impl impl = Impl::Best);

Impl best_impl();               // Avx2 neu CPU + OS ho tro, nguoc lai Sse2
const char* impl_name(Impl impl);

// ---------------------------------------------------------------------------------------------
// Tinh nang MOI cho hinh (luong V5, ocean_foam.cpp). KHONG co trong exe, KHONG can khop bit.
// Toa do u = vi tri trong o bien chuan hoa [0,1) (exe: k = m * 2pi). Truong doi ngang D sau
// advance(): displacement[2i] = Dx, [2i+1] = Dz (luoi 64x64, hang = z, cot = x).
// Jacobian cua anh xa u -> u + lambda*D:  J = (1 + l*Jxx)(1 + l*Jzz) - (l*Jxz)^2
//   Jxx = dDx/dx, Jzz = dDz/dz, Jxz = dDx/dz = dDz/dx (truong doi la gradient nen doi xung).
// lambda = he so choppy (doi don vi D -> don vi patch). J < 1: song bi nen (dinh nhon), J < 0: gap.
// ---------------------------------------------------------------------------------------------
// Dao ham pho: dung pho h(k,t) nhu advance(), nhan k_a*k_b*weight, IFFT 2 lan (Jxx|Jzz dong goi, Jxz).
void displacement_derivatives(const SpectrumIn& in, float time, float* jxx, float* jzz, float* jxz,
                              Impl impl = Impl::Best);
// Sai phan trung tam (bao vong) tren luoi doi da co (vd out.displacement sau advance()). Re hon, sai so
// o song ngan (sin(pi m/32)/(pi m/32)).
void displacement_derivatives_fd(const float* displacement, float* jxx, float* jzz, float* jxz);
void jacobian(const float* jxx, const float* jzz, const float* jxz, float lambda, float* J, int n = 4096);

struct FoamParams {
    float bias = 1.0f;          // J duoi bias bat dau sinh bot
    float scale = 1.0f;         // do dac moi: saturate((bias - J) * scale)
    float decayPerSec = 0.5f;   // bot cu tat dan: foam *= exp(-decay * dt)
};
// foam[i] = max(foam[i] * exp(-decay*dt), saturate((bias - J[i]) * scale))
void foam_update(float* foam, const float* J, int n, const FoamParams& p, float dt);

}  // namespace bspo

extern "C" {
BSPO_API int bspo_version();
BSPO_API float bspo_phillips(const float* p6, float kx, float ky, int fpu);
BSPO_API void bspo_fft32(float* pairs, int strideFloats, int fpu);
BSPO_API void bspo_fft64(int dir, float* re, float* im, int fpu);
BSPO_API void bspo_grid64(int dir, float* pairs, int fpu, int impl);
BSPO_API void bspo_advance(float time, const float* initial, const float* frequency,
                           const float* weight, float* height, float* displacement,
                           float* slope, int fpu, int impl);
BSPO_API int bspo_best_impl();
// tinh nang moi (khong khop exe)
BSPO_API void bspo_disp_derivatives(float time, const float* initial, const float* frequency, const float* weight,
                                    float* jxx, float* jzz, float* jxz, int impl);
BSPO_API void bspo_disp_derivatives_fd(const float* displacement, float* jxx, float* jzz, float* jxz);
BSPO_API void bspo_jacobian(const float* jxx, const float* jzz, const float* jxz, float lambda, float* J, int n);
BSPO_API void bspo_foam_update(float* foam, const float* J, int n, float bias, float scale, float decayPerSec,
                               float dt);
}
