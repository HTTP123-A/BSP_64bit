// Ban tham chieu scalar + chon SIMD + C ABI.
//
// Quy uoc do chinh xac (xem README "Vi sao khop bit"):
//   T = double  <-> x87 PC 53/64 bit: bieu thuc giu trong thanh ghi x87 tinh bang double,
//                   chi lam tron ve float o cho exe FSTP float.
//   T = float   <-> x87 PC 24 bit: moi phep + - * / sqrt deu lam tron ve float.
//   FSIN/FCOS/FYL2X/F2XM1 khong chiu anh huong PC -> luon tinh bang double roi lam tron float.
// Can bien dich KHONG gop FMA (MSVC /fp:precise mac dinh khong contract).
#include "ocean_internal.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <type_traits>
#include <utility>

#if defined(_MSC_VER)
#include <intrin.h>
#endif

namespace bspo {
namespace detail {

const unsigned char kBitrev64[64] = {
    0, 32, 16, 48, 8, 40, 24, 56, 4, 36, 20, 52, 12, 44, 28, 60,
    2, 34, 18, 50, 10, 42, 26, 58, 6, 38, 22, 54, 14, 46, 30, 62,
    1, 33, 17, 49, 9, 41, 25, 57, 5, 37, 21, 53, 13, 45, 29, 61,
    3, 35, 19, 51, 11, 43, 27, 59, 7, 39, 23, 55, 15, 47, 31, 63};
const unsigned char kBitrev32[32] = {
    0, 16, 8, 24, 4, 20, 12, 28, 2, 18, 10, 26, 6, 22, 14, 30,
    1, 17, 9, 25, 5, 21, 13, 29, 3, 19, 11, 27, 7, 23, 15, 31};

namespace {

// 1/float(sqrt(2.0)) do ham khoi tao 0xCD8870 cua exe tinh ra (= float(1/sqrt 2)).
const float kSqrtHalf = 1.0f / static_cast<float>(std::sqrt(2.0));

template <class T>
Twiddles make_twiddles(int n, int dir) {
    Twiddles tw{};
    float c = -1.0f, s = 0.0f;  // goc cua tang dau: (-1, 0)
    for (int half = 1; half < n; half *= 2) {
        float r = 1.0f, i = 0.0f;
        for (int j = 0; j < half; ++j) {
            tw.wr[half - 1 + j] = r;
            tw.wi[half - 1 + j] = i;
            float nr = static_cast<float>(T(r) * T(c) - T(i) * T(s));
            i = static_cast<float>(T(i) * T(c) + T(r) * T(s));
            r = nr;
        }
        if (n == 32) {  // 0xB95042..: s = sqrt((1-c)*0.5), c = sqrt((c+1)*0.5)
            float ns = std::sqrt(static_cast<float>((T(1) - T(c)) * T(0.5)));
            c = std::sqrt(static_cast<float>((T(c) + T(1)) * T(0.5)));
            s = ns;
        } else {        // 0xB95494..: s = sqrt(1-c)*[0x109048C]*(-dir), c = sqrt(1+c)*[0x109048C]
            float ns = static_cast<float>(std::sqrt(static_cast<float>(T(1) - T(c))) * kSqrtHalf);
            c = static_cast<float>(std::sqrt(static_cast<float>(T(1) + T(c))) * kSqrtHalf);
            s = dir > 0 ? -ns : ns;
        }
    }
    return tw;
}

template <class T>
void fft_n(int n, const Twiddles& tw, const unsigned char* rev, float* re, float* im, int stride) {
    for (int i = 0; i < n; ++i) {
        int j = rev[i];
        if (i < j) {
            std::swap(re[i * stride], re[j * stride]);
            std::swap(im[i * stride], im[j * stride]);
        }
    }
    for (int half = 1; half < n; half *= 2) {
        for (int j = 0; j < half; ++j) {
            const T wr = tw.wr[half - 1 + j], wi = tw.wi[half - 1 + j];
            for (int i = j; i < n; i += 2 * half) {
                float* ra = re + i * stride;
                float* ia = im + i * stride;
                float* rb = re + (i + half) * stride;
                float* ib = im + (i + half) * stride;
                const float r = static_cast<float>(wr * T(*rb) - wi * T(*ib));
                const float t = static_cast<float>(wr * T(*ib) + wi * T(*rb));
                *rb = *ra - r;
                *ib = *ia - t;
                *ra += r;
                *ia += t;
            }
        }
    }
}

// pow kieu x87 (0xB94DD5 / 0xB94E3B): FYL2X; FRNDINT; FSUB (phan le); F2XM1; FLD1 FADDP; FSCALE.
// FYL2X/F2XM1/FSCALE khong chiu PC, nhung FSUB va FADDP thi co: o PC24 phan le va 1+f2xm1
// bi lam tron ve 24 bit -> sai khac std::pow toi ~1 ulp float. O PC53 dung std::pow la du.
template <class T>
float x87_pow(float base, float e) {
    if (std::is_same<T, double>::value)
        return static_cast<float>(std::pow(static_cast<double>(base), static_cast<double>(e)));
    const double t = static_cast<double>(e) * std::log2(static_cast<double>(base));
    const double n = std::nearbyint(t);
    const float frac = static_cast<float>(t - n);
    const float m = static_cast<float>(std::exp2(static_cast<double>(frac)));
    return static_cast<float>(std::ldexp(static_cast<double>(m), static_cast<int>(n)));
}

template <class T>
float phillips_t(const PhillipsParams& p, float x, float y) {
    // 0xB94CAE..: y*y FSTP float, x*x FSTP float, roi FADD -> FSTP float (deu la phep float don)
    float k = std::sqrt(x * x + y * y);
    k = std::max(k, 1e-8f);                      // [0xCF7FE8]
    const float inv = static_cast<float>(T(1) / T(k));
    const float a = static_cast<float>(T(k) * T(p.len1));
    const float b = static_cast<float>(T(k) * T(p.len2));
    const float aa = static_cast<float>(T(a) * T(a));
    const float arg = static_cast<float>(T(-1.0) / T(aa) - T(static_cast<float>(T(b) * T(b))));
    const float decay = static_cast<float>(std::exp(static_cast<double>(arg)));  // CRT _CIexp (SSE2: double)
    const float ix = static_cast<float>(T(inv) * T(x));
    const float iy = static_cast<float>(T(inv) * T(y));
    const float dot = static_cast<float>(T(ix) * T(p.windX) + T(iy) * T(p.windY));
    const float align = dot == 0.0f ? 0.0f : x87_pow<T>(std::fabs(dot), p.dirExp);
    const float k4 = x87_pow<T>(k, 4.0f);                                         // [0xCE3D34] = 4.0
    return static_cast<float>(T(p.amplitude) * T(decay) * T(align) / T(k4));
}

template <class T>
void advance_cells_t(const SpectrumIn& in, float time, const SpectrumOut& out, int y0, int y1) {
    for (int y = y0; y < y1; ++y) {
        const float ky = static_cast<float>((y - 32) * kTau);
        for (int x = 0; x < 64; ++x) {
            const int i = y * 64 + x;
            const int o = 2 * (((y + 32) & 63) * 64 + ((x + 32) & 63));
            const int idx = y * 65 + x;
            const float* a = in.initial + 2 * idx;
            const float* b = in.initial + 2 * (4224 - idx);
            const float ph = in.frequency[i] * time;                     // FMUL float, FSTP float
            const T c = static_cast<float>(std::cos(static_cast<double>(ph)));  // FCOS -> FSTP float
            const T s = static_cast<float>(std::sin(static_cast<double>(ph)));
            const float r = static_cast<float>(c * (T(a[0]) + T(b[0])) - s * (T(a[1]) + T(b[1])));
            const float t = static_cast<float>(c * (T(a[1]) - T(b[1])) + s * (T(a[0]) - T(b[0])));
            out.height[o] = r;
            out.height[o + 1] = t;
            if (!out.displacement && !out.slope) continue;   // chi do cao (vat ly)
            const float kx = static_cast<float>((x - 32) * kTau);
            if (out.slope) {
                out.slope[o] = static_cast<float>(-T(kx) * T(t) - T(ky) * T(r));
                out.slope[o + 1] = static_cast<float>(T(kx) * T(r) - T(ky) * T(t));
            }
            if (!out.displacement) continue;
            const float w = in.weight[i];
            const float wx = static_cast<float>(T(kx) * T(w));
            const float wy = static_cast<float>(T(ky) * T(w));
            out.displacement[o] = static_cast<float>(T(wx) * T(t) + T(wy) * T(r));
            out.displacement[o + 1] = static_cast<float>(T(wy) * T(t) - T(wx) * T(r));
        }
    }
}

template <class T>
void grid64_t(int dir, float* p) {
    const Twiddles& tw = twiddles64(dir, std::is_same<T, float>::value ? Fpu::Pc24 : Fpu::Pc53);
    float re[64], im[64];
    for (int y = 0; y < 64; ++y) {
        float* row = p + 128 * y;
        for (int x = 0; x < 64; ++x) { re[x] = row[2 * x]; im[x] = row[2 * x + 1]; }
        fft_n<T>(64, tw, kBitrev64, re, im, 1);
        if (dir == 1) for (int x = 0; x < 64; ++x) { re[x] /= 64.0f; im[x] /= 64.0f; }
        for (int x = 0; x < 64; ++x) { row[2 * x] = re[x]; row[2 * x + 1] = im[x]; }
    }
    for (int x = 0; x < 64; ++x) {
        float* col = p + 2 * x;
        for (int y = 0; y < 64; ++y) { re[y] = col[128 * y]; im[y] = col[128 * y + 1]; }
        fft_n<T>(64, tw, kBitrev64, re, im, 1);
        if (dir == 1) for (int y = 0; y < 64; ++y) { re[y] /= 64.0f; im[y] /= 64.0f; }
        for (int y = 0; y < 64; ++y) { col[128 * y] = re[y]; col[128 * y + 1] = im[y]; }
    }
}

}  // namespace

const Twiddles& twiddles64(int dir, Fpu fpu) {
    static const Twiddles t[2][2] = {
        {make_twiddles<double>(64, -1), make_twiddles<double>(64, 1)},
        {make_twiddles<float>(64, -1), make_twiddles<float>(64, 1)}};
    return t[fpu == Fpu::Pc24][dir > 0];
}

const Twiddles& twiddles32(Fpu fpu) {
    static const Twiddles t[2] = {make_twiddles<double>(32, -1), make_twiddles<float>(32, -1)};
    return t[fpu == Fpu::Pc24];
}

void advance_cells_scalar(const SpectrumIn& in, float time, const SpectrumOut& out, Fpu fpu,
                          int y0, int y1) {
    if (fpu == Fpu::Pc24) advance_cells_t<float>(in, time, out, y0, y1);
    else advance_cells_t<double>(in, time, out, y0, y1);
}

void grid64_scalar(int dir, float* pairs, Fpu fpu) {
    if (fpu == Fpu::Pc24) grid64_t<float>(dir, pairs);
    else grid64_t<double>(dir, pairs);
}

}  // namespace detail

using namespace detail;

float phillips(const PhillipsParams& p, float kx, float ky, Fpu fpu) {
    return fpu == Fpu::Pc24 ? phillips_t<float>(p, kx, ky) : phillips_t<double>(p, kx, ky);
}

void fft32(float* pairs, int strideFloats, Fpu fpu) {
    if (fpu == Fpu::Pc24) fft_n<float>(32, twiddles32(fpu), kBitrev32, pairs, pairs + 1, strideFloats);
    else fft_n<double>(32, twiddles32(fpu), kBitrev32, pairs, pairs + 1, strideFloats);
}

void fft64(int dir, float* re, float* im, Fpu fpu) {
    if (fpu == Fpu::Pc24) fft_n<float>(64, twiddles64(dir, fpu), kBitrev64, re, im, 1);
    else fft_n<double>(64, twiddles64(dir, fpu), kBitrev64, re, im, 1);
    if (dir == 1)
        for (int i = 0; i < 64; ++i) { re[i] /= 64.0f; im[i] /= 64.0f; }
}

Impl best_impl() {
    static const Impl best = [] {
#if defined(_MSC_VER)
        int r[4];
        __cpuid(r, 0);
        if (r[0] < 7) return Impl::Sse2;
        __cpuid(r, 1);
        const bool osxsave = (r[2] >> 27) & 1, avx = (r[2] >> 28) & 1, fma = (r[2] >> 12) & 1;
        if (!osxsave || !avx || !fma) return Impl::Sse2;
        if ((_xgetbv(0) & 6) != 6) return Impl::Sse2;
        __cpuidex(r, 7, 0);
        return ((r[1] >> 5) & 1) ? Impl::Avx2 : Impl::Sse2;
#else
        return __builtin_cpu_supports("avx2") ? Impl::Avx2 : Impl::Sse2;
#endif
    }();
    return best;
}

const char* impl_name(Impl impl) {
    switch (impl == Impl::Best ? best_impl() : impl) {
        case Impl::Scalar: return "scalar";
        case Impl::Sse2: return "sse2";
        case Impl::Avx2: return "avx2";
        default: return "?";
    }
}

void grid64(int dir, float* pairs, Fpu fpu, Impl impl) {
    if (impl == Impl::Best) impl = best_impl();
    switch (impl) {
        case Impl::Avx2: grid64_avx2(dir, pairs, fpu); break;
        case Impl::Sse2: grid64_sse2(dir, pairs, fpu); break;
        default: grid64_scalar(dir, pairs, fpu); break;
    }
}

void advance(const SpectrumIn& in, float time, const SpectrumOut& out, Fpu fpu, Impl impl) {
    if (impl == Impl::Best) impl = best_impl();
    switch (impl) {
        case Impl::Avx2: advance_avx2(in, time, out, fpu); break;
        case Impl::Sse2: advance_sse2(in, time, out, fpu); break;
        default:
            advance_cells_scalar(in, time, out, fpu, 0, 64);
            grid64_scalar(-1, out.height, fpu);
            if (out.displacement) grid64_scalar(-1, out.displacement, fpu);
            break;
    }
}

}  // namespace bspo

