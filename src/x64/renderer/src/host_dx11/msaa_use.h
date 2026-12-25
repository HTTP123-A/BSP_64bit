// msaa_use.h - how many MSAA samples the scene really gets, and why it is not what the menu says (lxmsaa 23.12). Plain C++ (no D3D, no Windows): the renderer
// (bsp_r4host.cpp msaaCount / onReset) and the offline check (clean/tests/msaa) use the same function.
// Four voices, the smallest wins: the game (its Video page "Anti-Aliasing", options.txt Antialias N = the samples it asks D3D9 for), the menu (Options >
// Graphics > Anti-aliasing = option msaa=), the launcher's cap (d3d9.ini msaa=, from boot.ini) and the card. A temporal upscaler (TAA / FSR 2 / DLSS) needs a
// single-sample depth and does the smoothing itself: MSAA is off while one runs. Linux had msaa=1 in bsp.sh AND "Antialias 0" in the options.txt it made,
// so the row did nothing there: two voices said 1.
#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <string>
namespace bsp::msaa {
struct Ask {
    uint32_t game;       // D3DMULTISAMPLE_TYPE the game asked (0 none, 1 = non-maskable: counts as 4)
    uint32_t menu;       // option msaa= (0 = not given)
    uint32_t cap;        // d3d9.ini msaa= (R4Header::msaaMax)
    bool temporal;       // TAA / FSR 2 / DLSS runs
};
inline uint32_t gameSamples(uint32_t type) { return type == 1 ? 4 : type; }
inline uint32_t menuSamples(const Ask& a) { return std::max(1u, a.menu ? a.menu : a.cap); }
// ok(n): the card has n samples for every surface of the scene (colour, HDR and depth must have the same count)
template <class Ok> uint32_t samples(const Ask& a, Ok ok) {
    if (a.temporal) return 1;
    uint32_t n = std::min({gameSamples(a.game), std::max(1u, a.cap), menuSamples(a)});
    while (n > 1 && !ok(n)) n /= 2;
    return std::max(1u, n);
}
// empty: the scene has what the menu says
inline std::string whyNot(const Ask& a, uint32_t used) {
    const uint32_t want = menuSamples(a);
    if (used == want) return "";
    if (a.temporal) return "a temporal upscaler runs and does the smoothing";
    if (gameSamples(a.game) < want && used <= std::max(1u, gameSamples(a.game))) return a.game ? "the game's Video page asks fewer samples" : "Anti-Aliasing is off in the game's Video page";
    if (a.cap < want && used <= std::max(1u, a.cap)) return "the launcher caps it (msaa= in boot.ini)";
    return "the card has no such sample count";
}
// the cap the game side gives the renderer (d3d9/ring.cpp). ini = d3d9.ini msaa= (boot.ini msaa=, what a player wrote there or the Windows launcher's 4), -1 =
// no such line: the option string alone decides. user = the player's part of the options (after the shipped ones): MSAA 8x chosen in the menu wins over
// a cap of 4; 2x / FXAA need nothing here (the smaller of cap and option is taken).
inline uint32_t optionSamples(const std::string& options) {   // the last msaa= of "k=v,k=v" (a later key wins), 0 = none
    for (size_t at = options.size(); at && (at = options.rfind("msaa=", at - 1)) != std::string::npos;)
        if (at == 0 || options[at - 1] == ',') return (uint32_t)std::max(1, std::atoi(options.c_str() + at + 5));
    return 0;
}
inline uint32_t launcherCap(int ini, const std::string& options, const std::string& user) {
    if (ini < 0) return std::min(8u, optionSamples(options) ? optionSamples(options) : 4u);
    const uint32_t want = optionSamples(user);
    return want > (uint32_t)ini && want <= 8 ? want : std::max(1u, (uint32_t)ini);
}
// ---- what the menu reads (R4Header::reserved[34]; 35 ray tracing, 36 upscalers, 37 r7s caps): bit 15 valid, bits 1 / 2 / 3 the card has 2x / 4x / 8x for the
// surfaces of the scene, bits 8..11 the samples in use
constexpr uint32_t kCapsIndex = 34, kCapsValid = 1u << 15;
template <class Ok> uint32_t capsWord(Ok ok, uint32_t used) {
    return kCapsValid | (ok(2u) ? 2u : 0u) | (ok(4u) ? 4u : 0u) | (ok(8u) ? 8u : 0u) | ((used & 15u) << 8);
}
}  // namespace bsp::msaa
