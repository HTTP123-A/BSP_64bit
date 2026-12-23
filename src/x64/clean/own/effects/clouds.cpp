// clouds.cpp - puffs of clouds: how they are laid out, lit, sorted and drawn; how clouds drift with the wind.
#include "../shared/owners.h"
#include "cloud_puffs.h"
#include "own/native64/marshal_cloud_puffs.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <algorithm>
#include "../exe/addresses.h"

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
// island life (own/fx/birds.cpp): a build or a test without the module still links (Windows: the stand-in below; Linux g++: a weak symbol, not called)
#if defined(_MSC_VER)
extern "C" void island_life_sky(const float* eye, const float* wind, float windSpeed, float seconds);
extern "C" void island_life_sky_none(const float*, const float*, float, float) {}
#pragma comment(linker, "/alternatename:island_life_sky=island_life_sky_none")
#define ISLAND_LIFE_SKY_LINKED true
#else
extern "C" __attribute__((weak)) void island_life_sky(const float* eye, const float* wind, float windSpeed, float seconds);
#define ISLAND_LIFE_SKY_LINKED (&island_life_sky != nullptr)
#endif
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

// what the code of the cloud asks of the game more than once, in one place
void release32(u32 block) { call(::game::exe::fn::crt::free, 0, {block}); }
void letGoOf(u32 address) { if (address) { Counted<CountedObject> last; last.address = address; last.set(nullptr); } }
void* geometryOf(const void* cloud) { return call<void*>(exe::fn::effects::geometry, cloud, {0}); }
void show(const void* node, float opacity) { call(exe::fn::node::setVisibility, node, {opacity, 0}); }
void placeAt(Cloud* cloud, const Vec3& at) { constexpr int kSetPlace = 12; callVirtual(cloud, kSetPlace, {&at}); }
template <class T> T* lockOf(void* buffer, int slot) { return callVirtual<T*>(buffer, slot, {0, 0, 0}); }
void unlockOf(void* buffer, int slot) { callVirtual(buffer, slot); }
const Matrix& toLocal(const SceneNode* node) { return *call<const Matrix*>(exe::fn::physics::matrixToPart, node); }
Vec3 turnedBy(Vec3 v, const Matrix& m) { return m.turn().right * v.x + m.turn().up * v.y + m.turn().front * v.z; }
}  // namespace

// ---- a cloud in the sky
void Cloud::light() {
    constexpr int kOpen = 4, kClose = 5;
    if (hasLight) return;
    const Matrix inverse = toLocal(this);
    const Vec3 ways[2] = {kind->sky->sun->direction, {0.0f, -1.0f, 0.0f}};
    for (int which = 0; which < 2; ++which) brightness[which] = puffsOf(kind.get()).computeLight(which, normalizedAsExe(turnedBy(normalizedAsExe(ways[which]), inverse)), density(), blurRadius());
    auto* to = lockOf<PuffCorner>(corners.get(), kOpen);
    if (to) callVia<u32>(k3_00BC33B0, ::game::exe::fn::weatherLayerSet::forEachLayerSlot8, kind, {to});   // guard: no room from the card; the exe (BBE73B) writes the corners to address 0
    unlockOf(corners.get(), kClose);
    hasLight = 1;
}
void Cloud::returnWhenUnseen(SceneNode* camera) {
    if (lengthAsExe(drifted) == 0.0f) return;
    const Vec3 start = place() - drifted;
    const float distance = distanceFrom(camera->world().place.v, start);
    const float visibility = static_cast<float>(1.0 - (distance - 2000.0) * 0.002f);
    if (!(visibility <= 0.0f)) return;  // An unordered distance does not permit a reset.
    placeAt(this, start);
    drifted = {0, 0, 0};
}
void Cloud::drift(const Sky& sky, float seconds) {
    constexpr float kWindFactor = 30.0f;
    const Vec3 way = sky.atmosphere->wind * seconds * sky.atmosphere->windSpeed * kWindFactor;
    drifted = drifted + way;
    const Vec3 now = place() + way;
    placeAt(this, now);
}
void Cloud::setMaterial() {
    const auto* element = call<const ElementOfCloud*>(exe::fn::effects::part, geometryOf(this), {0});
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
    void* renderer = owners::renderService<Ref<void>>().get();
    const auto bind = [material](u32 slot, u32 texture) { call(exe::fn::material::setTextureSlot, material, {slot, texture}); };
    bind(3, call(exe::fn::effects::mapShadow, renderer));
    bind(4, call(exe::fn::effects::shipShadow, renderer));
}
void Cloud::step(SceneNode* camera, float seconds) {
    light();
    camera->world();
    show(this, 1.0f);
    const Vec3 here = place();
    const float distance = distanceFrom(camera->world().place.v, here);
    const float faded = static_cast<float>((distance - 2000.0) / 600.0);
    const float visibility = 1.0f - std::clamp(faded, 0.0f, 1.0f);
    show(this, opacity * visibility);
    if (visibility == 0.0f) return returnWhenUnseen(camera);
    const Sky& sky = *kind->sky.get();
    if (sky.hasWind && movesWithWind) drift(sky, seconds);
    callVirtual(this, kSort, {camera});
    setMaterial();
}

