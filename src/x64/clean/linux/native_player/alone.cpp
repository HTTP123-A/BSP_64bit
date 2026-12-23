// alone.cpp - np_alone: the native player's platform and renderer without the game (builds in seconds): N made-up frames of 8 ships
// circling and 4 planes crossing, handed over as the Linux host hands its frames. ./np_alone [frames]   (same NATIVE_* env as bsp_native)
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <vector>
extern "C" void bsp_native_frame(int frame, uint64_t digest, const float* xyzk, int count);
int main(int argc, char** argv) {
    const int frames = argc > 1 ? std::atoi(argv[1]) : 60;
    std::vector<float> p;
    for (int f = 1; f <= frames; ++f) {
        p.clear();
        for (int i = 0; i < 8; ++i) { const float a = 0.785f * i + 0.02f * f; p.insert(p.end(), {2000 * std::cos(a), 0, 2000 * std::sin(a), 1}); }
        for (int i = 0; i < 4; ++i) p.insert(p.end(), {-2500.0f + 40.0f * f, 300, -1000.0f + 600 * i, 2});
        bsp_native_frame(f, 0x1000u + f, p.data(), static_cast<int>(p.size() / 4));
    }
    return 0;
}
