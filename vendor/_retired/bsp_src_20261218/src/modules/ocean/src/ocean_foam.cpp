// Jacobian cua truong doi ngang + ban do bot (luong V5). Tinh nang moi: khong khop bit voi exe.
//
// Pho cua exe (OceanSpectrum_Advance 0xB95D30), voi h = r + i t la pho do cao tai thoi diem t:
//   D~ = A + i B, A = -i kx w h, B = -i kz w h   -> IFFT: Re = Dx, Im = Dz (dong goi 2 truong thuc)
// Dao ham theo u (IFFT cua exe dung e^{+i k u}):  d/du <-> nhan i k
//   Jxx = IFFT(i kx A) = IFFT(kx^2 w h),  Jzz = IFFT(kz^2 w h),  Jxz = IFFT(kx kz w h)
// Dong goi C1 = kx^2 w h + i kz^2 w h (-> Re = Jxx, Im = Jzz), C2 = kx kz w h (-> Re = Jxz).
#include <cmath>
#include <vector>

#include "ocean_internal.h"

namespace bspo {

void displacement_derivatives(const SpectrumIn& in, float time, float* jxx, float* jzz, float* jxz, Impl impl) {
    std::vector<float> c1(8192), c2(8192);
    for (int y = 0; y < 64; ++y) {
        const double kz = (y - 32) * detail::kTau;
        for (int x = 0; x < 64; ++x) {
            const double kx = (x - 32) * detail::kTau;
            const int i = y * 64 + x, idx = y * 65 + x;
            const int o = 2 * (((y + 32) & 63) * 64 + ((x + 32) & 63));
            const float* a = in.initial + 2 * idx;
            const float* b = in.initial + 2 * (4224 - idx);
            const double ph = static_cast<double>(in.frequency[i]) * time;
            const double c = std::cos(ph), s = std::sin(ph);
            const double r = c * (double(a[0]) + b[0]) - s * (double(a[1]) + b[1]);
            const double t = c * (double(a[1]) - b[1]) + s * (double(a[0]) - b[0]);
            // Hang/cot Nyquist (m = -32) khong co cap doi xung: dao ham khong xac dinh -> bo (thong le).
            const double w = (x == 0 || y == 0) ? 0.0 : in.weight[i];
            const double fx = kx * kx * w, fz = kz * kz * w, fxz = kx * kz * w;
            c1[o] = static_cast<float>(fx * r - fz * t);
            c1[o + 1] = static_cast<float>(fx * t + fz * r);
            c2[o] = static_cast<float>(fxz * r);
            c2[o + 1] = static_cast<float>(fxz * t);
        }
    }
    grid64(-1, c1.data(), Fpu::Pc53, impl);
    grid64(-1, c2.data(), Fpu::Pc53, impl);
    for (int i = 0; i < 4096; ++i) {
        jxx[i] = c1[2 * i];
        jzz[i] = c1[2 * i + 1];
        jxz[i] = c2[2 * i];
    }
}

void displacement_derivatives_fd(const float* d, float* jxx, float* jzz, float* jxz) {
    // buoc luoi 1/64 theo u -> sai phan trung tam * 32
    auto at = [d](int z, int x, int c) { return d[2 * (((z & 63) * 64) + (x & 63)) + c]; };
    for (int z = 0; z < 64; ++z)
        for (int x = 0; x < 64; ++x) {
            const int i = z * 64 + x;
            jxx[i] = 32.0f * (at(z, x + 1, 0) - at(z, x - 1, 0));
            jzz[i] = 32.0f * (at(z + 1, x, 1) - at(z - 1, x, 1));
            const float dxdz = 32.0f * (at(z + 1, x, 0) - at(z - 1, x, 0));
            const float dzdx = 32.0f * (at(z, x + 1, 1) - at(z, x - 1, 1));
            jxz[i] = 0.5f * (dxdz + dzdx);
        }
}

void jacobian(const float* jxx, const float* jzz, const float* jxz, float lambda, float* J, int n) {
    for (int i = 0; i < n; ++i) {
        const float xx = 1.0f + lambda * jxx[i], zz = 1.0f + lambda * jzz[i], xz = lambda * jxz[i];
        J[i] = xx * zz - xz * xz;
    }
}

void foam_update(float* foam, const float* J, int n, const FoamParams& p, float dt) {
    const float keep = std::exp(-p.decayPerSec * dt);
    for (int i = 0; i < n; ++i) {
        float fresh = (p.bias - J[i]) * p.scale;
        fresh = fresh < 0.0f ? 0.0f : (fresh > 1.0f ? 1.0f : fresh);
        const float old = foam[i] * keep;
        foam[i] = old > fresh ? old : fresh;
    }
}

}  // namespace bspo

extern "C" {
void bspo_disp_derivatives(float time, const float* initial, const float* frequency, const float* weight,
                           float* jxx, float* jzz, float* jxz, int impl) {
    bspo::displacement_derivatives({initial, frequency, weight}, time, jxx, jzz, jxz, static_cast<bspo::Impl>(impl));
}
void bspo_disp_derivatives_fd(const float* displacement, float* jxx, float* jzz, float* jxz) {
    bspo::displacement_derivatives_fd(displacement, jxx, jzz, jxz);
}
void bspo_jacobian(const float* jxx, const float* jzz, const float* jxz, float lambda, float* J, int n) {
    bspo::jacobian(jxx, jzz, jxz, lambda, J, n);
}
void bspo_foam_update(float* foam, const float* J, int n, float bias, float scale, float decayPerSec, float dt) {
    bspo::FoamParams p;
    p.bias = bias;
    p.scale = scale;
    p.decayPerSec = decayPerSec;
    bspo::foam_update(foam, J, n, p, dt);
}
}