void Sky::step(SceneNode* camera, float seconds) {
    {   // island life (fx/birds.cpp, J8 22/12): camera, wind and the frame time for the foliage sway and the birds (reads only)
        const Vec3 eye = camera->world().place.v; const Atmosphere* air = atmosphere ? atmosphere.get() : nullptr;
        const float eyeXyz[3] = {eye.x, eye.y, eye.z}, wind[3] = {air ? air->wind.x : 0.0f, air ? air->wind.y : 0.0f, air ? air->wind.z : 0.0f};
        if (ISLAND_LIFE_SKY_LINKED) island_life_sky(eyeXyz, air ? wind : nullptr, air ? air->windSpeed : 0.0f, seconds);
    }
    if (!isShown) { show(nodes.get(), 0.0f); return; }
    const Vec3 front = camera->world().front.v;
    Vec3 &right = axes[1], &up = axes[2];
    up = unit(cross(cross(front, up), front));
    right = unit(cross(front, up));
    if (0.5f > length(up)) { up = {0, 1, 0}; right = {1, 0, 0}; }      // it looks straight up or down (a not-a-number length keeps the unit vectors, as the exe's jbe)
    unknown5C = 1.0f;
    unknown90 = 0;
    for (const Ref<Cloud>& cloud : clouds) cloud->step(camera, seconds);
}

// ---- the owners of the kinds, and what the native puffs ask of the 32-bit game (cloud_puffs.h)
namespace bridge {
Puff* makePuff(s32 number, Vec3 place, float angle, float size) {
    constexpr int kMake = 3;
    return callVirtual<Puff*>(owners::puffFactory<Ref<void>>().get(), kMake, {number, &place, angle, size});
}
void letGoPuff(Puff* puff) { letGoOf(native64::shellAddress(puff)); }
void releaseBlock(u32 block) { release32(block); }
void lookAt(Matrix* view, Vec3 eye, Vec3 middle, Vec3 up) { callRegisters(exe::fn::cameraInput::lookAt, view, &eye, {&middle, up.x, up.y, up.z}); }
float random(float low, float high) { return randomBetween(low, high); }
void writeQuad(const Legacy32_CloudKind* kind, const Puff* puff, u32 buffer) {
    constexpr int kWrite = 2;
    const u32 first = native64::shellAddress(&kind->unknown6C[0]), second = native64::shellAddress(&kind->unknown84[0]);      // the two parts of the kind the table's function is given (it reads neither)
    callVirtual(puff, kWrite, {(static_cast<u32>(puff->number) << 7) + buffer, first, second});
}
}  // namespace bridge

