// cases_shapes.cpp - the small sums below everything that moves and collides (own/shared/geometry.cpp), the building of hulls and the ships that another
// machine of a network game moves, the waves at bow and stern, against the frozen translation
// modules: own/shared/geometry.cpp own/physics/hull_building.cpp own/ships/network_correction.cpp own/ships/bow_and_stern_waves.cpp
// lifted: 85CAD0 B64780 467050 414C60 415510 415550 40EF40 C36730 92E5B0 C31F20 C31F40 C32000 C37E20 C37E50 438AA0 438B10 834820 834CC0
#include "../effects_twin/chip.h"
#include "../effects_twin/twin.h"
#include <bit>
#include <cmath>
#include <cstdlib>
#include <vector>
using namespace twin;
extern "C" const x32::Fn k3a_00414C60, k3a_00415510, k3a_00415550;
extern "C" {                                                              // the direct ways from C++ to C++: here all calls go through the test
void k3_00414DB0(Cpu& c) { x32::call(c, 0x414DB0); }
void k3_0042D7E0(Cpu& c) { x32::call(c, 0x42D7E0); }
void k3_00439820(Cpu& c) { x32::call(c, 0x439820); }
void k3_004842C0(Cpu& c) { x32::call(c, 0x4842C0); }
void k3_0078CF20(Cpu& c) { x32::call(c, 0x78CF20); }
void k3_00866B70(Cpu& c) { x32::call(c, 0x866B70); }
void k3_00867B10(Cpu& c) { x32::call(c, 0x867B10); }
void k3_00438AA0(Cpu& c) { x32::call(c, 0x438AA0); }
void k3_00438B10(Cpu& c) { x32::call(c, 0x438B10); }
void k3_00C37E20(Cpu& c) { x32::call(c, 0xC37E20); }
void k3_00C37E50(Cpu& c) { x32::call(c, 0xC37E50); }
}
namespace game { void enterFurthestPoint(Cpu& c); }
namespace {
enum { kMatrixBytes = 0x40 };
const float kSignalling = std::bit_cast<float>(0x7F800001u);               // a NaN that the chip turns into a quiet one
struct Axis { float x, y, z; };
Axis anyAxis(float size) { return {real(-size, size), real(-size, size), real(-size, size)}; }
void put(u32 at, Axis a) { mf(at) = a.x; mf(at + 4) = a.y; mf(at + 8) = a.z; }
void putWord(u32 at, float v) { m32(at) = bits(v); }                       // not through a register that would change a signalling NaN
float nudged(float v) { for (u32 n = number(3); n; --n) v = std::nextafter(v, chance() ? INFINITY : -INFINITY); return v; }      // up to two steps beside it

// `both` lets a number in st0 differ a little. Here every bit of it counts (which NaN it is does not)
void exactly(const char* name, u32 va, x32::Fn ours, u32 ecx, u32 edx) {
    const u32 stack = arena(0x200);
    for (const u16 cw : {u16(0x007F), u16(0x027F)}) {
        double result[2];
        for (int side = 0; side < 2; ++side) {
            Cpu& c = *x32::cur();
            memset(static_cast<void*>(&c), 0, sizeof c);
            c.df = 1; c.cw = cw; c.esp = stack + 0x1C0; c.ecx = ecx; c.edx = edx;
            (side ? ours : x32::find(va))(c);
            result[side] = c.st[c.top & 7];
        }
        if (std::isnan(result[0]) && std::isnan(result[1])) continue;
        if (std::bit_cast<u64>(result[0]) == std::bit_cast<u64>(result[1])) continue;
        std::printf("FAIL %s of %08X and %08X: exe %.17g, ours %.17g\n", name, m32(ecx), edx ? m32(edx) : m32(ecx + 4), result[0], result[1]);
        std::exit(1);
    }
}
}  // namespace

// ---- the smaller and the larger of two numbers
static void ofTwo(u32 function, const char* name, x32::Fn ours) {
    const u32 a = arena(4), b = arena(4);
    const auto any = [] { return chance(0.4f) ? oneOf<float>({0.0f, -0.0f, NAN, kSignalling, INFINITY, -INFINITY, 1e-40f}) : real(-9, 9); };
    putWord(a, any()); putWord(b, any());
    if (chance(0.2f)) m32(b) = m32(a);
    both({function, name, 0, Pops::All, Gives::Float}, a, b, {});
    exactly(name, function, ours, a, b);
}
TWIN(smallerOfTwo) { ofTwo(0x415510, "Math_MinFloatByRef", k3a_00415510); }
TWIN(largerOfTwo) { ofTwo(0x415550, "Math_MaxFloatByRef", k3a_00415550); }

