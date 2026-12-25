// cases_post.cpp - own/effects/post_effect_passes.cpp against the frozen translation
// modules: own/effects/post_effect_passes.cpp
// lifted: B4DCC0 B4DEF0 B4D980 B4D500 B4ED30 B4CEA0 BFEEEC C1A21E
#include "twin.h"
using namespace twin;
namespace {
constexpr u32 kRenderer = 0xF8D394, kHasSse2 = 0x109EEA0, kExp = 0xBFEEEC, kExpSse2 = 0xC1A21E, kGaussian = 0xB4CEA0;

// ---- drawing: the calls and their order, each object another one
u32 object(u32 bytes, u32 table) { const u32 at = arena(bytes); fill(at, bytes); m32(at) = table; return at; }
u32 tableWith(std::initializer_list<std::pair<int, u32>> functions) {
    const u32 at = arena(4 * 48);
    for (const auto& [slot, function] : functions) m32(at + 4 * slot) = function;
    return at;
}
// an effect of either kind: targets 8, camera C, model 10, material 14. Its first surface and its second one are not the same here, so that the test sees which gives what
u32 effect(u32 bytes) {
    const u32 surfaces[2] = {
        object(8, tableWith({{7, madeUp({"first surface width", "i x", 0, Gives::Eax})}, {8, madeUp({"first surface height", "i x", 0, Gives::Eax})}})),
        object(8, tableWith({{7, madeUp({"second surface width", "i x", 0, Gives::Eax})}, {8, madeUp({"second surface height", "i x", 0, Gives::Eax})}}))};
    static int turn; turn = 0;
    callee(0xB1F6D0, {"colour surface", "i x i", 1, Gives::Eax, [first = surfaces[0], second = surfaces[1]](Cpu&, Answer& a) { a.eax = turn++ & 1 ? second : first; }});
    callee(0xB6FDE0, {"viewport of camera", "i x", 0, Gives::Eax, [viewport = arena(4)](Cpu&, Answer& a) { a.eax = viewport; }});
    callee(0xB1F940, {"viewport size", "i x p8", 1});
    m32(kRenderer) = object(8, tableWith({{38, madeUp({"bind targets", "i x i", 1})}, {40, madeUp({"use camera", "i x i", 1})}, {41, madeUp({"use viewport", "i x i", 1})}}));
    const u32 drawer = object(8, tableWith({{2, madeUp({"draw entry", "i x i", 1})}})), shader = object(0xA0, 0), material = object(0x80, 0), self = object(bytes, 0);
    for (u32 at = 8; at < bytes; at += 4) m32(self + at) = arena(4);                                                   // every word another object
    m32(shader + 0x9C) = drawer; m32(material + 0x7C) = shader; m32(self + 0x14) = material;
    return self;
}
}  // namespace
TWIN(drawFullscreen) {
    const u32 self = effect(0x20), bytes = 5 * 0x1C, corners = arena(bytes), atUnlock = arena(bytes);
    fill(corners, bytes);
    const u32 stream = object(8, tableWith({{4, madeUp({"lock corners", "i x i i i", 3, Gives::Eax, [corners](Cpu&, Answer& a) { a.eax = corners; }})},
                                            {5, madeUp({"unlock corners", "i x", 0, Gives::Nothing, [=](Cpu&, Answer&) { memcpy(&m8(atUnlock), &m8(corners), bytes); }})}}));
    callee(0xB74640, {"geometry of model", "i x i", 1, Gives::Eax, [geometry = arena(4)](Cpu&, Answer& a) { a.eax = geometry; }});
    callee(0xB73260, {"vertex stream", "i x i", 1, Gives::Eax, [stream](Cpu&, Answer& a) { a.eax = stream; }});
    m32(self + 0x1C) = oneOf<u32>({3, 3, 4, 4, number(7)});
    both({0xB4DCC0, "PostEffect_DrawFullscreenPrimitive", 1, Pops::All, Gives::Eax}, self, 0, {number(2)});
}
TWIN(drawRectangles) {
    const u32 self = effect(0x24);
    both({0xB4DEF0, "PostEffect_SubmitCurrentEntry", 0, Pops::All, Gives::Eax}, self, 0, {});
}

// ---- the sample tables. Real exponentials on both sides: the exe's own exp (its SSE2 way, as on every computer of today)
static void realExp() {
    m32(kHasSse2) = 1; through(kExp); through(kExpSse2);
    const char* const why = "the exp of the C library: x87 way without SSE2, arguments out of range; not the function under test";
    for (u32 label : {0xBFEF31u, 0xC07F1Eu, 0xC07F38u, 0xC07F53u, 0xC1A323u, 0xC1A3D8u, 0xC1A3DFu, 0xC1A3E4u, 0xC1A412u, 0xC1A423u, 0xC1A448u, 0xC1A45Bu, 0xC1A47Du, 0xC1A484u}) unreached(label, why);
}
static u32 pixels() { return chance(0.05f) ? 0x80000000u + number(0x7FFFFFFF) : 1 + number(chance() ? 64 : 4096); }                // the exe adds 2^32 for a number with the top bit
static u32 vectors(u32 count) { const u32 at = arena(16 * count); fill(at, 16 * count); return at; }
TWIN(offsetsGaussian5x5) {
    realExp();
    constexpr u32 kSamples = 13; const u32 offsets = vectors(kSamples + 2), weights = vectors(kSamples + 2);
    for (u32 i = 0; i < kSamples; ++i) floats(offsets + 16 * i, 2);
    floats(weights, 4 * kSamples);
    both({0xB4D980, "PostEffect_SampleOffsetsGaussBlur5x5", 5, Pops::All, Gives::Nothing}, 0, 0, {pixels(), pixels(), offsets, weights, bits(chance(0.3f) ? 1.0f : real(0, 4))});
}
static void bloom() {
    realExp();
    constexpr u32 kSamples = 15; const u32 offsets = vectors(kSamples + 2), weights = vectors(kSamples + 2);
    for (u32 i = 0; i < kSamples; ++i) { floats(offsets + 16 * i, 2); floats(weights + 16 * i, 3); }
    both({0xB4D500, "PostEffect_SampleOffsetsBloom15", 6, Pops::All, Gives::Nothing}, 0, 0, {pixels(), pixels(), offsets, weights, bits(real(0.4f, 8)), bits(chance(0.3f) ? 1.0f : real(0, 4))});
}
TWIN(offsetsBloom15) { through(kGaussian); bloom(); }
TWIN(offsetsBloom15Middle) { callee(kGaussian, {"gaussian", "x x f f f", 3, Gives::Float}); bloom(); }

TWIN(sizeOf) {
    const u32 self = arena(0x30), out = arena(12);
    fill(self, 0x30); fill(out, 12); mf(self + 0x24) = real(-2000, 2000); mf(self + 0x28) = real(-2000, 2000);
    both({0xB4ED30, "PostEffectPass_GetExtent", 1, Pops::All, Gives::Eax}, self, 0, {out});
}
