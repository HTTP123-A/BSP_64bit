// lightning.cpp - thunderstorms: a storm shows one of seven ready-made models of a flash now and then, with a light that flickers (Storm);
// a LightningModel makes its flashes itself: short branches that go on from each other, and a bolt down to the horizon below them.
#include "own/shared/mission_end.h"
#include "effect_parts.h"
#include <utility>
#include "own/shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../../../renderer/src/host_dx11/weather_fx_packet.h"   // V4 (22/12): the flash for the renderer (weatherfx::g_flash), thunder delay
namespace ultra { int IniInt(const char*, const char*, int); }

namespace effects {
namespace {
constexpr float kFarAway = 4500.0f, kNever = -1000.0f;

// ---- what flashes look like
struct Flash {                                                            // one picture: a rectangle far away that stands upright
    Vec3 direction;
    float width, height, opacity;
    float fromU, fromV, toU, toV;
    float middleU, middleV;                                               // which point of the picture lies in the direction
};
static_assert(sizeof(Flash) == 0x30);
struct FlashLife { float left, fading; };                                 // fading: how much opacity goes in a second
struct AtlasItem { u8 unknown00[0x14]; float fromU, fromV, toU, toV; };
struct BoltPicture { float middleU, middleV; String name; Ref<const AtlasItem> item; };
struct LightningLook {
    float shortestLife, longestLife, smallest, largest, widthShare;
    s32 mostBranches;
    float longestPause;
    String branchTexture;
    Ref<BoltPicture> bolts;
    s32 boltCount;
};
static_assert(sizeof(BoltPicture) == 0x14); FIELD_AT(LightningLook, bolts, 0x24);
struct FlashList {
    Array<Flash> flashes;
    Array<FlashLife> lives;
    static constexpr s32 kMost = 49;
    bool isFull() const { return flashes.count >= kMost; }
    void add(const Flash& flash, FlashLife life) {
        if (flashes.count == flashes.capacity) flashes.reserve(2 * flashes.capacity);
        flashes.append(flash);
        if (lives.count == lives.capacity) lives.reserve(2 * lives.capacity);
        lives.append(life);
    }
    void removeEnded() {
        for (s32 i = lives.count; i-- > 0;) {                             // from the end: the last one takes the free place. BC8553 / BC9200 take the old numbers upwards and drop living ones
            if (!(lives[i].left <= 0.0f)) continue;
            lives.removeUnordered(i);
            flashes.removeUnordered(i);
        }
    }
    void destroy() { release(lives.items.get()); release(flashes.items.get()); }
};
struct LightningModel : SceneNode {
    u8 unknown14C[0x38];
    Ref<const LightningLook> look;
    FlashList branches, bolts;
    float pause;
};
FIELD_AT(LightningModel, branches, 0x188); FIELD_AT(LightningModel, bolts, 0x1A0); FIELD_AT(LightningModel, pause, 0x1B8);

// ---- making flashes
bool flipACoin() { return static_cast<s32>(randomBetween(0.0f, 1.0f)) != 0; }                                                 // sic: hardly ever true, only for exactly 1
Vec3 unitOrNothing(Vec3 v) { const float size = length(v); return size > 0.0f ? v * (1.0f / size) : Vec3{0, 0, 0}; }
Vec3 turned(Vec3 v, float pitch, float heading) {                         // first about X, then about Y
    const float s = std::sin(pitch), c = std::cos(pitch), sh = std::sin(heading), ch = std::cos(heading);
    const Vec3 w{v.x, v.y * c - v.z * s, v.y * s + v.z * c};
    return {w.x * ch + w.z * sh, w.y, w.z * ch - w.x * sh};
}
// The bolts a model has just made, for the light on sea and sky and the thunder (stepAndDraw takes them): the largest one is the place of the strike.
struct NewStrikes { const LightningModel* model; Vec3 direction; float size; u32 count; };
NewStrikes g_struck{};
void noteBolt(const LightningModel& model, const Flash& bolt) {
    if (g_struck.model != &model) g_struck = {&model, {}, 0.0f, 0};
    ++g_struck.count;
    if (bolt.height > g_struck.size) { g_struck.size = bolt.height; g_struck.direction = bolt.direction; }
}
void addBolt(LightningModel& model, Vec3 middleOfBranches, float life) {
    constexpr float kHighest = 200.0f;
    const LightningLook& look = *model.look.get();
    Vec3 way = unitOrNothing(middleOfBranches);
    const float height = way.y * kFarAway;
    if (height > kHighest) return;
    const s32 number = static_cast<s32>(randomBetween(1.0f, static_cast<float>(look.boltCount)) - 1.0f);
    const BoltPicture& picture = look.bolts.get()[std::clamp(number, 0, std::max(look.boltCount - 1, 0))];
    const float size = randomBetween(look.smallest * 0.25f, look.largest * 0.25f), below = picture.middleV + 1.0f;
    if (height < 2.0f * below * size) way.y += below * size / kFarAway;   // else it would go through the sea
    const AtlasItem& item = *picture.item.get();
    Flash bolt{unitOrNothing(way), (item.toU - item.fromU) / (item.toV - item.fromV) * size, size, 1.0f, item.fromU, item.fromV, item.toU, item.toV, picture.middleU, picture.middleV};
    if (static_cast<s32>(randomBetween(0.0f, 1000.0f)) & 1) {
        std::swap(bolt.fromU, bolt.toU);
        bolt.middleU = 1.0f - bolt.middleU;
    }
    model.bolts.add(bolt, {life * 0.05f, life * 0.05f});
    noteBolt(model, bolt);
}
void addFlash(LightningModel& model) {
    const LightningLook& look = *model.look.get();
    Vec3 way;
    way.x = randomBetween(-1.0f, 1.0f);
    way.y = randomBetween(0.02f, 0.06f);
    way.z = randomBetween(-1.0f, 1.0f);
    way = unitOrNothing(way);
    const s32 wanted = static_cast<s32>(randomBetween(0.0f, 4.0f));
    const float headingSide = flipACoin() ? 1.0f : -1.0f, pitchSide = flipACoin() ? 1.0f : -1.0f;
    Vec3 sum{0, 0, 0};
    float shortest = 1e10f;
    s32 made = 0;
    for (s32 i = 0; i < wanted && !model.branches.isFull(); ++i, ++made) {
        const float size = randomBetween(look.smallest, look.largest);
        const float life = randomBetween(look.shortestLife, look.longestLife);
        model.branches.add({way, size * look.widthShare, size, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.5f, -0.5f}, {life, life});
        shortest = std::min(shortest, life);
        sum = sum + way;
        constexpr float kSmallTurn = 0.0349065885f;
        const float heading = randomBetween(kSmallTurn, 3.0f * kSmallTurn) * pitchSide, pitch = randomBetween(kSmallTurn, 2.0f * kSmallTurn) * headingSide;
        way = unitOrNothing(turned(way, pitch, heading));
    }
    if (made > 1 && !model.bolts.isFull()) addBolt(model, sum * (1.0f / static_cast<float>(made)), shortest);
}
void stepBranches(LightningModel* model, float seconds) {
    const LightningLook& look = *model->look.get();
    model->branches.removeEnded();
    const s32 old = model->branches.lives.count;
    if (model->pause <= 0.0f) {
        for (s32 left = static_cast<s32>(randomBetween(0.0f, static_cast<float>(look.mostBranches))); left > 0; --left) addFlash(*model);
        model->pause = randomBetween(0.0f, look.longestPause);
    }
    for (u32 i = 0; i < static_cast<u32>(old); ++i) {
        FlashLife& life = model->branches.lives[i];
        life.left -= seconds;
        model->branches.flashes[i].opacity -= life.fading * seconds;
    }
    model->pause -= seconds;
}
void stepBolts(LightningModel* model, float seconds) {
    model->bolts.removeEnded();
    auto& lives = model->bolts.lives;
    for (u32 i = 0; i < static_cast<u32>(lives.count); ++i) lives[i].left -= seconds;
}

// ---- drawing
struct FlashCorner { Vec3 place; float opacity, u, v; };
static_assert(sizeof(FlashCorner) == 0x18);
void writeFlash(FlashCorner* corner, const Flash* flash) {
    const Vec3 middle = flash->direction * kFarAway, right{flash->direction.z, 0.0f, -flash->direction.x};
    const float left = -2.0f * flash->middleU * flash->width, rightEnd = 2.0f * (1.0f - flash->middleU) * flash->width;
    const float top = -2.0f * flash->middleV * flash->height, bottom = -2.0f * (flash->middleV + 1.0f) * flash->height;
    for (int i = 0; i < 4; ++i, ++corner) {
        const bool isRight = i == 1 || i == 2, isBottom = i >= 2;
        corner->place = middle + right * (isRight ? rightEnd : left) + Vec3{0.0f, isBottom ? bottom : top, 0.0f};
        corner->opacity = flash->opacity;
        corner->u = isRight ? flash->toU : flash->fromU;
        corner->v = isBottom ? flash->toV : flash->fromV;
    }
}
struct MeshPart { u8 unknown00[0x10]; s32 corners; u32 unknown14; s32 triangles; u8 unknown1C[0x20]; Ref<void> buffer; };
FIELD_AT(MeshPart, buffer, 0x3C);
void drawFlashes(LightningModel* model, s32 partNumber, const Array<Flash>& flashes) {
    constexpr int kOpen = 4, kClose = 5;
    auto& part = *call<MeshPart*>(exe::fn::effects::part, call<void*>(exe::fn::effects::geometry, model, {0}), {partNumber});
    if (flashes.count > 0) {
        if (auto* corner = callVirtual<FlashCorner*>(part.buffer.get(), kOpen, {flashes.count * 4, 0, 0}))
            for (const Flash& flash : flashes) { writeFlash(corner, &flash); corner += 4; }
        callVirtual(part.buffer.get(), kClose);
    }
    part.triangles = flashes.count * 2;
    part.corners = flashes.count * 4;
}
void drawLightning(LightningModel* model) {
    drawFlashes(model, 0, model->branches.flashes);
    drawFlashes(model, 1, model->bolts.flashes);
}
void stepLightning(LightningModel* model, u32, float seconds) {
    stepBolts(model, seconds);
    stepBranches(model, seconds);
}
LightningModel* constructLightning(LightningModel* model) {
    const OwnedString name("Lightning");
    call(exe::fn::effects::generatedModel, model, {&name});
    model->table = exe::vtable::EffectsLightning;
    model->branches = model->bolts = {};
    return model;
}
void forgetStorm(const void* storm);
void destroyLightning(LightningModel* model) {
    forgetStorm(model);
    model->table = exe::vtable::EffectsLightning;
    model->bolts.destroy();
    model->branches.destroy();
    call(exe::fn::effects::endModel, model);
}

// ---- storms
struct StormLight : SceneNode { u8 unknown14C[0xA0]; Vec3 place; float radius; };
FIELD_AT(StormLight, place, 0x1EC); FIELD_AT(StormLight, radius, 0x1F8);
struct StormCamera : SceneNode { u8 unknown14C[0x60]; Vec3 front; };
FIELD_AT(StormCamera, front, 0x1AC);
struct Storm {
    static constexpr int kModels = 7, kUsedModels = 6, kFlashes = 6;
    float flashSeconds, longestPause;
    Ref<CountedObject> models[kModels];
    Ref<SceneNode> nodes[kModels];
    float untilFlash, sinceFlash;                                         // since: kNever while it is dark
    Ref<StormLight> light;
    u32 flashesLeft;                                                      // of this strike
    s32 shown;                                                            // number of the model
    SceneNode* node() const { return nodes[shown].get(); }
    void destroy();
    void showLight(const StormCamera& camera, Vec3 at, float brightness);
    void hide();
    void flash() { call(exe::fn::node::setVisibility, node(), {1.0f, 0}); sinceFlash = 0.0f; untilFlash = -kNever; }
};
FIELD_AT(Storm, nodes, 0x24); FIELD_AT(Storm, untilFlash, 0x40); FIELD_AT(Storm, shown, 0x50);
float& ageOfFlash() { return global<float>(::game::exe::var::ocean::lightning); }                  // the shader "3dLightning.mshd" knows it as cLifetime
void Storm::destroy() {
    ageOfFlash() = 0.0f;
    for (int i = 0; i < kModels; ++i) {
        static_cast<Counted<CountedObject>&>(models[i]).set(nullptr);
        nodes[i].address = 0;                                             // belonged to the model
    }
}
void Storm::showLight(const StormCamera& camera, Vec3 at, float brightness) {
    constexpr float kAbove = 500.0f, kReach = 20000.0f;
    void* memory = call<void*>(exe::fn::effects::newLight, 0);
    light.address = 0;
    if (!memory) return;
    const OwnedString name("dynamic_light_3Dlightning");
    setRef(light, call<StormLight*>(exe::fn::effects::lightConstruct, memory, {&name}));
    light->place = at + Vec3{0.0f, kAbove, 0.0f};
    light->radius = kReach;
    {
        const Guard guard(sceneLock());
        call(exe::fn::effects::addLight, light, {camera.root});
    }
    const float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    call(exe::fn::effects::lightColour, light, {white});
    call(exe::fn::effects::lightScale, light, {brightness});
}
void Storm::hide() {
    constexpr float kFlicker = 0.07f;
    call(exe::fn::node::setVisibility, node(), {0.0f, 0});
    untilFlash = randomBetween(0.0f, flashesLeft == 0 ? longestPause : kFlicker);
    sinceFlash = kNever;
    ageOfFlash() = 0.0f;
    if (light) call(exe::fn::effects::endNode, light);
    light.address = 0;
}
Vec3 level(Vec3 v) { return unit(Vec3{v.x, 0.0f, v.z}); }
void strike(Storm& storm, const StormCamera& camera, Vec3* sound) {       // somewhere in front of the camera
    constexpr int kSetPlace = 12;
    constexpr float kNearest = 500.0f, kFarthest = 2000.0f, kSoundNearest = 200.0f, kSoundFarthest = 1500.0f;
    storm.shown = static_cast<s32>(call(exe::fn::random::bits, 0) % Storm::kUsedModels);
    const float angle = randomBetween(-80.0f, 80.0f) * kDegree;
    const Vec3 way = unit(level(camera.front) * std::cos(angle) + level(*call<const Vec3*>(exe::fn::effects::rightOfCamera, &camera)) * std::sin(angle));
    const float distance = randomBetween(kNearest, kFarthest);
    const float soundDistance = kSoundNearest + (distance - kNearest) * (kSoundFarthest - kSoundNearest) / (kFarthest - kNearest);
    const Vec3 from = camera.world().place.v, at = from + way * distance;
    callVirtual(storm.node(), kSetPlace, {&at});
    *sound = from + way * soundDistance;
    storm.flash();
    storm.showLight(camera, at, 4.0f);
    storm.flashesLeft = static_cast<s32>(randomBetween(1.0f, 5.0f));
}
bool stepStorm(Storm* storm, StormCamera* camera, float seconds, Vec3* sound) {                                               // true: it strikes, sound = where thunder comes from
    storm->untilFlash -= seconds;
    if (storm->sinceFlash >= 0.0f) {
        storm->sinceFlash += seconds;
        ageOfFlash() = 1.0f - (Storm::kFlashes - static_cast<float>(storm->flashesLeft)) * 0.14f;
    }
    const bool strikes = storm->untilFlash <= 0.0f && storm->flashesLeft == 0;
    if (strikes) {
        strike(*storm, *camera, sound);
        ageOfFlash() = 0.0f;
    } else if (storm->untilFlash <= 0.0f) {
        storm->flash();
        ageOfFlash() = 0.0f;
        storm->showLight(*camera, storm->node()->world().place.v, 4.0f - static_cast<float>(Storm::kFlashes - storm->flashesLeft) * 0.5f);
        --storm->flashesLeft;
    }
    if (storm->sinceFlash > storm->flashSeconds) storm->hide();
    return strikes;
}
// ---- V4 (22/12, visual_realism_1222.md brief 4): the flash for the renderer and thunder that comes distance / 343 m/s after it
// The game played the thunder at the moment of the strike, 200-1500 m away whatever the distance of the flash (500-2000 m). Now stepStorm keeps
// the strike's thunder (where it sounds, as before) and lets the caller play it only when sound from the flash would arrive: 1.5-5.8 s later.
// [weather] thunder_delay=0 in bsp_ultra.ini: as before (at once). The flash itself (brightness, direction, age) goes to weatherfx::g_flash.
weatherfx::ThunderQueue<Vec3> g_thunder;                                  // a strike comes every few seconds: 8 waiting is plenty
bool thunderDelayed() { static const bool on = ultra::IniInt("weather", "thunder_delay", 1) != 0; return on; }
void noteFlash(const Storm& storm, const StormCamera& camera, float brightness) {
    const Vec3 eye = camera.world().place.v, at = storm.node()->world().place.v;
    Vec3 way = at - eye;
    const float metres = length(Vec3{way.x, 0.0f, way.z});
    way.y += 400.0f;                                                      // the light is the cloud base above the strike (showLight: 500 m above it)
    const Vec3 dir = unitOrNothing(way);
    auto& f = weatherfx::g_flash;
    f.peak = std::clamp(brightness, 0.0f, 1.0f); f.age = 0.0f; f.dirX = dir.x; f.dirY = dir.y; f.dirZ = dir.z; f.distance = metres; ++f.count;
}
void sendThunder(const void* storm, float metres, Vec3 sound) {
    g_thunder.push(storm, metres, sound);
    static u32 told;
    if (told++ < 20) x32::glog("storm: strike %u, %.0f m away: thunder in %.1f s", weatherfx::g_flash.count, metres, weatherfx::thunderDelay(metres));
}
bool thunderNow(const void* storm, float seconds, Vec3* sound) {
    if (!g_thunder.due(storm, seconds, sound)) return false;
    static u32 told;
    if (told++ < 20) x32::glog("storm: thunder %u", told);
    return true;
}
void forgetStorm(const void* storm) {
    g_thunder.drop(storm);
    weatherfx::g_flash.peak = 0.0f;
}
float lastFlashStep = -1.0f;
void ageFlash(float seconds) {                                             // a storm may have models and pictures: once for each picture
    const float now = global<float>(exe::var::gameTime);
    if (now == lastFlashStep) return;
    lastFlashStep = now;
    weatherfx::g_flash.age += seconds; ++weatherfx::g_flash.steps;
}
bool stepStormDelayed(Storm* storm, StormCamera* camera, float seconds, Vec3* sound) {
    ageFlash(seconds);
    const u32 before = storm->flashesLeft;
    Vec3 strikeSound{};
    const bool strikes = stepStorm(storm, camera, seconds, &strikeSound);
    if (strikes) {
        noteFlash(*storm, *camera, 1.0f);
        if (!thunderDelayed()) { *sound = strikeSound; return true; }
        const Vec3 eye = camera->world().place.v, at = storm->node()->world().place.v;
        sendThunder(storm, length(Vec3{at.x - eye.x, 0.0f, at.z - eye.z}), strikeSound);
    } else if (storm->flashesLeft < before) {                             // a flicker of the same strike (only that branch counts down): dimmer each time (showLight 4 - 0.5 k)
        noteFlash(*storm, *camera, (4.0f - static_cast<float>(Storm::kFlashes - static_cast<int>(before)) * 0.5f) / 4.0f);
    }
    return thunderDelayed() && thunderNow(storm, seconds, sound);
}
void destroyStorm(Storm* storm) {
    forgetStorm(storm);
    storm->destroy();
}

// ---- storms of pictures (Has3Dlightning = false: "ObsoleteStorm02"): the bolts stand kFarAway from the camera, all around, several in a second.
// The game gave them neither light nor sound. Each bolt is a flash for the renderer, weaker than a strike nearby; the thunders of bolts that come
// close together run into one, as they do over such a distance: one in kThunderPause at most (and the queue never overflows: 13 s x 1 / 3 s < 8).
constexpr float kFarPeak = 0.45f, kThunderPause = 3.0f, kThunderHeard = 1500.0f;                                               // heard: how far away the sound is put
float g_sinceThunder = kThunderPause;
bool g_farThunder;                                                        // thunder_delay=0: sounds at once
Vec3 g_farSound;
const ::game::mission_end::Registered kStormEnd("lightning", nullptr, +[] {
    g_struck = {};
    g_thunder = {};
    g_sinceThunder = kThunderPause;
    g_farThunder = false;
    lastFlashStep = -1.0f;
    weatherfx::g_flash.peak = 0.0f;   // count and steps are process counters for the renderer
});
void stepAndDraw(LightningModel* model, const SceneNode* camera, float seconds) {
    stepLightning(model, 0, seconds);
    drawLightning(model);
    auto& f = weatherfx::g_flash;
    ageFlash(seconds);
    g_sinceThunder += seconds;
    if (g_struck.model != model || g_struck.count == 0) return;
    const NewStrikes struck = g_struck;
    g_struck = {};
    const float largest = 0.25f * model->look->largest, peak = kFarPeak * std::clamp(largest > 0.0f ? struck.size / largest : 1.0f, 0.3f, 1.0f);
    f.count += struck.count;
    if (peak >= weatherfx::flashLevel(f.peak, f.age)) { f.peak = peak; f.age = 0.0f; f.dirX = struck.direction.x; f.dirY = struck.direction.y; f.dirZ = struck.direction.z; f.distance = kFarAway; }
    if (g_sinceThunder < kThunderPause || !camera) return;
    g_sinceThunder = 0.0f;
    const Vec3 sound = camera->world().place.v + level(struck.direction) * kThunderHeard;
    if (thunderDelayed()) sendThunder(model, kFarAway, sound);
    else { g_farThunder = true; g_farSound = sound; }
}

// ---- 873C80: the running part of an effect that is a thunderstorm: its pictures or its models go on, and thunder sounds when it is due
struct GameOfStorm { u8 unknown0000[0x19E0]; Ref<EffectKind> thunder; u8 unknown19E4[8]; Ref<void> sceneRoot; u8 unknown19F0[0xC]; Ref<StormCamera> camera; };
FIELD_AT(GameOfStorm, thunder, 0x19E0); FIELD_AT(GameOfStorm, sceneRoot, 0x19EC); FIELD_AT(GameOfStorm, camera, 0x19FC);
struct StormPart : Part { Ref<LightningModel> pictures; Ref<Storm> storm; };
FIELD_AT(StormPart, pictures, 0x1C); FIELD_AT(StormPart, storm, 0x20);
void playThunder(const GameOfStorm& game, Vec3 at) {
    Matrix place{};
    place.right.v = {1.0f, 0.0f, 0.0f}; place.up.v = {0.0f, 1.0f, 0.0f}; place.front.v = {0.0f, 0.0f, 1.0f}; place.place.v = at; place.place.w = 1.0f;
    EffectKind* const kind = game.thunder.get();
    if (kind) _InterlockedIncrement(reinterpret_cast<volatile WinLong*>(reinterpret_cast<u8*>(kind) + 4));                    // the call takes one
    Ref<Effect> made{};
    callRegisters<const Ref<Effect>*>(exe::fn::effect::startAtMatrix, &made, game.sceneRoot, {kind, &place, 0, 0});
    Effect* const effect = made.get();
    if (!effect) return;
    effect->isReleased = 1;                                               // 873DA6 tests the pointer against the ADDRESS E186EC: "is there one"
    if (_InterlockedDecrement(reinterpret_cast<volatile WinLong*>(reinterpret_cast<u8*>(effect) + 4)) == 0) callVirtual(effect, 0);
}
void stepStormPart(StormPart* self, float seconds, u32) {
    constexpr int kStepModel = 23;
    const GameOfStorm& game = *owners::game<Ref<GameOfStorm>>().get();
    Vec3 sound{};
    if (LightningModel* const pictures = self->pictures.get()) {
        callVirtual(pictures, kStepModel, {game.camera, seconds});
        if (std::exchange(g_farThunder, false)) playThunder(game, g_farSound);
        else if (thunderNow(pictures, seconds, &sound)) playThunder(game, sound);
    }
    if (self->storm && stepStormDelayed(self->storm.get(), game.camera.get(), seconds, &sound)) playThunder(game, sound);
}

x32::Rep rows[] = {
    {0x873C80, "weather_lightning", "stepStormPart", GAME_MEMBER(stepStormPart)},
    {0xBC04C0, "weather_lightning", "destroyStorm", GAME_MEMBER(destroyStorm)},
    {0xBC0510, "weather_lightning", "stepStorm", GAME_MEMBER(stepStormDelayed)},
    {0xBC66B0, "weather_lightning", "writeFlash", GAME_STDCALL(writeFlash)},
    {0xBC6FA0, "weather_lightning", "drawLightning", GAME_MEMBER(drawLightning)},
    {0xBC7170, "weather_lightning", "stepAndDraw", GAME_MEMBER(stepAndDraw)},
    {0xBC8380, "weather_lightning", "destroyLightning", GAME_MEMBER(destroyLightning)},
    {0xBC84A0, "weather_lightning", "stepBranches", GAME_MEMBER(stepBranches)},
    {0xBC9160, "weather_lightning", "stepBolts", GAME_MEMBER(stepBolts)},
    {0xBC9390, "weather_lightning", "stepLightning", GAME_MEMBER(stepLightning)},
    {0xBC93E0, "weather_lightning", "constructLightning", GAME_MEMBER(constructLightning)},
};
extern "C" const x32::Fn k3a_00BC93E0 = GAME_MEMBER(constructLightning); extern "C" void k3_00BC93E0(x32::Cpu& c) { k3a_00BC93E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC0510 = GAME_MEMBER(stepStormDelayed); extern "C" void k3_00BC0510(x32::Cpu& c) { k3a_00BC0510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC8380 = GAME_MEMBER(destroyLightning); extern "C" void k3_00BC8380(x32::Cpu& c) { k3a_00BC8380(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects
