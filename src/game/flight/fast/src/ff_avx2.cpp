// AVX2 instance of the SoA integrator kernel (8 planes per vector). Built with /arch:AVX2 (MSVC) or -mavx2 (gcc), still
// /fp:precise / -ffp-contract=off: no FMA, so every lane gives the bits of the SSE2 instance.
#define FF_WITH_AVX2 1
#include "flight_fast.h"
#include "ff_kernel.h"

void ff_integrate_avx2(float* soa, int blocks) {   // AoSoA blocks of 8 planes (flight_fast.h)
    static const ff::Thr th = ff::MakeThr();
    for (int b = 0; b < blocks; ++b) {
        float* blk = soa + b * FF_FIELDS * 8;
        ff::K<__m256>::Step([blk](int k) { return blk + k * 8; }, th);
    }
    _mm256_zeroupper();
}
