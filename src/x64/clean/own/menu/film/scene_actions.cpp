// scene_actions.cpp - the lines of a cut scene: how each class is made and what it does to the object of its track.
// Guns, torpedoes, depth charges and planes that fire: weapons/parts/movie.cpp. A line is made by 45DE50, which knows the classes by the names of the scene file.
#include "own/menu/film/scene.h"
#include "own/shared/exe_fields.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu::scene {
namespace {
constexpr char kModule[] = "menu_scene_actions";
constexpr s32 kUnit = 5, kShip = 6;                                       // for isKindOf
constexpr u32 kHudBinoculars = 132, kHudBlackBars = 160, kHudNarrative = 164;                                                    // places in the view: its screens

// ---- making. Key and Action begin alike: a time and a name
struct Timed { float time; String name; };
Timed* constructTimed(Timed* item, float time) {
    item->time = time;
    item->name.construct();
    return item;
}
Action* constructAction(Action* action, float time) {
    constructTimed(reinterpret_cast<Timed*>(&action->time), time);
    action->table = exe::var::rdata::movieActionVtable;
    action->other.address = 0;
    action->otherName.construct();
    action->number = action->yaw = action->pitch = 0;
    action->word.construct();
    action->offsetX = action->offsetY = action->offsetZ = 0;
    return action;
}
template <s32 KIND, u32 TABLE> Action* newAction(Action* action, float time) {
    constructAction(action, time);
    action->kind = KIND;
    action->table = TABLE;
    if constexpr (KIND == 20) action->effect.address = 0;                 // ParticleEffect
    return action;
}
Key* constructKey(Key* key, float time) {                                 // place and speeds are left as the memory was
    constructTimed(reinterpret_cast<Timed*>(key), time);
    key->unknown18 = 0;
    key->kind = 1;
    return key;
}
Key* constructKeyAt(Key* key, float x, float y, float z, float time) {
    constexpr float kSlope = 50.0f;                                       // ? both speeds are the place, less 50 to the side and to the front
    constructKey(key, time);
    key->place = {x, y, z};
    key->arriving = key->leaving = {x - kSlope, y, z - kSlope};
    return key;
}
Key* constructWholeKey(Key* key, float x, float y, float z, float time, float arrivingX, float arrivingY, float arrivingZ, float leavingX, float leavingY, float leavingZ,
                       s32 kind, float unknown18, String name) {
    constructTimed(reinterpret_cast<Timed*>(key), time);
    key->place = {x, y, z};
    key->arriving = {arrivingX, arrivingY, arrivingZ};
    key->leaving = {leavingX, leavingY, leavingZ};
    key->kind = kind;
    key->name.assign(name);
    key->unknown18 = unknown18;
    name.destroy();                                                       // a string that is passed by value belongs to the function
    return key;
}

// ---- tracks: an object rides on the object of another track, or gets off
void setParent(const Action* action, const Actor* who) {
    Scene* scene = runningScene();
    const auto trackOf = [scene](const Actor* actor) { return call<Track*>(exe::fn::planes::BSP_EngineMovie_FindTrackByEntity, scene, {actor}); };
    Track *track = trackOf(who), *parent = trackOf(action->other.get());
    if (!track || !parent) return;
    const Vec3 offset = action->offset();
    call(exe::fn::other::BSP_MovieTrack_SetParent, track, {action->number, parent, &offset, scene->time});
}
void leaveParent(const Action* action, const Actor* who) {
    Scene* scene = runningScene();
    if (Track* track = call<Track*>(exe::fn::planes::BSP_EngineMovie_FindTrackByEntity, scene, {who})) call(exe::fn::other::BSP_MovieTrack_Unparent, track, {action->number, scene->time});
}

// ---- units
void setTarget(const Action* action, const Actor* who) {
    const Actor* target = action->other.get();
    if (!target) return;
    struct OrderTarget { u8 isUnit, isPlace; u16 id; Ref<const Actor> unit; Vec3 place; float radius; };
    const OrderTarget order{1, 0, target->id, {addressOf(target)}, global<Vec3>(exe::var::nowhere), 0};
    call(exe::fn::unit::orderGiven, who, {who->isKindOf(kShip) ? exe::var::attackMoveOrder : exe::var::orders, &order, 1});      // orders + 0 = "set target"
}
void failEngine(const Action*, const Actor* unit) {
    const OwnedString effect("explosion_delayed");
    callVirtual(unit, 101, {&effect, 0});
}
void dropBombs(const Action*, const Actor* plane) {
    struct Step { u8 mayRelease, unknown1[7]; };                          // the game keeps the last two steps of a plane and swaps them
    if (field<Step[2]>(plane, 0x9C0)[global<u16>(exe::var::pictureParity) & 1].mayRelease) call(exe::fn::planes::releaseOrdnance, plane);
}
struct Submarine { GAP(00, 1235); u8 periscopeIsOut; }; AT_OFFSET(Submarine, periscopeIsOut, 0x1235);
struct Plane { GAP(00, 96A); u8 hasTrails; }; AT_OFFSET(Plane, hasTrails, 0x96A);
struct Ship { GAP(00, 748); u8 steersForPoints; }; AT_OFFSET(Ship, steersForPoints, 0x748);
void raisePeriscope(const Action* action, Actor* submarine) { field<u8>(submarine, offsetof(Submarine, periscopeIsOut)) = action->says("Out"); }
void stayPut(const Action* action, Actor* who) { who->staysPut = action->says("Stay"); }
void moveGear(const Action* action, const Actor* plane) {
    const auto set = [plane](s32 mode, s32 byHand) { call(exe::fn::plane::setGearMode, plane, {mode, byHand}); };
    if (action->says("Auto")) set(0, 0);
    else if (action->says("Down")) set(1, 1);
    else if (action->says("Up")) set(2, 1);
}
void climb(const Action* action, Actor* plane) { plane->climbAngle = action->number; }
void trailFromWings(const Action* action, Actor* plane) { field<u8>(plane, offsetof(Plane, hasTrails)) = action->says("On"); }
void moveToPoints(const Action* action, Actor* ship) { field<u8>(ship, offsetof(Ship, steersForPoints)) = action->says("Enable"); }                       // it looks at the next point of its path, not along it
void hide(const Action* action, Actor* who) { if (who->isKindOf(kUnit)) who->isHidden = action->says("Hide"); }

// ---- the picture
void shakeCamera(const Action* action, const Actor*) {
    const bool both = action->says("CameraAndLookAt"), place = both || action->says("CameraPos"), look = both || action->says("LookAtPos");
    Scene* scene = runningScene();
    if (!scene) return;
    Track* camera = call<Track*>(exe::fn::planes::BSP_EngineMovie_FindCameraTrack, scene);
    if (!camera) return;
    const float seconds = action->number > 0 ? action->number : 0.0f;
    const Vec3 strength = action->offset();
    const auto shake = [&](s32 ofPlace) { call(exe::fn::camera::BSP_MovieCameraTrack_AddShake, camera, {action->time, strength.x, strength.y, strength.z, seconds, ofPlace}); };
    if (place) shake(1);
    if (look) shake(0);
}
void nothing(u32) {}                                                      // FOV, FOVNow and ForceArtilleryAngle: the scene file knows the lines, the game does nothing

void lookThrough(const Action* action, const Actor*) {                    // binoculars or a periscope around the picture
    struct Binoculars { u8 unknown00[0x20]; Ref<Widget> glasses; u8 unknown24[0x48]; Ref<Widget> frame, periscope; };
    AT_OFFSET(Binoculars, frame, 0x6C);
    const Binoculars* s = hudScreen<Binoculars>(kHudBinoculars);
    if (!s->glasses || !s->periscope) return;                             // the page is not loaded
    if (action->says("Binocular")) {
        show(s->frame, true);
        show(s->glasses, true);
        show(s->periscope, false);
    } else if (action->says("Periscope")) {
        show(s->frame, true);
        show(s->periscope, true);
        show(s->glasses, false);
    } else if (action->says("OFF")) {                                     // the frame stays
        show(s->glasses, false);
        show(s->periscope, false);
    }
}
void blackBars(const Action* action, const Actor*) {
    call(action->says("Enable") ? exe::fn::hudEngineMovieScreen::showBlackBars : exe::fn::hudEngineMovieScreen::hideBlackBars, hudScreen(kHudBlackBars));
}
void blackOut(const Action* action, const Actor*) {
    const OwnedString noText;
    call(exe::fn::hudNarrativeScreen::armBlackoutFade, hudScreen(kHudNarrative), {action->number, action->yaw, &noText});
}

// ---- an effect at the object. number = how old the effect already is when it appears: it is run ahead in steps
void startEffect(Action* action, const Actor* who) {
    constexpr float kLongestStep = 0.2f;
    constexpr float kNoTurn[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    const void* node = callVirtual<void*>(who, 6);
    refreshPlace(who);
    Ref<void> kind;
    callRegisters(exe::fn::other::BSP_EffectHandle_AcquireByName, &kind, &action->word, {1});
    Counted<CountedObject> made;
    made.address = 0;
    alignas(16) float turn[4][4];
    std::memcpy(turn, kNoTurn, sizeof turn);
    callRegisters(exe::fn::effect::startOnNode, &made, node, {kind.get(), turn, 1, 0, 0});                                       // the kind goes over to the function
    auto* effect = reinterpret_cast<LiveEffect*>(made.get());
    made.set(nullptr);                                                    // the list of all live effects holds it from here on
    effect->startedHere = 0;
    for (float ahead = action->number; ahead > 0; ahead -= kLongestStep) {
        const u32 camera = ofGame<u32>(offsetof(exe_fields::Game, sceneCamera));
        callRegisters(exe::fn::other::BSP_Effect_UpdateChildren, effect, camera, {std::min(ahead, kLongestStep), camera});
    }
    setRef(action->effect, effect);
}
void endEffect(Action* action) {
    if (action->effect) call(exe::fn::other::BSP_WreckEffectItem_ClearOwnedReferences, action->effect.get());
    action->effect.address = 0;
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::other::BSP_MovieTimedItem_Construct, constructTimed),
    MENU_ROW(exe::fn::other::BSP_MovieTimedFlag_Construct, constructKey),
    MENU_ROW(exe::fn::menu::MovieTimedBox_Construct, constructKeyAt),
    MENU_ROW(exe::fn::menu::MovieTimedRecord_Construct, constructWholeKey),
    MENU_ROW(exe::fn::movie::newAction, constructAction),
    {EXE_ROW(fn::menu::MovieAction_SetTarget_Construct), kModule, "newSetTarget", GAME_MEMBER((newAction<0, 0xCE54A4>))},
    {EXE_ROW(fn::menu::MovieAction_SetParent_Construct), kModule, "newSetParent", GAME_MEMBER((newAction<1, 0xCE54AC>))},
    {EXE_ROW(fn::menu::MovieAction_EngineFailure_Construct), kModule, "newEngineFailure", GAME_MEMBER((newAction<2, 0xCE54BC>))},
    {EXE_ROW(fn::menu::MovieAction_ForceRelease_Construct), kModule, "newDropBombs", GAME_MEMBER((newAction<3, 0xCE54D8>))},
    {EXE_ROW(fn::menu::MovieAction_UnParent_Construct), kModule, "newLeaveParent", GAME_MEMBER((newAction<5, 0xCE54B4>))},
    {EXE_ROW(fn::menu::MovieAction_TogglePeriscope_Construct), kModule, "newPeriscope", GAME_MEMBER((newAction<8, 0xCE54F0>))},
    {EXE_ROW(fn::menu::MovieAction_SetDepth_Construct), kModule, "newSetDepth", GAME_MEMBER((newAction<16, 0xCE5530>))},
    {EXE_ROW(fn::other::BSP_MovieAction_FOV_Construct), kModule, "newFieldOfView", GAME_MEMBER((newAction<18, 0xCE5540>))},
    {EXE_ROW(fn::menu::MovieAction_BlackOut_Construct), kModule, "newBlackOut", GAME_MEMBER((newAction<19, 0xCE5550>))},
    {EXE_ROW(fn::effects::MovieAction_ParticleEffect_Construct), kModule, "newEffect", GAME_MEMBER((newAction<20, 0xCE5558>))},
    {EXE_ROW(fn::menu::MovieAction_DontMove_Construct), kModule, "newStayPut", GAME_MEMBER((newAction<21, 0xCE5560>))},
    {EXE_ROW(fn::menu::MovieAction_FOVNow_Construct), kModule, "newFieldOfViewNow", GAME_MEMBER((newAction<22, 0xCE5548>))},
    {EXE_ROW(fn::menu::MovieAction_SetGear_Construct), kModule, "newSetGear", GAME_MEMBER((newAction<23, 0xCE5568>))},
    {EXE_ROW(fn::menu::MovieAction_CameraShake_Construct), kModule, "newCameraShake", GAME_MEMBER((newAction<24, 0xCE5570>))},
    {EXE_ROW(fn::menu::MovieAction_Binocular_Construct), kModule, "newBinocular", GAME_MEMBER((newAction<25, 0xCE5578>))},
    {EXE_ROW(fn::menu::MovieAction_TakeOffHack_Construct), kModule, "newClimb", GAME_MEMBER((newAction<26, 0xCE5580>))},
    {EXE_ROW(fn::effects::MovieAction_WingTipEffect_Construct), kModule, "newWingTrails", GAME_MEMBER((newAction<27, 0xCE5588>))},
    {EXE_ROW(fn::menu::MovieAction_MoveToPoint_Construct), kModule, "newMoveToPoints", GAME_MEMBER((newAction<28, 0xCE5590>))},
    {EXE_ROW(fn::menu::MovieAction_WideBlackBars_Construct), kModule, "newBlackBars", GAME_MEMBER((newAction<29, 0xCE5598>))},
    MENU_ROW(exe::fn::menu::MovieAction_SetParent_Run, setParent),
    MENU_ROW(exe::fn::menu::MovieAction_UnParent_Run, leaveParent),
    MENU_ROW(exe::fn::menu::MovieAction_SetTarget_Run, setTarget),
    MENU_ROW(exe::fn::menu::MovieAction_EngineFailure_Run, failEngine),
    MENU_ROW(exe::fn::menu::MovieAction_ForceRelease_Run, dropBombs),
    MENU_ROW(exe::fn::menu::MovieAction_TogglePeriscope_Run, raisePeriscope),
    MENU_ROW(exe::fn::menu::MovieAction_DontMove_Run, stayPut),
    MENU_ROW(exe::fn::menu::MovieAction_SetGear_Run, moveGear),
    MENU_ROW(exe::fn::menu::MovieAction_TakeOffHack_Run, climb),
    MENU_ROW(exe::fn::effects::MovieAction_WingTipEffect_Run, trailFromWings),
    MENU_ROW(exe::fn::menu::MovieAction_MoveToPoint_Run, moveToPoints),
    MENU_ROW(exe::fn::menu::MovieAction_HideEntity_Run, hide),
    MENU_ROW(exe::fn::menu::MovieAction_CameraShake_Run, shakeCamera),
    MENU_STDCALL(exe::fn::menu::MovieAction_FOV_Run, nothing),
    MENU_STDCALL(exe::fn::menu::MovieAction_FOVNow_Run, nothing),
    MENU_STDCALL(exe::fn::weapons::MovieAction_ForceArtilleryAngle_Run, nothing),
    MENU_ROW(exe::fn::menu::MovieAction_Binocular_Run, lookThrough),
    MENU_ROW(exe::fn::menu::MovieAction_WideBlackBars_Run, blackBars),
    MENU_ROW(exe::fn::menu::MovieAction_BlackOut_Run, blackOut),
    MENU_ROW(exe::fn::effects::BSP_MovieAction_ParticleEffect_Run, startEffect),
    MENU_ROW(exe::fn::effects::MovieAction_ParticleEffect_Stop, endEffect),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu::scene
extern "C" const x32::Fn k3a_00465850 = game::entryOf<x32::CC_THISCALL, &::menu::scene::constructTimed>(); extern "C" void k3_00465850(x32::Cpu& c) { k3a_00465850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004658D0 = game::entryOf<x32::CC_THISCALL, &::menu::scene::constructKey>(); extern "C" void k3_004658D0(x32::Cpu& c) { k3a_004658D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00465B60 = game::entryOf<x32::CC_THISCALL, &::menu::scene::constructAction>(); extern "C" void k3_00465B60(x32::Cpu& c) { k3a_00465B60(c); }   // K3 direct target