TWIN(lengthOfTwoParts) {
    const u32 v = arena(8);
    const float way = real(-4, 4), size = chance() ? 1e-5f * real(0.9999995f, 1.0000005f) : oneOf<float>({0, 1e-30f, 0.001f, 1, 700, 1e25f});    // on both sides of the limit, a square sum of 1e-10
    putWord(v, size * std::cos(way)); putWord(v + 4, size * std::sin(way));
    if (chance(0.1f)) putWord(v + 4 * number(2), oneOf<float>({NAN, kSignalling, INFINITY, -INFINITY, -0.0f}));
    both({0x414C60, "Vector2f_LengthWithCutoff", 0, Pops::All, Gives::Float}, v, 0, {});
    exactly("Vector2f_LengthWithCutoff", 0x414C60, k3a_00414C60, v, 0);
}

// ---- turns
static float anyAngle() { return chance(0.15f) ? oneOf<float>({0.0f, -0.0f, 1.57079637f, 3.14159274f, NAN, INFINITY, 1e-20f}) : real(-1, 1) * oneOf<float>({0.001f, 3.2f, 3.2f, 700, 1e6f}); }
TWIN(turnAboutOneAxis) {
    const u32 out = arena(kMatrixBytes), angle = chance(0.2f) ? out + 4 * number(16) : arena(4);                       // the angle may lie where the matrix goes
    fill(out, kMatrixBytes); mf(angle) = anyAngle();
    floats(out, 16, 0.0f);                                                 // the same numbers; only which NaN it is and the sign of a zero may differ
    both({0xB64780, "Matrix_BuildRotationZ", 0, Pops::All, Gives::Eax}, out, angle, {});
}
TWIN(turnFromThreeAngles) {
    const u32 matrix = arena(kMatrixBytes); fill(matrix, kMatrixBytes);    // the fourth column and the place stay
    for (u32 row = 0; row < 3; ++row) floats(matrix + 0x10 * row, 3, 0.0f);
    both({0x467050, "Matrix_SetRotationFromEuler", 3, Pops::All, Gives::Eax}, matrix, 0, {bits(anyAngle()), bits(anyAngle()), bits(anyAngle())});
}

// ---- a way against a box
TWIN(wayTouchesBox) {
    enum Kind { kAny, kWholeNumbers, kEndsAtASide, kAlongAnEdge, kNoNumber };
    const Kind kind = oneOf({kAny, kWholeNumbers, kEndsAtASide, kAlongAnEdge, kAlongAnEdge, kAlongAnEdge, kNoNumber});
    const u32 low = arena(12), high = arena(12), start = arena(12), end = arena(12);
    const float size = oneOf<float>({0.3f, 5, 300});
    Axis a = anyAxis(size), b = anyAxis(size), from = anyAxis(2 * size), to = anyAxis(2 * size);
    for (int i = 0; i < 3; ++i) if ((&a.x)[i] > (&b.x)[i] && !chance(0.02f)) std::swap((&a.x)[i], (&b.x)[i]);           // now and then a box the wrong way round
    const int i = static_cast<int>(number(3)), j = (i + 1 + static_cast<int>(number(2))) % 3, k = 3 - i - j;
    switch (kind) {
        case kWholeNumbers:                                                // often exactly at a side, an edge or a corner
            for (Axis* p : {&a, &from, &to}) *p = {float(number(7)), float(number(7)), float(number(7))};
            b = {a.x + number(4), a.y + number(4), a.z + number(4)};
            break;
        case kEndsAtASide: {                                               // the end nearest to the box lies in the plane of a side or a last bit beside it
            const bool isAbove = chance(); const float plane = nudged(isAbove ? (&b.x)[i] : (&a.x)[i]);
            (&from.x)[i] = plane; (&to.x)[i] = plane + (isAbove ? 1 : -1) * real(0, size); if (chance()) std::swap(from, to);
            break;
        }
        case kAlongAnEdge: {                                               // across an edge that runs along axis k: a last bit decides whether it is touched
            const float signI = chance() ? 1.0f : -1.0f, signJ = chance() ? 1.0f : -1.0f;
            const Axis middle{(a.x + b.x) / 2, (a.y + b.y) / 2, (a.z + b.z) / 2}; Axis edge = middle, way{};
            (&edge.x)[i] = signI > 0 ? (&b.x)[i] : (&a.x)[i]; (&edge.x)[j] = signJ > 0 ? (&b.x)[j] : (&a.x)[j];
            (&way.x)[i] = signI * real(0.1f, 1) * size; (&way.x)[j] = -signJ * real(0.1f, 1) * size; (&way.x)[k] = real(-0.1f, 0.1f) * ((&b.x)[k] - (&a.x)[k]);
            const float back = real(0.3f, 1), on = real(0.3f, 1);
            for (int n = 0; n < 3; ++n) { (&from.x)[n] = nudged((&edge.x)[n] - (&way.x)[n] * back); (&to.x)[n] = nudged((&edge.x)[n] + (&way.x)[n] * on); }
            break;
        }
        case kNoNumber: (&oneOf<Axis*>({&a, &b, &from, &to})->x)[i] = oneOf<float>({NAN, INFINITY, -INFINITY}); break;
        default: break;
    }
    put(low, a); put(high, b); put(start, from); put(end, to);
    both({0x85CAD0, "Geometry_SegmentOverlapsAabb", 2, Pops::All, Gives::Al}, low, high, {start, end});
}

