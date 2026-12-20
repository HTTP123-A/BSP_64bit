// native64_test.cpp - Step 2a S3a/S3b: the marshal rules and the life of the first two native objects, without the game.
//   1. every rule of tools/native64/marshal_gen.py (copy, ptr->ptr, ptr->handle, String->std::string, Array->vector) imports, gives back and refuses garbage
//   2. OceanLife through its real rows (ocean/field_life*.cpp): construct, quality, destruct, construct again at the same address; each object let go once
//   3. CloudPuffs (effects/cloud_puffs.cpp) with a fake bridge: the game's growth of the list, the exe's NaN order, the game's qsort, taking over a kind, the list in the shell and back, ending
//   4. the curves' pool (effects/curve_pool.cpp, S4): the exe's order of places, a generation for every place (a stale handle finds nothing), a place given twice, the growth of the list of blocks
// The game behind it is fake: x32::call answers with fresh objects below 4 GB. Built and run by tools/checks/native64_unit.py, also with planted faults.
#include "own/ocean/ocean_life.h"
#include "own/effects/cloud_puffs.h"
#include "own/effects/curve_pool.h"
#include "own/shared/weak_pool.h"
#include "own/native64/marshal_cloud_puffs.h"
#include <cmath>
#include "own/ocean/shadow_parts.h"
#include <cstdio>
#include <cstdlib>
#include <map>
#include <thread>
#include <vector>
#if !defined(_WIN32)
#include <sys/mman.h>
#endif

