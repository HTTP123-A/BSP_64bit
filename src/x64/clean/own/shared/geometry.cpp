// geometry.cpp - see geometry.h; below, the functions of the game that stand for the same.
#include "geometry.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "containers.h"

namespace game {
namespace {
constexpr float kPi = 3.14159274f, kFullTurn = 6.28318548f;
constexpr float kTiny = 1e-10f, kStraightUp = 1e-4f, kSameDirection = 0.999f, kNudge = 0.1f;

Vec3 scaledToInverse(Vec3 row) {                                          // a row of length l becomes one of length 1 / l
    const float squared = lengthSquared(row);
    return squared > 0.0f ? row * (1.0f / squared) : Vec3{0.0f, 0.0f, 0.0f};
}
Vec3 without(Vec3 v, Vec3 direction) { return v - direction * dot(v, direction); }
// pushed off the direction of sight, else there is no right hand
Vec3 nudged(Vec3 up, Vec3 sight) {                                         // B63FF3: the dot in extended precision kept as a float, against 0.999 (a double)
    const float along = static_cast<float>(static_cast<double>(up.y) * sight.y + static_cast<double>(up.x) * sight.x + static_cast<double>(up.z) * sight.z);
    if (!(std::fabs(along) > 0.999)) return up;
    const Vec3 s = magnitude(sight);
    const auto plus = [](float& to, float by) { to = static_cast<float>(to + static_cast<double>(by) * kNudge); };   // one rounding, as the x87
    if (s.x > s.y && s.x > s.z) plus(up.z, sight.x);
    else plus(up.x, s.y > s.z ? sight.y : sight.z);
    return up;
}
}  // namespace

// as the exe (B63B30): a copy of m (the fourth column stays as it was), the turn transposed with each row divided by its squared length
// (no guard: a row without length gives infinities / NaN as in the exe), the place as -0 - (place . column), sums in extended precision
Matrix inverseOf(const Matrix& m) {
    const auto* in = reinterpret_cast<const float(*)[4]>(&m);
    Matrix out = m;
    auto* o = reinterpret_cast<float(*)[4]>(&out);
    for (int i = 0; i < 3; ++i) {
        const float x = in[i][0], y = in[i][1], z = in[i][2];
        const float squared = static_cast<float>(static_cast<double>(x * x) + static_cast<double>(y * y) + static_cast<double>(z * z));
        for (int j = 0; j < 3; ++j) o[j][i] = static_cast<float>(static_cast<double>(in[i][j]) / squared);
    }
    const double px = in[3][0], py = in[3][1], pz = in[3][2];
    for (int j = 0; j < 3; ++j) o[3][j] = -0.0f - static_cast<float>(px * o[0][j] + py * o[1][j] + pz * o[2][j]);
    return out;
}
// as the exe (85DEA0): a copy of m, the turn transposed, the place as -0 - (place . row); no scaling, the fourth column stays
Matrix rigidInverseOf(const Matrix& m) {
    const auto* in = reinterpret_cast<const float(*)[4]>(&m);
    Matrix out = m;
    auto* o = reinterpret_cast<float(*)[4]>(&out);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) o[j][i] = in[i][j];
    const double px = in[3][0], py = in[3][1], pz = in[3][2];
    for (int j = 0; j < 3; ++j) o[3][j] = -0.0f - static_cast<float>(px * o[0][j] + py * o[1][j] + pz * o[2][j]);
    return out;
}
Matrix turnAboutFront(float angle) {
    const float s = std::sin(angle), c = std::cos(angle);
    return Matrix::of({{{c, s, 0.0f}, {-s, c, 0.0f}, {0.0f, 0.0f, 1.0f}}, {0.0f, 0.0f, 0.0f}});
}
Turn turnFromAngles(float pitch, float heading, float roll) {
    const float sp = std::sin(pitch), cp = std::cos(pitch), sh = std::sin(heading), ch = std::cos(heading), sr = std::sin(roll), cr = std::cos(roll);
    return {{cr * ch + sr * sp * sh, sr * cp, sr * sp * ch - cr * sh}, {cr * sp * sh - sr * ch, cr * cp, cr * sp * ch + sr * sh}, {cp * sh, -sp, cp * ch}};
}
Angles anglesOf(const Turn& t) {
    const Vec3 right = unit(t.right), up = unit(t.up), front = unit(t.front);
    const float pitch = -std::asin(std::clamp(front.y, -1.0f, 1.0f));
    if (std::cos(pitch) <= kStraightUp) return {pitch, std::atan2(up.x, right.x), 0.0f};
    return {pitch, std::atan2(front.x, front.z), std::atan2(right.y, up.y)};
}
Turn squareToUp(const Turn& t) {
    const Vec3 up = unit(t.up), front = unit(without(t.front, up));
    return {unit(cross(up, front)), up, front};
}
Turn squareToFront(const Turn& t) {
    const Vec3 front = unit(t.front);
    if (std::fabs(dot(t.up, front)) > kSameDirection) {                   // up is lost: right has to do
        const Vec3 right = unit(without(t.right, front));
        return {right, unit(cross(front, right)), front};
    }
    const Vec3 up = unit(without(t.up, front));
    return {unit(cross(up, front)), up, front};
}
// as the exe (B63F10): lengths by 419440 and v * (1 / length) (v * 0 without a length), cross products (4F9B30) and the place
// in extended precision, each kept as a float; so a part that cancels is 0, not a tiny float
Matrix viewFrom(Vec3 eye, Vec3 target, Vec3 up) {
    const auto toUnit = [](Vec3 v) { const float l = lengthAsExe(v); return v * (l > 0.0f ? 1.0f / l : 0.0f); };
    const auto crossed = [](Vec3 a, Vec3 b) {
        const auto one = [](float p, float q, float r, float t) { return static_cast<float>(static_cast<double>(p) * q - static_cast<double>(r) * t); };
        return Vec3{one(a.y, b.z, a.z, b.y), one(a.z, b.x, a.x, b.z), one(a.x, b.y, a.y, b.x)};
    };
    const auto placed = [&eye](Vec3 axis) { return -static_cast<float>(static_cast<double>(axis.y) * eye.y + static_cast<double>(axis.x) * eye.x + static_cast<double>(axis.z) * eye.z); };
    const Vec3 upward = toUnit(up), sight = toUnit(target - eye), right = toUnit(crossed(nudged(upward, sight), sight)), top = toUnit(crossed(sight, right));
    return {{{right.x, top.x, sight.x}, 0.0f}, {{right.y, top.y, sight.y}, 0.0f}, {{right.z, top.z, sight.z}, 0.0f}, {{placed(right), placed(top), placed(sight)}, 1.0f}};
}

