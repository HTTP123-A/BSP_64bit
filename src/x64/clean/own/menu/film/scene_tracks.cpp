// scene_tracks.cpp - a cut scene and its tracks: made, started, wound back, taken down; the lines of a track act when their time has come.
#include "own/menu/film/scene.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/shared/vectors.h"
#include "own/shared/working_precision.h"

namespace game { template <> struct Element<menu::scene::Key> { static void end(menu::scene::Key& key) { key.name.destroy(); } }; }

namespace menu::scene {
namespace {
constexpr char kModule[] = "menu_scene_tracks";
constexpr u32 kHudBlackBars = 160, kHudNarrative = 164;                   // places in the view: its screens

// ---- the lines of a track
void runDueActions(Track* track, float now) {
    Cursor<Ref<Action>>& next = track->nextAction;
    while (next.node.address != track->actions.head.address && now > next.node->value->time) {
        const Actor* actor = track->actor.get();
        if (actor && !actor->isRemoved && !actor->isDead) callVirtual(next.node->value.get(), kAct, {actor});                 // the line of an object that is gone is left out
        next.node = next.node->next;
    }
}
template <class F> void forActions(Track* track, F each) {                // with the cursor of the track, as the game walks
    auto& at = track->actionAt;
    setRef(at.list, &track->actions);
    for (at.node = track->actions.head->next; at.node.address != track->actions.head.address; at.node = at.node->next) each(at.node->value.get());
}
void stopActions(Track* track) { forActions(track, [](Action* action) { callVirtual(action, kStop); }); }
void rewindTrack(Track* track) {
    setRef(track->nextAction.list, &track->actions);
    track->nextAction.node = track->actions.head->next;
    callVirtual(track, kStopActions);
    track->riding = kOwnPath;
}
// The list stays in the order of time; of lines with the same time the new one comes last
void insertAction(Track* track, Ref<Action> action) {
    auto& all = track->actions;
    const auto first = all.head->next;
    if (first.address == all.head.address || first->value->time > action->time) {
        all.insert(first.get(), action);
        return;
    }
    Cursor<Ref<Action>> before;
    call(exe::fn::other::BSP_EntityTrack_FindActionBefore, track, {&before, action->time});
    all.insert(before.node->next.get(), action);
    callVirtual(track, kRewind);
}

// ---- a track rides on another one (458D50 lets it get on). The change takes some seconds: a path of two keys leads over to the parent or away from it
Vec3 placeOnPath(Track* track, float time) {
    Vec3 room;
    return *call<const Vec3*>(exe::fn::other::BSP_EntityTrack_EvalPosition, track, {&room, time, 1});
}
constexpr float kMoment = 0.2f, kSpeedPerStep = 200.0f;                   // ? the speed at a key: the way of the last 0.2 s times 200, backwards
Vec3 speedAt(const Key& key, Vec3 aMomentAgo) { return (aMomentAgo - key.place) * kSpeedPerStep; }

void leaveParent(Track* track, float seconds, float now) {                // the parent stays noted: a second call does the same again
    const WorkingPrecision kept;
    if (!track->parent) return;
    callVirtual(track->actor.get(), 43, {0});                             // the object itself is no part of the other one any more
    track->riding = kOwnPath;                                             // so that the places below are those of its own path
    track->changeFrom.place = placeOnPath(track->parent.get(), now) + track->offset;
    track->changeFrom.time = now;
    track->changeFrom.arriving = track->changeFrom.leaving = speedAt(track->changeFrom, placeOnPath(track->parent.get(), now - kMoment));                                      // ? without the offset

    const double end = kept(static_cast<double>(seconds) + now);
    track->changeTo.place = placeOnPath(track, static_cast<float>(end));
    track->changeTo.time = static_cast<float>(end);
    track->changeTo.arriving = track->changeTo.leaving = speedAt(track->changeTo, placeOnPath(track, static_cast<float>(kept(end - kMoment))));

    track->changeSeconds = seconds;
    track->offset = {};
    track->riding = kGettingOff;
}

// ---- making and taking down
Track* constructTrack(Track* track) {
    track->table = exe::vtable::FilmTrack;
    track->keys.construct();
    track->keyAt = {};
    track->actions.construct();
    track->actionAt = {};
    track->actorName.construct();
    for (Key* key : {&track->changeFrom, &track->changeTo}) call(exe::fn::other::BSP_MovieTimedFlag_Construct, key, {0.0f});
    setRef(track->nextAction.list, &track->actions);
    track->nextAction.node = track->actions.head;                         // the end: nothing is due before the first rewind
    track->riding = kOwnPath;
    track->roll = 0;
    for (Vec3& direction : track->directions) direction = {};
    return track;
}
CameraTrack* constructCameraTrack(CameraTrack* track) {
    constructTrack(track);
    track->table = exe::vtable::FilmCameraTrack;
    track->placeShakes.construct();
    track->lookShakes.construct();
    track->unknown1D4 = 0;
    return track;
}
void destroyTrack(Track* track) {
    track->table = exe::vtable::FilmTrack;
    track->keys.clear();
    forActions(track, [](Action* action) {
        if (!action) return;
        call(exe::fn::other::BSP_MovieAction_DestructBase, action);
        release(action);
    });
    track->actions.clear();
    track->changeTo.name.destroy();
    track->changeFrom.name.destroy();
    track->actorName.destroy();
    track->actions.destroy();
    track->keys.destroy();
}
void updateCameraTrack(CameraTrack* track, float now) {
    call(exe::fn::other::BSP_MovieEntityTrack_Update, track, {now});
    call(exe::fn::camera::BSP_CameraTrack_UpdateShakes, track);
}
String* copyActorName(const Track* track, String* to) {
    to->construct(track->actorName);
    return to;
}
void setActorName(Track* track, String name) {
    track->actorName.assign(name);
    name.destroy();                                                       // a string that is passed by value belongs to the function
}

// ---- the scene. The number of tracks is asked again at every step: a line may end the scene
template <class F> void forTracks(const Scene* scene, F each) { for (s32 i = 0; i < scene->tracks.size(); ++i) each(scene->tracks[i].get()); }
Track* createTrack(String name) {
    const bool isCamera = sameName(OwnedString(kCameraName), name);
    Track* track = isCamera ? constructCameraTrack(static_cast<CameraTrack*>(allocate(sizeof(CameraTrack)))) : constructTrack(static_cast<Track*>(allocate(sizeof(Track))));
    name.destroy();
    return track;
}
Track* trackOf(const Scene* scene, const Actor* actor) {
    for (const Ref<Track>& track : scene->tracks) if (track->actor.get() == actor) return track.get();
    return nullptr;
}
Track* cameraTrack(const Scene* scene) {
    for (const Ref<Track>& track : scene->tracks) {
        OwnedString name;
        if (sameName(*copyActorName(track.get(), &name), kCameraName)) return track.get();
    }
    return nullptr;
}
void updateTracks(const Scene* scene) { forTracks(scene, [scene](Track* track) { callVirtual(track, kUpdate, {scene->time}); }); }
void rewindScene(Scene* scene) {
    forTracks(scene, [](Track* track) { callVirtual(track, kRewind); });
    scene->time = 0;
    std::memset(scene->unknown08, 0, sizeof scene->unknown08);
    updateTracks(scene);
}
void startScene(Scene* scene) {                                           // picture and sound come out of the black, bars above and below
    scene->state = 1;
    setCinematic(false, false, true);
    void* narrative = hudScreen<void>(kHudNarrative);
    {
        const OwnedString noText;
        call(exe::fn::hudNarrativeScreen::armBlackoutFade, narrative, {0.99f, -0.01f, &noText});
    }
    {
        const OwnedString noText;
        call(exe::fn::sound::BSP_VoiceManager_BeginSoundFade, narrative, {1.0f, 1.0f, &noText});
    }
    call(exe::fn::planes::BSP_HudEngineMovieScreen_ShowBlackBarsImmediate, hudScreen(kHudBlackBars));
}
void clearScene(Scene* scene) {                                           // ready for another scene file
    forTracks(scene, [](Track* track) {
        if (!track) return;
        destroyTrack(track);                                              // of a camera, too: the game loses the two lists of its shakes here
        release(track);
    });
    scene->tracks.last = scene->tracks.first;
    scene->speed = 1.0f;
    scene->time = 0.5f;
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::menu::MovieTrack_RunDueActions, runDueActions),
    MENU_ROW(exe::fn::menu::MovieTrack_StopActions, stopActions),
    MENU_ROW(exe::fn::menu::MovieTrack_Rewind, rewindTrack),
    MENU_ROW(exe::fn::other::BSP_MovieTrack_InsertActionSorted, insertAction),
    MENU_ROW(exe::fn::other::BSP_MovieTrack_Unparent, leaveParent),
    MENU_ROW(exe::fn::other::BSP_MovieEntityTrack_Construct, constructTrack),
    MENU_ROW(exe::fn::other::BSP_MovieEntityTrack_Destroy, destroyTrack),
    MENU_ROW(exe::fn::camera::BSP_MovieCameraTrack_Construct, constructCameraTrack),
    MENU_ROW(exe::fn::camera::BSP_MovieCameraTrack_Update, updateCameraTrack),
    MENU_ROW(exe::fn::other::BSP_MovieTrack_CopyName, copyActorName),
    MENU_ROW(exe::fn::other::BSP_MovieTrack_SetEntityPath, setActorName),
    MENU_STDCALL(exe::fn::planes::BSP_EngineMovie_CreateTrack, createTrack),
    MENU_ROW(exe::fn::planes::BSP_EngineMovie_FindTrackByEntity, trackOf),
    MENU_ROW(exe::fn::planes::BSP_EngineMovie_FindCameraTrack, cameraTrack),
    MENU_ROW(exe::fn::planes::BSP_EngineMovie_UpdateTracks, updateTracks),
    MENU_ROW(exe::fn::planes::BSP_EngineMovie_Rewind, rewindScene),
    MENU_ROW(exe::fn::planes::BSP_EngineMovie_Start, startScene),
    MENU_ROW(exe::fn::planes::BSP_EngineMovie_Reset, clearScene),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu::scene
extern "C" const x32::Fn k3a_0045A210 = game::entryOf<x32::CC_THISCALL, &::menu::scene::insertAction>(); extern "C" void k3_0045A210(x32::Cpu& c) { k3a_0045A210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00458A70 = game::entryOf<x32::CC_THISCALL, &::menu::scene::leaveParent>(); extern "C" void k3_00458A70(x32::Cpu& c) { k3a_00458A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045B100 = game::entryOf<x32::CC_THISCALL, &::menu::scene::constructTrack>(); extern "C" void k3_0045B100(x32::Cpu& c) { k3a_0045B100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045B220 = game::entryOf<x32::CC_THISCALL, &::menu::scene::destroyTrack>(); extern "C" void k3_0045B220(x32::Cpu& c) { k3a_0045B220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045BD00 = game::entryOf<x32::CC_THISCALL, &::menu::scene::constructCameraTrack>(); extern "C" void k3_0045BD00(x32::Cpu& c) { k3a_0045BD00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045D840 = game::entryOf<x32::CC_THISCALL, &::menu::scene::copyActorName>(); extern "C" void k3_0045D840(x32::Cpu& c) { k3a_0045D840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045C690 = game::entryOf<x32::CC_THISCALL, &::menu::scene::trackOf>(); extern "C" void k3_0045C690(x32::Cpu& c) { k3a_0045C690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045DCA0 = game::entryOf<x32::CC_THISCALL, &::menu::scene::cameraTrack>(); extern "C" void k3_0045DCA0(x32::Cpu& c) { k3a_0045DCA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045C560 = game::entryOf<x32::CC_THISCALL, &::menu::scene::updateTracks>(); extern "C" void k3_0045C560(x32::Cpu& c) { k3a_0045C560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045DB40 = game::entryOf<x32::CC_THISCALL, &::menu::scene::startScene>(); extern "C" void k3_0045DB40(x32::Cpu& c) { k3a_0045DB40(c); }   // K3 direct target
