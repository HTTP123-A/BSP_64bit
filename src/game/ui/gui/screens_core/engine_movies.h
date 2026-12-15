// engine_movies.h - engine movies
#pragma once
#include "../gui_common.h"

namespace gui::screens_core {

// ---------------------------------------------------------------- engine movies
struct ShakeChannel {
    float values00[3];
    uint8_t flag0C;
    uint8_t unknown0D[3];
    float values10[3];
    uint8_t curves[5][0x10];         // +1C
    uint8_t flag6C;
};
static_assert(offsetof(ShakeChannel, curves) == 0x1C && offsetof(ShakeChannel, flag6C) == 0x6C);

inline ShakeChannel* __fastcall copyShakeChannel(ShakeChannel* self, int /*edx*/, const ShakeChannel* other) {
    self->values00[0] = other->values00[0];
    self->values00[1] = other->values00[1];
    self->values00[2] = other->values00[2];
    self->flag0C = other->flag0C;
    self->values10[0] = other->values10[0];
    self->values10[1] = other->values10[1];
    self->values10[2] = other->values10[2];
    game::copyConstructElements(&self->curves, &other->curves, 0x10, 5, game::kCopyCurve);  // vector copy constructor iterator
    self->flag6C = other->flag6C;
    return self;
}

struct MovieEntity {
    uint8_t unknown00[0xC8];
    uint8_t worldValid;              // +C8
    uint8_t unknownC9[0x33];
    Vec3 worldPosition;              // +FC
};
static_assert(offsetof(MovieEntity, worldPosition) == 0xFC);

// one end of the glide from one track to the next
struct GlidePoint {
    float time;
    uint8_t unknown04[8];
    Vec3 position;                   // +C
    uint8_t unknown18[4];
    Vec3 velocityOut;                // +1C
    Vec3 velocityIn;                 // +28: always the same as velocityOut here
};
struct MovieTrack {
    uint8_t unknown000[0x11C];
    Ptr32<MovieEntity> entity;       // +11C
    uint8_t unknown120[0x2C];
    uint32_t gliding;                // +14C
    float glideDuration;             // +150
    Ptr32<MovieTrack> glideTarget;   // +154
    GlidePoint start;                // +158
    uint8_t unknown18C[4];
    GlidePoint end;                  // +190
    uint8_t unknown1C4[4];
    Vec3 targetOffset;               // +1C8
    uint32_t stamp;                  // +1D4
};
static_assert(offsetof(MovieTrack, entity) == 0x11C && offsetof(MovieTrack, gliding) == 0x14C && offsetof(MovieTrack, start) == 0x158 && offsetof(MovieTrack, end) == 0x190);
static_assert(offsetof(MovieTrack, targetOffset) == 0x1C8 && offsetof(MovieTrack, stamp) == 0x1D4 && sizeof(GlidePoint) == 0x34);

inline void __fastcall bindWithGameStamp(MovieTrack* self, int /*edx*/) {
    self->stamp = addressOf(theGame()->cameraNode);
    game::movieTrackBindEntities(self);
}

// velocity from a position 0.2 earlier (x 200 as in the game, not x 5; the sign is earlier - now)
inline void setGlideVelocity(GlidePoint* point, const Vec3& earlier) {
    const Vec3 velocity = {(earlier.x - point->position.x) * 200.0f, (earlier.y - point->position.y) * 200.0f, (earlier.z - point->position.z) * 200.0f};
    point->velocityOut = velocity;
    point->velocityIn = velocity;
}

// starts a glide from the entity's place now to the place on another track after "duration"
inline void __fastcall startGlide(MovieTrack* self, int /*edx*/, float duration, MovieTrack* target, const Vec3* offset, float time) {
    const auto positionAt = [](const MovieTrack* track, Vec3* scratch, float when) {
        return game::entityTrackEvalPosition(track, scratch, when, 1);
    };
    Vec3 scratch;
    MovieEntity* const entity = self->entity;
    if (entity->worldValid == 0) game::entityPoseRefreshWorld(entity);
    const Vec3 origin = entity->worldPosition;
    self->start.position = origin;
    self->start.time = time;
    const Vec3 before = *positionAt(self, &scratch, time - 0.2f);
    setGlideVelocity(&self->start, before);

    const float endTime = duration + time;
    const Vec3* place = positionAt(target, &scratch, endTime);
    const Vec3 goal = {place->x + offset->x, place->y + offset->y, place->z + offset->z};
    self->end.position = goal;
    self->end.time = endTime;
    place = positionAt(target, &scratch, endTime - 0.2f);
    const Vec3 beforeGoal = {offset->x + place->x, place->y + offset->y, place->z + offset->z};
    setGlideVelocity(&self->end, beforeGoal);

    self->glideTarget = target;
    self->glideDuration = duration;
    self->targetOffset.x = offset->x;
    self->targetOffset.y = offset->y;
    self->targetOffset.z = offset->z;
    self->gliding = 1;
}

struct NamedNode {
    Ptr32<NamedNode> next, prev;
    uint32_t value;
    NativeString name;               // +C
};
static_assert(offsetof(NamedNode, name) == 0xC);
struct NamedList {
    uint32_t unknown00;
    Ptr32<NamedNode> head;
    uint32_t size;
};

// clear() of a std::list of (value, name)
inline void __fastcall clearNamedList(NamedList* self, int /*edx*/) {
    NamedNode* node = self->head->next;
    self->head->next = self->head;
    self->head->prev = self->head;
    NamedNode* const head = self->head;
    self->size = 0;
    if (node == head) return;
    do {
        NamedNode* const next = node->next;
        releaseString(node->name);
        freeMemory(node);
        node = next;
    } while (node != self->head);
}

struct MovieAction {
    uint32_t vtable;
    uint32_t unknown04;
    NativeString name08;             // +8
    uint32_t kind;                   // +10
    uint32_t unknown14;
    NativeString name18;             // +18
    uint8_t unknown20[0xC];
    NativeString name2C;             // +2C
};
static_assert(offsetof(MovieAction, kind) == 0x10 && offsetof(MovieAction, name18) == 0x18 && offsetof(MovieAction, name2C) == 0x2C);

inline void __fastcall destructAction(MovieAction* self, int /*edx*/) {
    self->vtable = game::kMovieActionVtable;
    releaseString(self->name2C);
    releaseString(self->name18);
    releaseString(self->name08);
}

inline MovieAction* __fastcall constructHideEntity(MovieAction* self, int /*edx*/, float time) {
    game::movieActionConstructBase(self, time);
    self->vtable = game::kMovieActionHideEntityVtable;
    self->kind = 0x1F;
    return self;
}

struct WorldListNode {
    uint32_t unknown00;
    Ptr32<WorldListNode> next;
    Ptr32<void> object;
};

struct LookatWorld {
    uint8_t unknown000[0x33C];
    uint32_t lookats;                // +33C: list
    Ptr32<WorldListNode> firstLookat;
};
static_assert(offsetof(LookatWorld, firstLookat) == 0x340);
struct Lookat { uint8_t unknown00[0x30]; Ptr32<LookatWorld> world; };
inline void __fastcall unregisterLookat(Lookat* self, int /*edx*/) {
    game::gameEntityUnlinkFromParentList(self);                                              // unlink from the parent's list
    LookatWorld* const world = self->world;
    for (WorldListNode* node = world->firstLookat; node != nullptr; node = node->next) {
        if (node->object != self) continue;
        game::unitListEraseNode(&world->lookats, node);
        return;
    }
}

}  // namespace gui::screens_core
