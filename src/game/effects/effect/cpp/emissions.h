// emissions.h - what particles leave behind: sprites and ribbons, held by the emitters of a model. How a sprite starts, ends, and gets into the vertex buffer.
#pragma once
#include "curve.h"

namespace effect::emissions {
using namespace curve;

// ---- emitters
inline void __fastcall updateEmitter(Emitter* self, Edx, float dt) {
    EmissionContainer* const container = self->container;
    self->living = container != nullptr ? stepContainer(container, dt) : 0;
    if (container == nullptr || self->living != 0) return;
    self->container = nullptr;
    deleteContainer(container);
}
inline EmissionContainer* __fastcall acquireContainer(Emitter* self, Edx) {
    if (static_cast<EmissionContainer*>(self->container) == nullptr)
        if (void* const memory = allocate<EmissionContainer>()) self->container = constructContainer(memory, self->model, self, self->definition->capacity);
    return self->container;
}
// the row from goes to the place to, those between move up
inline void __fastcall moveRowBack(const Ptr32<EmissionRow>* self, Edx, int32_t from, int32_t to) {
    const EmissionRow moved = (*self)[from];
    for (int32_t i = from; i < to; ++i) {
        EmissionRow* const rows = *self;
        rows[i].emission = rows[i + 1].emission;
        rows[i].key = rows[i + 1].key;
    }
    EmissionRow& last = (*self)[to];
    last.emission = moved.emission;
    last.key = moved.key;
}
inline uint8_t __fastcall cleanUp(Emission* self, Edx, uint32_t argument) {
    const uint8_t gone = mayEmissionGo(self->definition, self, argument);
    if (PointLight* const light = self->light) {
        LockGuard guard(lightLock());
        switchOffLight(light);
        unlinkNode(light);
        self->light = nullptr;
    }
    return gone;
}
inline void countForBuffers(ParticleModel* model, const EmissionDefinition& kind) {
    if (kind.kind == EmissionDefinition::kSprite) ++(kind.inFront ? model->spritesInFront : model->sprites);
    else if (kind.kind == EmissionDefinition::kFloating) ++model->floatingSprites;
}
// the number still living
inline int32_t __fastcall updateContainer(EmissionContainer* self, Edx, float dt) {
    for (int32_t i = 0; i < self->count;) {
        Emission& emission = self->emissions[self->rows[i].emission];
        const EmissionDefinition& kind = *emission.definition;
        emission.age += dt;
        if (kind.kind == EmissionDefinition::kRibbon) stepRibbon(emission.ribbon, dt);
        const bool old = emission.age > kind.longestLife || emission.age > emission.life;
        if (old && endEmission(&emission)) {
            if (i < self->count - 1) moveRow(&self->rows, i, self->count < self->capacity ? self->count : self->capacity - 1);
            self->count -= 1;
        } else ++i;
        countForBuffers(self->model, kind);                                  // one that just ended still counts in this frame
    }
    return self->count;
}

// ---- birth
// the start point moves with the particle during its step
inline void __fastcall findStart(const Particle* self, Edx, Vec3* point, Vec3* speed, int32_t /*number*/, float part) {
    chooseEmissionStart(self->definition, self, point, speed);
    const Vec3 way = difference(self->position, self->previous);
    addScaled(*point, way, part - 1.0f);
}
inline int32_t __fastcall spawn(EmissionContainer* self, Edx, const EmissionDefinition* kind, const Particle* particle, float wanted, float time, float step) {
    const int32_t whole = static_cast<int32_t>(roundDown(wanted));
    if (whole <= 0) return 0;
    const int32_t room = static_cast<int32_t>(static_cast<uint32_t>(self->capacity) - self->count);
    const int32_t number = whole < room ? whole : room;
    int32_t created = 0;
    const float part = 1.0f / static_cast<float>(number);
    for (; created < number && self->count < self->capacity; ++created) {
        Emission& emission = self->emissions[self->rows[self->count].emission];
        Vec3 point, speed;
        findEmissionStart(particle, &point, &speed, created, static_cast<float>(created + 1) * part);
        beginEmission(&emission, kind, static_cast<double>(created) * (part * step) + time, self->emitter, &point, &speed, particle);
        emission.opacity *= particle->opacity;
        self->count += 1;
    }
    ParticleModel* const model = self->emitter->model;                       // counted everywhere; the next update counts exactly
    if (kind->inFront) model->spritesInFront += created;
    model->sprites += created;
    model->floatingSprites += created;
    return number;
}
inline void startLight(Emission* self, const Vec3& point) {
    PointLight* const light = self->light;
    ParticleModel* const model = self->emitter->model;
    light->place = point;
    if (model->ownSpace) addScaled(light->place, worldPlace(model), 1.0f);
    const float radius = self->definition->lightRadius;
    light->radius = radius > 0.01f ? radius : 0.01f;
    LockGuard guard(lightLock());
    addLight(light, model->root);
}
inline void __fastcall start(Emission* self, Edx, EmissionDefinition* kind, float /*birth*/, Emitter* emitter, const Vec3* point, const Vec3* speed, const Particle* particle) {
    self->emitter = emitter;
    self->definition = kind;
    self->light = nullptr;
    self->age = 0.0f;
    self->place = self->start = *point;
    self->direction = *speed;
    self->particleVelocity = particle->velocity;
    fillEmission(kind, self, particle);
    if (self->light) startLight(self, *point);
}
inline PointLight* makeLight(const EmissionDefinition& kind) {
    LockGuard guard(lightLock());
    PointLight* const memory = allocateLight();
    if (memory == nullptr) return nullptr;
    const GameText prefix("dynamic_light_");
    NativeString name;
    PointLight* const light = constructLight(memory, joinStrings(&prefix, &name, &kind.material->name));
    releaseString(name);
    return light;
}
// the random numbers of a sprite; their order is the game's
inline void __fastcall startSprite(const EmissionDefinition* self, Edx, Emission* emission, const Particle* /*particle*/) {
    constexpr float kDegree = 3.14159265f / 180.0f;
    if (self->hasLight) emission->light = makeLight(*self);
    emission->life = randomValue(self->life);
    emission->angle = randomValue(self->angle) * kDegree;
    emission->direction = scaled(emission->direction, randomFactor(self->ownSpeed));
    emission->cameraShare = randomFactor(self->cameraSpeed);
    emission->windShare = randomFactor(self->windSpeed);
    emission->turnShare = randomFactor(self->turning);
    if (self->turnsEitherWay && !(randomUnit() >= 0.5f)) emission->turnShare = -emission->turnShare;
    emission->size = randomFactor(self->size);
    emission->opacity = randomFactor(self->opacity);
    emission->pictureShare = randomFactor(self->pictureSpeed);
    emission->picture = emission->pictureStart = self->startsAnywhere ? randomPicture(*self) : static_cast<float>(self->firstPicture);
    emission->nextPicture = self->randomPictures ? randomPicture(*self) : emission->picture + 1.0f;
    spriteCount() += 1;
}

// ---- drawing: where a sprite is by now, how it looks, and its four corners in the vertex buffer. It always faces the camera
struct ViewAxis { uint8_t unknown00[0x10]; Vec3 towardsCamera; };
inline const Picture& pictureNumber(const EmissionDefinition& kind, float number) {
    const int32_t count = static_cast<int32_t>(pictureCount(kind)), first = kind.firstPicture;
    int32_t index = static_cast<int32_t>(roundDown(number)) - first;
    if (count <= 0) index = 0;
    else if (!kind.picturesRepeat) index = index < 0 ? 0 : index < count ? index : count - 1;
    else index = (index % count + count) % count;
    return kind.pictures[index + first];
}
inline void moveSprite(Emission& self, const EmissionDefinition& kind, const Vec3& towardsCamera, float share, float life) {
    Vec3 place = self.start;
    addScaled(place, self.direction, areaUntil(kind.ownSpeed, share) * life);
    addScaled(place, towardsCamera, areaUntil(kind.cameraSpeed, share) * life * self.cameraShare);
    addScaled(place, wind(), areaUntil(kind.windSpeed, share) * life * self.windShare);
    if (kind.particleSpeed) addScaled(place, self.particleVelocity, areaUntil(kind.particleSpeed, share) * life);
    self.place = place;
}
// a sprite that fills the screen is not drawn: 1 far away .. 0
inline float nearFade(const Vec3& place, float size, float scale) {
    Camera* const camera = drawingCamera();
    if ((camera->flags & kInverseIsFresh) == 0) computeInverse(camera);
    const float(&m)[16] = camera->inverseWorld.m;
    const float depth = place.x * m[2] + place.y * m[6] + place.z * m[10] + m[14], clear = 1.0f - limit(size * scale / depth);
    return clear * clear;
}
inline void shineLight(const Emission& self, ParticleModel* model, const Vec4& colour, float size) {
    PointLight* const light = self.light;
    light->place = self.place;
    if (model->ownSpace) addScaled(light->place, worldPlace(model), 1.0f);
    setLightColour(light, &colour);
    light->radius = size > 0.01f ? size : 0.01f;
}
inline uint32_t packColour(const Vec4& colour, float opacity, bool additive) {
    const auto byte = [](float v) { return static_cast<uint32_t>(static_cast<int32_t>(v > 0.0f ? (v < 255.0f ? v : 255.0f) : 0.0f)); };
    const float scale = opacity * 255.0f;
    return byte(colour.z * scale) | byte(colour.y * scale) << 8 | byte(colour.x * scale) << 16 | (additive ? 1u : byte(scale)) << 24;
}
struct Look { float size, turn; uint32_t colour; bool additive; };
inline void writeCorners(SpriteCorner* corners, const Emission& self, const EmissionDefinition& kind, const Look& look) {
    constexpr float kPi = 3.14159274f, kAngle[4] = {-0.75f * kPi, -0.25f * kPi, 0.75f * kPi, 0.25f * kPi};
    constexpr uint16_t kHalfOne = 0x3C00;
    const Picture &now = pictureNumber(kind, self.picture), &next = pictureNumber(kind, self.nextPicture);
    const float mix = fraction(self.picture);
    for (int i = 0; i < 4; ++i) {
        const bool right = (i & 1) != 0, top = (i & 2) != 0;
        corners[i] = {self.place, look.turn + kAngle[i], look.colour, {1.0f, 1.0f, 1.0f}, mix,
                      right ? now.right : now.left, top ? now.top : now.bottom, right ? next.right : next.left, top ? next.top : next.bottom,
                      look.size, look.turn, 0, look.additive ? kHalfOne : uint16_t{0}};
    }
}
// 0 = nothing to see
inline uint32_t __fastcall drawSprite(const EmissionDefinition* self, Edx, Emission* emission, float share, const void* /*unused*/, const ViewAxis* view, float scale) {
    constexpr float kDegree = 3.14159274f / 180.0f, kFaintest = 0.004f, kNotWorthDrawing = 0.007f;
    const EmissionDefinition& kind = *self;
    const Emitter& emitter = *emission->emitter;
    ParticleModel* const model = emitter.model;
    int32_t& left = kind.inFront ? model->frontSpritesLeft : model->spritesLeft;
    Ptr32<SpriteCorner>& corners = kind.inFront ? model->nextFrontSprite : model->nextSprite;
    if (emitter.opacity < kFaintest) return 0;

    const float life = emission->life / 100.0f;
    moveSprite(*emission, kind, view->towardsCamera, share, life);
    if (kind.animated) kTestedAlone ? nextPictureOf(emission) : advancePicture(emission, 0);
    Look look;
    look.size = emission->size * valueAt(kind.size, share);
    const float opacity = emission->opacity * valueAt(kind.opacity, share) * emitter.opacity;
    if (!kind.inFront && nearFade(emission->place, look.size, scale) * opacity < kNotWorthDrawing) return 0;

    const Vec4 colour = {valueAt(kind.red, share), valueAt(kind.green, share), valueAt(kind.blue, share), 1.0f};
    if (emission->light) shineLight(*emission, model, colour, look.size);
    if (left <= 0) return 0;                                                 // the buffer is full
    look.turn = emission->turnShare * areaUntil(kind.turning, share) * kDegree * life + emission->angle;
    look.additive = kind.blend == kAdditive;
    look.colour = packColour(colour, opacity, look.additive);
    writeCorners(corners, *emission, kind, look);
    corners = corners + 4;
    --left;
    return 1;
}
}  // namespace effect::emissions
