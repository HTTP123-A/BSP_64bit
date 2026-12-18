// flight_fast.cpp - see include\flight_fast.h. SSE2 parts (x86 /arch:SSE2 or x64), dispatch to ff_avx2.cpp.
#include "flight_fast.h"
#include "ff_kernel.h"
#include <cstring>
#include <initializer_list>
#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <cpuid.h>
#endif

void ff_integrate_avx2(float* soa, int blocks);   // ff_avx2.cpp

namespace {
int DetectIsa() {
#if defined(_MSC_VER)
    int r[4];
    __cpuid(r, 0);
    if (r[0] < 7) return FF_ISA_SSE2;
    __cpuid(r, 1);
    const bool osxsave = (r[2] >> 27) & 1, avx = (r[2] >> 28) & 1;
    if (!osxsave || !avx) return FF_ISA_SSE2;
    if ((_xgetbv(0) & 6) != 6) return FF_ISA_SSE2;   // XMM + YMM state saved by the OS
    __cpuidex(r, 7, 0);
    return ((r[1] >> 5) & 1) ? FF_ISA_AVX2 : FF_ISA_SSE2;
#else
    return __builtin_cpu_supports("avx2") ? FF_ISA_AVX2 : FF_ISA_SSE2;
#endif
}
const int kRot[9] = {0, 1, 2, 4, 5, 6, 8, 9, 10};
const ff::Thr& Th() { static const ff::Thr th = ff::MakeThr(); return th; }

// one block (8 lanes) with the SSE2 kernel: two halves
void StepBlockSse(float* blk) {
    for (int h = 0; h < 8; h += 4) ff::K<__m128>::Step([blk, h](int k) { return blk + k * 8 + h; }, Th());
}
void StepBlock(float* blk, int isa) {
    if (isa == FF_ISA_AVX2) ff_integrate_avx2(blk, 1);
    else if (isa == FF_ISA_SCALAR) for (int l = 0; l < 8; ++l) ff::K<float>::Step([blk, l](int k) { return blk + k * 8 + l; }, Th());
    else StepBlockSse(blk);
}
// scalar accessor straight on the exe's objects (no copy): state dwords, dt, M / Minv entries
struct DirectAcc {
    uint8_t* d; float* dt; const float* M; const float* Mi;
    float* operator()(int k) const {
        if (k < FF_NSTATE) return reinterpret_cast<float*>(d + 4 * k);
        if (k == FF_DT) return dt;
        if (k < FF_MI) return const_cast<float*>(M + kRot[k - FF_M]);
        return const_cast<float*>(Mi + kRot[k - FF_MI]);
    }
};
}  // namespace

FF_API int ff_soa_floats(int n) { return ((n + 7) >> 3) * FF_FIELDS * 8; }
FF_API int ff_best_isa(void) { static const int isa = DetectIsa(); return isa; }

FF_API void ff_pack(float* soa, int i, const uint8_t* d, float dt, const float* M, const float* Minv) {
    float* b = soa + (i >> 3) * FF_FIELDS * 8 + (i & 7);
    for (int k = 0; k < FF_NSTATE; ++k) std::memcpy(b + k * 8, d + 4 * k, 4);
    b[FF_DT * 8] = dt;
    for (int k = 0; k < 9; ++k) { b[(FF_M + k) * 8] = M[kRot[k]]; b[(FF_MI + k) * 8] = Minv[kRot[k]]; }
}
FF_API void ff_unpack(const float* soa, int i, uint8_t* d) {
    const float* b = soa + (i >> 3) * FF_FIELDS * 8 + (i & 7);
    for (int k = 0; k < FF_NSTATE; ++k) std::memcpy(d + 4 * k, b + k * 8, 4);
}
FF_API void ff_pad(float* soa, int n) {
    if (n <= 0 || (n & 7) == 0) return;
    float* b = soa + ((n - 1) >> 3) * FF_FIELDS * 8;
    const int last = (n - 1) & 7;
    for (int k = 0; k < FF_FIELDS; ++k)
        for (int l = last + 1; l < 8; ++l) b[k * 8 + l] = b[k * 8 + last];
}
FF_API int ff_integrate_soa(float* soa, int n, int isa) {
    if (n <= 0) return 0;
    if (isa == FF_ISA_AUTO || isa > ff_best_isa()) isa = ff_best_isa();
    if (isa == FF_ISA_AVX2) { ff_integrate_avx2(soa, (n + 7) >> 3); return isa; }
    for (int b = 0; b < ((n + 7) >> 3); ++b) StepBlock(soa + b * FF_FIELDS * 8, isa);
    return isa;
}
FF_API void ff_integrate_1(uint8_t* d, float dt, const float* M, const float* Minv) {
    ff::K<float>::Step(DirectAcc{d, &dt, M, Minv}, Th());
}
FF_API int ff_integrate_aos(uint8_t* state, int stride, const float* dt, const float* M, const float* Minv, int n, int isa) {
    if (n <= 0) return 0;
    if (isa == FF_ISA_AUTO || isa > ff_best_isa()) isa = ff_best_isa();
    alignas(32) float blk[FF_FIELDS * 8];
    for (int b = 0; b < n; b += 8) {
        const int m = n - b < 8 ? n - b : 8;
        for (int l = 0; l < m; ++l) ff_pack(blk, l, state + size_t(stride) * (b + l), dt[b + l], M + 16 * (b + l), Minv + 16 * (b + l));
        ff_pad(blk, m);
        StepBlock(blk, isa);
        for (int l = 0; l < m; ++l) ff_unpack(blk, l, state + size_t(stride) * (b + l));
    }
    return isa;
}

