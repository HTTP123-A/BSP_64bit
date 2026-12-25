// scene_command.h - the order to draw one picture: a scene as a camera sees it, on its targets, in two batches (solid things, then clear ones).
#pragma once
#include "entries.h"

namespace game::render {
struct CameraFields : CountedObject {                                     // a camera, the parts of it that change while a picture is drawn
    u8 a[0xA4 - 8]; Ref<Scene> scene; u8 b[0x188 - 0xA8]; u32 clearFlags, unknown18C; u32 clearColour, clearStencil, mode, modeMask;
};
AT(CameraFields, scene, 0xA4); AT(CameraFields, clearFlags, 0x188); AT(CameraFields, mode, 0x198);
struct Command;
struct View : CountedObject {                                             // what is given to every node on the walk through the scene
    Counted<CameraFields> camera, sizeCamera;                             // sizeCamera decides how large a thing looks
    Ref<Command> command; Counted<FrameTargets> targets;
};
struct InstanceGroup;                                                     // equal things that are drawn at once
struct Command {
    u32 table; Counted<Scene> scene; u32 unknown8; Counted<Batch> batches[2]; String label; u32 marker[3]; Counted<View> view;
    Array<Ref<InstanceGroup>> groups; Array<Ref<void>> unknown38;         // the command owns its groups; the place in the array is the number of the kind of thing
    CameraFields* camera() const { return view->camera.get(); }
};
static_assert(sizeof(View) == 0x18 && sizeof(Command) == 0x44);
AT(View, targets, 0x14); AT(Command, batches, 0xC); AT(Command, label, 0x14); AT(Command, view, 0x28); AT(Command, groups, 0x2C);

struct BatchPool { u32 table; Array<Ref<Batch>> unused; };                // the one place for batches that no command has now
BatchPool* batchPool();
Batch* takeBatch(Array<Ref<Batch>>* unused);                              // an empty one, with one user
}  // namespace game::render
