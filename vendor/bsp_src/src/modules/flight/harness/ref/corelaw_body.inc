#include <algorithm>
#include <cmath>
#include <cstring>

namespace {
template<class T, class U>
T core_bits(U value) {
    static_assert(sizeof(T) == sizeof(U), "bit width");
    T result;
    std::memcpy(&result, &value, sizeof(result));
    return result;
}

// Round the significand without reducing the exponent range to binary32 (x87 PC24).
// Built a second time with kPc53 (CW 027F): the host double op already rounded to 53 bits.
double pc24(double value) {
    if (kPc53) return value;
    if (!std::isfinite(value) || value == 0) return value;
    int exponent;
    const double normalized = std::frexp(value, &exponent);
    return std::ldexp(std::nearbyint(std::ldexp(normalized, 24)), exponent - 24);
}
} // namespace

BSP_REF_API void bsp_corelaw_lifted(CoreLawCtx* ctx, const CoreLawCalls* calls) {
    auto& c = *ctx;
    auto read = [&](uint32_t a, unsigned n) { return calls->read(c.user, a, n); };
    auto write = [&](uint32_t a, unsigned n, uint64_t v) { calls->write(c.user, a, n, v); };
    auto word = [&](uint32_t a) { return static_cast<uint32_t>(read(a, 4)); };
    auto single = [&](uint32_t a) { return core_bits<float>(word(a)); };
    auto wide = [&](uint32_t a) { return core_bits<double>(read(a, 8)); };
    auto push = [&](uint32_t v) { c.esp -= 4; write(c.esp, 4, v); };
    auto pop = [&]() { const auto v = word(c.esp); c.esp += 4; return v; };
    auto fld = [&](double v) {
        if (c.depth == 8) { c.fault = 1; return; }
        std::move_backward(c.st, c.st + c.depth, c.st + c.depth + 1);
        ++c.depth;
        c.st[0] = v;
    };
    auto drop = [&]() {
        if (!c.depth) { c.fault = 2; return; }
        std::move(c.st + 1, c.st + c.depth, c.st);
        --c.depth;
    };
    auto compare = [&](double a, double b) {
        c.flags = std::isunordered(a,b) ? 0x45 : a < b ? 1 : a == b ? 0x40 : 0;
    };
    auto test = [&](uint32_t v) {
        unsigned p = v & 255;
        p ^= p >> 4; p ^= p >> 2; p ^= p >> 1;
        c.flags = (v == 0 ? 0x40 : 0) | ((p & 1) ? 0 : 4);
    };
    auto outside = [&](uint32_t pc) {
        c.exit_pc = pc;
        return c.fault || pc < c.low || pc >= c.high;
    };
#include "corelaw_steps.inc"

