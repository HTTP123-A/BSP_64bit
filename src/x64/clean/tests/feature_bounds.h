#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>

constexpr float missing = std::numeric_limits<float>::quiet_NaN();
inline bool nearValue(float a, float b) { return std::fabs(a - b) < 0.0001f; }

// Each probe runs once with the intended inputs and once with one faulty
// input or output. A crash or an already failing baseline cannot pass.
static bool plants;
static int failures;
template<class Probe> void check(const char* name, Probe probe) {
    if (!probe(false)) {
        std::printf("FAIL %s\n", name);
        ++failures;
    } else if (plants) {
        const bool missed = probe(true);
        std::printf("plant %s -> %s\n", name, missed ? "MISSED" : "caught");
        if (missed) ++failures;
    }
}
static void cases();
int main(int argc, char** argv) {
    plants = argc == 2 && std::strcmp(argv[1], "--plant") == 0;
    cases();
    return failures ? 1 : 0;
}
