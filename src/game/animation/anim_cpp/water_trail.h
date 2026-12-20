// water_trail.h - the foam trail behind a ship or a torpedo: a ring of points laid down on the water (BSP_SkinedWaterTracer_*).
#pragma once
#include "mesh_types.h"

namespace anim::water_trail {

struct TrailPoint {
    Vec2 place;                      // x and z on the water
    Vec2 direction;                  // first the one given with the point, then towards the next point
    float value10;                   // time it was laid down (guess: compared with the trail's clock)
    float eyeDistance;               // +14: to the trail's own point at +1C8h
    float way;                       // +18: length of the trail up to here
    float width[2];                  // +1C: left and right
    float alpha;                     // +24
    Ptr32<TrailPoint> previous, next;
};
static_assert(offsetof(TrailPoint, way) == 0x18 && offsetof(TrailPoint, alpha) == 0x24 && offsetof(TrailPoint, next) == 0x2C && sizeof(TrailPoint) == 0x30);

struct TrailShape {                  // what the trail's section draws for each number of points
    uint8_t unknown00[0x10];
    int32_t count;
    uint8_t unknown14[4];
    Ptr32<uint32_t> values10;        // for DrawSection::value10
    uint8_t unknown1C[8];
    Ptr32<uint32_t> values18;        // for DrawSection::value18
};
static_assert(offsetof(TrailShape, count) == 0x10 && offsetof(TrailShape, values10) == 0x18 && offsetof(TrailShape, values18) == 0x24);

struct WaterTrail {                  // begins with a Model
    uint8_t unknown000[0x184];
    float widthSlow, widthFast;      // +184
    uint8_t unknown18C[4];
    Ptr32<TrailShape> shape;         // +190
    Ptr32<TrailPoint> points;        // +194: a ring of pointCount places
    int32_t pointCount;
    uint8_t unknown19C[0x10];
    int32_t nextPoint;               // +1AC
    uint8_t unknown1B0[8];
    Ptr32<TrailPoint> newest;        // +1B8
    Ptr32<Material> material;        // +1BC
    uint8_t starting, unknown1C1[3]; // +1C0: no point laid yet
    float clock;                     // +1C4
    Vec2 eye;                        // +1C8: where the last point was laid
    int32_t newestNumber;            // +1D0
    uint8_t unknown1D4[4];
    float pointDistance;             // +1D8: a new point after this way
    float speedShare;                // +1DC: 0 = slow, 1 = fast (guess)
    float widthFactor;               // +1E0
    uint8_t unknown1E4[8];
    float fadeFactor;                // +1EC
    float wayFactor;                 // +1F0
    float alphaFactor;               // +1F4
    int32_t pointsMade;              // +1F8
    uint8_t unknown1FC[4];
    uint8_t flag200, flag201, flag202;   // laying points | something to draw | a fixed picture that moves with the ship
    uint8_t unknown203;
    float scaledWay;                 // +204
    float value208;                  // rises from 0 to 1 after the start
    float startTime, riseFactor;     // +20C
    float way;                       // +214
    Vec3 last;                       // +218: place at the last call
    Vec3 heading;                    // +224
    float turnFactor;                // +230: 1 / cosine between the old and the new heading
    Vec2 place, direction;           // +234
    uint8_t unknown244[0x10];
    Ptr32<Model> staticModel;        // +254
    uint8_t unknown258[0x550];
    float value7A8;
};
static_assert(offsetof(WaterTrail, points) == 0x194 && offsetof(WaterTrail, nextPoint) == 0x1AC && offsetof(WaterTrail, newest) == 0x1B8);
static_assert(offsetof(WaterTrail, clock) == 0x1C4);
static_assert(offsetof(WaterTrail, newestNumber) == 0x1D0 && offsetof(WaterTrail, speedShare) == 0x1DC && offsetof(WaterTrail, fadeFactor) == 0x1EC);
static_assert(offsetof(WaterTrail, alphaFactor) == 0x1F4);
static_assert(offsetof(WaterTrail, shape) == 0x190 && offsetof(WaterTrail, pointDistance) == 0x1D8 && offsetof(WaterTrail, wayFactor) == 0x1F0);
static_assert(offsetof(WaterTrail, scaledWay) == 0x204 && offsetof(WaterTrail, startTime) == 0x20C && offsetof(WaterTrail, last) == 0x218);
static_assert(offsetof(WaterTrail, turnFactor) == 0x230 && offsetof(WaterTrail, direction) == 0x23C);
static_assert(offsetof(WaterTrail, flag200) == 0x200 && offsetof(WaterTrail, value208) == 0x208 && offsetof(WaterTrail, staticModel) == 0x254);
static_assert(offsetof(WaterTrail, value7A8) == 0x7A8);

// how solid the trail and its second model are drawn
inline void __fastcall setAlpha(WaterTrail* self, int /*edx*/, float alpha) {
    if (Material* const material = self->material) materialDiffuse(material, 0)->a = alpha;
    if (Model* const model = self->staticModel) materialDiffuse(meshSection(modelMesh(model, 0), 0)->material, 0)->a = alpha;
}

// The name is from the first listing; by what it compares, true means there is still something to draw
inline bool __fastcall isComplete(const WaterTrail* self) {
    if (!self->flag201 || self->flag200 == 1) return true;
    if (self->flag202 && !self->flag200) return !(self->value7A8 <= 0.0f);
    const TrailPoint* const newest = self->newest;
    if (newest == nullptr) return true;
    const float faded = -((newest->value10 - self->clock) * self->fadeFactor);
    const float root = static_cast<float>(squareRoot(faded)), none = 0.0f, all = 1.0f;
    const float gone = game::floatClampByPointer(&root, addressOf(&none), &all);   // between 0 and 1
    const float left = (1.0f - gone) * newest->alpha;
    return !(left <= 0.02f);
}

inline float distance(float x, float y) {
    const float xx = x * x, yy = y * y, sum = yy + xx;
    return static_cast<float>(squareRoot(sum));
}

// one more point; when the ring is full it takes the place of the oldest
inline void __fastcall appendPoint(WaterTrail* self, int /*edx*/, const Vec3* place, const Vec3* direction) {
    const int32_t number = self->nextPoint;
    TrailPoint* const point = self->points + number;
    ++self->pointsMade;
    self->newestNumber = number;
    if (point->next) point->next->previous = nullptr;
    ++self->nextPoint;
    point->previous = self->newest;
    point->place = {place->x, place->z};
    point->direction = {direction->x, direction->z};
    for (float& width : point->width) {
        const float slow = self->widthSlow;
        const float now = (self->widthFast - slow) * self->speedShare + slow;
        width = now * self->widthFactor;
    }
    const float alpha = self->alphaFactor * self->speedShare * self->value208;
    point->alpha = alpha < 0.0f ? 0.0f : alpha > 1.0f ? 1.0f : alpha;
    if (self->newest) self->newest->next = point;
    self->newest = point;
    if (self->nextPoint == self->pointCount) self->nextPoint = 0;

    if (TrailPoint* const previous = point->previous) {
        const Vec2 step = {point->place.x - previous->place.x, point->place.y - previous->place.y};
        const float scale = game::vector2fReciprocalLength(&step);                          // 1 / length
        previous->direction = {scale * step.x, scale * step.y};
        point->previous->eyeDistance = distance(self->eye.x - place->x, self->eye.y - place->z);
        const TrailPoint* const before = point->previous;
        point->way = distance(before->place.x - point->place.x, before->place.y - point->place.y) + before->way;
    } else {
        point->way = 0.0f;
    }
    TrailPoint* const newest = self->newest;
    if (!newest->previous) newest->alpha = 0.1f;                                       // the first point is nearly invisible
}
// small vector functions of the game
inline float length(const Vec2& v) { return game::vector2fLength(&v); }
inline float length(const Vec3* v) { return game::vector3fLength(v); }
inline float inverseLength(const Vec2& v) { return game::vector2fReciprocalLength(&v); }
inline const Vec3* normalized(Vec3& result, const Vec3* v) { return game::vector3fNormalize(&result, addressOf(v)); }
inline Vec2 flat(const Vec3* v) { return {v->x, v->z}; }
inline Vec2 minus(const Vec2& a, const Vec2& b) { return {a.x - b.x, a.y - b.y}; }
inline void setVisibility(void* node, float visibility) { game::sceneNodeSetVisibilityFactor(node, visibility, 0); }

// the newest point follows the ship until the next one is laid
inline void moveNewest(WaterTrail* self, float time, const Vec3* position) {
    const Vec2 here = flat(position);
    const Vec2 way = minus(here, self->newest->place);
    const float scale = inverseLength(way);
    self->newest->direction = {scale * way.x, scale * way.y};
    self->newest->eyeDistance = length(minus(here, self->newest->place));
    TrailPoint* const point = self->newest;
    if (point->previous) point->way = point->previous->way + point->eyeDistance;
    self->newest->value10 = time;
}

// the fixed picture: put on the water at the ship, turned to where it goes
inline void movePicture(WaterTrail* self, const Vec3* position, const Vec3* velocity) {
    const float way = length(minus(flat(position), self->eye));
    self->scaledWay = way * self->wayFactor + self->scaledWay;
    self->eye = flat(position);
    const Vec2 here = flat(position);
    const Vec3 level = {velocity->x, 0.0f, velocity->z};
    Vec3 result;
    const Vec3* const ahead = normalized(result, &level);
    const float matrix[16] = {-0.0f - ahead->z, 0, ahead->x, 0,   0, 1, ahead->y, 0,   ahead->x, 0, ahead->z, 0,   here.x, 0, here.y, 1};
    vcall<void, 0x34>(self, &matrix[0]);
}

inline void layPoint(WaterTrail* self, const Vec3* position, const Vec3* velocity) {
    Vec3 result;
    const Vec3* const ahead = normalized(result, velocity);
    game::skinedWaterTracerAppendPoint(self, position, ahead);
}

// the circle around all points, for the visibility test
inline void boundAll(WaterTrail* self) {
    Vec2 low = {1e10f, 1e10f}, high = {-1e10f, -1e10f};
    for (const TrailPoint* point = self->newest; point != nullptr; point = point->previous) {
        Vec2 result;
        low = *game::vector2fComponentMinimum(&result, addressOf(&low), &point->place);
        high = *game::vector2fComponentMaximum(&result, addressOf(&high), &point->place);
    }
    const auto middle = [](float a, float b) { return (a + b) * 0.5f; };
    Sphere bounds = {{middle(high.x, low.x), 0.0f, middle(high.y, low.y)}, 0.0f};
    bounds.radius = length(minus(high, low)) * 0.5f;
    game::generatedModelSetLocalBounds(self, &bounds);
}

// the course and how sharply it turns; the trail is widened by that in a curve
inline void followCourse(WaterTrail* self, const Vec3* position, const Vec3* velocity) {
    self->place = flat(position);
    const Vec2 course = flat(velocity);
    const float scale = inverseLength(course);
    self->direction = {scale * course.x, scale * course.y};
    if (self->starting) {
        Vec3 result;
        self->heading = *normalized(result, velocity);
    }
    const float size = length(velocity), k = size > 0.0f ? 1.0f / size : 0.0f;
    const Vec3 ahead = {k * velocity->x, k * velocity->y, k * velocity->z}, old = self->heading;
    float cosine = old.y * ahead.y + old.x * ahead.x + old.z * ahead.z;
    // the exe's x87 sum keeps products too small for a float and rounds at the end, so the zero has the sign of the sum (1 / -0 = -infinity)
    if (cosine == 0.0f) cosine = static_cast<float>(double(old.y) * ahead.y + double(old.x) * ahead.x + double(old.z) * ahead.z);
    self->turnFactor = 1.0f / cosine;
    self->heading = ahead;
}

inline void startTrail(WaterTrail* self, float time, const Vec3* position, const Vec3* velocity) {
    if (!self->flag202) {
        const Sphere bounds = {*position, self->pointDistance};
        game::generatedModelSetLocalBounds(self, &bounds);
    }
    self->startTime = time;
    self->eye = flat(position);
    layPoint(self, position, velocity);
    self->starting = 0;
    self->last = {0.0f, 0.0f, 0.0f};
}

// counts the way and lays a new point when it is long enough
inline void continueTrail(WaterTrail* self, float time, const Vec3* position, const Vec3* velocity) {
    const Vec3 step = {self->last.x - position->x, self->last.y - position->y, self->last.z - position->z};
    self->way = length(&step) + self->way;
    self->last = *position;
    const Vec2 here = flat(position);
    if (!(length(minus(here, self->eye)) >= self->pointDistance)) return;
    layPoint(self, position, velocity);
    const Vec2 towards = flat(velocity);
    const float k = inverseLength(towards);
    self->newest->direction = {k * towards.x, k * towards.y};
    self->newest->eyeDistance = 0.0f;
    self->newest->value10 = time;
    self->eye = here;
    boundAll(self);
}

// how many of the prepared triangles are drawn for the points laid so far
inline void chooseShape(WaterTrail* self) {
    const int32_t points = self->pointsMade;
    DrawSection* const section = meshSection(modelMesh(self, 0), 0);
    const TrailShape* const shape = self->shape;
    const int32_t last = shape->count - 1, wanted = points - 2, k = wanted < 0 ? 0 : wanted > last ? last : wanted;
    section->value10 = shape->values10[k];
    section->value18 = shape->values18[k];
    if (static_cast<uint32_t>(points) >= 2) self->flag201 = 1;
}

// once per picture and trail; the first and the last argument are not read
inline void __fastcall update(WaterTrail* self, int /*edx*/, uint32_t, float time, const Vec3* position, const Vec3* velocity, float speedShare, uint32_t) {
    const float elapsed = time - self->clock;
    self->speedShare = speedShare;
    self->clock = time;
    followCourse(self, position, velocity);
    if (self->staticModel) setVisibility(self->staticModel, 0.0f);

    if (self->flag200) {
        if (self->newest) {
            if (self->flag202) movePicture(self, position, velocity);
            else moveNewest(self, time, position);
        }
        if (self->starting) startTrail(self, time, position, velocity);
        else if (!self->flag202) continueTrail(self, time, position, velocity);
    }
    if (self->flag202) self->flag201 = 1;
    else chooseShape(self);

    const float risen = (time - self->startTime) * self->riseFactor;
    self->value208 = risen > 1.0f ? 1.0f : risen;
    setVisibility(self, meshSection(modelMesh(self, 0), 0)->value10 != 0 ? 1.0f : 0.0f);
    if (!self->flag202) return;
    if (!self->flag200) {
        const float alpha = self->value7A8 - elapsed;
        self->value7A8 = alpha;
        game::skinedWaterTracerSetAlpha(self, alpha);
    }
    if (self->staticModel) setVisibility(self->staticModel, 0.0f);
}

}  // namespace anim::water_trail