// a length as the exe takes it here: a square sum of 1e-10 or less (or not a number) counts as 0, no root taken
static float lengthOrZero(Vec3 v) { const float squares = dot(v, v); return squares > 1e-10 ? std::sqrt(squares) : 0.0f; }
OnLine nearestOnLine(Vec3 point, Vec3 start, Vec3 direction) {             // as 46F550
    const Vec3 foot = start + direction * dot(point - start, direction);
    return {foot, lengthOrZero(point - foot)};
}
// as the exe (470150): the way is turned into a unit vector first (a length of 0 or no number gives a vector of 0), then the two dot products; x87 precision as in hot_pose.cpp
template <class T> bool isBesideAs(Vec3 point, Vec3 start, Vec3 end) {
    const Vec3 along = end - start;
    const float length = lengthAsExe(along), scale = length > 0.0f ? static_cast<float>(static_cast<T>(1) / static_cast<T>(length)) : 0.0f;
    const Vec3 unitWay = along * scale;
    const auto product = [](float a, float b) { return static_cast<T>(static_cast<T>(a) * b); };
    const Vec3 fromStart = point - start, toEnd = end - point;
    const float first = static_cast<float>(static_cast<T>(static_cast<T>(product(fromStart.x, unitWay.x) + product(fromStart.y, unitWay.y)) + product(fromStart.z, unitWay.z)));
    if (first < 0.0f) return false;
    const float second = static_cast<float>(static_cast<T>(static_cast<T>(product(toEnd.y, unitWay.y) + product(toEnd.x, unitWay.x)) + product(toEnd.z, unitWay.z)));
    return second >= 0.0f;                                                   // no number: not beside
}
bool isBeside(Vec3 point, Vec3 start, Vec3 end) {
    return (cpu().cw & 0x300) == 0 ? isBesideAs<float>(point, start, end) : isBesideAs<double>(point, start, end);
}
bool enterBox(const Box& box, const Way& way, Vec3& place, int* side) {   // between the two planes of every axis at once
    // step by step as 85CDB0: the plane met first is chosen by the direction, so a box whose low side lies above its high side is never entered
    const Vec3 along = way.end - way.start;
    float first = 0.0f, last = 1.0f;
    int axis = 0;
    for (int i = 0; i < 3; ++i) {
        const float from = axisOf(way.start, i), to = axisOf(way.end, i), low = axisOf(box.low, i), high = axisOf(box.high, i);
        const bool isRising = to > from;
        if ((isRising ? from : to) > high || low > (isRising ? to : from)) return false;
        const float length = isRising ? to - from : from - to;
        const auto share = [length](double way) { return static_cast<float>(way / length); };
        const float enters = isRising ? (low > from ? share(double{low} - from) : 0.0f) : (from > high ? share(double{from} - high) : 0.0f);
        const float leaves = isRising ? (to > high ? share(double{high} - from) : 1.0f) : (low > to ? share(double{from} - low) : 1.0f);
        if (enters > first) { first = enters; axis = i; }
        if (last > leaves) last = leaves;
        if (first > last) return false;
    }
    place = way.start + along * first;
    if (side) *side = axis;
    return true;
}
float interpolateClamped(float x0, float y0, float x1, float y1, float x) {   // as the exe (419010): the line in extended precision, kept as a float
    if (x0 == x1) return y0;
    const float y = static_cast<float>((static_cast<double>(x) - x0) / (static_cast<double>(x1) - x0) * (static_cast<double>(y1) - y0) + y0);
    return std::clamp(y, std::min(y0, y1), std::max(y0, y1));
}
float stepTowards(float from, float to, float step) {
    if (std::fabs(to - from) < step) return to;
    return to > from ? from + step : from - step;
}
float wrapAngle(float angle) {
    const float rest = std::fmod(angle, kFullTurn);
    return rest <= -kPi ? rest + kFullTurn : rest > kPi ? rest - kFullTurn : rest;
}