// ------------------------------------------------------------------ C ABI
extern "C" {
int bspo_version() { return 1; }
float bspo_phillips(const float* p6, float kx, float ky, int fpu) {
    bspo::PhillipsParams p{p6[0], p6[1], p6[2], p6[3], p6[4], p6[5]};
    return bspo::phillips(p, kx, ky, static_cast<bspo::Fpu>(fpu));
}
void bspo_fft32(float* pairs, int strideFloats, int fpu) {
    bspo::fft32(pairs, strideFloats, static_cast<bspo::Fpu>(fpu));
}
void bspo_fft64(int dir, float* re, float* im, int fpu) {
    bspo::fft64(dir, re, im, static_cast<bspo::Fpu>(fpu));
}
void bspo_grid64(int dir, float* pairs, int fpu, int impl) {
    bspo::grid64(dir, pairs, static_cast<bspo::Fpu>(fpu), static_cast<bspo::Impl>(impl));
}
void bspo_advance(float time, const float* initial, const float* frequency, const float* weight,
                  float* height, float* displacement, float* slope, int fpu, int impl) {
    bspo::advance({initial, frequency, weight}, time, {height, displacement, slope},
                  static_cast<bspo::Fpu>(fpu), static_cast<bspo::Impl>(impl));
}
int bspo_best_impl() { return static_cast<int>(bspo::best_impl()); }
}
