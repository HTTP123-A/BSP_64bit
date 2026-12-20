// hot_flag.cpp - the cloth of the three waving flags: a grid of points held together by springs, blown by the wind, fixed to the pole at column 0.
// One call moves a flag by the time of a frame in steps of at most 1/40 s, each step with the speeds of its middle.
#include "shared/owners.h"
#include "hot.h"
#include "exe/addresses.h"

namespace {
using namespace hot;

struct Flag {
    u32 unknown00;
    s32 pointCount;
    Ref<Vec3> place, middlePlace, speed, middleSpeed, force, normal;
    Vec3 wind;
    float windAngle;
    u8 unknown30[0x0C];
    s32 columns, rows;
    u8 unknown44[8];
    float stiffness, damping, drag, weight, columnGap, rowGap;
    u8 unknown64[0x10];
    u32 frame;
};
AT(Flag, place, 0x08); AT(Flag, normal, 0x1C); AT(Flag, windAngle, 0x2C); AT(Flag, columns, 0x3C); AT(Flag, stiffness, 0x4C); AT(Flag, rowGap, 0x60); AT(Flag, frame, 0x74);

constexpr float kLongestFrame = 0.5f, kStepsPerSecond = 40.0f, kWindSpeed = 100.0f;

void findNormals(const Flag& flag) {
    const s32 columns = flag.columns, rows = flag.rows;
    for (s32 row = 1; row < rows - 1; ++row) {
        const Vec3* place = flag.place.get() + row * columns;
        Vec3* normal = flag.normal.get() + row * columns;
        for (s32 i = 1; i < columns - 1; ++i) {
            const __m128 down = _mm_sub_ps(load3(place + i - columns), load3(place + i + columns));
            const __m128 back = _mm_sub_ps(load3(place + i - 1), load3(place + i + 1));
            store3(normal + i, unitOrShorter(cross(down, back)));
        }
    }
    for (s32 row = 0; row < rows; ++row) {                                // the edge takes the normals beside it
        Vec3* normal = flag.normal.get() + row * columns;
        normal[0] = normal[1];
        normal[columns - 1] = normal[columns - 2];
    }
    Vec3* const top = flag.normal.get();
    Vec3* const bottom = top + (rows - 1) * columns;
    for (s32 i = 0; i < columns; ++i) {
        top[i] = top[i + columns];
        bottom[i] = bottom[i - columns];
    }
}

struct Pull { const Vec3 *place, *speed; Vec3* force; float stiffness, damping; };
// the spring between two points
inline void pull(const Pull& p, s32 a, s32 b, float gap) {
    const __m128 apart = _mm_sub_ps(load3(p.place + b), load3(p.place + a));
    const float square = dot3(apart, apart);
    if (!(square > kShortest)) return;
    const float length = std::sqrt(square);
    const __m128 along = _mm_mul_ps(apart, splat(1.0f / length));
    const float drift = dot3(_mm_sub_ps(load3(p.speed + b), load3(p.speed + a)), along);
    const __m128 force = _mm_mul_ps(along, splat((length - gap) * p.stiffness + drift * p.damping));
    store3(p.force + a, _mm_add_ps(load3(p.force + a), force));
    store3(p.force + b, _mm_sub_ps(load3(p.force + b), force));
}
void findForces(const Flag& flag, const Vec3* place, const Vec3* speed) {
    const __m128 wind = load3(&flag.wind), weight = _mm_setr_ps(0.0f, flag.weight, 0.0f, 0.0f), drag = splat(flag.drag);
    Vec3* const force = flag.force.get();
    for (s32 i = 0; i < flag.pointCount; ++i) {
        const __m128 normal = load3(&flag.normal[i]);
        const float square = dot3(normal, normal);
        const __m128 push = _mm_mul_ps(normal, splat(square > 0.0f ? dot3(normal, wind) / square : 0.0f));
        store3(force + i, _mm_add_ps(_mm_add_ps(push, weight), _mm_mul_ps(load3(speed + i), drag)));
    }
    const Pull springs{place, speed, force, flag.stiffness, flag.damping};
    const s32 columns = flag.columns;
    for (s32 row = 0; row < flag.rows; ++row)
        for (s32 i = row * columns; i < (row + 1) * columns - 1; ++i) pull(springs, i, i + 1, flag.columnGap);
    for (s32 i = 0; i < (flag.rows - 1) * columns; ++i) pull(springs, i, i + columns, flag.rowGap);
}
// from the points as they are (place, speed) by `time` with the speeds `pace`; a force counts more the farther its point is from the pole
void move(const Flag& flag, Vec3* newPlace, Vec3* newSpeed, const Vec3* pace, float time) {
    const __m128 step = splat(time);
    const Vec3 *place = flag.place.get(), *speed = flag.speed.get(), *force = flag.force.get();
    for (s32 i = 0; i < flag.pointCount; ++i) {
        const s32 column = i % flag.columns;
        const __m128 share = splat(static_cast<float>(column) / static_cast<float>(flag.columns - 1) * time);
        store3(newPlace + i, _mm_add_ps(load3(place + i), _mm_mul_ps(load3(pace + i), step)));
        store3(newSpeed + i, _mm_add_ps(load3(speed + i), _mm_mul_ps(load3(force + i), share)));
    }
}

void wave(Cpu& c) {
    Flag& flag = *self<Flag>(c);
    const float time = argument<float>(c, 0) > kLongestFrame ? kLongestFrame : argument<float>(c, 0);
    flag.frame = global<u32>(::game::exe::var::hotFlag::flagFrame) = x32::m32(owners::game<u32>() + 0x648);

    const float flutter = callFloat(c, ::game::exe::fn::random::between, {bitsOf(-0.01f), bitsOf(0.01f)});
    const __m128 wind = _mm_setr_ps(flutter, std::sin(flag.windAngle), -std::cos(flag.windAngle), 0.0f);
    store3(&flag.wind, _mm_mul_ps(unitOrShorter(wind), splat(kWindSpeed)));

    const int steps = 1 + static_cast<int>(time * kStepsPerSecond);
    const float step = time / static_cast<float>(steps);
    for (int i = 0; i < steps; ++i) {
        findNormals(flag);
        findForces(flag, flag.place.get(), flag.speed.get());
        move(flag, flag.middlePlace.get(), flag.middleSpeed.get(), flag.speed.get(), step * 0.5f);
        findForces(flag, flag.middlePlace.get(), flag.middleSpeed.get());
        move(flag, flag.place.get(), flag.speed.get(), flag.middleSpeed.get(), step);
    }
    leave(c, 1);
}

x32::Rep replaced[] = {{::game::exe::fn::flagModel::updateWave, "hot_flag", "wave", wave}};
const bool registered = [] { for (x32::Rep& r : replaced) x32::rep_own(&r); return true; }();
}  // namespace
extern "C" int x64_keep_hot_flag() { return registered; }
