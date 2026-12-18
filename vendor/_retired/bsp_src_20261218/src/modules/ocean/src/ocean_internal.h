// Noi bo: bang twiddle va ham dung chung giua ban scalar va SIMD.
#pragma once
#include "bsp_ocean.h"

namespace bspo {
namespace detail {

constexpr double kTau = 6.283184051513671875;  // hang double 0xD638E8 (dung bang 1 float)
constexpr int kGrid = 64;

// Twiddle cua n diem, gom theo tang: tang co half phan tu nam o [half-1, 2*half-1).
// Gia tri giong het chuoi hoi quy float trong exe (tinh lai moi lan goi trong exe,
// o day tinh 1 lan). dirIndex: 0 = dir -1, 1 = dir +1.
struct Twiddles {
    float wr[63], wi[63];
};
const Twiddles& twiddles64(int dir, Fpu fpu);
const Twiddles& twiddles32(Fpu fpu);
extern const unsigned char kBitrev64[64];
extern const unsigned char kBitrev32[32];

// Ban SIMD (ocean_sse2.cpp / ocean_avx2.cpp). Tra false neu khong ho tro.
void grid64_sse2(int dir, float* pairs, Fpu fpu);
void grid64_avx2(int dir, float* pairs, Fpu fpu);
void advance_sse2(const SpectrumIn& in, float time, const SpectrumOut& out, Fpu fpu);
void advance_avx2(const SpectrumIn& in, float time, const SpectrumOut& out, Fpu fpu);

// Pho mot o (dung chung cho ban scalar va phan duoi cua SIMD).
void advance_cells_scalar(const SpectrumIn& in, float time, const SpectrumOut& out, Fpu fpu,
                          int y0, int y1);
void grid64_scalar(int dir, float* pairs, Fpu fpu);

}  // namespace detail
}  // namespace bspo