namespace {
// the shells a twin row of a Cloud or a Sky reaches (marshal.h ThroughTwin): the kind of the cloud, the kinds of the clouds of the sky
bool kindOfCloud(std::uint32_t cloud, native64::Check& check, std::vector<std::uint32_t>& kinds) {
    if (cloud == 0) return true;                                          // an empty place of the list: nothing to import (the exe's own run decides what it does there)
    if (!check.pointer(cloud, offsetof(Cloud, kind) + 4, "cloud")) return false;
    const std::uint32_t kind = reinterpret_cast<const Cloud*>(static_cast<std::uintptr_t>(cloud))->kind.address;
    if (kind && !check.pointer(kind, sizeof(CloudKind), "cloud kind")) return false;
    if (kind && std::find(kinds.begin(), kinds.end(), kind) == kinds.end()) kinds.push_back(kind);
    return true;
}
bool kindsOfSky(std::uint32_t sky, native64::Check& check, std::vector<std::uint32_t>& kinds) {
    if (!check.pointer(sky, offsetof(Sky, clouds) + 12, "sky")) return false;
    const auto& list = reinterpret_cast<const Sky*>(static_cast<std::uintptr_t>(sky))->clouds;
    if (list.count < 0 || list.count > list.capacity || (list.count > 0 && !list.items)) return check.fail("sky clouds", list.items.address, "is an array with a count below 0 or above its room");
    if (list.count > 0 && !check.block(list.items.address, list.count, 4, "sky clouds items")) return false;
    for (std::int32_t i = 0; i < list.count; ++i) if (!kindOfCloud(list.items.get()[i].address, check, kinds)) return false;
    return true;
}
struct Marshal : native64::CloudPuffsMarshal {
    static bool importFrom(const Legacy32_CloudKind& from, CloudPuffs& to, native64::Check& check) {
        if (!CloudPuffsMarshal::importFrom(from, to, check)) return false;
        // Keep growth and release between factory calls, even for intermediate blocks.
        to.publishPuff = [](CloudPuffs& owner, Puff* made) {
            auto& list = owner.shell->puffs;
            if (list.count == list.capacity) list.reserve(owner.room);
            if (auto* slot = list.place(list.count)) slot->address = native64::shellAddress(made);
            ++list.count;
        };
        return true;
    }
};
const bool twinned = native64::registerTwin<Legacy32_CloudKind, CloudPuffs, Marshal, &cloudKinds>() &&
                     native64::registerThrough<Legacy32_CloudKind, CloudPuffs, Marshal, &cloudKinds, &kindOfCloud>("cloud") &&
                     native64::registerThrough<Legacy32_CloudKind, CloudPuffs, Marshal, &cloudKinds, &kindsOfSky>("sky");

// ---- the game's functions
void addPuff(CloudKind* kind, const Vec3* place, float angle, float size) { puffsOf(kind).addPuff(*place, angle, size); }
void scatterPuffs(CloudKind* kind, const Vec3* middle, float nearest, float farthest, float count, float size) { puffsOf(kind).scatterPuffs(middle, nearest, farthest, count, size); }
void sortPuffs(CloudKind* kind, const Vec3* way) { puffsOf(kind).sortFrom(*way); }
void computeLight(CloudKind* kind, u32 which, const Vec3* toLight, float density, float blur, float* brightness) { *brightness = puffsOf(kind).computeLight(static_cast<int>(which), *toLight, density, blur); }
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
    CloudPuffs& puffs = puffsOf(cloud->kind.get());
    puffs.sortFrom(inverse.pose().toWorld(eye.place.v));
    void* buffer = reinterpret_cast<Ref<void>*>(static_cast<u8*>(geometryOf(cloud)) + 0x60)->get();
    if (auto* index = lockOf<u16>(buffer, IndexBuffer::kOpen)) puffs.writeIndices(index);
    unlockOf(buffer, IndexBuffer::kClose);
}
// BC4660, the end of a kind: the table, then what it holds, in the exe's order. The puffs are let go by the owner; the game's own list is emptied and its block freed
// as the exe does (the list is empty in the shell once the owner has taken the kind over: nothing then, as the exe on an empty list)
void destructBody(CloudKind* self) {
    CloudPuffs& puffs = puffsOf(self);
    self->table = ::game::exe::vtable::CloudKind;
    puffs.end();
    for (s32 i = 0; i < self->puffs.count; ++i) self->puffs.items.get()[i].address = 0;
    letGoOf(self->material);
    self->material = 0;
    self->texture.destroy();
    if (self->spheres[2] < 0) call(::game::exe::fn::ocean::BSP_CloudSphereVector_Reserve, &self->spheres, {0});
    while (self->spheres[1] > 0) --self->spheres[1];
    self->spheres[1] = 0;
    release32(static_cast<u32>(self->spheres[0]));
    call(::game::exe::fn::ocean::BSP_CloudPuffPtrVector_Resize, &self->puffs, {0});
    release32(self->puffs.items.address);
    self->name.destroy();
    call(::game::exe::fn::counted::end, self);
    cloudKinds().drop(native64::shellAddress(self));
}
// BC3100: how many puffs the kind has (the exe's own getter of the word at +20: the shell's word is empty once the owner holds the list). The render model of a cloud (BC54F0) asks it
// four times for the sizes of its vertex and index buffers.
s32 puffCount(CloudKind* kind) { return static_cast<s32>(puffsOf(kind).puffs.size()); }
void lightCloud(Cloud* cloud) { cloud->light(); }
void stepCloud(Cloud* cloud, SceneNode* camera, const Vec3*, float, float, float seconds) { cloud->step(camera, seconds); }
void stepSky(Sky* sky, SceneNode* camera, float seconds) { sky->step(camera, seconds); }

