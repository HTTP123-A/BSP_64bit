// hot_math.cpp - the matrix and vector helpers that a frame calls some 100,000 times (and the sea's height at a point, called as often).
#include "hot_node.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "exe/addresses.h"
#include "shared/vectors.h"

namespace {
using namespace hot;

// ---- the replaced functions
// 0x4F3630 (fastcall a, b; stack c, d, &t, &u; ret 10h): where the lines a + t d and c + u b meet, in the exe's x87 order. false when d and
// b are parallel (their cross is relatively equal to 0). The exe keeps d in its first two argument words and leaves eax = &t with al = 1.
void segmentParameters(Cpu& c) {
    namespace exe = ::game::exe;
    constexpr u32 kLocalBytes = 28;                                       // sub esp,1Ch
    const bool bits24 = (c.cw & 0x300) == 0;
    auto p = [bits24](double x) { return bits24 ? roundTo24Bits(x) : x; };
    const float* a = x32::gp<float>(c.ecx);
    const float* b = x32::gp<float>(c.edx);
    const float* from = pointer<float>(c, 0);
    const float* along = pointer<float>(c, 1);
    const double ax = a[0], ay = a[1], bx = b[0], by = b[1], cx = from[0], cy = from[1], dx = along[0], dy = along[1];
    argument<float>(c, 0) = along[0];
    argument<float>(c, 1) = along[1];
    const float cross = static_cast<float>(p(p(dx * by) - p(dy * bx)));
    const u32 entry = c.esp;
    c.esp = entry - kLocalBytes;
    const bool parallel = (callGame(c, exe::fn::other::BSP_Math_RelativeEqualFloat, {bitsOf(cross), bitsOf(0.0f)}) & 0xFF) != 0;
    c.esp = entry;
    if (parallel) { c.eax &= ~0xFFu; return leave(c, 4); }
    const u32 tAt = argument<u32>(c, 2), uAt = argument<u32>(c, 3);
    const double k = cross;
    *x32::gp<float>(tAt) = static_cast<float>(p(p(p(p(p(dy * ax) + p(dx * cy)) - p(dy * cx)) - p(dx * ay)) / k));
    *x32::gp<float>(uAt) = static_cast<float>(p(p(p(p(p(ay * bx) + p(cx * by)) - p(ax * by)) - p(cy * bx)) / -k));
    c.eax = (tAt & ~0xFFu) | 1;
    leave(c, 4);
}
// 0x4F3560 (stdcall a, b; ret 8): a and b equal relative to the larger of |a|, |b| and 1, within the game's tolerance word (1e-4, data,
// read each time). Magnitudes as the exe's SSE (-0 - x when x is not above 0); |a - b| and the scale end in the argument words. eax 1 / 0.
void relativelyEqual(Cpu& c) {
    namespace exe = ::game::exe;
    const bool bits24 = (c.cw & 0x300) == 0;
    auto p = [bits24](double x) { return bits24 ? roundTo24Bits(x) : x; };
    auto size = [](float x) { return x > 0.0f ? x : -0.0f - x; };
    const float a = argument<float>(c, 0), b = argument<float>(c, 1);
    const float difference = static_cast<float>(p(static_cast<double>(a) - b));
    const float sizeA = size(a), sizeB = size(b);
    const float larger = static_cast<double>(sizeA) > sizeB ? sizeA : sizeB;   // fcompi + ja: NaN takes |b|
    const float scale = 1.0 > static_cast<double>(larger) ? 1.0f : larger;
    const float gap = size(difference);
    argument<float>(c, 0) = gap;
    argument<float>(c, 1) = scale;
    const bool equal = p(static_cast<double>(scale) * global<float>(exe::var::data::data_E0830C)) > gap;
    leave(c, 2, equal ? 1 : 0);
}
// 0x419260 (thiscall vector of 2): 1 / its length, 0 for a vector without length. eax keeps the flags of the exe's lahf (length vs 0).
void reciprocalLength(Cpu& c) {
    const bool bits24 = (c.cw & 0x300) == 0;
    auto p = [bits24](double x) { return bits24 ? roundTo24Bits(x) : x; };
    const float* v = self<float>(c);
    const float xx = static_cast<float>(p(static_cast<double>(v[0]) * v[0]));
    const float yy = static_cast<float>(p(static_cast<double>(v[1]) * v[1]));
    const float square = static_cast<float>(p(static_cast<double>(xx) + yy));
    const float length = static_cast<float>(x32::xsqrt(c.cw, square));   // _CIsqrt: the lifter makes it fsqrt in place (eax untouched)
    c.eax = withCompareFlags(c.eax, length, 0.0);
    if (length == 0.0f && length == length) return leaveFloat(c, 0, 0.0);
    leaveFloat(c, 0, static_cast<float>(p(1.0 / length)));
}
// 0x78CF20 (thiscall world, x, z; ret 8): the sea's height at x, z = the wave field's height times its coverage there (the field at
// world + A8h). The height is kept as a double between the calls, as the exe. The result also ends in the second argument word; eax as the
// coverage call leaves it.
struct SeaWorldView { u8 unknown000[0xA8]; u32 waveField; };
AT(SeaWorldView, waveField, 0xA8);
void waveHeight(Cpu& c) {
    namespace exe = ::game::exe;
    const bool bits24 = (c.cw & 0x300) == 0;
    auto p = [bits24](double x) { return bits24 ? roundTo24Bits(x) : x; };
    const u32 entry = c.esp, field = self<SeaWorldView>(c)->waveField;
    const u32 x = argument<u32>(c, 0), z = argument<u32>(c, 1);
    auto sample = [&](u32 function) {                                     // sub esp,8; push esi; sub esp,8: the exe's esp before each call
        c.esp = entry - 12;
        x32::m32(c.esp) = c.esi;
        enter(c, function, {x, z}, field);
        const double result = c.st[c.top & 7];
        c.top = (c.top + 1) & 7;
        return result;
    };
    const double height = sample(exe::fn::ocean::BSP_OceanWaveField_SampleHeight);
    const double coverage = sample(exe::fn::ocean::BSP_OceanWaveField_CoverageMask);
    c.esp = entry;
    const float result = static_cast<float>(p(coverage * height));
    argument<float>(c, 1) = result;
    leaveFloat(c, 2, result);
}
// 0x4F3730 (fastcall a, b; stack p, q, out; ret 0Ch): where the segments a -> b and p -> q cross: out = a + t (b - a) when both
// parameters (segmentParameters) lie in 0..1; al = crossed. segmentParameters writes t into the second argument word and u into the first;
// eax's high bytes are its eax (out when crossed).
struct CrossingFrame { float a[2], ab[2], pq[2]; };                       // the exe's sub esp,18h
void segmentCrossing(Cpu& c) {
    namespace exe = ::game::exe;
    const bool bits24 = (c.cw & 0x300) == 0;
    auto p = [bits24](double x) { return bits24 ? roundTo24Bits(x) : x; };
    auto R = [](double x) { return static_cast<float>(x); };
    const u32 entry = c.esp, frameAt = entry - static_cast<u32>(sizeof(CrossingFrame));
    CrossingFrame& f = *x32::gp<CrossingFrame>(frameAt);
    const float* a = x32::gp<float>(c.ecx);
    const float* b = x32::gp<float>(c.edx);
    const u32 fromAt = argument<u32>(c, 0);
    const float* from = x32::gp<float>(fromAt);
    const float* to = pointer<float>(c, 1);
    f.a[0] = a[0];
    f.ab[0] = R(p(double(b[0]) - f.a[0]));
    f.a[1] = a[1];
    f.ab[1] = R(p(double(b[1]) - f.a[1]));
    f.pq[0] = R(p(double(to[0]) - from[0]));
    f.pq[1] = R(p(double(to[1]) - from[1]));
    c.esp = frameAt;
    c.edx = addressOf(f.ab);
    u32 eax = callGame(c, exe::fn::other::BSP_Math_SegmentParameters2D, {fromAt, addressOf(f.pq), entry + 8, entry + 4}, c.ecx);
    c.esp = entry;
    const float t = argument<float>(c, 1), u = argument<float>(c, 0);
    const bool crossed = (eax & 0xFF) && t >= 0.0f && !(1.0f < t) && u >= 0.0f && !(1.0f < u);   // NaN: jb taken
    if (!crossed) return leave(c, 3, eax & ~0xFFu);
    const u32 outAt = argument<u32>(c, 2);
    float* out = x32::gp<float>(outAt);
    f.pq[0] = R(p(double(f.ab[0]) * t));
    f.pq[1] = R(p(double(t) * f.ab[1]));
    f.ab[0] = R(p(double(f.a[0]) + f.pq[0]));
    f.ab[1] = R(p(double(f.a[1]) + f.pq[1]));
    out[0] = f.ab[0];
    out[1] = f.ab[1];
    leave(c, 3, (outAt & ~0xFFu) | 1);
}
void multiply(Cpu& c) {                                                   // out = this * second
    const u32 out = argument<u32>(c, 0);
    *x32::gp<Matrix>(out) = multipliedLikeExe(*self<Matrix>(c), *pointer<Matrix>(c, 1), c.cw);   // out may be either input: made whole first
    leave(c, 2, out);
}
void copyMatrix(Cpu& c) {
    store(*self<Matrix>(c), load(*pointer<Matrix>(c, 0)));
    leave(c, 1, c.ecx);
}
void transformPoint(Cpu& c) {                                             // at 53 bits (workers) the sums are kept in double, as the exe's x87
    const u32 out = argument<u32>(c, 0);
    if ((c.cw & 0x300) != 0) {
        const Vec3 p = *self<Vec3>(c);
        const Matrix& m = *pointer<Matrix>(c, 1);
        float result[3];
        for (int k = 0; k < 3; ++k)
            result[k] = static_cast<float>(static_cast<double>(p.y) * m.row[1][k] + static_cast<double>(p.x) * m.row[0][k] + static_cast<double>(p.z) * m.row[2][k] + m.row[3][k]);
        std::memcpy(x32::gp(out), result, sizeof result);
        return leave(c, 2, out);
    }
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
    const Matrix local = *x32::gp<Matrix>(c.edx), parent = *pointer<Matrix>(c, 0);
    Matrix& out = *self<Matrix>(c);
    composeAffine(out, local, parent);
    if ((c.cw & 0x300) == 0) composeAffineLikeX87<true>(out, local, parent); else composeAffineLikeX87<false>(out, local, parent);
    leave(c, 1);
}
void refreshWorld(Cpu& c) {
    Node& node = *self<Node>(c);
    node.flags &= ~kWorldReady;                                           // callers ask without looking at the flag when it must be made again
    refreshWorld(node, (c.cw & 0x300) == 0);
    leave(c, 0);
}
void invertAffine(Cpu& c) {                                               // of rows at right angles, each with a length of its own
    store(*self<Matrix>(c), invertedAffine(load(*x32::gp<Matrix>(c.edx))));
    leave(c, 0);
}
void length(Cpu& c) {                                                     // the exe keeps x*x+y*y at the x87 precision of the thread (53 bits on workers)
    const Vec3& v = *self<Vec3>(c);
    const float xx = v.x * v.x, yy = v.y * v.y, zz = v.z * v.z;           // each square is stored as a float
    double sum = static_cast<double>(xx) + yy;
    if ((c.cw & 0x300) == 0) sum = static_cast<float>(sum);
    leaveFloat(c, 0, std::sqrt(static_cast<float>(sum + zz)));
}
void normalize(Cpu& c) {                                                  // 419510: the one exe-exact rule lives in shared normalizedAsExe
    *x32::gp<game::Vec3>(c.ecx) = game::normalizedAsExe(*x32::gp<game::Vec3>(c.edx));
    leave(c, 0, c.ecx);
}
void normalizeInPlace(Cpu& c) {                                           // a vector without length stays short
    store3(self(c), unitOrShorter(load3(self(c))));
    leave(c, 0);
}
void crossProduct(Cpu& c) {                                               // at 53 bits each a*b - c*d is exact before its one rounding to float
    if ((c.cw & 0x300) == 0) {
        store3(self(c), cross(load3(x32::gp(c.edx)), load3(pointer<Vec3>(c, 0))));
    } else {
        const Vec3 a = *x32::gp<Vec3>(c.edx), b = *pointer<Vec3>(c, 0);
        Vec3& out = *self<Vec3>(c);
        out.x = static_cast<float>(static_cast<double>(a.y) * b.z - static_cast<double>(a.z) * b.y);
        out.y = static_cast<float>(static_cast<double>(a.z) * b.x - static_cast<double>(a.x) * b.z);
        out.z = static_cast<float>(static_cast<double>(a.x) * b.y - static_cast<double>(a.y) * b.x);
    }
    leave(c, 1, c.ecx);
}
void classifySphere(Cpu& c) { leave(c, 2, classify(*self<PlaneSet>(c), *pointer<Sphere>(c, 0), argument<u32>(c, 1))); }

// 0xAE9D80 (thiscall tree, square, enterX, enterZ, leaveX, leaveZ, ray; ret 18h): a line through one square of the ground's height tree.
// Numbers along the line are metres from its start, the line mirrored so that it runs towards larger x and z (ray.mirror says which).
// 1 = the line hits a tile, -1 = the square begins past the line's end (the walk stops), 0 = no hit here. The exe keeps the line's
// heights, then the middles, in its first and last argument words.
struct HeightSquare { float low, high; s32 firstChild, column, row; };    // firstChild -1: a tile
static_assert(sizeof(HeightSquare) == 0x14);
struct HeightTreeView {
    u32 table;
    Vec3 low, high;                                                       // the box of the tree
    u8 unknown1C[0x20];
    Ref<HeightSquare> squares;
};
AT(HeightTreeView, low, 0x4); AT(HeightTreeView, high, 0x10); AT(HeightTreeView, squares, 0x3C);
enum RayMirrorBits : u32 { kMirrorZBit = 0x2, kMirrorXBit = 0x4 };
struct TreeRay { Vec3 start, unknown0C, direction, hit; float length; u32 mirror; };
AT(TreeRay, direction, 0x18); AT(TreeRay, hit, 0x24); AT(TreeRay, mirror, 0x34);
struct WalkFrame {                                                        // the exe's frame from its esp before a call (sub esp,34h; push esi edi ebx)
    u8 callArea[0x1C];
    Vec3 from, to;                                                        // the part of the line inside the tile
    u8 unknown34[0xC];
};
static_assert(sizeof(WalkFrame) == 0x40);
s32 walkHeightTree(Cpu& c) {
    namespace exe = ::game::exe;
    enum Quarter : s32 { kLow = 0, kUpperZ = 2, kUpperX = 4, kUpperBoth = 6, kNoQuarter = 8 };
    enum Answer : s32 { kBeyondEnd = -1, kMissed = 0, kHit = 1 };
    constexpr double kHalf = 0.5;
    const bool bits24 = (c.cw & 0x300) == 0;
    auto p = [bits24](double x) { return bits24 ? roundTo24Bits(x) : x; };
    auto R = [](double x) { return static_cast<float>(x); };
    auto D = [](float x) { return static_cast<double>(x); };
    HeightTreeView& tree = *self<HeightTreeView>(c);
    const s32 number = argument<s32>(c, 0);
    const float enterX = argument<float>(c, 1), enterZ = argument<float>(c, 2), leaveX = argument<float>(c, 3), leaveZ = argument<float>(c, 4);
    TreeRay& ray = *pointer<TreeRay>(c, 5);
    float& firstWord = argument<float>(c, 0);                             // the exe's spare places
    float& lastWord = argument<float>(c, 5);
    if (0.0f >= leaveX || 0.0f >= leaveZ) return kMissed;                 // the square lies behind the start
    float inAt = enterX >= enterZ ? enterX : enterZ;
    if (0.0f > inAt) inAt = 0.0f;
    float outAt = leaveZ >= leaveX ? leaveX : leaveZ;
    lastWord = ray.length;
    if (outAt > ray.length) outAt = ray.length;
    if (inAt >= outAt) return kBeyondEnd;
    Vec3 start = ray.start, direction = ray.direction;                    // not mirrored
    if (ray.mirror & kMirrorXBit) { direction.x = -0.0f - direction.x; start.x = R(p(p(D(tree.high.x) + tree.low.x) - start.x)); }
    if (ray.mirror & kMirrorZBit) { direction.z = -0.0f - direction.z; start.z = R(p(p(D(tree.high.z) + tree.low.z) - start.z)); }
    const float riseIn = R(p(D(direction.y) * inAt)), heightIn = R(p(D(riseIn) + start.y));
    const float riseOut = R(p(D(direction.y) * outAt)), heightOut = R(p(D(riseOut) + start.y));
    const float lowest = heightOut > heightIn ? heightIn : heightOut;
    lastWord = lowest;
    const HeightSquare& square = tree.squares[number];
    if (lowest > square.high) return kMissed;
    firstWord = heightOut;
    const float highest = heightIn > heightOut ? heightIn : heightOut;
    lastWord = highest;
    if (square.low > highest) return kMissed;
    const u32 entry = c.esp, base = entry - static_cast<u32>(sizeof(WalkFrame));
    if (square.firstChild == -1) {
        WalkFrame& f = *x32::gp<WalkFrame>(base);
        f.to = {R(p(D(R(p(D(direction.x) * outAt))) + start.x)), R(p(D(riseOut) + start.y)), R(p(D(R(p(D(direction.z) * outAt))) + start.z))};
        f.from = {R(p(D(start.x) + R(p(D(direction.x) * inAt)))), R(p(D(start.y) + riseIn)), R(p(D(start.z) + R(p(D(direction.z) * inAt))))};
        c.esp = base;
        const u32 hit = callGame(c, exe::fn::scene::hitTreeTile, {static_cast<u32>(square.column), static_cast<u32>(square.row), addressOf(&f.from), addressOf(&f.to), addressOf(&ray.hit)}, addressOf(&tree));
        c.esp = entry;
        return (hit & 0xFF) ? kHit : kMissed;
    }
    const float middleX = R(p(p(D(enterX) + leaveX) * kHalf));
    lastWord = middleX;
    const float middleZ = R(p(p(D(enterZ) + leaveZ) * kHalf));
    firstWord = middleZ;
    s32 quarter = kLow;                                                   // the quarter the line enters first
    if (enterX >= enterZ) { if (enterX > middleZ) quarter = kUpperZ; } else if (enterZ > middleX) quarter = kUpperX;
    c.esp = base;
    s32 answer = kMissed;
    while (quarter < kNoQuarter) {
        const bool upperX = quarter & kUpperX, upperZ = quarter & kUpperZ;
        const float inX = upperX ? middleX : enterX, inZ = upperZ ? middleZ : enterZ, outX = upperX ? leaveX : middleX, outZ = upperZ ? leaveZ : middleZ;
        const s32 child = tree.squares[number].firstChild + (static_cast<s32>(ray.mirror ^ static_cast<u32>(quarter)) >> 1);
        enter(c, {static_cast<u32>(child), bitsOf(inX), bitsOf(inZ), bitsOf(outX), bitsOf(outZ), addressOf(&ray)}, addressOf(&tree), [&] { answer = walkHeightTree(c); });
        if (answer != kMissed) break;
        if (quarter == kUpperBoth) break;
        const s32 ifX = upperX ? s32{kNoQuarter} : quarter + kUpperX, ifZ = upperZ ? s32{kNoQuarter} : quarter + kUpperZ;
        quarter = outZ >= outX ? ifX : ifZ;                               // 0xAE9A00: the side the line crosses first
    }
    c.esp = entry;
    return answer;
}
void walkHeightTreeRow(Cpu& c) { leave(c, 6, static_cast<u32>(walkHeightTree(c))); }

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
    {0x4F3630, "hot_math", "segmentParameters", segmentParameters},
    {0xAE9D80, "hot_math", "walkHeightTree", walkHeightTreeRow},
    {0x4F3560, "hot_math", "relativelyEqual", relativelyEqual},
    {0x419260, "hot_math", "reciprocalLength", reciprocalLength},
    {0x78CF20, "hot_math", "waveHeight", waveHeight},
    {0x4F3730, "hot_math", "segmentCrossing", segmentCrossing},
};
const bool registered = [] { for (x32::Rep& r : replaced) x32::rep_own(&r); return true; }();
}  // namespace
extern "C" int x64_keep_hot_math() { return registered; }
extern "C" const x32::Fn k3a_004F3560 = relativelyEqual; extern "C" void k3_004F3560(x32::Cpu& c) { k3a_004F3560(c); }   // K3 direct target (batch 5: the row replace_install uses, was auto_* text)
extern "C" const x32::Fn k3a_004F3630 = segmentParameters; extern "C" void k3_004F3630(x32::Cpu& c) { k3a_004F3630(c); }   // K3 direct target (batch 5: the row replace_install uses, was auto_* text)
extern "C" const x32::Fn k3a_004134F0 = &::copyMatrix; extern "C" void k3_004134F0(x32::Cpu& c) { k3a_004134F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00413920 = &::multiply; extern "C" void k3_00413920(x32::Cpu& c) { k3a_00413920(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_004142E0 = &::transformPoint; extern "C" void k3_004142E0(x32::Cpu& c) { k3a_004142E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00419260 = &::reciprocalLength; extern "C" void k3_00419260(x32::Cpu& c) { k3a_00419260(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00419440 = &::length; extern "C" void k3_00419440(x32::Cpu& c) { k3a_00419440(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00419510 = &::normalize; extern "C" void k3_00419510(x32::Cpu& c) { k3a_00419510(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_004F3730 = &::segmentCrossing; extern "C" void k3_004F3730(x32::Cpu& c) { k3a_004F3730(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_004F9B30 = &::crossProduct; extern "C" void k3_004F9B30(x32::Cpu& c) { k3a_004F9B30(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0078CF20 = &::waveHeight; extern "C" void k3_0078CF20(x32::Cpu& c) { k3a_0078CF20(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007C1180 = &::transformSphere; extern "C" void k3_007C1180(x32::Cpu& c) { k3a_007C1180(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6DB70 = &::refreshWorld; extern "C" void k3_00B6DB70(x32::Cpu& c) { k3a_00B6DB70(c); }   // K3 direct target (batch 6: adapter of this module)
