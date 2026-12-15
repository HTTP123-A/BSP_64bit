// hot_math.cpp - the matrix and vector helpers that a frame calls some 100,000 times.
#include "../render/hot_node.h"

namespace {
using namespace hot;

// ---- the replaced functions
void multiply(Cpu& c) {                                                   // out = this * second
    const u32 out = argument<u32>(c, 0);
    const Rows a = load(*self<Matrix>(c)), b = load(*pointer<Matrix>(c, 1));
    Rows result;
    for (int i = 0; i < 4; ++i) result.r[i] = _mm_add_ps(turn(a.r[i], b), _mm_mul_ps(lane<3>(a.r[i]), b.r[3]));
    store(*x32::gp<Matrix>(out), result);
    leave(c, 2, out);
}
void copyMatrix(Cpu& c) {
    store(*self<Matrix>(c), load(*pointer<Matrix>(c, 0)));
    leave(c, 1, c.ecx);
}
void transformPoint(Cpu& c) {
    const u32 out = argument<u32>(c, 0);
    store3(x32::gp(out), transformPoint(*self<Vec3>(c), *pointer<Matrix>(c, 1)));
    leave(c, 2, out);
}
void transformSphere(Cpu& c) {
    const u32 out = argument<u32>(c, 0);
    *x32::gp<Sphere>(out) = transformSphere(*self<Sphere>(c), *pointer<Matrix>(c, 1));
    leave(c, 2, out);
}
void longestRow(Cpu& c) { leaveFloat(c, 0, longestRowSquared(*self<Matrix>(c))); }
void composeAffine(Cpu& c) {
    composeAffine(*self<Matrix>(c), *x32::gp<Matrix>(c.edx), *pointer<Matrix>(c, 0));
    leave(c, 1);
}
void refreshWorld(Cpu& c) {
    Node& node = *self<Node>(c);
    node.flags &= ~kWorldReady;                                           // callers ask without looking at the flag when it must be made again
    refreshWorld(node);
    leave(c, 0);
}
void invertAffine(Cpu& c) {                                               // of rows at right angles, each with a length of its own
    const Rows m = load(*x32::gp<Matrix>(c.edx));
    __m128 x = _mm_div_ps(m.r[0], splat(dot3(m.r[0], m.r[0])));
    __m128 y = _mm_div_ps(m.r[1], splat(dot3(m.r[1], m.r[1])));
    __m128 z = _mm_div_ps(m.r[2], splat(dot3(m.r[2], m.r[2])));
    __m128 unused = _mm_setzero_ps();
    _MM_TRANSPOSE4_PS(x, y, z, unused);
    const Rows turned{firstThree(x), firstThree(y), firstThree(z)};
    const __m128 place = _mm_sub_ps(_mm_setzero_ps(), turn(m.r[3], turned));
    store(*self<Matrix>(c), {turned.r[0], turned.r[1], turned.r[2], _mm_or_ps(firstThree(place), _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f))});
    leave(c, 0);
}
void length(Cpu& c) {
    const __m128 v = load3(self(c));
    leaveFloat(c, 0, std::sqrt(dot3(v, v)));
}
void normalize(Cpu& c) {                                                  // a vector without length becomes 0
    const __m128 v = load3(x32::gp(c.edx));
    const float square = dot3(v, v);
    store3(self(c), square > 0.0f ? _mm_div_ps(v, splat(std::sqrt(square))) : _mm_setzero_ps());
    leave(c, 0, c.ecx);
}
void normalizeInPlace(Cpu& c) {                                           // a vector without length stays short
    store3(self(c), unitOrShorter(load3(self(c))));
    leave(c, 0);
}
void crossProduct(Cpu& c) {
    store3(self(c), cross(load3(x32::gp(c.edx)), load3(pointer<Vec3>(c, 0))));
    leave(c, 1, c.ecx);
}
void classifySphere(Cpu& c) { leave(c, 2, classify(*self<PlaneSet>(c), *pointer<Sphere>(c, 0), argument<u32>(c, 1))); }

x32::Rep replaced[] = {
    {0x413920, "hot_math", "multiply", multiply},
    {0x4134F0, "hot_math", "copyMatrix", copyMatrix},
    {0x4142E0, "hot_math", "transformPoint", transformPoint},
    {0x7C1180, "hot_math", "transformSphere", transformSphere},
    {0x7BB620, "hot_math", "longestRow", longestRow},
    {0xB6D4D0, "hot_math", "composeAffine", composeAffine},
    {0xB6DB70, "hot_math", "refreshWorld", refreshWorld},
    {0xB63D50, "hot_math", "invertAffine", invertAffine},
    {0x419440, "hot_math", "length", length},
    {0x419510, "hot_math", "normalize", normalize},
    {0x42B260, "hot_math", "normalizeInPlace", normalizeInPlace},
    {0x4F9B30, "hot_math", "crossProduct", crossProduct},
    {0xB651E0, "hot_math", "classifySphere", classifySphere},
};
const bool registered = [] { for (x32::Rep& r : replaced) x32::rep_own(&r); return true; }();
}  // namespace
extern "C" int x64_keep_hot_math() { return registered; }
