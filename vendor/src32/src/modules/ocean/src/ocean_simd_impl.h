// Loi SIMD dung chung, include boi ocean_sse2.cpp (V = Sse2) va ocean_avx2.cpp (V = Avx2).
// Lan SIMD chay theo chieu "doc lap" (nhieu FFT 64 diem cung luc), nen moi lan tinh dung
// cung chuoi phep tinh voi ban scalar -> khop bit voi ban scalar (va exe).
//   Pc53: tich/hieu trong thanh ghi x87 -> tinh bang lan double, roi lam tron float.
//   Pc24: moi phep lam tron float -> lan float, KHONG FMA.
// Khong #pragma once: moi TU include 1 lan voi BSPO_SIMD_NS rieng (tranh gop COMDAT khac /arch).
#include <cmath>
#include <cstring>

#include "ocean_internal.h"

namespace bspo {
namespace detail {
namespace BSPO_SIMD_NS {

// ---------------------------------------------------------------- sincos double (vector)
// fdlibm: rut gon Cody-Waite 3 hang, nhan sin/cos tren [-pi/4, pi/4]. Sai so < 1 ulp double,
// nen sau khi lam tron float trung voi std::cos/std::sin gan nhu moi lan (xem README).
constexpr double kInvPio2 = 6.36619772367581382433e-01;
constexpr double kPio2_1 = 1.57079632673412561417e+00;   // 33 bit dau
constexpr double kPio2_2 = 6.07710050630396597660e-11;   // 33 bit tiep
constexpr double kPio2_2t = 2.02226624879595063154e-21;  // phan con lai
constexpr double kMagic = 6755399441055744.0;            // 1.5 * 2^52
constexpr double kS1 = -1.66666666666666324348e-01, kS2 = 8.33333333332248946124e-03,
                 kS3 = -1.98412698298579493134e-04, kS4 = 2.75573137070700676789e-06,
                 kS5 = -2.50507602534068634195e-08, kS6 = 1.58969099521155010221e-10;
constexpr double kC1 = 4.16666666666666019037e-02, kC2 = -1.38888888888741095749e-03,
                 kC3 = 2.48015872894767294178e-05, kC4 = -2.75573143513906633035e-07,
                 kC5 = 2.08757232129817482790e-09, kC6 = -1.13596475577881948265e-11;
// |phase| lon hon nguong nay -> ca hang tinh bang std::cos/std::sin (rut gon 3 hang mat chinh xac).
constexpr float kSincosLimit = 1.0e5f;

template <class V>
inline void sincos_pd(typename V::D x, typename V::D& s, typename V::D& c) {
    using D = typename V::D;
    const D m = V::dadd(V::dmul(x, V::dset(kInvPio2)), V::dset(kMagic));
    const D n = V::dsub(m, V::dset(kMagic));
    D r = V::dsub(x, V::dmul(n, V::dset(kPio2_1)));
    r = V::dsub(r, V::dmul(n, V::dset(kPio2_2)));
    r = V::dsub(r, V::dmul(n, V::dset(kPio2_2t)));
    const D z = V::dmul(r, r);
    D ps = V::dadd(V::dset(kS5), V::dmul(z, V::dset(kS6)));
    ps = V::dadd(V::dset(kS4), V::dmul(z, ps));
    ps = V::dadd(V::dset(kS3), V::dmul(z, ps));
    ps = V::dadd(V::dset(kS2), V::dmul(z, ps));
    ps = V::dadd(V::dset(kS1), V::dmul(z, ps));
    const D sr = V::dadd(r, V::dmul(V::dmul(r, z), ps));
    D pc = V::dadd(V::dset(kC5), V::dmul(z, V::dset(kC6)));
    pc = V::dadd(V::dset(kC4), V::dmul(z, pc));
    pc = V::dadd(V::dset(kC3), V::dmul(z, pc));
    pc = V::dadd(V::dset(kC2), V::dmul(z, pc));
    pc = V::dadd(V::dset(kC1), V::dmul(z, pc));
    const D hz = V::dmul(V::dset(0.5), z);
    const D w = V::dsub(V::dset(1.0), hz);
    const D cr = V::dadd(w, V::dadd(V::dsub(V::dsub(V::dset(1.0), w), hz), V::dmul(V::dmul(z, z), pc)));
    // goc phan tu q = n & 3 nam o bit thap cua m
    const D swap = V::bit0_mask(m);         // q le -> doi sin/cos
    const D sgn_s = V::bit1_sign(m, 0);     // q & 2 -> sin am
    const D sgn_c = V::bit1_sign(m, 1);     // (q+1) & 2 -> cos am
    s = V::dxor(V::dsel(swap, cr, sr), sgn_s);
    c = V::dxor(V::dsel(swap, sr, cr), sgn_c);
}

// ---------------------------------------------------------------- bo dem lam viec
struct alignas(32) Planar {
    float re[64][64];
    float im[64][64];
};

struct alignas(32) Work {
    Planar a, b, h, d;
};

inline Work& work() {
    thread_local Work w;
    return w;
}

// ---------------------------------------------------------------- FFT doc cot (lan = cot)
// Butterfly tren mang phang src[k][lane], k da hoan vi dao bit. 64 lan / hang.
template <class V, bool Pc24>
inline void fft_columns(Planar& p, const Twiddles& tw, bool scale) {
    using F = typename V::F;
    constexpr int L = V::L;
    for (int half = 1; half < 64; half *= 2) {
        for (int j = 0; j < half; ++j) {
            const float wrs = tw.wr[half - 1 + j], wis = tw.wi[half - 1 + j];
            for (int i = j; i < 64; i += 2 * half) {
                float* ra = p.re[i];
                float* ia = p.im[i];
                float* rb = p.re[i + half];
                float* ib = p.im[i + half];
                for (int x = 0; x < 64; x += L) {
                    const F vrb = V::load(rb + x), vib = V::load(ib + x);
                    F r, t;
                    if (Pc24) {
                        const F wr = V::set(wrs), wi = V::set(wis);
                        r = V::sub(V::mul(wr, vrb), V::mul(wi, vib));
                        t = V::add(V::mul(wr, vib), V::mul(wi, vrb));
                    } else {
                        const auto wr = V::dset(wrs), wi = V::dset(wis);
                        const auto rbl = V::lo(vrb), rbh = V::hi(vrb), ibl = V::lo(vib), ibh = V::hi(vib);
                        r = V::pack(V::dsub(V::dmul(wr, rbl), V::dmul(wi, ibl)),
                                    V::dsub(V::dmul(wr, rbh), V::dmul(wi, ibh)));
                        t = V::pack(V::dadd(V::dmul(wr, ibl), V::dmul(wi, rbl)),
                                    V::dadd(V::dmul(wr, ibh), V::dmul(wi, rbh)));
                    }
                    const F vra = V::load(ra + x), via = V::load(ia + x);
                    V::store(rb + x, V::sub(vra, r));
                    V::store(ib + x, V::sub(via, t));
                    V::store(ra + x, V::add(vra, r));
                    V::store(ia + x, V::add(via, t));
                }
            }
        }
    }
    if (scale) {  // dir +1: /64 (luy thua 2 -> nhan 1/64 la chinh xac)
        const F k = V::set(1.0f / 64.0f);
        for (int y = 0; y < 64; ++y)
            for (int x = 0; x < 64; x += L) {
                V::store(p.re[y] + x, V::mul(V::load(p.re[y] + x), k));
                V::store(p.im[y] + x, V::mul(V::load(p.im[y] + x), k));
            }
    }
}

// dst[k][y] = src[y][rev(k)]
inline void transpose_bitrev(const Planar& src, Planar& dst) {
    for (int k = 0; k < 64; ++k) {
        const int c = kBitrev64[k];
        for (int y = 0; y < 64; ++y) {
            dst.re[k][y] = src.re[y][c];
            dst.im[k][y] = src.im[y][c];
        }
    }
}

// Luoi 64x64: tu src (phang, thu tu tu nhien) -> ghi xen ke vao out. Huy src.
template <class V, bool Pc24>
inline void grid_planar(int dir, Planar& src, Planar& tmp, float* out) {
    const Twiddles& tw = twiddles64(dir, Pc24 ? Fpu::Pc24 : Fpu::Pc53);
    transpose_bitrev(src, tmp);                 // tmp[k][y]: hang y, phan tu rev(k)
    fft_columns<V, Pc24>(tmp, tw, dir == 1);    // FFT 64 hang (0xB95AA0 vong 1)
    transpose_bitrev(tmp, src);                 // src[k][x] = hang-da-FFT[rev(k)][x]
    fft_columns<V, Pc24>(src, tw, dir == 1);    // FFT 64 cot (vong 2)
    for (int y = 0; y < 64; ++y) {
        float* o = out + 128 * y;
        for (int x = 0; x < 64; x += V::L) V::store_interleaved(o + 2 * x, V::load(src.re[y] + x), V::load(src.im[y] + x));
    }
}

template <class V>
inline void grid64(int dir, float* pairs, Fpu fpu) {
    Work& w = work();
    for (int y = 0; y < 64; ++y)
        for (int x = 0; x < 64; ++x) {
            w.a.re[y][x] = pairs[128 * y + 2 * x];
            w.a.im[y][x] = pairs[128 * y + 2 * x + 1];
        }
    if (fpu == Fpu::Pc24) grid_planar<V, true>(dir, w.a, w.b, pairs);
    else grid_planar<V, false>(dir, w.a, w.b, pairs);
}

// ---------------------------------------------------------------- Advance
template <class V, bool Pc24>
inline void advance_rows(const SpectrumIn& in, float time, const SpectrumOut& out, Work& w) {
    using F = typename V::F;
    constexpr int L = V::L;
    alignas(32) float a0[64], a1[64], b0[64], b1[64], kxs[64], cs[64], ss[64];
    for (int x = 0; x < 64; ++x) kxs[x] = static_cast<float>((x - 32) * kTau);
    const F vt = V::set(time);
    const bool full = out.displacement || out.slope;   // false: chi do cao (vat ly)
    const bool wantSlope = out.slope != nullptr, wantDisp = out.displacement != nullptr;
    for (int y = 0; y < 64; ++y) {
        const float* ra = in.initial + 2 * (y * 65);
        const float* rb = in.initial + 2 * ((64 - y) * 65 + 64);
        for (int x = 0; x < 64; ++x) {
            a0[x] = ra[2 * x];
            a1[x] = ra[2 * x + 1];
            b0[x] = rb[-2 * x];
            b1[x] = rb[-2 * x + 1];
        }
        const float* fr = in.frequency + 64 * y;
        const float* wt = in.weight + 64 * y;
        // pha + sincos
        bool slow = false;
        for (int x = 0; x < 64; x += L) {
            const F ph = V::mul(V::load(fr + x), vt);
            if (V::any_abs_gt(ph, kSincosLimit)) { slow = true; break; }
            typename V::D sl, cl, sh, ch;
            sincos_pd<V>(V::lo(ph), sl, cl);
            sincos_pd<V>(V::hi(ph), sh, ch);
            V::store(cs + x, V::pack(cl, ch));
            V::store(ss + x, V::pack(sl, sh));
        }
        if (slow)
            for (int x = 0; x < 64; ++x) {
                const double ph = static_cast<double>(fr[x] * time);
                cs[x] = static_cast<float>(std::cos(ph));
                ss[x] = static_cast<float>(std::sin(ph));
            }
        const int oy = (y + 32) & 63;
        const float kys = static_cast<float>((y - 32) * kTau);
        for (int x = 0; x < 64; x += L) {
            const int ox = (x + 32) & 63;
            const F c = V::load(cs + x), s = V::load(ss + x);
            const F A0 = V::load(a0 + x), A1 = V::load(a1 + x), B0 = V::load(b0 + x), B1 = V::load(b1 + x);
            const F kx = V::load(kxs + x), ky = V::set(kys), wgt = V::load(wt + x);
            F r, t, sr, si, dr, di;
            if (Pc24) {
                r = V::sub(V::mul(c, V::add(A0, B0)), V::mul(s, V::add(A1, B1)));
                t = V::add(V::mul(c, V::sub(A1, B1)), V::mul(s, V::sub(A0, B0)));
                if (!full) {
                    V::store(w.h.re[oy] + ox, r);
                    V::store(w.h.im[oy] + ox, t);
                    continue;
                }
                sr = V::sub(V::mul(V::neg(kx), t), V::mul(ky, r));
                si = V::sub(V::mul(kx, r), V::mul(ky, t));
                const F wx = V::mul(kx, wgt), wy = V::mul(ky, wgt);
                dr = V::add(V::mul(wx, t), V::mul(wy, r));
                di = V::sub(V::mul(wy, t), V::mul(wx, r));
            } else {
                typename V::D rr[2], tt[2], srr[2], sii[2], wxx[2], wyy[2];
                const typename V::D dky = V::dset(static_cast<double>(kys));
                for (int h = 0; h < 2; ++h) {
                    auto half = [h](F v) { return h ? V::hi(v) : V::lo(v); };
                    const auto dc = half(c), ds = half(s);
                    rr[h] = V::dsub(V::dmul(dc, V::dadd(half(A0), half(B0))), V::dmul(ds, V::dadd(half(A1), half(B1))));
                    tt[h] = V::dadd(V::dmul(dc, V::dsub(half(A1), half(B1))), V::dmul(ds, V::dsub(half(A0), half(B0))));
                }
                r = V::pack(rr[0], rr[1]);
                t = V::pack(tt[0], tt[1]);
                if (!full) {
                    V::store(w.h.re[oy] + ox, r);
                    V::store(w.h.im[oy] + ox, t);
                    continue;
                }
                F wx = V::mul(kx, wgt), wy = V::mul(ky, wgt);  // ca hai deu FSTP float
                for (int h = 0; h < 2; ++h) {
                    auto half = [h](F v) { return h ? V::hi(v) : V::lo(v); };
                    const auto dkx = half(kx), dr_ = half(r), dt_ = half(t);
                    srr[h] = V::dsub(V::dmul(V::dneg(dkx), dt_), V::dmul(dky, dr_));
                    sii[h] = V::dsub(V::dmul(dkx, dr_), V::dmul(dky, dt_));
                    const auto dwx = half(wx), dwy = half(wy);
                    wxx[h] = V::dadd(V::dmul(dwx, dt_), V::dmul(dwy, dr_));
                    wyy[h] = V::dsub(V::dmul(dwy, dt_), V::dmul(dwx, dr_));
                }
                sr = V::pack(srr[0], srr[1]);
                si = V::pack(sii[0], sii[1]);
                dr = V::pack(wxx[0], wxx[1]);
                di = V::pack(wyy[0], wyy[1]);
            }
            V::store(w.h.re[oy] + ox, r);
            V::store(w.h.im[oy] + ox, t);
            if (wantDisp) {
                V::store(w.d.re[oy] + ox, dr);
                V::store(w.d.im[oy] + ox, di);
            }
            if (wantSlope) V::store_interleaved(out.slope + 2 * (oy * 64 + ox), sr, si);
        }
    }
}

template <class V>
inline void advance(const SpectrumIn& in, float time, const SpectrumOut& out, Fpu fpu) {
    Work& w = work();
    if (fpu == Fpu::Pc24) {
        advance_rows<V, true>(in, time, out, w);
        grid_planar<V, true>(-1, w.h, w.a, out.height);
        if (out.displacement) grid_planar<V, true>(-1, w.d, w.a, out.displacement);
    } else {
        advance_rows<V, false>(in, time, out, w);
        grid_planar<V, false>(-1, w.h, w.a, out.height);
        if (out.displacement) grid_planar<V, false>(-1, w.d, w.a, out.displacement);
    }
}

}  // namespace BSPO_SIMD_NS
}  // namespace detail
}  // namespace bspo