// ---- the hull of a model
// `both` gives every function the same ebx, but 40EF40 has its way there: run by hand
static void furthestPoint(u32 points, u32 count, u32 list, u32 way) {
    const u32 stack = arena(0x200) + 0x1C0, bytes = stack - 0x1C0 - points;
    std::vector<u8> before(&m8(points), &m8(points) + bytes);
    for (const u16 cw : {u16(0x007F), u16(0x027F)}) {
        u32 result[2];
        for (int side = 0; side < 2; ++side) {
            Cpu& c = *x32::cur();
            memset(static_cast<void*>(&c), 0, sizeof c);
            c.df = 1; c.cw = cw; c.esp = stack; c.ecx = 0xEC; c.edx = points; c.ebx = way; c.ebp = 0xB1; c.esi = 0xB2; c.edi = 0xB3;
            m32(stack) = 0xC0DE; m32(stack + 4) = count; m32(stack + 8) = list;
            (side ? game::enterFurthestPoint : x32::find(0x40EF40))(c);
            result[side] = c.eax;
            const bool isKept = c.esp == stack + 12 && c.ebx == way && c.ebp == 0xB1 && c.esi == 0xB2 && c.edi == 0xB3 && c.top == 0;
            if (!isKept || memcmp(before.data(), &m8(points), bytes)) { std::printf("FAIL furthest point: %s side leaves registers, stack or memory wrong\n", side ? "our" : "the exe's"); std::exit(1); }
        }
        if (result[0] != result[1]) { std::printf("FAIL furthest point of %u at cw %X: exe %d, ours %d\n", count, cw, s32(result[0]), s32(result[1])); std::exit(1); }
    }
}
TWIN(furthestPointOfHull) {
    enum Kind { kAny, kWholeNumbers, kCloseTogether, kNoNumber };
    const Kind kind = oneOf({kAny, kWholeNumbers, kCloseTogether, kCloseTogether, kNoNumber});
    const u32 count = number(15), points = arena(12 * 16), mayBeUsed = arena(4 * 16), list = arena(4), way = arena(12);
    const float share = oneOf<float>({0, 0.3f, 0.8f, 1});
    const Axis middle = anyAxis(20);
    for (u32 i = 0; i < 16; ++i) {
        Axis p = anyAxis(30);
        if (kind == kWholeNumbers) p = {float(number(3)), float(number(3)), float(number(3))};                            // many are equally far out
        if (kind == kCloseTogether) p = {nudged(middle.x), nudged(middle.y), nudged(middle.z)};                          // the last bit of the sum decides
        put(points + 12 * i, p);
        m32(mayBeUsed + 4 * i) = chance(share) ? oneOf<u32>({1, 3, 0x80000000}) : 0;
    }
    if (kind == kNoNumber) mf(points + 4 * number(48)) = oneOf<float>({NAN, INFINITY, -INFINITY});
    put(way, kind == kWholeNumbers ? Axis{float(number(3)) - 1, float(number(3)) - 1, float(number(3)) - 1} : anyAxis(1));
    m32(list) = mayBeUsed;
    furthestPoint(points, count, list, way);
    both({0x40EF40, "DYN_ConvexHull_FilteredSupportVertex", 2, Pops::All, Gives::Eax}, 0, points, {chance() ? 0 : u32(-1), list});      // the row itself; without points the way is not read
}
TWIN(neighbourOfTriangle) {
    const u32 triangle = arena(24);
    for (u32 i = 0; i < 6; ++i) m32(triangle + 4 * i) = number(4);         // now and then a corner twice, or an edge that is not there
    both({0xC36730, "DYN_ConvexHull_FindNeighborSlot", 3, Pops::All, Gives::Eax}, 0, 0, {triangle, number(4), number(4)});
}

