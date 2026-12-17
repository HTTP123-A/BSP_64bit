// effect_parts.h - effects in the world: an EffectKind (from the Lua table "Effects") has a list of PartKinds; an Effect placed in the world has a running Part for each of them:
// a particle model, sound, trace line, light, splash, flare, drops on the lens, storm, shaking camera, rumble of the gamepad.
// The module effect_cpp calls them EffectTemplate, EffectComponent, PointEffect and EffectInstance.
#pragma once
#include "particle_model.h"
#include "../exe/addresses.h"

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace effects {
struct Effect;
struct Part;

struct PartKind : CountedObject {
    static constexpr int kCreate = 6;                                     // its virtual functions: (effect) -> Part
    String name;
    u8 atStart, unknown11[3];                                             // made together with the effect, when the camera is near enough
    s32 startStep;                                                        // the others: number of the step at which they are made
    float range;
    u8 isNear, unknown1D[3];                                              // the last answer of the test of distance
    void construct(u32 itsTable);
    void destroy();
};
FIELD_AT(PartKind, atStart, 0x10); FIELD_AT(PartKind, range, 0x18); static_assert(sizeof(PartKind) == 0x20);
struct EffectKind : CountedObject {
    Array<Counted<PartKind>> parts;
    u32 unknown14;
    s32 number;                                                           // in the Lua table
    String name;
    s32 findPart(const String& wanted) const;                          // -1: none
};
FIELD_AT(EffectKind, parts, 8); FIELD_AT(EffectKind, name, 0x1C); static_assert(sizeof(EffectKind) == 0x24);

struct Part : CountedObject {
    enum Type : s32 { kPlain, kModel, kSound, kTraceLine, kWaterTracer, kFlare, kForce };
    static constexpr int kStop = 12;
    u32 eventTable;                                                       // the second base class
    u8 isRunning, unknown0D[3];
    Ref<Effect> effect;
    Ref<const PartKind> kind;
    Type type;
    void construct(u32 itsTable, const PartKind* from, Effect* owner, Type itsType);                                          // the event table stands 4 bytes before the table
    void destroy();
};
FIELD_AT(Part, isRunning, 0xC); FIELD_AT(Part, type, 0x18); static_assert(sizeof(Part) == 0x1C);
struct Effect : CountedObject {
    u8 isStopped, isReleased, unknown0A[2];                               // stopped: makes no new parts; released: is deleted when its parts are done
    Array<Counted<Part>> running;                                         // one place for each PartKind
    Array<Counted<Part>> fading;                                          // stopped, but still seen
    u8 unknown24[0x60];
    Ref<EffectKind> kind;
    u8 unknown88[0x88];
    Ref<SceneNode> node;
    Vec3 place() const { return node->world().place.v; }
    void end();
    bool stopPart(Part* part);                                            // false: it does not run
    Part* partNamed(const String& name);                                  // made now if it does not run yet, held for the caller; null: no such part
};
FIELD_AT(Effect, kind, 0x84); FIELD_AT(Effect, node, 0x110); static_assert(sizeof(Effect) == 0x114);

struct GameLock { u32 table; Ref<Lock> lock; };                           // an object that only holds a lock
inline Lock* effectLock() { return call<GameLock*>(exe::fn::effects::effectLock, 0)->lock.get(); }

// ---- the running game: the few fields that effects use
struct Target { u8 unknown00[0xC8]; u8 poseIsFresh, unknownC9[0x33]; Vec3 place; };                                           // what the player steers
struct Ocean { u8 unknown00[0xA8]; Ref<void> waves; };
struct World { u8 unknown0000[0x19EC]; Ref<void> root; Ref<Ocean> ocean; u8 unknown19F4[8]; Ref<SceneNode> camera; u8 unknown1A00[0x4D4]; Ref<Target> player; };
FIELD_AT(World, ocean, 0x19F0); FIELD_AT(World, camera, 0x19FC); FIELD_AT(World, player, 0x1ED4); FIELD_AT(Target, place, 0xFC);
inline World* world() { return global<Ref<World>>(exe::var::theGame).get(); }
}  // namespace effects
