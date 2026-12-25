// pose.h - playing animations: which frame, which phase, down the tree of nodes; soldiers, guns, moving parts of planes; the table of animation names.
#pragma once
#include "mesh_types.h"

namespace anim::pose {

// slot +24h of a node: shows animation `index` at `time`, with or without the nodes below
inline void showAnimation(Model* node, int32_t index, float time, uint32_t withChildren) { vcall<void, 0x24>(node, index, time, withChildren); }
inline float animationLength(Model* node, int32_t index) { return game::nodeAnimationLength(node, index); }
inline float randomBetween(float low, float high) { return game::randomUniformFloatRange(nullptr, low, high); }      // ecx = number of the generator: 0

// ------------------------------------------------------------------------------------------------ frames of a skinned model
struct TrackAnimation {
    float length;
    uint8_t unknown04[8];
    uint32_t frames;        // +0C: address of the first frame: one 3 x 4 matrix for each bone
    int32_t matrixCount;    // +10: matrices of all frames
    uint8_t unknown14[4];
};
static_assert(sizeof(TrackAnimation) == 0x18);
struct AnimationTrack {
    uint8_t unknown00[8];
    int32_t boneCount;
    Ptr32<TrackAnimation> animations;
};

struct AnimationList { uint32_t unknown00[4]; uint32_t count; };
struct NodeAnimator : RefCounted {
    uint8_t unknown08[0x24];
    Ptr32<AnimationList> animations;
    uint8_t unknown30[4];
    Ptr32<AnimationTrack> track;     // only of a skinned model
};
static_assert(offsetof(NodeAnimator, animations) == 0x2C && offsetof(NodeAnimator, track) == 0x34);

// where the matrices of the frame for `time` are (no blending between frames)
inline uint32_t __fastcall frameAddress(const AnimationTrack* self, int /*edx*/, int32_t index, float time) {
    const TrackAnimation& animation = self->animations[index];
    const float turns = time / animation.length;
    const float phase = static_cast<float>(remainder(turns, 1.0));
    const int32_t lastFrame = animation.matrixCount / self->boneCount - 1;
    const int32_t frame = static_cast<int32_t>(phase * static_cast<float>(lastFrame));
    return animation.frames + static_cast<uint32_t>(frame * self->boneCount) * 48;
}

// place and visibility of this node at `time`, then of the nodes below
inline void __fastcall applyAnimation(Model* self, int /*edx*/, int32_t index, float time, uint32_t withChildren) {
    if (self->animator) {
        float matrix[16];
        if (vcall<bool, 0x18>(self->animator, &matrix[0], index, time)) vcall<void, 0x38>(self, &matrix[0]);
        float hidden;
        if (vcall<bool, 0x1C>(self->animator, &hidden, index, 10, time)) {   // channel 10: how far the node is faded out
            const float visible = 1.0f - hidden;
            self->visibility = visible < 0.0f ? 0.0f : visible > 1.0f ? 1.0f : visible;
        }
    }
    if (self->animatesChildren && static_cast<uint8_t>(withChildren))
        for (Model* child = self->firstChild; child != nullptr; child = child->nextSibling) showAnimation(child, index, time, withChildren);
}

// the frame of the bones, then what every node does
inline void __fastcall updateSkin(Model* self, int /*edx*/, int32_t index, float time, uint32_t withChildren) {
    RefCounted* const animator = self->animator;
    bool bones = false;
    if (animator != nullptr) {
        const uint32_t vtable = animator->vtable;   // read before the type is asked for
        const uint32_t type = game::optimized3dNodeAnimatorGetTypeId();
        bones = icall<bool>(*ptr<const uint32_t>(vtable + 0xC), animator, type);
    }
    reinterpret_cast<SkinModel*>(self)->boneMatrices = bones ? game::animationTrackFrameAddress(static_cast<const NodeAnimator*>(animator)->track, index, time) : 0;
    game::nodeApplyAnimation(self, index, time, withChildren);
}

// ------------------------------------------------------------------------------------------------ things with one animated model
struct AnimatedObject {              // what hangs between an object on the map and the node of its model
    uint8_t unknown00[0x160];
    Ptr32<Ptr32<Model>> modelHolder; // its word 3 is the node
    Model* node() const { return modelHolder[3]; }
};
static_assert(offsetof(AnimatedObject, modelHolder) == 0x160);
// the list of animations of a node's animator
inline AnimationList* animations(const Model* node) { return static_cast<const NodeAnimator*>(static_cast<RefCounted*>(node->animator))->animations; }

struct Gun {
    uint8_t unknown00[0x360];
    Ptr32<AnimatedObject> model;
};
static_assert(offsetof(Gun, model) == 0x360);

// a gun whose model has an animation plays it over and over by the game clock
inline void __fastcall syncGunToClock(const Gun* self, int /*edx*/, uint32_t /*not read*/) {
    if (!self->model) return;
    const Model* const animated = self->model->node();
    if (!animated->animator || animations(animated)->count == 0) return;
    const float clock = gameClock();
    Model* const node = self->model->node();
    const float length = animationLength(node, 0);
    showAnimation(node, 0, static_cast<float>(remainder(clock, length)), 1);
}

struct Soldier {
    uint8_t unknown00[0xA4];
    Vec3 place;                      // +A4
    uint8_t unknownB0[0xC8];
    Ptr32<AnimatedObject> model;     // +178
    uint8_t unknown17C[0xC];
    Ptr32<uint8_t> soldierClass;     // +188: walking speeds by animation name at +28h
    uint8_t animated;                // +18C
    uint8_t unknown18D[3];
    int32_t animation;               // +190
    float length;                    // +194
    float speed;                     // +198: metres per second of animation, 0 = runs by the clock
    Vec3 lastPlace;                  // +19C
    float time;                      // +1A8
    uint8_t unknown1AC;
    uint8_t repeats;                 // +1AD
};
static_assert(offsetof(Soldier, place) == 0xA4 && offsetof(Soldier, model) == 0x178 && offsetof(Soldier, soldierClass) == 0x188 && offsetof(Soldier, animated) == 0x18C);
static_assert(offsetof(Soldier, lastPlace) == 0x19C && offsetof(Soldier, time) == 0x1A8 && offsetof(Soldier, repeats) == 0x1AD);

// starts the animation with this name; a repeating one somewhere in the middle, so that soldiers do not move in step
inline void __fastcall startSoldier(Soldier* self, int /*edx*/, const NativeString* name, uint32_t repeats, uint32_t restart) {
    if (!self->animated) return;
    if (!self->model->node()->animator || animations(self->model->node())->count == 0) return;                             // memreview: a model without movements, or without the one that is named
    int32_t index = game::findAnimation(animations(self->model->node()), name);
    if (index < 0) {
        x32::glog("soldier: its model has no movement \"%s\", it takes the first one", name->text != nullptr ? static_cast<const char*>(name->text) : "");
        index = 0;
    }
    if (self->animation != index || static_cast<uint8_t>(restart)) {
        self->animation = index;
        self->length = animationLength(self->model->node(), index);
        self->speed = *game::weatherFloatMapLookupOrInsert(static_cast<uint8_t*>(self->soldierClass) + 0x28, name);
        float from = 0.0f;
        if (static_cast<uint8_t>(repeats) && self->length > 0.0f) from = randomBetween(0.0f, self->length);
        self->time = from;
        showAnimation(self->model->node(), self->animation, from, 1);
        self->lastPlace = self->place;
    }
    self->repeats = static_cast<uint8_t>(repeats);
}

// one step of time, or of the way walked since the last step
inline void __fastcall advanceSoldier(Soldier* self) {
    if (self->animated) {
        const float speed = self->speed;
        float step;
        if (speed == 0.0f) {
            step = theGame()->stepTime;
        } else {
            const Vec3 way = {self->place.x - self->lastPlace.x, self->place.y - self->lastPlace.y, self->place.z - self->lastPlace.z};
            step = game::vector3LengthFloatThreshold(&way) / speed;
        }
        self->time = step + self->time;
        if (self->repeats) {
            self->time = static_cast<float>(remainder(self->time, self->length));
        } else {
            const float end = self->length - 0.0010000000474974513f, time = self->time;
            self->time = end > time ? time : end;
        }
        const int32_t index = self->animation;
        showAnimation(self->model->node(), index <= 0 ? 0 : index, self->time, 1);
        self->lastPlace = self->place;
    }
    game::sceneEntityRefreshVisibilityFactor(self);
}

struct NamedPlayer {
    uint8_t unknown000[0x70C];
    uint8_t playing, unknown70D[3];
    float startClock;
    NativeString animation;
};
static_assert(offsetof(NamedPlayer, playing) == 0x70C && offsetof(NamedPlayer, animation) == 0x714);
// remembers which animation an object plays and when it began
inline void __fastcall startNamed(NamedPlayer* self, int /*edx*/, const NativeString* name, float alreadyRun) {
    NativeString* const own = &self->animation;
    self->playing = 1;
    if (own != name) {
        resizeString(own, name->length, 1);
        if (name->length != 0) copyMemory(own->text, name->text, own->length);
    }
    self->startClock = gameClock() - alreadyRun;
}

// ------------------------------------------------------------------------------------------------ moving parts of planes (flaps, wheels, hook)
struct ActuatorChannel {
    uint8_t unknown00;
    uint8_t opening;                 // +01
    uint8_t unknown02[2];
    float position;                  // +04: where it was when it began to move
    uint8_t moving;                  // +08
    uint8_t unknown09[3];
    float speed;                     // +0C
    float timeClosed;                // +10: time in the animation at position 0
    float timeOpen;                  // +14: and at position 1
    float startClock;                // +18: negative = not started
};
static_assert(offsetof(ActuatorChannel, speed) == 0xC && offsetof(ActuatorChannel, startClock) == 0x18);

// the time in the animation for where the part is now
inline float __fastcall actuatorTime(const ActuatorChannel* self) {
    float position = self->position;
    if (self->moving && self->startClock >= 0.0f) {
        const float since = gameClock() - self->startClock;
        const float direction = self->opening ? 1.0f : -1.0f;
        position = self->speed * direction * since + self->position;
    }
    return game::mathInterpolateClamped(0.0f, self->timeClosed, 1.0f, self->timeOpen, position);
}

struct ActuatorBlock {
    uint8_t unknown00[0x11];
    uint8_t changed;                 // +11
    uint8_t unknown12[0x17];
    uint8_t gearDown;                // +29
    uint8_t unknown2A[2];
    float gearPosition;              // +2C
    uint8_t gearChanged;             // +30
};
static_assert(offsetof(ActuatorBlock, changed) == 0x11 && offsetof(ActuatorBlock, gearDown) == 0x29 && offsetof(ActuatorBlock, gearChanged) == 0x30);
// wheels up or down at once
inline void __fastcall setGear(ActuatorBlock* self, int /*edx*/, uint32_t argument) {
    const uint8_t down = static_cast<uint8_t>(argument);
    const float position = down ? 1.0f : 0.0f;
    if (self->gearDown != down || self->gearPosition != position) {
        self->gearPosition = position;
        self->gearDown = down;
        self->gearChanged = 1;
    }
    if (self->gearChanged) self->changed = 1;
}

struct StagedModelClass {
    uint8_t unknown00[0x40];
    int32_t announcement;            // what is shown and heard when it breaks, negative = nothing
};
struct StagedModel {
    uint8_t unknown000[0xC8];
    uint8_t poseIsFresh;             // the place in the world is up to date
    uint8_t unknown0C9[0x33];
    Vec3 place;
    uint8_t unknown108[0x24C];
    Ptr32<StagedModelClass> modelClass;
    int32_t stage;
    uint8_t unknown35C[4];
    Ptr32<void> groups;              // parts of the model by stage
};
static_assert(offsetof(StagedModel, poseIsFresh) == 0xC8 && offsetof(StagedModel, place) == 0xFC && offsetof(StagedModel, modelClass) == 0x354);
static_assert(offsetof(StagedModel, groups) == 0x360);

// the next stage of damage of a model; a worse one is announced at the unit's place
inline void __fastcall setModelState(StagedModel* self, int /*edx*/, int32_t stage) {
    const Ptr32<Game>& world = theGame();
    if (stage > self->stage && world) {
        const StagedModelClass* const modelClass = self->modelClass;
        if (modelClass && modelClass->announcement >= 0) {
            if (!self->poseIsFresh) game::entityPoseRefreshWorld(self);
            const Vec3 place = self->place, still = {0.0f, 0.0f, 0.0f};
            game::pointAnnouncementCreate(static_cast<void*>(world->announcements), &place, &still, modelClass->announcement);
        }
    }
    void* const groups = self->groups;
    self->stage = stage;
    if (groups != nullptr) game::modelGroupsSelectVisibleGroup(groups, stage);
}

// ------------------------------------------------------------------------------------------------ table of animation names (std::map<NativeString, number>)
struct NamedNumber { NativeString name; uint32_t value; };
struct NameNode {
    uint32_t left, parent, right;
    NamedNumber item;
    uint8_t black, isHead;
    uint8_t unknown1A[2];
};
static_assert(offsetof(NameNode, item) == 0xC && offsetof(NameNode, black) == 0x18 && sizeof(NameNode) == 0x1C);
struct NameTree {
    uint32_t unknown00;
    Ptr32<NameNode> head;            // = end()
    uint32_t size;
};
struct NamePosition { Ptr32<const NameTree> tree; Ptr32<NameNode> node; };

inline NameNode* __cdecl newHead() {
    auto* const node = static_cast<NameNode*>(operatorNewItem(sizeof(NameNode)));
    node->left = node->parent = node->right = 0;
    node->black = 1;
    node->isHead = 0;
    return node;
}

// what a new node holds: its neighbours, a copy of the name, the number, the colour
inline NameNode* __fastcall fillNode(NameNode* self, int /*edx*/, uint32_t left, uint32_t parent, uint32_t right, const NamedNumber* from, uint32_t black) {
    NamedNumber* const own = &self->item;
    self->left = left;
    self->parent = parent;
    self->right = right;
    own->name.length = 0;
    own->name.text = nullptr;
    if (own != from) {
        resizeString(&own->name, from->name.length, 1);
        if (from->name.length != 0) copyMemory(own->name.text, from->name.text, own->name.length);
    }
    own->value = from->value;
    self->black = static_cast<uint8_t>(black);
    self->isHead = 0;
    return self;
}

// the node with this name (capitals ignored) or end()
inline NamePosition* __fastcall findName(const NameTree* self, int /*edx*/, NamePosition* out, const NativeString* name) {
    NameNode* const node = game::animationNameTreeLowerBound(self, name);
    const bool found = node != self->head && !game::nativeStringLessCaseInsensitive(name, &node->item.name);
    NameNode* const position = found ? node : static_cast<NameNode*>(self->head);
    out->tree = self;
    out->node = position;
    return out;
}

inline NamePosition* __fastcall nextName(NamePosition* self) {
    game::moveToNextTreeNode(self);
    return self;
}

// new places are empty
inline void __fastcall resizeChannels(Array<uint32_t>* self, int /*edx*/, int32_t size) {
    if (size > self->capacity) game::animationChannelPointersReserve(self, size);
    for (int32_t i = self->size; i < size; ++i) self->data[i] = 0;
    self->size = size;
}

}  // namespace anim::pose