// ---- a ship that another machine moves
TWIN(shipFollowsOtherMachine) {
    enum { kController = 0x64, kBody = 0x88, kMotion = 0xC8 };
    const u32 controller = arena(kController), body = arena(kBody), motion = arena(kMotion);
    const auto numbers = [](u32 at, u32 bytes, float size) { for (u32 i = 0; i < bytes; i += 4) mf(at + i) = real(-size, size); };
    numbers(motion, kMotion, 12); numbers(body, kBody, 1); fill(controller, kController);
    m32(controller + 0x2C) = body; m32(body + 4) = motion;
    numbers(body + 0x2C, 12, 5000);                                        // where it is
    m32(body + 0x50) = number(0xFFFFFFFF);                                 // its flags: awake again when a speed is set
    const float turning = oneOf<float>({0.1f, 0.1f, 3, 25});               // so fast no ship turns: only to go round more than once
    mf(motion + 0x10) = real(-turning, turning);
    if (chance(0.1f)) mf(motion + 4) = -0.0f;
    numbers(controller + 0x40, 8, 15);                                     // the speed over there, then place, heading, spin and the last correction
    for (u32 i = 0; i < 2; ++i) mf(controller + 0x48 + 4 * i) = mf(body + 0x2C + 8 * i) + real(-60, 60);
    mf(controller + 0x50) = real(-3.2f, 3.2f); mf(controller + 0x54) = real(-turning, turning) * (chance(0.1f) ? 40.0f : 1.0f);
    numbers(controller + 0x58, 8, 10);
    if (chance(0.15f)) m8(controller + 0x60) = 0;
    callee(0xBF701A, {"atan2", "x x", 0, Gives::Nothing, [](Cpu& c, Answer&) {                                            // y and x lie on the stack of the chip
        const double x = c.st[c.top], y = c.st[(c.top + 1) & 7];
        c.top = (c.top + 1) & 7; c.st[c.top] = std::atan2(y, x);
    }, Pops::All, false});
    for (const u32 loop : {0x438B32, 0x438B65}) unreached(loop, "both headings lie in -pi ... pi already: their difference needs one whole turn at most");
    for (const u32 helper : {0xC31F20, 0xC31F40, 0xC32000, 0xC37E20, 0xC37E50, 0x438AA0, 0x438B10}) through(helper);
    both({0x92E5B0, "UnitController_ApplyNetworkCorrection", 1, Pops::All, Gives::Nothing}, controller, 0, {0xABCD00u | (chance() ? number(256) : 0)});
}

