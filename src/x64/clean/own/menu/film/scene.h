// scene.h - the cut scenes that run in the world itself ("engine movies"): the camera and some objects follow paths, and lines of the scene act at their time.
//
//   Scene    one cut scene: its clock and its tracks. The Game has at most one (Game +38)
//   Track    what one object does: a path of Keys and a list of Actions, both in the order of their time. CameraTrack: the same for the camera, and it can shake
//   Key      one point of a path: when, where, and how fast the object arrives and leaves
//   Action   one line that acts on the object of its track: fire, turn the gear, show an effect ... Its class table has two functions: act and stop
//
// A track may ride on another one (its parent): it then stays beside the object of that track. Getting on and off is a short path of its own between two Keys.
// The text file of a scene is read by 4602C0, the object of a track is moved by 459020 (modules/gui/movie_tracks.h); gun and torpedo lines are in weapons/parts/movie.cpp.
#pragma once
#include "own/menu/menu.h"

namespace menu::scene {
struct Key {
    float time;
    String name;                                                          // of a sound or a mark, mostly empty
    Vec3 place;
    float unknown18;
    Vec3 arriving, leaving;                                               // ? speed on both sides of the point
    s32 kind;                                                             // ? 1 = with speeds
};
AT_OFFSET(Key, place, 0xC); AT_OFFSET(Key, arriving, 0x1C); AT_OFFSET(Key, kind, 0x34); static_assert(sizeof(Key) == 0x38);

// ---- what a scene does to an object of the world
struct Actor {                                                            // any object of the world; the words behind +150 belong to its kind
    u32 table;
    GAP(04, 44);
    Ref<Actor> next, firstPart;                                           // the parts of a unit: guns, racks ...
    GAP(4C, 5D);
    u8 isDead, isRemoved;
    GAP(5F, 62);
    u8 staysPut;                                                          // the scene does not move it, it goes on by itself
    u8 unknown63;
    float climbAngle;                                                     // degrees; not 0: the nose points up by this angle whatever the path does
    u8 isHidden;
    GAP(69, C8);
    u8 worldIsFresh;
    GAP(C9, FC);
    Vec3 place;                                                           // in the world, once worldIsFresh
    GAP(108, 174);
    u16 id;
    bool isKindOf(s32 kind) const { return callVirtual<bool>(this, 23, {kind}); }
};
AT_OFFSET(Actor, firstPart, 0x48); AT_OFFSET(Actor, isDead, 0x5D); AT_OFFSET(Actor, staysPut, 0x62); AT_OFFSET(Actor, climbAngle, 0x64); AT_OFFSET(Actor, isHidden, 0x68);
AT_OFFSET(Actor, worldIsFresh, 0xC8); AT_OFFSET(Actor, place, 0xFC); AT_OFFSET(Actor, id, 0x174);

struct LiveEffect { u32 table; s32 users; u8 unknown08, startedHere; };     // ?
struct Action {
    u32 table;
    float time;
    String name;
    s32 kind;                                                             // number of its class, see the rows of scene_actions.cpp
    Ref<Actor> other;                                                     // the second object of the line, looked up by its name when the scene starts
    String otherName;
    float number, yaw, pitch;                                             // the numbers of the line. number: seconds, an angle or the number of a gun, as the class needs it
    String word;                                                          // the word of the line: "On", "Hide", "Periscope" ...
    float offsetX, offsetZ, offsetY;
    u32 unknown40;
    Ref<LiveEffect> effect;                                               // only in the class that starts one
    bool says(const char* text) const { return sameName(word, text); }
    Vec3 offset() const { return {offsetX, offsetY, offsetZ}; }
};
AT_OFFSET(Action, name, 8); AT_OFFSET(Action, other, 0x14); AT_OFFSET(Action, number, 0x20); AT_OFFSET(Action, word, 0x2C); AT_OFFSET(Action, offsetY, 0x3C); AT_OFFSET(Action, effect, 0x44);
enum ActionFunction { kAct, kStop };                                      // places in the class table

// ---- tracks
struct Shake { u8 unknown[0x70]; };                                       // one shaking of the camera (45AF70, 45ACC0)
struct Track;
enum Riding : s32 { kOwnPath = 0, kGettingOn = 1, kOnParent = 2, kGettingOff = 3 };
template <class T> struct Cursor { Ref<List<T>> list; Ref<typename List<T>::Node> node; };                                        // a place in a list, as the library of the game notes it
struct Track {
    u32 table;
    Vec3 directions[20];                                                  // the last directions, newest at the end: their mean is what the object shows
    List<Key> keys;
    Cursor<Key> keyAt;
    List<Ref<Action>> actions;
    Cursor<Ref<Action>> actionAt;                                         // used by the functions that walk over all actions
    Ref<Actor> actor;
    String actorName;
    GAP(128, 140);
    Cursor<Ref<Action>> nextAction;                                       // the first one whose time has not come yet
    float roll;
    s32 riding;                                                           // Riding
    float changeSeconds;                                                  // how long getting on or off takes
    Ref<Track> parent;
    Key changeFrom, changeTo;                                             // the short path of getting on or off
    Vec3 offset;                                                          // where it rides, from the object of the parent
};
AT_OFFSET(Track, keys, 0xF4); AT_OFFSET(Track, actions, 0x108); AT_OFFSET(Track, actionAt, 0x114); AT_OFFSET(Track, actor, 0x11C); AT_OFFSET(Track, nextAction, 0x140); AT_OFFSET(Track, riding, 0x14C);
AT_OFFSET(Track, parent, 0x154); AT_OFFSET(Track, changeFrom, 0x158); AT_OFFSET(Track, changeTo, 0x190); AT_OFFSET(Track, offset, 0x1C8); static_assert(sizeof(Track) == 0x1D4);
struct CameraTrack : Track {
    u32 unknown1D4, unknown1D8;
    List<Shake> placeShakes, lookShakes;                                  // ? which is which
};
AT_OFFSET(CameraTrack, placeShakes, 0x1DC); static_assert(sizeof(CameraTrack) == 0x1F4);
enum TrackFunction { kStopActions = 1, kRewind = 2, kUpdate = 3 };        // places in the class table
constexpr char kCameraName[] = "CameraPosition 01";                       // the track with this name moves the camera

struct Scene {
    float speed, time;
    u32 unknown08[20];
    u32 unknown58, unknown5C;
    s32 state;                                                            // 1 = runs
    Vector<Ref<Track>> tracks;
};
AT_OFFSET(Scene, state, 0x60); AT_OFFSET(Scene, tracks, 0x64);
inline Scene* runningScene() { return ofGame<Ref<Scene>>(0x38).get(); }

inline void refreshPlace(const Actor* actor) { if (!actor->worldIsFresh) call(exe::fn::entity::refreshWorld, actor); }
}  // namespace menu::scene
