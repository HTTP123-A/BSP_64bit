// clouds.cpp - puffs of clouds: how they are laid out, lit, sorted and drawn; how clouds drift with the wind.
#include "clouds.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <algorithm>
#include "../exe/addresses.h"

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace effects {
namespace {
struct CloudLook {                                                        // the same for all clouds; the materials point at these numbers
    Colour4 diffuse, sun, shadow;
    Vec3 toSun;
    Colour4 ambient;
    Colour4 ambientOfScene, diffuseOfScene, specularOfScene;
};
static_assert(sizeof(CloudLook) == 0x7C - 0x10 + 0x10);
CloudLook& look() { return global<CloudLook>(::game::exe::var::effects::lookValue); }
float density() { return global<float>(::game::exe::var::effects::densityValue); }
float blurRadius() { return global<float>(::game::exe::var::effects::blurRadiusValue); }
struct ElementOfCloud { u8 unknown00[0x20]; Ref<void> material; };
struct IndexBuffer { enum { kOpen = 3, kClose = 4 }; };

Vec3 unitOrNothing(Vec3 v) { const float size = length(v); return size > 0.0f ? v * (1.0f / size) : Vec3{0, 0, 0}; }
const Matrix& toLocal(const SceneNode* node) { return *call<const Matrix*>(exe::fn::physics::matrixToPart, node); }
Vec3 turnedBy(Vec3 v, const Matrix& m) { return m.turn().right * v.x + m.turn().up * v.y + m.turn().front * v.z; }
}  // namespace

// ---- puffs of a kind
void CloudKind::addPuff(Vec3 place, float angle, float size) {
    constexpr int kMake = 3;
    for (const Ref<Puff>& puff : puffs) if (length(place - puff->place) <= puff->size * 0.45f + size * 0.5f) return;
    auto* made = callVirtual<Puff*>(global<Ref<void>>(exe::var::effects::puffFactory).get(), kMake, {puffs.count, &place, angle, size});
    if (!made) return;
    Ref<Puff> one;
    setRef(one, made);
    if (puffs.count == puffs.capacity) puffs.reserve(2 * puffs.capacity);
    puffs.append(one);
    radius = std::max(radius, length(place) + size);
    lowest = {std::min(lowest.x, place.x - size), std::min(lowest.y, place.y - size), std::min(lowest.z, place.z - size)};
    highest = {std::max(highest.x, place.x + size), std::max(highest.y, place.y + size), std::max(highest.z, place.z + size)};
}
void CloudKind::sortFrom(Vec3 way) {
    const Vec3 eye = unitOrNothing(way) * radius;
    for (Ref<Puff>& puff : puffs) puff->distance = length(eye - puff->place);
    std::sort(puffs.items.get(), puffs.items.get() + puffs.count, [](const Ref<Puff>& a, const Ref<Puff>& b) { return a->distance > b->distance; });
}
float CloudKind::lightThrough(s32 number, float thinness, const Matrix& view) const {                                        // the puffs before it stand nearer to the light
    const auto onScreen = [&view](const Puff& puff) { return view.pose().toWorld(puff.place); };
    const Puff& puff = *puffs[number].get();
    const Vec3 here = onScreen(puff);
    float light = 1.0f;
    for (s32 i = 0; i < number; ++i) {
        const Puff& other = *puffs[i].get();
        const Vec3 there = onScreen(other);
        const float apart = std::hypot(here.x - there.x, here.y - there.y);
        light *= std::clamp(apart / (other.size + puff.size) + thinness, 0.0f, 1.0f);
    }
    return light;
}
void CloudKind::blurLight(int which, float blur) {                        // the mean of the light of all puffs nearby; its own counts twice
    for (const Ref<Puff>& puff : puffs) {
        float sum = puff->light[which], count = 1.0f;
        for (const Ref<Puff>& other : puffs) {
            if (length(other->place - puff->place) >= puff->size * blur) continue;
            sum += other->light[which];
            count += 1.0f;
        }
        puff->shade[which] = sum / count;
    }
}
float CloudKind::computeLight(int which, Vec3 toLight, float thinness, float blur) {
    if (puffs.isEmpty()) return 0.0f;
    constexpr float kLightDistance = 1000.0f;
    sortFrom(toLight * -1.0f);
    const Vec3 eye = toLight * kLightDistance, middle{0, 0, 0}, up = toLight.y > 0.9f ? Vec3{0, 0, 1} : Vec3{0, 1, 0};
    Matrix view;
    callRegisters(exe::fn::cameraInput::lookAt, &view, &eye, {&middle, up.x, up.y, up.z});
    float sum = 0.0f;
    for (s32 i = 0; i < puffs.count; ++i) {
        puffs[i]->light[which] = lightThrough(i, thinness, view);
        sum += puffs[i]->light[which];
        puffs[i]->opacity = static_cast<u8>(static_cast<s32>(randomBetween(0.6f, 0.75f) * 255.0f));
    }
    blurLight(which, blur);
    const float half = (highest.y - lowest.y) * 0.5f, middleHeight = lowest.y + half;                                         // the lower half gets dark
    for (const Ref<Puff>& puff : puffs) {
        const float depth = std::clamp(std::max(middleHeight - puff->place.y, 0.0f) / half, 0.0f, 1.0f);
        puff->shade[0] *= 1.0f - depth;
        puff->shade[1] = depth;
    }
    return sum / static_cast<float>(puffs.count);
}

// ---- a cloud in the sky
void Cloud::light() {
    constexpr int kOpen = 4, kClose = 5;
    if (hasLight) return;
    const Matrix inverse = toLocal(this);
    const Vec3 ways[2] = {kind->sky->sun->direction, {0.0f, -1.0f, 0.0f}};
    for (int which = 0; which < 2; ++which) brightness[which] = kind->computeLight(which, unit(turnedBy(unit(ways[which]), inverse)), density(), blurRadius());
    auto* to = callVirtual<PuffCorner*>(corners.get(), kOpen, {0, 0, 0});
    if (to) callVia<u32>(k3_00BC33B0, ::game::exe::fn::weatherLayerSet::forEachLayerSlot8, kind, {to});
    callVirtual(corners.get(), kClose);
    hasLight = 1;
}
void Cloud::returnWhenUnseen(Vec3 camera) {                               // it begins its way again, but only when nobody sees that either
    constexpr int kSetPlace = 12;
    constexpr float kUnseenFrom = 2500.0f;
    if (length(drifted) == 0.0f) return;
    const Vec3 start = place() - drifted;
    if (distanceFrom(camera, start) < kUnseenFrom) return;
    callVirtual(this, kSetPlace, {&start});
    drifted = {0, 0, 0};
}
void Cloud::drift(const Sky& sky, float seconds) {
    constexpr int kSetPlace = 12;
    constexpr float kWindFactor = 30.0f;
    const Vec3 way = sky.atmosphere->wind * (seconds * sky.atmosphere->windSpeed * kWindFactor);
    drifted = drifted + way;
    const Vec3 now = place() + way;
    callVirtual(this, kSetPlace, {&now});
}
void Cloud::setMaterial() {
    const auto* element = call<const ElementOfCloud*>(exe::fn::effects::part, call<void*>(exe::fn::effects::geometry, this, {0}), {0});
    void* material = element->material.get();
    const auto set = [material](u32 function, const char* name, const void* value) { const OwnedString text(name); call(function, material, {&text, value}); };
    const Sky& sky = *static_cast<const Ref<Sky>*>(material)[3].get();    // whom the material belongs to
    CloudLook& l = look();
    set(exe::fn::effects::numberOfMaterial, "cScale", scale);
    set(exe::fn::effects::numberOfMaterial, "cAlpha", alpha);
    l.diffuse = l.diffuseOfScene;
    l.diffuse.alpha = std::clamp(reinterpret_cast<const float*>(this)[0xAC / 4], 0.0f, 1.0f);                                  // how much of the node is seen
    set(exe::fn::effects::colourOfMaterial, "cCloudDiffuseColor", &l.diffuse);
    set(exe::fn::effects::colourOfMaterial, "cCloudSpecularColor", &l.specularOfScene);
    l.sun = sky.sunColour;
    l.shadow = sky.shadowColour;
    l.toSun = sky.sun->direction;
    set(exe::fn::effects::vectorOfMaterial, "cLightDir01", &l.toSun);
    set(exe::fn::effects::colourOfMaterial, "cColor01", &l.sun);
    set(exe::fn::effects::colourOfMaterial, "cColor02", &l.shadow);
    const Colour4 &a = sky.ambientColour, &b = l.ambientOfScene;
    l.ambient = {a.red * b.red, a.green * b.green, a.blue * b.blue, a.alpha * b.alpha};
    set(exe::fn::effects::colourOfMaterial, "cCloudAmbientColor", &l.ambient);
    void* renderer = global<Ref<void>>(exe::var::ship::updateSubmarine).get();
    call(exe::fn::material::setTextureSlot, material, {3, call(exe::fn::effects::mapShadow, renderer)});
    call(exe::fn::material::setTextureSlot, material, {4, call(exe::fn::effects::shipShadow, renderer)});
}
void Cloud::step(SceneNode* camera, float seconds) {
    constexpr float kFadesFrom = 2000.0f, kFadesWithin = 600.0f;
    light();
    const Vec3 eye = camera->world().place.v;
    const float faded = std::clamp((distanceFrom(eye, place()) - kFadesFrom) / kFadesWithin, 0.0f, 1.0f);
    call(exe::fn::node::setVisibility, this, {opacity * (1.0f - faded), 0});
    if (faded == 1.0f) return returnWhenUnseen(eye);
    const Sky& sky = *kind->sky.get();
    if (sky.hasWind && movesWithWind) drift(sky, seconds);
    callVirtual(this, kSort, {camera});
    setMaterial();
}

void Sky::step(SceneNode* camera, float seconds) {
    if (!isShown) { call(exe::fn::node::setVisibility, nodes, {0.0f, 0}); return; }
    const Vec3 front = camera->world().front.v;
    Vec3 &right = axes[1], &up = axes[2];
    up = unit(cross(cross(front, up), front));
    right = unit(cross(front, up));
    if (0.5f > length(up)) { up = {0, 1, 0}; right = {1, 0, 0}; }      // it looks straight up or down (a not-a-number length keeps the unit vectors, as the exe's jbe)
    unknown5C = 1.0f;
    unknown90 = 0;
    for (const Ref<Cloud>& cloud : clouds) cloud->step(camera, seconds);
}

// ---- the game's functions
namespace {
void addPuff(CloudKind* kind, const Vec3* place, float angle, float size) { kind->addPuff(*place, angle, size); }
void scatterPuffs(CloudKind* kind, const Vec3* middle, float nearest, float farthest, float count, float size) {
    constexpr float kAny = 100.0f;
    for (s32 i = 0; static_cast<float>(i) < count; ++i) {
        Vec3 way;
        way.x = randomBetween(-kAny, kAny);
        way.y = randomBetween(-kAny, kAny);
        way.z = randomBetween(-kAny, kAny);
        const float distance = randomBetween(nearest, farthest);
        kind->addPuff(*middle + unitOrNothing(way) * distance, randomBetween(0.0f, kFullTurn), size);
    }
}
void sortPuffs(CloudKind* kind, const Vec3* way) { kind->sortFrom(*way); }
void computeLight(CloudKind* kind, u32 which, const Vec3* toLight, float density, float blur, float* brightness) { *brightness = kind->computeLight(static_cast<int>(which), *toLight, density, blur); }
void writePuff(const Puff* puff, PuffCorner* corner, const void*, const void*) {
    static constexpr float kCorners[4][4] = {{-1, 1, 0, 0}, {1, 1, 1, 0}, {1, -1, 1, 1}, {-1, -1, 0, 1}};                     // x, y, u, v
    const float s = std::sin(puff->angle), c = std::cos(puff->angle);
    const auto byteOf = [](float v) { return static_cast<u32>(static_cast<s32>(v * 255.0f)); };
    const u32 colour = (((static_cast<u32>(puff->opacity) << 8) + byteOf(puff->shade[0])) << 8) + byteOf(puff->shade[1]);
    for (const auto& k : kCorners) {
        const float x = puff->size * k[0], y = puff->size * k[1];
        *corner++ = {puff->place, colour << 8, c * x - s * y, s * x + c * y, k[2], k[3]};
    }
}
void sortForCamera(Cloud* cloud, SceneNode* camera) {                     // the order of the puffs stays until the camera has turned
    constexpr int kSphere = 18;
    constexpr float kStillTheSame = 0.9f, kInside = 100.0f;
    constexpr u32 kOutside = 2;                                           // sic: the camera answers 0xAAA for outside, so clouds that nobody sees are sorted too
    if (reinterpret_cast<const float*>(cloud)[0xAC / 4] == 0.0f) return;
    const Matrix& eye = camera->world();
    if (length(eye.place.v - cloud->place()) < kInside) return;
    const Matrix& inverse = toLocal(cloud);
    const Vec3 front = turnedBy(eye.front.v, inverse);
    if (dot(cloud->lastFront, front) > kStillTheSame) return;
    if (call(exe::fn::effects::isInView, camera, {callVirtual<void*>(cloud, kSphere)}) == kOutside) return;
    cloud->lastFront = front;
    cloud->lastCamera = eye.place.v;
    cloud->kind->sortFrom(inverse.pose().toWorld(eye.place.v));
    void* buffer = reinterpret_cast<Ref<void>*>(call<u8*>(exe::fn::effects::geometry, cloud, {0}) + 0x60)->get();
    if (auto* index = callVirtual<u16*>(buffer, IndexBuffer::kOpen, {0, 0, 0}))
        for (const Ref<Puff>& puff : cloud->kind->puffs)
            for (int corner : {0, 1, 2, 2, 3, 0}) *index++ = static_cast<u16>(puff->number * 4 + corner);
    callVirtual(buffer, IndexBuffer::kClose);
}
void lightCloud(Cloud* cloud) { cloud->light(); }
void stepCloud(Cloud* cloud, SceneNode* camera, const Vec3*, float, float, float seconds) { cloud->step(camera, seconds); }
void stepSky(Sky* sky, SceneNode* camera, float seconds) { sky->step(camera, seconds); }

x32::Rep rows[] = {
    {0xBBD310, "weather_clouds", "stepSky", GAME_MEMBER(stepSky)},
    {0xBBE640, "weather_clouds", "lightCloud", GAME_MEMBER(lightCloud)},
    {0xBBE8B0, "weather_clouds", "stepCloud", GAME_MEMBER(stepCloud)},
    {0xBC3430, "weather_clouds", "sortPuffs", GAME_MEMBER(sortPuffs)},
    {0xBC3930, "weather_clouds", "computeLight", GAME_MEMBER(computeLight)},
    {0xBC3EF0, "weather_clouds", "addPuff", GAME_MEMBER(addPuff)},
    {0xBC40F0, "weather_clouds", "scatterPuffs", GAME_MEMBER(scatterPuffs)},
    {0xBC4D20, "weather_clouds", "sortForCamera", GAME_MEMBER(sortForCamera)},
    {0xBC64C0, "weather_clouds", "writePuff", GAME_MEMBER(writePuff)},
};
extern "C" const x32::Fn k3a_00BBD310 = GAME_MEMBER(stepSky); extern "C" void k3_00BBD310(x32::Cpu& c) { k3a_00BBD310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE640 = GAME_MEMBER(lightCloud); extern "C" void k3_00BBE640(x32::Cpu& c) { k3a_00BBE640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC3430 = GAME_MEMBER(sortPuffs); extern "C" void k3_00BC3430(x32::Cpu& c) { k3a_00BC3430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC40F0 = GAME_MEMBER(scatterPuffs); extern "C" void k3_00BC40F0(x32::Cpu& c) { k3a_00BC40F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects
