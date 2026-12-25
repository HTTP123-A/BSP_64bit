// geometry.cpp - see geometry.h; below, the functions of the game that stand for the same.
#include "geometry.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "containers.h"

namespace game {
namespace {
constexpr float kPi = 3.14159274f, kFullTurn = 6.28318548f;
constexpr float kTiny = 1e-10f, kStraightUp = 1e-4f, kSameDirection = 0.999f, kNudge = 0.1f;

Vec3 without(Vec3 v, Vec3 direction) { return v - direction * dot(v, direction); }

// ---- sums as the exe makes them: at the x87 precision of the thread (24 bits on the game's own thread: Real = float, 53 on the workers: Real = double), each result kept as a float
bool worksAt24Bits() { return (cpu().cw & 0x300) == 0; }
template <class Real> float dotAs(Vec3 a, Vec3 b) { return static_cast<float>(Real{a.x} * b.x + Real{a.y} * b.y + Real{a.z} * b.z); }
template <class Real> float lengthSquaredAs(Vec3 v) {                      // here each square is kept as a float, too
    const float xx = v.x * v.x, yy = v.y * v.y, zz = v.z * v.z;
    return static_cast<float>(Real{xx} + yy + zz);
}
template <class Real> Vec3 crossAs(Vec3 a, Vec3 b) {                       // 4F9B30
    return {static_cast<float>(Real{a.y} * b.z - Real{a.z} * b.y), static_cast<float>(Real{a.z} * b.x - Real{a.x} * b.z), static_cast<float>(Real{a.x} * b.y - Real{a.y} * b.x)};
}
template <class Real> Vec3 unitAs(Vec3 v) {                                // 0 without a length (419440)
    const float length = std::sqrt(lengthSquaredAs<Real>(v));
    return v * (length > 0.0f ? 1.0f / length : 0.0f);
}

template <class Real> Matrix inverseAs(const Matrix& m) {
    const auto column = [](Vec3 row) {                                     // no guard: a row without length gives infinities and NaN, as in the exe
        const Real squared = lengthSquaredAs<Real>(row);
        return Vec3{static_cast<float>(row.x / squared), static_cast<float>(row.y / squared), static_cast<float>(row.z / squared)};
    };
    const Vec3 x = column(m.right.v), y = column(m.up.v), z = column(m.front.v), place = m.place.v;
    return {{{x.x, y.x, z.x}, m.right.w}, {{x.y, y.y, z.y}, m.up.w}, {{x.z, y.z, z.z}, m.front.w},
            {{-dotAs<Real>(place, x), -dotAs<Real>(place, y), -dotAs<Real>(place, z)}, m.place.w}};
}
// looking straight along up there is no right hand: up is pushed off the direction of sight. Not when two parts of the sight are the longest, as in the exe
template <class Real> Vec3 nudgedAs(Vec3 up, Vec3 sight) {
    constexpr double kAlong = 0.999;
    if (!(std::fabs(dotAs<Real>(up, sight)) > kAlong)) return up;
    const Vec3 s = magnitude(sight);
    const auto pushed = [](float part, float by) { return static_cast<float>(Real{by} * kNudge + part); };
    if (s.x > s.y && s.x > s.z) up.z = pushed(up.z, sight.x);
    else if (s.y > s.x && s.y > s.z) up.x = pushed(up.x, sight.y);
    else if (s.z > s.x && s.z > s.y) up.x = pushed(up.x, sight.z);
    return up;
}
template <class Real> Matrix viewAs(Vec3 eye, Vec3 target, Vec3 up) {
    const Vec3 upward = unitAs<Real>(up), sight = unitAs<Real>(target - eye);
    const Vec3 right = unitAs<Real>(crossAs<Real>(nudgedAs<Real>(upward, sight), sight)), top = unitAs<Real>(crossAs<Real>(sight, right));
    return {{{right.x, top.x, sight.x}, 0.0f}, {{right.y, top.y, sight.y}, 0.0f}, {{right.z, top.z, sight.z}, 0.0f},
            {{-dotAs<Real>(right, eye), -dotAs<Real>(top, eye), -dotAs<Real>(sight, eye)}, 1.0f}};
}
}  // namespace

Matrix inverseOf(const Matrix& m) { return worksAt24Bits() ? inverseAs<float>(m) : inverseAs<double>(m); }
Matrix viewFrom(Vec3 eye, Vec3 target, Vec3 up) { return worksAt24Bits() ? viewAs<float>(eye, target, up) : viewAs<double>(eye, target, up); }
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
// both from the chip's own instructions, as the exe takes them (std::sin differs in the last bit now and then), then kept as floats
struct SineCosine { float sine, cosine; };
static SineCosine ofAngle(float angle) {
    double sine = angle, cosine = angle;
    x32::x87_sin(&sine);
    x32::x87_cos(&cosine);
    return {static_cast<float>(sine), static_cast<float>(cosine)};
}
Matrix turnAboutFront(float angle) {
    const auto [s, c] = ofAngle(angle);
    return Matrix::of({{{c, s, 0.0f}, {-s, c, 0.0f}, {0.0f, 0.0f, 1.0f}}, {0.0f, 0.0f, 0.0f}});
}
template <class Real> static Turn turnFromAnglesAs(float pitch, float heading, float roll) {
    const auto [sp, cp] = ofAngle(pitch);
    const auto [sh, ch] = ofAngle(heading);
    const auto [sr, cr] = ofAngle(roll);
    const Real rollPitch = Real{sr} * sp, levelPitch = Real{cr} * sp;     // the part of the pitch that shows in right, and in up
    const auto kept = [](Real v) { return static_cast<float>(v); };
    return {{kept(Real{cr} * ch + rollPitch * sh), kept(Real{sr} * cp), kept(rollPitch * ch - Real{cr} * sh)},
            {kept(levelPitch * sh - Real{sr} * ch), kept(Real{cr} * cp), kept(Real{sr} * sh + levelPitch * ch)},
            {kept(Real{cp} * sh), -sp, kept(Real{cp} * ch)}};
}
Turn turnFromAngles(float pitch, float heading, float roll) {
    return worksAt24Bits() ? turnFromAnglesAs<float>(pitch, heading, roll) : turnFromAnglesAs<double>(pitch, heading, roll);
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

// a length as the exe takes it here: a square sum of 1e-10 or less (or not a number) counts as 0, no root taken
static float lengthOrZero(Vec3 v) { const float squares = dot(v, v); return squares > 1e-10 ? std::sqrt(squares) : 0.0f; }
struct Flat { float x, y; };                                              // a vector with two parts
static float flatLengthOrZero(const Flat* v) {                             // 414C60: the same for two parts
    const float squares = worksAt24Bits() ? v->x * v->x + v->y * v->y : static_cast<float>(double{v->x} * v->x + double{v->y} * v->y);
    return squares > 1e-10 ? std::sqrt(squares) : 0.0f;
}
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
    return worksAt24Bits() ? isBesideAs<float>(point, start, end) : isBesideAs<double>(point, start, end);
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
// 415510 and 415550: equal, or one of them not a number: always the second one (so of 0 and -0, too)
static float smallerOf(const float* a, const float* b) { return *b > *a ? *a : *b; }
static float largerOf(const float* a, const float* b) { return *a > *b ? *a : *b; }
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
static void inverseOfPoseEntry(Matrix* out, const Matrix* m) { *out = Matrix::of(inverseOf(*m).pose()); }   // B63D50 fills the fourth column itself; its callers may count on eax, too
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
// 85CAD0: does the way from start to end touch the box? Every shot asks this for the boxes of a model's collision tree on its way down to the triangles.
// Seen along an axis both are only stretches; where the stretches do not meet, box and way do not touch (separating axes). Six axes are enough: the three
// of the box and the three crosswise to the way and one of them. Touching counts, and what is not a number keeps nothing apart.
struct Stretch { float half, size, apart; };                              // on one axis: half the way (with its sign), half the box, from the middle of the box to that of the way
template <class Real> static Stretch stretchOf(float from, float to, float low, float high) {
    constexpr Real kHalf = 0.5f;
    return {static_cast<float>((Real{to} - from) * kHalf), static_cast<float>((Real{high} - low) * kHalf), static_cast<float>(((Real{to} + from) - (Real{high} + low)) * kHalf)};
}
template <class Real> static bool isApart(const Stretch& s) { return std::fabs(s.apart) > Real{std::fabs(s.half)} + s.size; }
template <class Real> static bool isApartAcross(const Stretch& a, const Stretch& b) {
    const float across = static_cast<float>(Real{a.half} * b.apart - Real{a.apart} * b.half);
    return std::fabs(across) > Real{std::fabs(b.half)} * a.size + Real{std::fabs(a.half)} * b.size;
}
template <class Real> static bool touchesBoxAs(const Vec3& low, const Vec3& high, const Vec3& start, const Vec3& end) {
    const Stretch x = stretchOf<Real>(start.x, end.x, low.x, high.x);
    if (isApart<Real>(x)) return false;
    const Stretch z = stretchOf<Real>(start.z, end.z, low.z, high.z);
    if (isApart<Real>(z)) return false;
    const Stretch y = stretchOf<Real>(start.y, end.y, low.y, high.y);
    if (isApart<Real>(y)) return false;
    return !isApartAcross<Real>(y, z) && !isApartAcross<Real>(x, z) && !isApartAcross<Real>(x, y);
}
static bool touchesBox(const Vec3* low, const Vec3* high, const Vec3* start, const Vec3* end) {
    return worksAt24Bits() ? touchesBoxAs<float>(*low, *high, *start, *end) : touchesBoxAs<double>(*low, *high, *start, *end);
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
    {EXE_ROW(fn::math::invertAffine), "shared_geometry", "inverse", GAME_REGISTERS(inverseOfPoseEntry)},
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
    {EXE_ROW(fn::other::BSP_Vector2f_LengthWithCutoff), "shared_geometry", "flat_length_or_zero", GAME_MEMBER(flatLengthOrZero)},
    {EXE_ROW(fn::other::BSP_Math_MinFloatByRef), "shared_geometry", "smaller_of", GAME_REGISTERS(smallerOf)},
    {EXE_ROW(fn::other::BSP_Math_MaxFloatByRef), "shared_geometry", "larger_of", GAME_REGISTERS(largerOf)},
};
extern "C" const x32::Fn k3a_00414C60 = GAME_MEMBER(flatLengthOrZero); extern "C" void k3_00414C60(x32::Cpu& c) { k3a_00414C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00415510 = GAME_REGISTERS(smallerOf); extern "C" void k3_00415510(x32::Cpu& c) { k3a_00415510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00415550 = GAME_REGISTERS(largerOf); extern "C" void k3_00415550(x32::Cpu& c) { k3a_00415550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00419010 = GAME_STDCALL(interpolateClamped); extern "C" void k3_00419010(x32::Cpu& c) { k3a_00419010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042AC60 = GAME_MEMBER(stepTowardsEntry); extern "C" void k3_0042AC60(x32::Cpu& c) { k3a_0042AC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00467050 = GAME_MEMBER(turnFromAnglesEntry); extern "C" void k3_00467050(x32::Cpu& c) { k3a_00467050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00470150 = GAME_REGISTERS(isBesideEntry); extern "C" void k3_00470150(x32::Cpu& c) { k3a_00470150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00480A90 = GAME_REGISTERS(pickBySeed); extern "C" void k3_00480A90(x32::Cpu& c) { k3a_00480A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00605070 = GAME_MEMBER(wrapAngleEntry); extern "C" void k3_00605070(x32::Cpu& c) { k3a_00605070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085CDB0 = GAME_REGISTERS(enterBoxEntry); extern "C" void k3_0085CDB0(x32::Cpu& c) { k3a_0085CDB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0046F440 = GAME_REGISTERS(distanceFromLine); extern "C" void k3_0046F440(x32::Cpu& c) { k3a_0046F440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0046F550 = GAME_REGISTERS(nearestOnLineEntry); extern "C" void k3_0046F550(x32::Cpu& c) { k3a_0046F550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085BF20 = GAME_REGISTERS(boxesOverlap); extern "C" void k3_0085BF20(x32::Cpu& c) { k3a_0085BF20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B63D50 = GAME_REGISTERS(inverseOfPoseEntry); extern "C" void k3_00B63D50(x32::Cpu& c) { k3a_00B63D50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B63F10 = GAME_REGISTERS(viewEntry); extern "C" void k3_00B63F10(x32::Cpu& c) { k3a_00B63F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B64780 = GAME_REGISTERS(turnAboutFrontEntry); extern "C" void k3_00B64780(x32::Cpu& c) { k3a_00B64780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C33650 = GAME_MEMBER(matrixOf); extern "C" void k3_00C33650(x32::Cpu& c) { k3a_00C33650(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_shared_geometry() { return registered; }
}  // namespace game
