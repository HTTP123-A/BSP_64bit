// animation.cpp - moving parts of models: the curves of a track, the pose of a node, and reading them from the model file.
//
// Shape of a key (AnimationKey::shape), as in the modelling program the files come from:
//   0 tension / continuity / bias   1, 2 slopes given (curve[0] before, curve[1] after)   3 straight line   4 step   5 Bezier handles
// Outside the keys (AnimationTrack::before / after): 0 zero   1 hold the end value   2 repeat   3 there and back   4 repeat and go on from the end   5 straight on
#include "resources.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include "../shared/exe_frame.h"
#include <cmath>

namespace game {
namespace {
using namespace scene;
constexpr float kSmallHandle = 1.0e-5f;

// ---- curves
float handleSlope(float rise, float width) { return std::fabs(width) > kSmallHandle ? rise / width : rise * 100000.0f; }
// part of a slope that belongs to the piece next to the key, when the pieces on both sides have different lengths
float share(float from, float to, float start, float end) { return end == start ? 0.0f : (to - from) / (end - start); }

float slopeAfter(const AnimationKey& key, const AnimationKey* before, const AnimationKey& next) {
    const float length = before ? share(key.time, next.time, before->time, next.time) : 1.0f;
    switch (key.shape) {
    case 0: {
        const float loose = 1 - key.tension;
        const float forward = (1 - key.continuity) * loose * (1 - key.bias) * (next.value - key.value);
        if (!before) return forward;
        return (forward + (key.value - before->value) * (1 + key.bias) * loose * (1 + key.continuity)) * length;
    }
    case 1: case 2: return key.curve[1] * length;
    case 3: return before ? (key.value - before->value + next.value - key.value) * length : next.value - key.value;
    case 5: return handleSlope((next.time - key.time) * key.curve[3], key.curve[2]);
    default: return 0;
    }
}
float slopeBefore(const AnimationKey& key, const AnimationKey* after, const AnimationKey& previous) {
    const float length = after ? share(previous.time, key.time, previous.time, after->time) : 1.0f;
    switch (key.shape) {
    case 0: {
        const float loose = 1 - key.tension;
        const float backward = (1 - key.continuity) * loose * (1 + key.bias) * (key.value - previous.value);
        if (!after) return backward;
        return (backward + (after->value - key.value) * (1 - key.bias) * loose * (1 + key.continuity)) * length;
    }
    case 1: case 2: return key.curve[0] * length;
    case 3: return after ? (after->value - key.value + key.value - previous.value) * length : key.value - previous.value;
    case 5: return handleSlope((key.time - previous.time) * key.curve[1], key.curve[0]);
    default: return 0;
    }
}
float bezier(float a, float b, float c, float d, float s) {
    const float first = (b - a) * 3, second = (c - b) * 3 - first, third = d - a - first - second;
    return a + s * (first + s * (second + s * third));
}
float bezierPiece(const AnimationKey& key, const AnimationKey& next, float time) {
    const bool handles = key.shape == 5;
    const float timeB = key.time + (handles ? key.curve[2] : (next.time - key.time) / 3), timeC = next.time + next.curve[0];
    const float valueB = key.value + (handles ? key.curve[3] : key.curve[1] / 3), valueC = next.value + next.curve[1];
    float low = 0, high = 1, middle = 0.5f;
    for (int step = 0; step < 64; ++step) {                               // the game has no end here: it hangs when the time cannot be met to 0.0001
        middle = (low + high) * 0.5f;
        const float at = bezier(key.time, timeB, timeC, next.time, middle);
        if (std::fabs(time - at) <= 0.0001f) break;
        (at > time ? high : low) = middle;
    }
    return bezier(key.value, valueB, valueC, next.value, middle);
}

// moves time into start .. end by whole turns; turns = how many
float wrap(float time, float start, float end, s32& turns) {
    const float length = end - start;
    turns = 0;
    if (length == 0) return start;
    float inside = start + time - static_cast<float>(std::floor(time / length)) * length;       // the game counts turns from 0, not from start
    turns = static_cast<s32>(std::lround((time - inside) / length));
    if (inside > end) inside -= length;                                   // when the track does not begin at 0; the game then reads behind the last key
    return inside;
}

// the key at or before the time. Keys are in order of time; the first guess is by proportion, as most tracks have even steps
s32 findKey(const Array<AnimationKey>& keys, float time) {
    s32 low = 0, high = keys.count - 1;
    while (low < high - 1) {
        const s32 middle = (low + high) >> 1;
        (time > keys[middle].time ? low : high) = middle;
    }
    return low;
}
float curveBetween(const AnimationTrack& track, s32 at, float time) {
    const Array<AnimationKey>& keys = track.keys;
    const AnimationKey &key = keys[at], &next = keys[at + 1];
    if (time == key.time) return key.value;
    if (time == next.time) return next.value;
    const float s = (time - key.time) / (next.time - key.time);
    switch (next.shape) {
    case 0: case 1: case 2: {                                             // Hermite
        const float s2 = s * s, s3 = s2 * s, toNext = 3 * s2 - 2 * s3;
        const float out = slopeAfter(key, at > 0 ? &keys[at - 1] : nullptr, next);
        const float in = slopeBefore(next, at + 2 < keys.count ? &keys[at + 2] : nullptr, key);
        return key.value * (1 - toNext) + next.value * toNext + out * (s3 - 2 * s2 + s) + in * (s3 - s2);
    }
    case 3: return key.value + (next.value - key.value) * s;
    case 4: return key.value;
    case 5: return bezierPiece(key, next, time);
    default: return 0;
    }
}
}  // namespace

float sample(const AnimationTrack& track, float time) {
    const Array<AnimationKey>& keys = track.keys;
    if (keys.count <= 0) return 0;
    const AnimationKey &first = keys[0], &last = keys[keys.count - 1];
    if (keys.count == 1) return first.value;
    const bool early = time < first.time;
    if (!early && time <= last.time) return curveBetween(track, findKey(keys, time), time);
    s32 turns = 0;
    float added = 0;
    switch (early ? track.before : track.after) {
    case 0: return 0;
    case 1: return early ? first.value : last.value;
    case 2: time = wrap(time, first.time, last.time, turns); break;
    case 3:
        time = wrap(time, first.time, last.time, turns);
        if (turns % 2 != 0) time = last.time - first.time - time;
        break;
    case 4:
        time = wrap(time, first.time, last.time, turns);
        added = (last.value - first.value) * static_cast<float>(turns);
        break;
    case 5: {
        if (early) {
            const AnimationKey& second = keys[1];
            return first.value + (time - first.time) * slopeAfter(first, nullptr, second) / (second.time - first.time);
        }
        const AnimationKey& previous = keys[keys.count - 2];
        return last.value + (time - last.time) * slopeBefore(last, nullptr, previous) / (last.time - previous.time);
    }
    default: break;                                                       // unknown: the curve of the nearest piece goes on
    }
    return curveBetween(track, findKey(keys, time), time) + added;
}

namespace {
float sampleTrack(AnimationTrack* self, float time) { return sample(*self, time); }

// ---- pose of a node
void samplePose(AnimationGroup* self, float* place, float* angles, float* scale, float time) {
    float* const to[] = {place, angles, scale};
    for (s32 i = 0; i < kZoomFactor; ++i)
        if (const AnimationTrack* track = self->tracks[i].get()) to[i / 3][i % 3] = sample(*track, time);
}

// plays the groups of one node. Function 6 = matrix, 7 = one number, 8 = tell the lengths
struct LengthList { u8 other[0x14]; Array<float> lengths; };              // longest track of every movement of the model
struct NodeAnimator : ResourceItem {
    Vec3 place, angles;                                                   // where the node stands while a track is missing
    Array<Ref<AnimationGroup>> groups;                                    // one per movement, null = the node does not take part
    Counted<LengthList> lengths;
};
static_assert(sizeof(NodeAnimator) == 0x30 && offsetof(NodeAnimator, groups) == 0x20);
struct PackedAnimator : NodeAnimator { u8 ready; u8 fill[3]; Ref<void> track; };                 // ready-made matrices instead of curves
static_assert(offsetof(PackedAnimator, track) == 0x34);

AnimationGroup* groupOf(const NodeAnimator& animator, s32 movement) {  // B77367 / B77434: an unsigned test of the movement (jbe), its slot a 32-bit place
    if (static_cast<u32>(animator.groups.count) <= static_cast<u32>(movement)) return nullptr;
    Ref<Ref<AnimationGroup>> slot;
    slot.address = animator.groups.items.address + static_cast<u32>(movement) * 4u;
    return slot.get()->get();
}

bool nodeMatrix(NodeAnimator* self, Matrix* to, s32 movement, float time) {
    AnimationGroup* group = groupOf(*self, movement);
    if (!group) return false;
    Vec3 place = self->place, angles = self->angles, scale{1, 1, 1};
    samplePose(group, &place.x, &angles.x, &scale.x, time);
    callRegisters(::game::exe::fn::scene::matrixFromPose, to, &place, {&angles, &scale});
    return true;
}
bool nodeNumber(NodeAnimator* self, float* to, s32 movement, s32 track, float time) {
    const AnimationGroup* group = groupOf(*self, movement);
    const AnimationTrack* curve = group && track >= 0 && track < group->tracks.count ? group->tracks[track].get() : nullptr;
    if (!curve) return false;
    *to = sample(*curve, time);
    return true;
}
void includeLength(LengthList* self, s32 movement, float length) {
    if (!(self->lengths.count > movement)) call(::game::exe::fn::floatArray::resize, &self->lengths, {movement + 1});   // as B778C0: the float array's own resize
    float& at = self->lengths[movement];
    at = at > length ? at : length;                                       // fcomi: a NaN takes the new length
}
void tellLengths(NodeAnimator* self) {
    for (s32 i = 0; i < self->groups.count; ++i)
        if (const AnimationGroup* group = self->groups[i].get()) includeLength(self->lengths.get(), i, group->length);
}
void setAngles(NodeAnimator* self, const Vec3* angles) { self->angles = *angles; }
void destroyAnimator(NodeAnimator* self) {
    self->table = ::game::exe::vtable::NodeAnimator;
    if (self->lengths) letGo(reinterpret_cast<ResourceItem*>(self->lengths.get()));
    self->lengths.address = 0;
    self->groups.destroy();
    self->table = ::game::exe::vtable::CountedObject;
    call(::game::exe::fn::counted::end, self);
}

struct PackedFrame { float row[3][4]; };                                  // a matrix lying on its side, without the last row
bool packedMatrix(PackedAnimator* self, Matrix* to, s32 movement, float time) {
    if (!self->ready || !self->track) return false;
    const auto* frame = reinterpret_cast<const float*>(call<const PackedFrame*>(::game::exe::fn::scene::packedFrame, self->track, {movement, time}));
    auto* out = reinterpret_cast<float*>(to);                               // B75DE0: word by word in the game's order (the frame may lie in the same memory)
    for (int i = 0; i < 11; ++i) out[(i % 4) * 4 + i / 4] = frame[i];       // the frame may lie in the same memory: the order is the game's
    const float last = frame[11];                                         // loaded before the first zero is written
    out[3] = 0.0f;
    out[7] = 0.0f;
    out[14] = last;
    out[11] = 0.0f;
    out[15] = 1.0f;
    return true;
}
bool packedNumber(PackedAnimator*, float*, s32, s32, float) { return false; }                    // only whole matrices are kept
void packedTellLengths(PackedAnimator* self) { if (self->track) call(::game::exe::fn::scene::packedInclude, self->track, {self->lengths}); }

// ---- making and ending groups and tracks
AnimationGroup* constructGroup(AnimationGroup* self, const String* name) {
    call(::game::exe::fn::physics::startResource, self);
    self->table = ::game::exe::vtable::ConstructGroupTable;
    self->name.construct(name->view());
    self->tracks = {};
    self->tracks.resize(kTrackCount);
    self->length = 0;
    return self;
}
template <class T> void deleteAll(Array<Ref<T>>& list) {                  // back to front, as the game does
    while (list.count != 0) {
        Ref<T>& slot = *list.place(static_cast<s32>(static_cast<u32>(list.count) - 1));
        if (T* item = slot.get()) {
            callVirtual(item, 1, {1});
            slot = {};
        }
        if (list.count != 0) list.count = static_cast<s32>(static_cast<u32>(list.count) - 1);
    }
    list.destroy();
}
void destroyGroup(AnimationGroup* self) {
    self->table = ::game::exe::vtable::ConstructGroupTable;
    deleteAll(self->tracks);
    self->name.destroy();
    call(::game::exe::fn::physics::endResource, self);
}
void destroyTrack(AnimationTrack* self) {
    self->keys.destroy();
    self->name.destroy();
    call(::game::exe::fn::counted::end, self);
}
void destroyAnimationItem(AnimationItem* self) {
    self->table = ::game::exe::vtable::DestroyAnimationItemTable;
    deleteAll(self->groups);
    call(::game::exe::fn::physics::endResource, self);
}
void reserveKeys(Array<AnimationKey>* self, s32 wanted) { self->reserve(wanted); }
void resizeKeys(Array<AnimationKey>* self, s32 wanted) { self->resize(wanted); }
void appendKey(AnimationTrack* self, const AnimationKey* key) { self->keys.append(*key); }
void publishTrack(AnimationGroup* self, s32 number, AnimationTrack* track) {
    if (number < 0 || number >= self->tracks.count) return;               // the game writes before the list when the file has an unknown track
    setRef(self->tracks[number], track);
    if (track->keys.count > 0) self->length = std::max(self->length, track->keys[track->keys.count - 1].time);
}

// ---- from the file
AnimationKey readKey(NodeFile& file) {
    AnimationKey key;
    key.shape = file.readNumber();
    key.value = file.readFloat(); key.time = file.readFloat();
    key.tension = file.readFloat(); key.continuity = file.readFloat(); key.bias = file.readFloat();
    for (float& number : key.curve) number = file.readFloat();
    return key;
}
void readKeyInto(void*, NodeFile* file, AnimationTrack* track) {
    ExeFrame frame(48); // B8A0A0: ten words for the key and two saved registers before the file reads
    track->keys.append(readKey(*file));
}
s32 trackNumber(const String& name) {
    static constexpr const char* names[kTrackCount] = {"Position.X", "Position.Y", "Position.Z", "Rotation.H", "Rotation.P", "Rotation.B", "Scale.X", "Scale.Y", "Scale.Z", "ZoomFactor", "Dissolve"};
    for (s32 i = 0; i < kTrackCount; ++i) if (sameName(name, names[i])) return i;
    return -1;
}
void readTrack(void*, NodeFile* file, AnimationGroup* group) {
    auto* track = static_cast<AnimationTrack*>(allocate(sizeof(AnimationTrack)));
    track->table = ::game::exe::vtable::ReadTrackTable;
    track->users = 1;
    track->name.construct();
    track->unused = 0;
    track->keys = {};
    file->readText(track->name);
    track->before = file->readNumber();
    track->after = file->readNumber();
    while (file->hasMore()) {
        FilePartReader part(*file);
        if (part->isNamed("AnimationKey")) track->keys.append(readKey(*part));
        else part->skip();
    }
    const s32 number = trackNumber(track->name);
    if (number >= 0 && track->keys.count > 0) publishTrack(group, number, track);
    else callVirtual(track, 1, {1});                                      // without keys or of unknown name: the game keeps it nowhere and never frees it
}
void readAnimation(AnimationItem* self, NodeFile* file) {                 // a group name, then the tracks of that group, then the next name
    AnimationGroup* group = nullptr;
    while (file->hasMore()) {
        FilePartReader part(*file);
        if (part->isNamed("AnimationGroupName")) {
            OwnedString name;
            part->readText(name);
            group = constructGroup(static_cast<AnimationGroup*>(allocate(sizeof(AnimationGroup))), &name);
            Ref<AnimationGroup> place;
            setRef(place, group);
            self->groups.append(place);
        } else if (group && part->isNamed("ChannelAnimation")) readTrack(self, &*part, group);
        else part->skip();
    }
}
ResourceItem* readAnimationItem(void*, NodeFile* file) {
    auto* item = static_cast<AnimationItem*>(allocate(sizeof(AnimationItem)));
    call(::game::exe::fn::physics::startResource, item);
    item->table = ::game::exe::vtable::DestroyAnimationItemTable;
    item->groups = {};
    readAnimation(item, file);
    return item;
}
struct BoneItem : ResourceItem { String name; float numbers[7]; };        // rest place and angles of a bone, and its length
static_assert(sizeof(BoneItem) == 0x2C);
void readBone(BoneItem* self, NodeFile* file) {
    ExeFrame frame(72); // B8AF30: the file reader passes its byte count to the stream by address
    file->readText(self->name);
    float numbers[7];
    for (float& number : numbers) number = file->readFloat();
    std::copy_n(numbers, 7, self->numbers);
}
ResourceItem* readBoneItem(void*, NodeFile* file) {
    ExeFrame frame(20);
    auto* item = static_cast<BoneItem*>(allocate(sizeof(BoneItem)));
    call(::game::exe::fn::physics::startResource, item);
    item->table = ::game::exe::vtable::ReadBoneItemTable;
    item->name.construct();
    callVirtual(item, 8, {file});
    return item;
}
void destroyBone(BoneItem* self) {
    self->name.destroy();
    call(::game::exe::fn::physics::endResource, self);
}
struct TrackItem : ResourceItem { Array<Ref<void>> tracks; };
void registerNames(TrackItem* self, void* registry) { for (Ref<void>& track : self->tracks) call(::game::exe::fn::scene::registerName, registry, {call(::game::exe::fn::scene::trackName, track)}); }

x32::Rep rows[] = {
    {0xB76CE0, "scene_animation", "sampleTrack", GAME_MEMBER(sampleTrack)},
    {0xB77220, "scene_animation", "samplePose", GAME_MEMBER(samplePose)},
    {0xB77360, "scene_animation", "nodeMatrix", GAME_MEMBER(nodeMatrix)},
    {0xB77430, "scene_animation", "nodeNumber", GAME_MEMBER(nodeNumber)},
    {0xB778C0, "scene_animation", "includeLength", GAME_MEMBER(includeLength)},
    {0xB77990, "scene_animation", "tellLengths", GAME_MEMBER(tellLengths)},
    {0xB76570, "scene_animation", "setAngles", GAME_MEMBER(setAngles)},
    {0xB780D0, "scene_animation", "destroyAnimator", GAME_MEMBER(destroyAnimator)},
    {0xB75E90, "scene_animation", "packedMatrix", GAME_MEMBER(packedMatrix)},
    {0xB75ED0, "scene_animation", "packedNumber", GAME_MEMBER(packedNumber)},
    {0xB75EE0, "scene_animation", "packedTellLengths", GAME_MEMBER(packedTellLengths)},
    {0xB78C40, "scene_animation", "constructGroup", GAME_MEMBER(constructGroup)},
    {0xB78530, "scene_animation", "destroyGroup", GAME_MEMBER(destroyGroup)},
    {0xB8A7D0, "scene_animation", "destroyTrack", GAME_MEMBER(destroyTrack)},
    {0xB8A680, "scene_animation", "destroyAnimationItem", GAME_MEMBER(destroyAnimationItem)},
    {0xB76680, "scene_animation", "reserveKeys", GAME_MEMBER(reserveKeys)},
    {0xB8A3C0, "scene_animation", "resizeKeys", GAME_MEMBER(resizeKeys)},
    {0xB77870, "scene_animation", "appendKey", GAME_MEMBER(appendKey)},
    {0xB771C0, "scene_animation", "publishTrack", GAME_MEMBER(publishTrack)},
    {0xB8A0A0, "scene_animation", "readKey", GAME_MEMBER(readKeyInto)},
    {0xB8AAD0, "scene_animation", "readTrack", GAME_MEMBER(readTrack)},
    {0xB8AD80, "scene_animation", "readAnimation", GAME_MEMBER(readAnimation)},
    {0xB8A910, "scene_animation", "readAnimationItem", GAME_MEMBER(readAnimationItem)},
    {0xB8A990, "scene_animation", "readBoneItem", GAME_MEMBER(readBoneItem)},
    {0xB8AF30, "scene_animation", "readBone", GAME_MEMBER(readBone)},
    {0xB8A8A0, "scene_animation", "destroyBone", GAME_MEMBER(destroyBone)},
    {0xB8A330, "scene_animation", "registerNames", GAME_MEMBER(registerNames)},
};
extern "C" const x32::Fn k3a_00B8A330 = GAME_MEMBER(registerNames); extern "C" void k3_00B8A330(x32::Cpu& c) { k3a_00B8A330(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