FF_API void ff_beginstep(uint8_t* d, const float* pos, const float* vel, const float* zero3) {
    std::memcpy(d + 0x4C, pos, 12);
    std::memcpy(d + 0x64, vel, 12);
    for (int o : {0x1C, 0x28, 0x04, 0x10, 0x40, 0x34}) std::memcpy(d + o, zero3, 12);
    const float z = 0.0f;
    std::memcpy(d + 0x94, &z, 4);
}

// out = A * B, rows. One SSE row per output row; per element ((a0*b0 + a1*b1) + a2*b2) + a3*b3 like 0x413920.
// All of B is loaded first and row i of A is read before row i of out is stored, so out may alias A or B.
FF_API void ff_mat4mul(const float* A, float* out, const float* B) {
    const __m128 b0 = _mm_loadu_ps(B), b1 = _mm_loadu_ps(B + 4), b2 = _mm_loadu_ps(B + 8), b3 = _mm_loadu_ps(B + 12);
    for (int i = 0; i < 4; ++i) {
        const __m128 a = _mm_loadu_ps(A + 4 * i);
        const __m128 a0 = _mm_shuffle_ps(a, a, 0x00), a1 = _mm_shuffle_ps(a, a, 0x55);
        const __m128 a2 = _mm_shuffle_ps(a, a, 0xAA), a3 = _mm_shuffle_ps(a, a, 0xFF);
        __m128 r = _mm_add_ps(_mm_mul_ps(a0, b0), _mm_mul_ps(a1, b1));
        r = _mm_add_ps(r, _mm_mul_ps(a2, b2));
        r = _mm_add_ps(r, _mm_mul_ps(a3, b3));
        _mm_storeu_ps(out + 4 * i, r);
    }
}

// 0x414DB0 without recursion: walk up while dirty, then refresh top-down
FF_API void ff_refreshworld(uint8_t* nodes, int stride, const int* parent, int index) {
    int chain[64];
    int n = 0;
    for (int i = index; i >= 0 && n < 64 && !nodes[size_t(stride) * i + 0xC8]; i = parent[i]) chain[n++] = i;
    for (int k = n - 1; k >= 0; --k) {
        uint8_t* nd = nodes + size_t(stride) * chain[k];
        const int p = parent[chain[k]];
        if (p >= 0) ff_mat4mul(reinterpret_cast<const float*>(nd + 0x74), reinterpret_cast<float*>(nd + 0xCC),
                               reinterpret_cast<const float*>(nodes + size_t(stride) * p + 0xCC));
        else std::memcpy(nd + 0xCC, nd + 0x74, 64);
        nd[0xC8] = 1;
        nd[0x10C] = 0;
    }
}
FF_API void ff_refreshworld_chain(uint8_t* const* chain, int depth) {
    int n = 0;
    while (n < depth && !chain[n][0xC8]) ++n;
    for (int k = n - 1; k >= 0; --k) {
        uint8_t* nd = chain[k];
        if (k + 1 < depth) ff_mat4mul(reinterpret_cast<const float*>(nd + 0x74), reinterpret_cast<float*>(nd + 0xCC),
                                      reinterpret_cast<const float*>(chain[k + 1] + 0xCC));
        else std::memcpy(nd + 0xCC, nd + 0x74, 64);
        nd[0xC8] = 1;
        nd[0x10C] = 0;
    }
}