extern "C" const x32::Fn k3a_00BBD310 = GAME_MEMBER(stepSky); extern "C" void k3_00BBD310(x32::Cpu& c) { k3a_00BBD310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE640 = GAME_MEMBER(lightCloud); extern "C" void k3_00BBE640(x32::Cpu& c) { k3a_00BBE640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC3430 = GAME_MEMBER(sortPuffs); extern "C" void k3_00BC3430(x32::Cpu& c) { k3a_00BC3430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC40F0 = GAME_MEMBER(scatterPuffs); extern "C" void k3_00BC40F0(x32::Cpu& c) { k3a_00BC40F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC3100 = GAME_MEMBER(puffCount); extern "C" void k3_00BC3100(x32::Cpu& c) { k3a_00BC3100(c); }   // K3 direct target
x32::Rep rows[] = {
    {0xBBD310, "weather_clouds", "stepSky", k3a_00BBD310},
    {0xBBE640, "weather_clouds", "lightCloud", k3a_00BBE640},
    {0xBBE8B0, "weather_clouds", "stepCloud", GAME_MEMBER(stepCloud)},
    {0xBC3430, "weather_clouds", "sortPuffs", k3a_00BC3430},
    {0xBC3930, "weather_clouds", "computeLight", GAME_MEMBER(computeLight)},
    {0xBC3EF0, "weather_clouds", "addPuff", GAME_MEMBER(addPuff)},
    {0xBC40F0, "weather_clouds", "scatterPuffs", k3a_00BC40F0},
    {0xBC4D20, "weather_clouds", "sortForCamera", GAME_MEMBER(sortForCamera)},
    {0xBC64C0, "weather_clouds", "writePuff", GAME_MEMBER(writePuff)},
    {0xBC4660, "weather_clouds", "destructBody", GAME_MEMBER(destructBody)},
    {0xBC3100, "weather_clouds", "puffCount", k3a_00BC3100},
};
const bool installed = install(rows);
}  // namespace
}  // namespace effects