// ---- the waves at bow and stern
static void wave(bool isBow) {
    enum { kShip = 0x1100, kClass = 0x700, kEffect = 0x120, kGame = 0x1A00, kSeaOfGame = 0x19F0, kTheGame = 0xE188A8, kIsWorldKnown = 0xC8, kWorld = 0xCC, kShipClass = 0x538,
           kRudder = 0x984, kBowWave = 0x9E8, kSternWave = 0x9EC, kBowIsDry = 0x9F8, kSternIsDry = 0x9FC, kBowPoints = 0x1054, kSternPoints = 0x638, kTopSpeed = 0x500 };
    const u32 ship = arena(kShip), kind = arena(kClass), effect = arena(kEffect), game = arena(kGame), otherWorld = arena(0x40), sea = 0x5EA0;
    fill(ship, 0x40); fill(effect, kEffect); m32(kTheGame) = game; m32(game + kSeaOfGame) = sea;
    m32(ship) = table({0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, madeUp({"speed ahead", "i x", 0, Gives::Float}), 0});
    m32(ship + kShipClass) = kind; m32(ship + (isBow ? kBowWave : kSternWave)) = effect;
    m32(ship + (isBow ? kSternWave : kBowWave)) = 0xDEAD0;                 // the other one is not touched
    for (const u32 size : {0xA0, 0xA4, 0xA8}) mf(kind + size) = real(5, 300);
    mf(kind + kTopSpeed) = chance(0.05f) ? 0 : real(3, 25);
    mf(ship + kRudder) = real(-1, 1);
    const u32 isDry = ship + (isBow ? kBowIsDry : kSternIsDry), points = isBow ? ship + kBowPoints : kind + kSternPoints;
    mf(ship + kBowIsDry) = real(0, 1); mf(ship + kSternIsDry) = real(0, 1);
    float seconds = real(0.001f, 0.2f);
    if (chance(0.3f)) { mf(isDry) = oneOf<float>({0.75f, 0.5f, 0.8f, 0}); seconds = 0.8f - mf(isDry); if (chance()) seconds = nudged(seconds); }     // just about 0.8 seconds
    // the hull: upright now and then, else turned and pitched by a little
    for (const u32 world : {ship + kWorld, otherWorld})
        for (u32 row = 0; row < 4; ++row) for (u32 i = 0; i < 4; ++i) mf(world + 0x10 * row + 4 * i) = i == 3 ? float(row == 3) : row == 3 ? real(-900, 900) : (row == i ? 1.0f : real(-0.2f, 0.2f));
    mf(ship + kWorld + 0x34) = real(-3, 3);
    const Axis top = anyAxis(20), bottom = chance(0.05f) ? top : anyAxis(20);
    put(points, top); put(points + 12, bottom);
    m8(ship + kIsWorldKnown) = chance(0.6f) ? 1 + number(255) : 0;
    const bool isKnownAtOnce = chance(0.7f);
    callee(0x414DB0, {"refresh world", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) {
        for (u32 i = 0; i < 0x40; i += 4) mf(c.ecx + kWorld + i) = mf(otherWorld + i) + (m8(c.ecx + 0xC9) ? 0.5f : 0.0f);
        m8(c.ecx + kIsWorldKnown) = isKnownAtOnce; m8(c.ecx + 0xC9) = 1;     // else it is asked for a second time
    }});
    const float share = oneOf<float>({0, 1, real(0, 1), real(0, 1), real(0, 1), real(-3, 4), real(-0.001f, 0.001f), real(0.999f, 1.001f), chance(0.2f) ? NAN : 0.5f});
    const u32 heights = arena(8); u32 asked = heights;                     // of the two points in the world, for the height of the sea
    callee(0x439820, {"into world", "o12 p12 | p64 i", 2, Gives::Eax, [=](Cpu& c, Answer& r) {
        const u32 p = c.edx, m = argument(c, 0), out = c.ecx;
        for (u32 i = 0; i < 3; ++i) mf(out + 4 * i) = mf(p) * mf(m + 4 * i) + mf(p + 4) * mf(m + 0x10 + 4 * i) + mf(p + 8) * mf(m + 0x20 + 4 * i) + mf(m + 0x30 + 4 * i);
        mf(asked + (p == points ? 0 : 4)) = mf(out + 4); r.eax = out;
    }});
    callee(0x78CF20, {"height of the sea", "i x | f f", 2, Gives::Float, [=](Cpu&, Answer& r) {
        const float a = mf(asked), b = mf(asked + 4); r.st0 = share == 0 ? a : share == 1 ? b : a + (b - a) * share;
    }});
    callee(0x866B70, {"restart", "i x", 0}); callee(0x867B10, {"stop", "i x", 0});
    callee(0x4842C0, {"set place", "i x | p12", 1});
    callee(0x42D7E0, {"world of the ship", "i x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = otherWorld; }});
    if (chance(0.05f)) m32(ship + (isBow ? kBowWave : kSternWave)) = 0;
    else if (isBow && chance(0.1f)) m32(chance() ? u32(kTheGame) : game + kSeaOfGame) = 0;
    if (isBow) both({0x834820, "UnitInstance_UpdateBowWave", 1, Pops::All, Gives::Nothing}, ship, 0, {bits(seconds)});
    else both({0x834CC0, "UnitInstance_UpdateSternWave", 1, Pops::All, Gives::Nothing}, ship, 0, {bits(seconds)});
}
TWIN(bowWave) { wave(true); }
TWIN(sternWave) { wave(false); }