// ---- as the game calls them
static Matrix* inverseEntry(Matrix* out, const Matrix* m) {
    *out = inverseOf(*m);
    return out;
}
static Matrix* turnAboutFrontEntry(Matrix* out, const float* angle) {
    *out = turnAboutFront(*angle);
    return out;
}
static Matrix* viewEntry(Matrix* out, const Vec3* eye, const Vec3* target, float upX, float upY, float upZ) {
    *out = viewFrom(*eye, *target, {upX, upY, upZ});
    return out;
}
static void setTurn(Matrix& m, const Turn& t) {
    m.right.v = t.right;
    m.up.v = t.up;
    m.front.v = t.front;
}
static Matrix* turnFromAnglesEntry(Matrix* m, float pitch, float heading, float roll) {
    setTurn(*m, turnFromAngles(pitch, heading, roll));
    return m;
}
static void anglesEntry(const Matrix* m, float* pitch, float* heading, float* roll) {
    const Angles a = anglesOf(m->turn());
    *pitch = a.pitch;
    *heading = a.heading;
    *roll = a.roll;
}
static void squareToUpEntry(Matrix* m) { setTurn(*m, squareToUp(m->turn())); }
static void squareToFrontEntry(Matrix* m) { setTurn(*m, squareToFront(m->turn())); }
static float distanceFromLine(const Vec3* point, const Vec3* start, const Vec3* direction) {   // as 46F440: the part of point - start across the line
    const Vec3 from = *point - *start;
    return lengthOrZero(from - *direction * dot(from, *direction));
}
static Vec3* nearestOnLineEntry(Vec3* foot, const Vec3* point, const Vec3* start, const Vec3* direction, float* distance) {
    const OnLine found = nearestOnLine(*point, *start, *direction);
    *foot = found.point;
    *distance = found.distance;
    return foot;
}
static bool isBesideEntry(const Vec3* point, const Vec3* start, const Vec3* end) { return isBeside(*point, *start, *end); }
struct PointList { u32 unused; Vector<Ref<Vec3>> points; };
static s32 nearestPointToLine(const PointList* list, const Vec3* start, const Vec3* direction, float* distance) {
    float best = FLT_MAX;
    s32 index = 0;
    for (s32 i = 0; i < list->points.size(); ++i) {
        const float d = nearestOnLine(*list->points[i].get(), *start, unit(*direction)).distance;
        if (d < best) { best = d; index = i; }
    }
    if (distance) *distance = best;
    return index;
}
static bool boxesOverlap(const Vec3* lowA, const Vec3* highA, const Vec3* lowB, const Vec3* highB) { return Box{*lowA, *highA}.touches({*lowB, *highB}); }
static void matrixOf(const Pose* pose, Matrix* m) { *m = Matrix::of(*pose); }
static bool enterBoxEntry(Vec3* place, const Vec3* low, const Vec3* high, const Vec3* start, const Vec3* end) { return enterBox({*low, *high}, {*start, *end}, *place); }
static bool touchesBox(const Vec3* low, const Vec3* high, const Vec3* start, const Vec3* end) {
    // 85CAD0: do the two overlap on the three axes of the box and on the three crosswise to the way (separating axes)? In extended precision between the stored halves
    float half[3], size[3], apart[3];
    const auto word = [](const Vec3* v, int i) { return double{axisOf(*v, i)}; };
    for (const int i : {0, 2, 1}) {
        half[i] = static_cast<float>((word(end, i) - word(start, i)) * 0.5);
        size[i] = static_cast<float>((word(high, i) - word(low, i)) * 0.5);
        apart[i] = static_cast<float>(((word(end, i) + word(start, i)) - (word(high, i) + word(low, i))) * 0.5);
        if (std::fabs(apart[i]) > double{std::fabs(half[i])} + size[i]) return false;
    }
    for (const auto [a, b] : {std::pair{1, 2}, {0, 2}, {0, 1}}) {
        const float across = static_cast<float>(double{half[a]} * apart[b] - double{apart[a]} * half[b]);
        if (std::fabs(across) > double{std::fabs(half[b])} * size[a] + double{std::fabs(half[a])} * size[b]) return false;
    }
    return true;
}
static void makeUnit(Vec3* v) {                                           // without a length: stays short instead of growing endless
    const float squared = lengthSquared(*v);
    *v = *v * (1.0f / (squared > kTiny ? std::sqrt(squared) : 1e-5f));
}
static void stepTowardsEntry(float* value, float to, float step) { *value = stepTowards(*value, to, step); }
static void wrapAngleEntry(float* angle) { *angle = wrapAngle(*angle); }
static s32 pickBySeed(u32 seed, const Vector<float>* shares) {            // shares add up to 1; one seed always gives the same answer
    constexpr u32 kRange = 369097;
    const float wanted = static_cast<float>(static_cast<double>((seed * 506131u + 424243u) % kRange) / kRange);   // 480AC2: a double division
    float sum = 0.0f;
    for (u32 i = 0; i < static_cast<u32>(shares->size()); ++i) {         // the exe counts without a sign (480B13 jb), as its size() is unsigned
        sum += (*shares)[i];
        if (sum > wanted) return i;
    }
    return 0;
}

