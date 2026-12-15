// movie_camera.h - the movie camera
#pragma once
#include "../gui_common.h"

namespace gui::movcam_listbox {

// ---------------------------------------------------------------- the movie camera

// a point given relative to an entity; the entity is observed, so that its death is noticed
struct CameraRef {
    uint32_t vtable;
    uint32_t callbacks[3];
    uint8_t flag10;
    uint8_t unknown11[3];
    Ptr32<Entity> entity;            // +14
    Vec3 offset;                     // +18
    float value24;
};
static_assert(offsetof(CameraRef, entity) == 0x14 && offsetof(CameraRef, offset) == 0x18 && sizeof(CameraRef) == 0x28);

struct CameraSettings {
    uint8_t unknown00[0x50];
    float turnStep;                  // +50 (guess): length of one step of the angles
};
static_assert(offsetof(CameraSettings, turnStep) == 0x50);

struct PathRecord {                  // one waypoint of a camera path
    uint32_t vtable;
    uint32_t callbacks[3];
    uint8_t flag10;
    uint8_t unknown11[3];
    uint32_t entity;                 // +14
    Vec3 point;                      // +18
    uint32_t value24;
    float values28[5];
    float weights3C[2];              // 1/3 each
    float value44;
    uint32_t value48;
};
static_assert(offsetof(PathRecord, point) == 0x18 && offsetof(PathRecord, weights3C) == 0x3C && sizeof(PathRecord) == 0x4C);

struct ScriptArguments { Ptr32<void> values; };      // vector of Lua values, made by the script function

struct MovieCamera {
    uint32_t vtable;
    uint8_t unknown004[0xC];
    uint32_t vtable10;
    uint8_t unknown014[0x10];
    uint32_t vtable24;
    uint8_t unknown028[0x148];
    uint32_t vtable170;
    uint8_t unknown174[0x210];
    int32_t mode;                    // +384: 2 = deck camera, 4 = fixed point, 7 = "Tompi"
    uint32_t deckCamera;             // +388
    Ptr32<Entity> target;            // +38C
    Ptr32<Entity> lookTarget;        // +390
    Vec3 position;                   // +394
    Vec3 value3A0;
    Vec3 value3AC;
    uint8_t unknown3B8[0xC];
    Vec2 value3C4;
    Vec2 angles;                     // +3CC
    Vec2 angleSpeed;                 // +3D4
    Vec2 wantedAngles;               // +3DC (guess)
    uint32_t brakeTime;              // +3E4: bits of a float, 0 = not braking
    float brakeLength;               // +3E8
    float brakeFactor;               // +3EC
    CameraRef reference;             // +3F0
    uint8_t unknown418[0x4C];
    uint32_t value464;
    uint8_t unknown468[0xC];
    uint32_t value474;
    Vector<Ptr32<PathRecord>> path;  // +478
    uint8_t unknown488[0xC];
    float value494, value498;
    NativeString callbackName;       // +49C: Lua function called at the end
    NativeString value4A4;
    Ptr32<ScriptArguments> callbackArguments;     // +4AC
    uint32_t value4B0;
    uint8_t hasTompiPoint;           // +4B4
    uint8_t unknown4B5[3];
    Vec3 tompiPoint;                 // +4B8
    Vec3 tompiOffset;                // +4C4
    Ptr32<CameraSettings> settings;  // +4D0
    uint32_t list4D4;
    uint32_t listHead4D8, listSize4DC;
    Vec3 value4E0;
    Vec2 value4EC;
    uint8_t unknown4F4[0x44];
    uint8_t flag538;
    uint8_t unknown539[3];
    float value53C;
};
static_assert(offsetof(MovieCamera, vtable170) == 0x170 && offsetof(MovieCamera, mode) == 0x384);
static_assert(offsetof(MovieCamera, position) == 0x394 && offsetof(MovieCamera, angles) == 0x3CC);
static_assert(offsetof(MovieCamera, brakeTime) == 0x3E4 && offsetof(MovieCamera, reference) == 0x3F0);
static_assert(offsetof(MovieCamera, value464) == 0x464 && offsetof(MovieCamera, path) == 0x478);
static_assert(offsetof(MovieCamera, value494) == 0x494 && offsetof(MovieCamera, callbackArguments) == 0x4AC);
static_assert(offsetof(MovieCamera, tompiPoint) == 0x4B8 && offsetof(MovieCamera, settings) == 0x4D0);
static_assert(offsetof(MovieCamera, value4E0) == 0x4E0 && offsetof(MovieCamera, flag538) == 0x538 && offsetof(MovieCamera, value53C) == 0x53C);

inline void setTarget(MovieCamera* camera, Entity* entity) { game::movCamSetTarget(camera, entity); }
inline void setLookTarget(MovieCamera* camera, Entity* entity) { game::movCamSetLookTarget(camera, entity, 0); }
inline void enterMode(MovieCamera* camera, uint32_t atOnce) { game::movCamEnterMode(camera, atOnce); }
inline CameraSettings* currentSettings() { return static_cast<CameraSettings*>(static_cast<void*>(inGame()->cameraSettings)); }

// the camera keeps the Lua function (and its arguments) to call when the movement has ended
inline void keepCallback(MovieCamera* self, const NativeString* name, ScriptArguments* arguments) {
    if (name->length == 0) return;
    assignString(&self->callbackName, name);
    if (ScriptArguments* const old = self->callbackArguments) {
        game::luaVariantVectorResize(old, 0);
        freeArray(old->values);
        freeMemory(old);
        self->callbackArguments = nullptr;
    }
    self->callbackArguments = arguments;
}

// the reference point becomes 'offset' in the space of the entity
inline void setReference(MovieCamera* self, Entity* entity, const Vec3* offset) {
    CameraRef made;
    const CameraRef* const from = game::cameraRefConstructPoint(&made, entity, offset);
    self->reference.entity = from->entity;
    self->reference.offset = from->offset;
    self->reference.value24 = from->value24;
    if (self->reference.entity != nullptr) game::observerRegisterPair(static_cast<Entity*>(self->reference.entity), &self->reference);
    game::callbackOwnerDestroy(&made);
}

// the speed limit with which the camera reaches its reference point in the given time
inline void limitSpeedForTime(MovieCamera* self, float seconds) {
    Vec3 scratch;
    const Vec3* const goal = game::cameraRefResolve(&self->reference, &scratch, 1);
    const Vec3 way = {goal->x - self->position.x, goal->y - self->position.y, goal->z - self->position.z};
    const float speed = game::vector3LengthFloatThreshold(&way) / seconds;
    game::movCamSetLinearSpeedLimit(static_cast<CameraSettings*>(self->settings), speed);
}

inline float lengthOf(const Vec2& v) {
    const float squared = v.x * v.x + v.y * v.y;
    return squared > 1e-10 ? static_cast<float>(squareRoot(squared)) : 0.0f;
}

// adds a step to the angle speed that steers by (x, y); brakes the more, the further the angles are off
inline void __fastcall steerAnglesBraking(MovieCamera* self, int /*edx*/, float x, float y, float brakeTime) {
    const CameraSettings* const settings = self->settings;
    const Vec2 before = {self->angles.x - self->wantedAngles.x, self->angles.y - self->wantedAngles.y};
    const float distance = lengthOf(before) / settings->turnStep;
    Vec2 steer = {x, y};
    uint32_t brakeBits;
    std::memcpy(&brakeBits, &brakeTime, 4);
    if (brakeBits != 0) {
        const float length = game::vector2fLengthWithCutoff(&steer);
        if (self->brakeTime == 0) self->brakeLength = length;
        else self->brakeLength = length > self->brakeLength ? self->brakeLength : length;
        self->brakeFactor = 0.9f;
        self->brakeTime = brakeBits;
    }
    const Vec2 off = {self->angles.x - self->wantedAngles.x, self->angles.y - self->wantedAngles.y};
    const Vec2 pull = {distance * off.x, distance * off.y};
    const Vec2 rest = {x - static_cast<float>(pull.x * 0.5), y - static_cast<float>(pull.y * 0.5)};
    float strength = static_cast<float>(lengthOf(rest) * 1000.0);
    if (strength > 2.0f) strength = 2.0f;
    const float stepLength = settings->turnStep * strength;
    const Vec2* const step = game::vector2fScaleToLength(&steer, &rest, stepLength);
    self->angleSpeed.x = step->x + self->angleSpeed.x;
    self->angleSpeed.y = step->y + self->angleSpeed.y;
}

inline MovieCamera* __fastcall construct(MovieCamera* self) {
    game::cameraMoverConstructBase(self);
    self->vtable = game::kMovCamVtableD04B58;
    self->vtable10 = game::kMovCamVtableD04B3C;
    self->vtable24 = game::kMovCamVtableD04B34;
    self->vtable170 = game::kMovCamVtableD04B1C;
    CameraRef& reference = self->reference;
    reference.callbacks[0] = reference.callbacks[1] = reference.callbacks[2] = 0;
    reference.flag10 = 0;
    reference.vtable = game::kMovCamVtable;
    reference.entity = nullptr;
    reference.offset = {0.0f, 0.0f, 0.0f};
    reference.value24 = 0.0f;
    self->path.first = nullptr;
    self->path.last = nullptr;
    self->path.capacityEnd = nullptr;
    self->callbackName.length = 0;
    self->callbackName.text = nullptr;
    self->value4A4.length = 0;
    self->value4A4.text = nullptr;
    self->listHead4D8 = game::makePathListHead(&self->list4D4);
    self->listSize4DC = 0;
    self->mode = 0;
    self->target = nullptr;
    self->lookTarget = nullptr;
    self->value3AC = {0.0f, 0.0f, 0.0f};
    self->value3A0 = {0.0f, 0.0f, 0.0f};
    self->position = {0.0f, 0.0f, 0.0f};
    self->angleSpeed = {0.0f, 0.0f};
    self->angles = {0.0f, 0.0f};
    self->value3C4 = {0.0f, 0.0f};
    self->value4EC = {0.0f, 0.0f};
    self->value4E0 = {0.0f, 0.0f, 0.0f};
    self->brakeTime = 0;
    self->value464 = 0;
    self->value474 = 0;
    self->settings = currentSettings();
    // the limits a script may have changed go back to their standard: speed, acceleration time, deviation, height of the overview
    game::movCamResetSpeedLimits(static_cast<CameraSettings*>(self->settings));
    game::movCamResetAccelTime(static_cast<CameraSettings*>(self->settings));
    game::movCamResetDeviationFactor(static_cast<CameraSettings*>(self->settings));
    game::movCamResetOverviewHeight(static_cast<CameraSettings*>(self->settings));
    self->flag538 = 0;
    self->value4B0 = 0;
    self->callbackArguments = nullptr;
    self->hasTompiPoint = 0;
    self->value494 = 0.0f;
    self->value498 = 0.0f;
    self->value53C = 0.0f;
    return self;
}

// looks at the entity from a point given by distance, yaw and pitch
inline void __fastcall setReferencePolar(MovieCamera* self, int /*edx*/, Entity* entity, float distance, float yaw, float pitch, uint32_t atOnce, float seconds,
                                         const NativeString* callbackName, ScriptArguments* callbackArguments) {
    keepCallback(self, callbackName, callbackArguments);
    const Vec3 offset = {-sine(yaw) * distance * cosine(pitch), sine(pitch) * distance, cosine(yaw) * distance * cosine(pitch)};
    self->mode = 4;
    setTarget(self, entity);
    setReference(self, entity, &offset);
    enterMode(self, atOnce);
    if (!isSet(atOnce) && seconds > 0.0f) limitSpeedForTime(self, seconds);
}

// what the network or a script sends: the last point of the path and the numbers of the walk
struct PathMessage {
    uint8_t unknown00[0x18];
    Vec3 point;
    float value24;
    uint8_t flag28;
    uint8_t unknown29[3];
    float value2C;
};
static_assert(offsetof(PathMessage, point) == 0x18 && offsetof(PathMessage, value2C) == 0x2C);

inline void __fastcall receivePathPoints(MovieCamera* self, int /*edx*/, const PathMessage* message) {
    game::movCamClearPathRecords(self);
    game::resizePath(&self->path, 3, 0);
    PathRecord* const record = game::allocate<PathRecord*>(static_cast<uint32_t>(sizeof(PathRecord)));
    if (record != nullptr) {
        record->callbacks[0] = record->callbacks[1] = record->callbacks[2] = 0;
        record->flag10 = 0;
        record->vtable = game::kMovCamReceivePathPointsVtable;
        record->entity = 0;
        record->point = {0.0f, 0.0f, 0.0f};
        record->value24 = 0;
        for (float& v : record->values28) v = 0.0f;
        record->value48 = 0;
        record->weights3C[0] = record->weights3C[1] = 0.33333334f;
        record->value44 = 0.0f;
    }
    record->point = message->point;
    record->value48 = 0;
    static_cast<Ptr32<PathRecord>*>(self->path.first)[2] = record;
    const TempString noCallback("");
    const float value24 = message->value24, value2C = message->value2C;
    const uint32_t flag28 = message->flag28;
    void* const camera = game::movCamEnsureTarget(currentSettings());
    game::movCamBeginPathWalk(camera, value24, flag28, value2C, static_cast<const NativeString*>(&noCallback), 0);
}

inline void __fastcall setTompiModeWeak(MovieCamera* self, int /*edx*/, Entity* entity, const Vec3* offset, Entity* lookTarget, const Vec3* point, uint32_t atOnce, float seconds,
                                        const NativeString* callbackName, ScriptArguments* callbackArguments) {
    keepCallback(self, callbackName, callbackArguments);
    self->mode = 0;
    setTarget(self, nullptr);
    setLookTarget(self, lookTarget);
    setTarget(self, entity);
    self->mode = 4;
    setReference(self, entity, offset);
    enterMode(self, atOnce);
    self->hasTompiPoint = 1;
    self->tompiPoint = *point;
    if (!isSet(atOnce) && seconds > 0.0f) limitSpeedForTime(self, seconds);
}

inline void __fastcall setTompiMode(MovieCamera* self, int /*edx*/, Entity* entity, const Vec3* offset, Entity* lookTarget, const Vec3* point) {
    self->mode = 7;
    setTarget(self, entity);
    setLookTarget(self, lookTarget);
    enterMode(self, 1);
    self->tompiOffset = *offset;
    self->hasTompiPoint = 1;
    self->tompiPoint = *point;
}

// a random camera on the deck of the target
inline void __fastcall pickDeckPosition(MovieCamera* self, int /*edx*/, uint32_t kind, Entity* entity, Entity* lookTarget) {
    setTarget(self, entity);
    setLookTarget(self, lookTarget);
    self->mode = 2;
    self->deckCamera = game::movCamPickRandomDeckCamera(self, static_cast<Entity*>(self->target), static_cast<Entity*>(self->lookTarget), kind);
    enterMode(self, 0);
}

// the point is fixed to the entity, or (inWorld) turned into a fixed place of the world
inline void __fastcall setReferencePoint(MovieCamera* self, int /*edx*/, Entity* entity, float x, float y, float z, uint32_t inWorld, float seconds) {
    const Vec3 point = {x, y, z};
    if (!isSet(inWorld)) {
        self->mode = 4;
        setReference(self, entity, &point);
        enterMode(self, 0);
        return;
    }
    setTarget(self, entity);
    Entity* const target = self->target;
    refreshWorldPose(target);
    Vec3 place;
    game::vector3fTransformAffinePoint<Vec3*>(&point, &place, static_cast<const float*>(target->world().m));
    self->position = place;
    game::movCamSetRefPosPointImpl(self, self->position.x, self->position.y, self->position.z, inWorld, seconds);
}

}  // namespace gui::movcam_listbox