namespace {
using namespace game;
int bad = 0;
void expect(bool ok, const char* what) { if (!ok) { ++bad; std::printf("FAIL %s\n", what); } }

// ---- memory below 4 GB, never given out twice
constexpr u32 kLow = 0x30000000, kRoom = 64u << 20;
u32 used = kLow;
void* lowBlock(u32 bytes) { const u32 at = used; used += (bytes + 31) & ~15u; if (used > kLow + kRoom) { std::printf("FAIL the fake heap is full\n"); std::exit(2); } return x32::gp<void>(at); }
bool open(u32 at, u32 bytes) {
#if defined(_WIN32)
    return VirtualAlloc(reinterpret_cast<void*>(static_cast<uintptr_t>(at)), bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) != nullptr;
#else
    return mmap(reinterpret_cast<void*>(static_cast<uintptr_t>(at)), bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != MAP_FAILED;
#endif
}
// the heap, and the pages of the exe's fixed data that the settings twin reads and writes (this program itself lies above 4 GB)
constexpr u32 kPage = 1u << 16;
u32 pageOf(u32 address) { return address & ~(kPage - 1); }
bool openLow() { return open(kLow, kRoom) && open(pageOf(game::exe::var::ocean::hasHalfFloats), kPage) && open(pageOf(game::exe::var::ocean::quality), kPage); }
int known(u32 address, u32 bytes) { return address >= kLow && static_cast<u64>(address) + bytes <= used; }

// ---- the fake game
constexpr u32 kSlots = 0xF0000000u, kObjectBytes = 0x800, kPoints = 2u << 20;
u32 table = 0;
std::map<u32, int> deleted;                                               // how often the game was asked to delete an object
std::vector<x32::Rep*>& installed() { static std::vector<x32::Rep*> all; return all; }
u32 object() {
    const u32 at = addressOf(lowBlock(kObjectBytes));
    x32::m32(at) = table;
    x32::m32(at + 4) = 1;
    return at;
}
}  // namespace

namespace x32 {
void (*k3_unused)() = nullptr;
Cpu* cur() { static Cpu cpu{}; return &cpu; }
void glog(const char*, ...) {}
void call(Cpu& c, u32 function) {
    if (function == kSlots) { ++deleted[c.ecx]; return; }                 // slot 0: delete
    static const u32 points = addressOf(lowBlock(kPoints));
    if (function == kSlots + 3 || function == kSlots + 4) { c.eax = points; return; }   // the locks of both kinds of buffers
    c.eax = object();
}
Rep::Rep(u32 v, const char* m, const char* n, Fn f) : va(v), module(m), name(n), fn(f), next(nullptr) {}
bool rep_own(Rep* r) { installed().push_back(r); return true; }
}  // namespace x32
namespace game {
void* allocate(u32 bytes) { return lowBlock(bytes); }
void release(void*) {}
void* poolAllocate(u32 bytes) { return lowBlock(bytes); }
void poolRelease(void*, u32) {}
void String::resize(s32 wanted, bool) { if (wanted != length) { setRef(characters, static_cast<char*>(wanted ? lowBlock(static_cast<u32>(wanted) + 1) : nullptr)); length = wanted; } }
void String::assign(std::string_view from) { resize(static_cast<s32>(from.size()), false); if (!from.empty()) { std::memcpy(characters.get(), from.data(), from.size()); characters.get()[from.size()] = 0; } }
bool retire(std::uint32_t, std::uint32_t, const char*) { return true; }
}  // namespace game
namespace game::ocean {
Vec2 sampleSlope(const WaveField&, float x, float z) { return {x, z}; }
Level* resizeLevel(Level* self, s32, s32) { return self; }
}  // namespace game::ocean

// ---- 1. the rules
namespace {
struct OtherShell;
struct ProbeShell { u32 table; float left, right; Ref<OtherShell> other; String text; Array<u32> list; Ref<void> plain; };
struct OtherShell { u32 table; s32 value; Ref<ProbeShell> back; };
struct ProbeNative { float left = 0, right = 0; game::Handle other; OwnedText text; OwnedVector<u32> list; void* plain = nullptr; };
struct OtherNative { s32 value = 0; game::Handle back; };
Owners<ProbeNative>& probes() { static Owners<ProbeNative> owners; return owners; }
Owners<OtherNative>& others() { static Owners<OtherNative> owners; return owners; }
}  // namespace
#include "marshal_rule_probe.h"                                           // generated into the build folder from tests/native64/types; they name each other's owners
#include "marshal_other_probe.h"
#include "own/native64/marshal_ocean_settings.h"
using ProbeTwin = native64::Twin<ProbeShell, ProbeNative, native64::RuleProbeMarshal, &probes>;
using OtherTwin = native64::Twin<OtherShell, OtherNative, native64::OtherProbeMarshal, &others>;

namespace {
void testRules() {
    auto* other = static_cast<OtherShell*>(lowBlock(sizeof(OtherShell)));
    auto* probe = static_cast<ProbeShell*>(lowBlock(sizeof(ProbeShell)));
    *other = {7, 41, {addressOf(probe)}};                                 // the two point at each other
    *probe = {9, 1.5f, -2.5f, {addressOf(other)}, {}, {}, {addressOf(lowBlock(16))}};
    probe->text.construct("deep sea");
    for (u32 n : {5u, 6u, 7u}) probe->list.append(n);
    const u32 self = addressOf(probe), otherAt = addressOf(other);
    const ProbeShell before = *probe;
    char why[240] = "";
    static const bool added = ProbeTwin::add() && OtherTwin::add();
    (void)added;

    expect(ProbeTwin::checkShell(self, known, why, sizeof why) == 1, why);
    bsp_owners_reset();
    expect(ProbeTwin::importShell(self, known, why, sizeof why) == 1, why);
    ProbeNative* n = probes().of(self);
    OtherNative* o = others().of(otherAt);
    expect(n && n->left == 1.5f && n->right == -2.5f, "copy: each float in its own member");
    expect(n && n->text == "deep sea" && n->list.size() == 3 && n->list[2] == 7 && n->plain == probe->plain.get(), "text, list and plain pointer imported");
    expect(o && o->value == 41 && n && others().get(n->other) == o, "ptr->handle: the other object is adopted from its own shell");
    expect(o && probes().get(o->back) == n, "ptr->handle: a pointer back finds the owner that is being imported");
    expect(n && native64::shellAddress(n->plain) == probe->plain.address && (reinterpret_cast<uintptr_t>(n) >> 32) != 0, "the owner lies above 4 GB, its shells below");
    native64::exportEverything();
    expect(std::memcmp(&before, probe, sizeof before) == 0, "an unchanged object comes back word for word (its text and list blocks, too)");
    if (n && o) {
        n->left = 8; n->text = "a longer text than before"; n->list.push_back(9); o->value = 42;
#if defined(_WIN32) && !defined(BSP_CHECK_ADDRESSES)
        for (const void* p : {static_cast<const void*>(n), static_cast<const void*>(o),
                              static_cast<const void*>(n->text.data()), static_cast<const void*>(n->list.data())})
            expect(reinterpret_cast<uintptr_t>(p) >= (8ull << 30), "owners and grown buffers start at or above 8 GB");
#endif
        native64::exportEverything();
        expect(probe->left == 8 && probe->text.view() == "a longer text than before" && probe->list.count == 4 && probe->list[3] == 9, "changes go back to the shell");
        expect(other->value == 42 && probe->other.address == otherAt && other->back.address == self, "a change of the OTHER owner goes back, too");
    }
    // garbage is refused, with the field's name
    const ProbeShell good = *probe;
    const auto refused = [&](const char* field) {
        bsp_owners_reset(); why[0] = 0;
        expect(ProbeTwin::importShell(self, known, why, sizeof why) == 0 && std::strstr(why, field), field);
        expect(probes().size() == 0, "a refused import leaves no owner");
        *probe = good;
    };
    probe->other.address = 0x3F800000; refused("other +C");
    probe->text.length = -3; refused("text +10");
    probe->text.characters.address = 0x12; refused("text +10 characters");
    probe->list.count = 99; refused("list +18");
    probe->list.items.address = 0x40; refused("list +18 items");
    probe->plain.address = 0xFFFFFFFF; refused("plain +24");
    bsp_owners_reset();
}

// ---- the settings: words at fixed places of the exe, over to the owner and back; a value that is no bool comes back as it was
using SettingsTwin = native64::FixedTwin<ocean::OceanSettings, native64::OceanSettingsMarshal, &ocean::settings>;
void testSettings() {
    u8& floats = *x32::gp<u8>(game::exe::var::ocean::hasHalfFloats);
    s32& quality = *x32::gp<s32>(game::exe::var::ocean::quality);
    char why[240] = "";
    floats = 0x37; quality = -5;
    expect(SettingsTwin::checkFixed(why, sizeof why) == 1, "fixed words: the round trip holds for every value");
    SettingsTwin::importFixed();
    expect(ocean::settings().hasHalfFloats == 0x37 && ocean::settings().askedQuality == -5, "fixed words imported");
    ocean::forgetQuality();
    native64::exportEverything();
    expect(quality == 0 && floats == 0x37, "fixed words go back with every export");
    bsp_owners_reset();
    expect(ocean::settings().hasHalfFloats == 0 && ocean::settings().askedQuality == 0, "a reset forgets the settings, too");
    quality = 2;
    native64::exportEverything();                                         // a run that never took the settings in (the occlusion rows, 20.12)
    expect(quality == 2 && floats == 0x37, "settings that were not taken in leave the exe's words alone");
}

// ---- 2. the life of the sea
using ocean::OceanLife; using ocean::Legacy32_OceanLife; using ocean::seas;
enum Row : u32 { kConstruct = 0xBA6C40, kDestruct = 0xBA24B0, kQuality = 0xBA6BD0 };
void row(u32 va, u32 self, std::initializer_list<u32> arguments) {
    for (x32::Rep* r : installed()) {
        if (r->va != va) continue;
        x32::Cpu& c = *x32::cur();
        static const u32 stack = addressOf(lowBlock(1u << 16)) + (1u << 15);
        c.esp = stack; c.ecx = self;
        u32 at = stack;
        for (u32 a : arguments) x32::m32(at += 4) = a;
        r->fn(c);
        return;
    }
    expect(false, "a row of the sea is missing");
}
template <class T> void fill(Ref<T>& place) { place.address = object(); }
Legacy32_OceanLife* prepared() {                                          // what the exe's base constructor and material function would have made
    auto* sea = static_cast<Legacy32_OceanLife*>(lowBlock(sizeof(Legacy32_OceanLife)));
    return sea;
}
void furnish(Legacy32_OceanLife* sea) {
    std::memset(static_cast<void*>(sea), 0, sizeof *sea);
    fill(sea->reflectionTargets); fill(sea->refractionTargets); fill(sea->reflection); fill(sea->refraction); fill(sea->depth); fill(sea->grid);
    sea->grid->geometry.address = object();
    fill(sea->generator);
    fill(sea->generator->streams[0]);
}
void testLife() {
    Legacy32_OceanLife* sea = prepared();
    const u32 self = addressOf(sea);
    ownerSink() = [](const char* text, bool fatal) { if (fatal) throw text; };
    furnish(sea);
    ocean::settings() = {};
    *x32::gp<u8>(game::exe::var::ocean::hasHalfFloats) = 1;                // as the start of the program leaves it; nobody told the settings
    row(kConstruct, self, {0, 0});
    expect(ocean::settings().hasHalfFloats == 1, "a sea takes the word of the exe when it is made");
    const game::Handle first = seas().handleOf(self);
    OceanLife* life = seas().get(first);
    expect(life && life->shadow && life->shadowCamera && life->shadowTargets && !life->gridPoints, "construct: the owner has the shadow camera, its picture and targets");
    expect(sea->shadow.address == 0 && sea->shadowCamera.address == 0 && sea->shadowTargets.address == 0, "the shell holds no second pointer to what the owner has");
    if (!life) return;
    const ocean::ShadowParts parts = ocean::shadowPartsOf(sea);
    expect(parts.camera && parts.picture == native64::shellAddress(life->shadow) && parts.camera == native64::shellAddress(life->shadowCamera) && parts.targets == native64::shellAddress(life->shadowTargets), "the drawing of the sea gets the shadow parts of the owner");
    row(kQuality, self, {1});
    const u32 grid1 = native64::shellAddress(life->gridPoints);
    row(kQuality, self, {2});
    const u32 grid2 = native64::shellAddress(life->gridPoints);
    expect(grid1 && grid2 && grid1 != grid2 && deleted[grid1] == 1 && deleted[grid2] == 0, "a new grid lets go of the old one, once");
    expect(ocean::settings().askedQuality == 2 && sea->gridPoints.address == 0, "the quality asked for is kept; the shell's word of the grid stays empty");
    const u32 shadow = native64::shellAddress(life->shadow), targets = native64::shellAddress(life->shadowTargets);
    row(kDestruct, self, {});
    expect(seas().size() == 0 && seas().get(first) == nullptr && seas().of(self) == nullptr, "destruct: the owner is gone, its old handle finds nothing");
    expect(deleted[grid2] == 1 && deleted[shadow] == 1 && deleted[targets] == 1, "destruct lets go of grid, picture and targets, once each");

    furnish(sea);
    row(kConstruct, self, {0, 1});                                        // the same address again
    const game::Handle second = seas().handleOf(self);
    OceanLife* fresh = seas().get(second);
    expect(fresh && !(second == first) && fresh->gridPoints == nullptr && native64::shellAddress(fresh->shadow) != shadow && seas().get(first) == nullptr,
           "a sea at the same address gets a fresh owner; the old handle still finds nothing");
    row(kDestruct, self, {});
    expect(seas().size() == 0, "no owner is left");

    furnish(sea);                                                         // a sea made before its owner (a captured state)
    fill(sea->gridPoints); fill(sea->shadow); fill(sea->shadowCamera); fill(sea->shadowTargets);
    const u32 taken = sea->gridPoints.address;
    row(kQuality, self, {0});
    expect(deleted[taken] == 1 && seas().size() == 1 && sea->shadow.address == 0 && seas().of(self)->shadow != nullptr, "a sea without an owner is taken over: one holder only");
    row(kDestruct, self, {});
    expect(seas().size() == 0, "and it ends like any other");
}
}  // namespace

// the game's qsort (crt2008_shim.cpp) is linked as it is; the maths of that unit is not used here
extern "C" {
#define STUB1(n) double crt2008_##n(double x, unsigned) { return x; }
#define STUB2(n) double crt2008_##n(double x, double, unsigned) { return x; }
STUB1(sin) STUB1(cos) STUB1(tan) STUB1(asin) STUB1(acos) STUB1(atan) STUB1(exp) STUB1(log) STUB1(log10) STUB1(sinh) STUB1(cosh) STUB1(tanh) STUB2(atan2) STUB2(pow) STUB2(fmod)
int crt2008_mut = 0; unsigned crt2008_bad_access = 0;
}
// ---- 3. the puffs of a kind of cloud: native methods, with the game behind the bridge faked
namespace effects::bridge {
std::map<u32, int> letGone;                                               // puffs let go, by address
std::map<u32, int> freed;                                                 // blocks of the game's heap given back
int madeCount = 0;
Puff* makePuff(s32 number, Vec3 place, float angle, float size) {
    auto* puff = static_cast<Puff*>(lowBlock(sizeof(Puff)));
    std::memset(static_cast<void*>(puff), 0, sizeof *puff);
    puff->users = 1; puff->number = number; puff->place = place; puff->angle = angle; puff->size = size;
    ++madeCount;
    return puff;
}
void letGoPuff(Puff* puff) { ++letGone[native64::shellAddress(puff)]; }
void releaseBlock(u32 block) { ++freed[block]; }
void lookAt(Matrix* view, Vec3, Vec3, Vec3) { std::memset(static_cast<void*>(view), 0, sizeof *view); }
float random(float low, float high) { static float at = 0.25f; at = at * 3.7f - std::floor(at * 3.7f); return low + (high - low) * at; }
void writeQuad(const Legacy32_CloudKind*, const Puff*, u32) {}
}  // namespace effects::bridge
namespace {
using effects::CloudKind; using effects::CloudPuffs; using effects::Puff; using effects::cloudKinds; using effects::puffsOf;
using CloudMarshal = native64::CloudPuffsMarshal;
CloudKind* newKind() {
    auto* kind = static_cast<CloudKind*>(lowBlock(sizeof(CloudKind)));
    std::memset(static_cast<void*>(kind), 0, sizeof *kind);
    kind->lowest = {1e10f, 1e10f, 1e10f}; kind->highest = {-1e10f, -1e10f, -1e10f};
    return kind;
}
std::string order(const CloudPuffs& owner) { std::string text; for (const Puff* puff : owner.puffs) text += std::to_string(puff->number) + " "; return text; }
void testClouds() {
    bsp_owners_reset();
    CloudKind* shell = newKind();
    const u32 at = addressOf(shell);
    CloudPuffs& owner = puffsOf(shell);
    expect(cloudKinds().of(at) == &owner && (reinterpret_cast<uintptr_t>(&owner) >> 32) != 0 && owner.puffs.empty(), "a kind gets an owner above 4 GB");
    int rooms[5], i = 0;
    for (const float x : {0.0f, 100.0f, 200.0f, 300.0f, 400.0f}) { owner.addPuff({x, 0, 0}, 0, 10); rooms[i++] = owner.room; }
    expect(rooms[0] == 1 && rooms[1] == 2 && rooms[2] == 4 && rooms[3] == 4 && rooms[4] == 8, "the room of the list grows as the game's list does: twice, at least 1");
    const int made = effects::bridge::madeCount;
    owner.addPuff({1, 0, 0}, 0, 10);
    expect(owner.puffs.size() == 5 && effects::bridge::madeCount == made, "a puff where one is already is not made");
    expect(shell->radius == 410.0f && shell->lowest.x == -10.0f && shell->highest.x == 410.0f, "the radius and the box of the kind (in the shell) follow the puffs");
    // the exe's larger of two (BC4053): a not-a-number puff gives not-a-number, std::max would keep the old radius
    CloudKind* nanKind = newKind();
    CloudPuffs& nanOwner = puffsOf(nanKind);
    nanOwner.addPuff({std::nanf(""), 0, 0}, 0, 10);
    expect(std::isnan(nanKind->radius), "the exe's order of larger of two: a not-a-number place gives a not-a-number radius");

    // the game's qsort over plain indices: puffs less than 1 m apart count as equal and stay where the exe's qsort leaves them
    CloudKind* sortKind = newKind();
    CloudPuffs& sorted = puffsOf(sortKind);
    sortKind->radius = 100.0f;
    const float xs[] = {14.4f, 0.3f, 20.0f, 5.2f, 9.9f, 0.0f, 20.5f, 10.5f, 5.0f, 14.0f, 0.6f, 9.0f, 33.0f, 33.4f};
    for (const float x : xs) { auto* puff = effects::bridge::makePuff(static_cast<s32>(sorted.puffs.size()), {x, 0, 0}, 0, 1); sorted.puffs.push_back(puff); }
    sorted.room = 16;
    sorted.sortFrom({1, 0, 0});
    expect(order(sorted) == "1 10 5 3 8 4 11 7 0 9 2 6 13 12 " || (std::printf("order: %s\n", order(sorted).c_str()), false), "the farthest first, equal ones in the order of the game's qsort");

    // taking over a kind the game made before its owner: its list goes to the owner, the shell keeps none, the block of the game goes back once
    bsp_owners_reset();
    CloudKind* old = newKind();
    old->puffs.capacity = 4; old->puffs.count = 3;
    old->puffs.items.address = addressOf(lowBlock(16));
    for (int k = 0; k < 3; ++k) old->puffs.items.get()[k].address = addressOf(effects::bridge::makePuff(k, {float(k), 0, 0}, 0, 1));
    const u32 block = old->puffs.items.address;
    CloudPuffs& taken = puffsOf(old);
    expect(taken.puffs.size() == 3 && taken.room == 4 && old->puffs.items.address == 0 && old->puffs.count == 0 && old->puffs.capacity == 0, "a kind made before its owner: one holder only");
    expect(effects::bridge::freed[block] == 1, "the exe's block of the list is given back once");

    // the list in the shell and back (the twin judge)
    bsp_owners_reset();
    CloudKind* twin = newKind();
    twin->puffs.capacity = 4; twin->puffs.count = 2;
    twin->puffs.items.address = addressOf(lowBlock(16));
    Puff* first = effects::bridge::makePuff(0, {0, 0, 0}, 0, 1);
    Puff* second = effects::bridge::makePuff(1, {50, 0, 0}, 0, 1);
    twin->puffs.items.get()[0].address = addressOf(first); twin->puffs.items.get()[1].address = addressOf(second);
    native64::Check check; check.known = known;
    CloudPuffs mirror(twin);
    expect(CloudMarshal::importFrom(*twin, mirror, check) && mirror.puffs.size() == 2 && mirror.room == 4 && mirror.puffs[1] == second, "the list of a shell is imported");
    CloudKind* copy = newKind(); *copy = *twin;
    CloudMarshal::exportTo(mirror, *copy);
    expect(std::memcmp(copy, twin, sizeof *copy) == 0, "an unchanged list comes back word for word");
    mirror.room = 8; mirror.puffs.push_back(effects::bridge::makePuff(2, {80, 0, 0}, 0, 1)); mirror.puffs.push_back(effects::bridge::makePuff(3, {90, 0, 0}, 0, 1));
    CloudMarshal::exportTo(mirror, *copy);
    expect(copy->puffs.count == 4 && copy->puffs.capacity == 8 && copy->puffs.items.address != twin->puffs.items.address && copy->puffs.items.get()[3].address == addressOf(mirror.puffs[3]), "a longer list goes back with the capacity the game would have: its room");
    CloudPuffs roomier(twin); native64::Check again; again.known = known;
    CloudKind* same = newKind(); *same = *twin;
    CloudMarshal::importFrom(*twin, roomier, again);
    roomier.room = 16;                                                    // the same puffs, a larger room: the game grew its list once
    CloudMarshal::exportTo(roomier, *same);
    expect(same->puffs.capacity == 16 && same->puffs.count == 2 && same->puffs.items.get()[1].address == addressOf(second), "the room alone is given back, too");
    const auto refused = [&](const char* what, const char* field) {
        CloudPuffs again(twin); native64::Check bad; bad.known = known;
        expect(!CloudMarshal::importFrom(*twin, again, bad) && std::strstr(bad.why, field), what);
    };
    twin->puffs.count = 9; refused("a count above the room is refused", "puffs +1C");
    twin->puffs.count = 2; twin->puffs.items.get()[1].address = 0x3F800000; refused("a puff that lies in no block is refused", "puffs +1C item");
    twin->puffs.items.get()[1].address = 0; refused("an empty place in the list is refused (the judge: the exe reads address 0C there)", "puffs +1C item");
    twin->puffs.items.get()[1].address = addressOf(second);
    {                                                                     // a made-up count of 2^30 pointers is 0 bytes in 32 bits: it passed the check, and the import then walked 2^30 places (judge, BC3EF0, 20.12)
        native64::Check wide; wide.known = known;
        expect(!wide.block(addressOf(lowBlock(16)), 0x40000000, 4, "wide") && std::strstr(wide.why, "4 GB"), "a count of 2^30 pointers is a block of 4 GB, not 0 bytes");
        expect(wide.block(addressOf(lowBlock(16)), 2, 4, "narrow"), "a small list in a known block passes");
    }

    // ending: every puff let go once, in order
    bsp_owners_reset();
    CloudKind* ending = newKind();
    CloudPuffs& last = puffsOf(ending);
    Puff* a = effects::bridge::makePuff(0, {0, 0, 0}, 0, 1); Puff* b = effects::bridge::makePuff(1, {9, 0, 0}, 0, 1);
    last.puffs.push_back(a); last.puffs.push_back(b);
    last.end();
    expect(effects::bridge::letGone[addressOf(a)] == 1 && effects::bridge::letGone[addressOf(b)] == 1 && last.puffs.empty(), "ending lets go of every puff, once");
    bsp_owners_reset();
}

// ---- 4. the curves' pool: its blocks come from the fake game's heap, 0x904 bytes, the number of the block in the word behind each place
}  // namespace
namespace effects::bridge {
void* makeSlab() { return lowBlock(CurvePool::kSlabBytes); }
void numberSlab(void* slab, std::uint32_t number) { for (u32 i = 0; i < CurvePool::kPlaces; ++i) x32::m32(addressOf(slab) + 16 * i + 12) = number; }
std::uint32_t blockNumberOf(const void* place) { return x32::m32(addressOf(place) + 12); }
}  // namespace effects::bridge
namespace shared_weak_owner::bridge {
void* makeSlab() { return effects::bridge::makeSlab(); }
void numberSlab(void* p, std::uint32_t n) { effects::bridge::numberSlab(p, n); }
std::uint32_t blockNumberOf(const void* p) { return effects::bridge::blockNumberOf(p); }
}
namespace {
void testCurvePool() {
    auto& weak = shared_weak_owner::WeakHandleOwner::get().pool;
    game::Handle old;
    auto* slot = weak.take(&old);
    expect(slot && old && weak.resolve(old) == slot, "weak handle resolves");
    bool returned = false;
    std::thread unload([&] { returned = shared_weak_owner::WeakHandleOwner::get().pool.give(slot); });
    unload.join();
    expect(returned && !weak.resolve(old), "stale weak handle finds nothing");
    expect(weak.take() == slot && !weak.resolve(old), "weak slot reused with a new generation");
    // Stay within the first block so the fake heap is never shared by workers.
    void* takenBy[4][16] = {};
    std::thread workers[4];
    for (int i = 0; i < 4; ++i) workers[i] = std::thread([&, i] {
        for (auto& place : takenBy[i]) place = shared_weak_owner::WeakHandleOwner::get().pool.take();
    });
    for (auto& worker : workers) worker.join();
    for (auto& batch : takenBy) for (auto place : batch)
        expect(place && weak.give(place), "workers took distinct weak slots");
    using effects::CurvePool;
    auto* pool = new CurvePool();
    // places come out as the exe's pool gives them: block 0, place 0 first, then 1, 2 ...; a second block when the first is full
    std::vector<void*> taken;
    for (u32 i = 0; i < 130; ++i) taken.push_back(pool->take());
    expect(pool->slabs.size() == 2 && taken[0] == pool->slabs[0].places && taken[1] == static_cast<char*>(taken[0]) + 16 && taken[127] == static_cast<char*>(taken[0]) + 127 * 16, "places come out in the exe's order (block 0, place 0, 1, 2 ...)");
    expect(taken[128] == pool->slabs[1].places && effects::bridge::blockNumberOf(taken[129]) == 1 && effects::bridge::blockNumberOf(taken[5]) == 0, "the 129th place is the first of block 1; every place holds the number of its block");
    expect(pool->room == 32 && pool->firstWithSpace == 1, "the room of the list of blocks starts at 32; the first block with space is the second");
    // the last place given back goes out first, from any block; the lowest block with a free place is where a take looks
    expect(pool->give(taken[3]) && pool->give(taken[7]) && pool->firstWithSpace == 0, "a give in block 0 makes block 0 the first with space");
    expect(pool->take() == taken[7] && pool->take() == taken[3], "the last place given back goes out first");
    // generations: a handle names one life of one place
    game::Handle first;
    void* place = pool->take(&first);
    expect(place == static_cast<char*>(taken[128]) + 2 * 16 && pool->resolve(first) == place && pool->handleOf(place) == first, "a handle finds its place while the place is in use");
    expect(pool->give(place), "a place in use goes back");
    expect(pool->resolve(first) == nullptr, "stale handle finds nothing");
    game::Handle second;
    void* again = pool->take(&second);
    expect(again == place && pool->resolve(first) == nullptr && pool->resolve(second) == place && !(first == second), "the place comes out again with a new generation; the old handle still finds nothing");
    // a place given back twice, an address that is no place
    expect(pool->give(again) && !pool->give(again), "a place given back twice is refused");
    expect(!pool->give(lowBlock(32)), "an address that lies in no block of the pool is refused");
    // the room of the list of blocks grows twice plus two: 32 blocks fill it, the 33rd grows it
    CurvePool grown;
    for (u32 i = 0; i < 32 * 128; ++i) grown.take();
    expect(grown.room == 32, "32 blocks fit the first room");
    grown.take();
    expect(grown.room == 66 && grown.slabs.size() == 33, "the 33rd block grows the room to twice plus two");
    // a handle of a place that was never taken, and one of a block that does not exist
    expect(pool->resolve(game::Handle{(99u << 7) | 3u, 1u}) == nullptr && pool->resolve(game::Handle{}) == nullptr && !pool->handleOf(lowBlock(16)), "a handle of no block finds nothing");
    delete pool;
}
}  // namespace

#if defined(_WIN32)
long CALLBACK onCrash(EXCEPTION_POINTERS* e) {                             // where in the program (compare with t.map) and which address it touched
    const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr));
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION)
        std::printf("FAIL the test crashed at +%llX, address %llX\n", static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(e->ExceptionRecord->ExceptionAddress) - base),
                    static_cast<unsigned long long>(e->ExceptionRecord->ExceptionInformation[1]));
    return EXCEPTION_CONTINUE_SEARCH;
}
#endif
int main() {
#if defined(_WIN32)
    AddVectoredExceptionHandler(1, &onCrash);
#endif
    std::setvbuf(stdout, nullptr, _IONBF, 0);                             // a crash must not swallow what failed before it
    if (!openLow()) { std::printf("FAIL no memory below 4 GB\n"); return 2; }
    table = addressOf(lowBlock(4 * 256));
    for (u32 i = 0; i < 256; ++i) x32::m32(table + 4 * i) = kSlots + i;
    x32::m32(game::exe::var::mission::renderer) = object();               // on the page of the settings word
    testRules();
    testSettings();
    testLife();
    testClouds();
    testCurvePool();
    std::printf(bad ? "native64_test: %d failures\n" : "native64_test: all rules, the life of the sea, the puffs of a cloud and the pool of the curves right\n", bad);
    return bad != 0;
}