static x32::Rep rows[] = {
    {EXE_ROW(fn::math::invertAffine), "shared_geometry", "inverse", GAME_REGISTERS(inverseEntry)},
    {EXE_ROW(fn::cameraInput::inverseOfPose), "shared_geometry", "inverse_2", GAME_REGISTERS(inverseEntry)},
    {EXE_ROW(fn::matrix::buildRotationZ), "shared_geometry", "turn_about_front", GAME_REGISTERS(turnAboutFrontEntry)},
    {EXE_ROW(fn::cameraInput::lookAt), "shared_geometry", "view", GAME_REGISTERS(viewEntry)},
    {EXE_ROW(fn::matrix::setRotationFromEuler), "shared_geometry", "turn_from_angles", GAME_MEMBER(turnFromAnglesEntry)},
    {EXE_ROW(fn::matrix::extractNormalizedBasisAngles), "shared_geometry", "angles", GAME_REGISTERS(anglesEntry)},
    {EXE_ROW(fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ), "shared_geometry", "square_to_up", GAME_MEMBER(squareToUpEntry)},
    {EXE_ROW(fn::math::makeSquare), "shared_geometry", "square_to_front", GAME_MEMBER(squareToFrontEntry)},
    {EXE_ROW(fn::other::BSP_Geometry_PointLineDistance), "shared_geometry", "distance_from_line", GAME_REGISTERS(distanceFromLine)},
    {EXE_ROW(fn::other::BSP_Geometry_ClosestPointOnLine), "shared_geometry", "nearest_on_line", GAME_REGISTERS(nearestOnLineEntry)},
    {EXE_ROW(fn::other::BSP_Geometry_PointProjectsOntoSegment), "shared_geometry", "is_beside", GAME_REGISTERS(isBesideEntry)},
    {EXE_ROW(fn::shared_geometry::nearest_point_to_line), "shared_geometry", "nearest_point_to_line", GAME_MEMBER(nearestPointToLine)},
    {EXE_ROW(fn::other::BSP_Aabb_Overlaps), "shared_geometry", "boxes_overlap", GAME_REGISTERS(boxesOverlap)},
    {EXE_ROW(fn::other::BSP_Geometry_SegmentBoxHit), "shared_geometry", "enter_box", GAME_REGISTERS(enterBoxEntry)},
    {EXE_ROW(fn::other::BSP_Geometry_SegmentOverlapsAabb), "shared_geometry", "touches_box", GAME_REGISTERS(touchesBox)},
    {EXE_ROW(fn::other::Dyn_Transform_Expand3x4To4x4), "shared_geometry", "matrix_of", GAME_MEMBER(matrixOf)},
    {EXE_ROW(fn::math::normalize), "shared_geometry", "make_unit", GAME_MEMBER(makeUnit)},
    {EXE_ROW(fn::math::stepTowards), "shared_geometry", "step_towards", GAME_MEMBER(stepTowardsEntry)},
    {EXE_ROW(fn::math::rampThroughTwo), "shared_geometry", "interpolate_clamped", GAME_STDCALL(interpolateClamped)},
    {EXE_ROW(fn::other::BSP_Math_WrapAngleInPlace_Provisional), "shared_geometry", "wrap_angle", GAME_MEMBER(wrapAngleEntry)},
    {EXE_ROW(fn::other::BSP_WeightedIndex_PickBySeed), "shared_geometry", "pick_by_seed", GAME_REGISTERS(pickBySeed)},
};
extern "C" const x32::Fn k3a_00419010 = GAME_STDCALL(interpolateClamped); extern "C" void k3_00419010(x32::Cpu& c) { k3a_00419010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042AC60 = GAME_MEMBER(stepTowardsEntry); extern "C" void k3_0042AC60(x32::Cpu& c) { k3a_0042AC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00470150 = GAME_REGISTERS(isBesideEntry); extern "C" void k3_00470150(x32::Cpu& c) { k3a_00470150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00480A90 = GAME_REGISTERS(pickBySeed); extern "C" void k3_00480A90(x32::Cpu& c) { k3a_00480A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00605070 = GAME_MEMBER(wrapAngleEntry); extern "C" void k3_00605070(x32::Cpu& c) { k3a_00605070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085CDB0 = GAME_REGISTERS(enterBoxEntry); extern "C" void k3_0085CDB0(x32::Cpu& c) { k3a_0085CDB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0046F440 = GAME_REGISTERS(distanceFromLine); extern "C" void k3_0046F440(x32::Cpu& c) { k3a_0046F440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0046F550 = GAME_REGISTERS(nearestOnLineEntry); extern "C" void k3_0046F550(x32::Cpu& c) { k3a_0046F550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085BF20 = GAME_REGISTERS(boxesOverlap); extern "C" void k3_0085BF20(x32::Cpu& c) { k3a_0085BF20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C33650 = GAME_MEMBER(matrixOf); extern "C" void k3_00C33650(x32::Cpu& c) { k3a_00C33650(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_shared_geometry() { return registered; }
}  // namespace game
