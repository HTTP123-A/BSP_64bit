// cmpmask.h - claude2 / opt_hitches (09/12/2026). CHUA THU trong game.
// Thay cho std::regex R"re(SamplerComparisonState\s+S(\d+))re" trong prepareShader (bsp_r4host.cpp ~dong 354):
// cung ket qua (patch\tests\cmpmask_test.cpp so tren ca 1633 file shaders_sm5), khong cap phat, O(n).
// std::regex cua MSVC chay tren nguon HLSL 5-40 KB moi lan shader duoc dung lan dau, tren luong render cua host.
#pragma once
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>

namespace hh {
inline bool isRegexSpace(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v'; }
// bit i = "SamplerComparisonState<khoang trang>S<i>" co trong nguon (i < 32, nhu ma cu: 1u << atoi)
inline uint32_t cmpMaskFast(const std::string& src) {
    static const char kKey[] = "SamplerComparisonState";
    const size_t kl = sizeof kKey - 1;
    uint32_t mask = 0;
    for (size_t p = src.find(kKey); p != std::string::npos; p = src.find(kKey, p + 1)) {
        size_t q = p + kl, ws = q;
        while (q < src.size() && isRegexSpace(src[q])) ++q;
        if (q == ws || q >= src.size() || src[q] != 'S') continue;           // \s+ can it nhat 1 khoang trang
        size_t d = q + 1, d0 = d;
        while (d < src.size() && src[d] >= '0' && src[d] <= '9') ++d;
        if (d == d0) continue;                                                // (\d+) can it nhat 1 chu so
        const int i = atoi(src.substr(d0, d - d0).c_str());
        mask |= 1u << (i & 31);                                               // ma cu: 1u << atoi(..) (i >= 32 la UB; & 31 = x86 shl)
    }
    return mask;
}
}  // namespace hh
