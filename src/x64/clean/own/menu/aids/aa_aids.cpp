// aa_aids.cpp - what helps a player at the anti-aircraft guns against high planes, in the game (rules and their test: aa_aids.h). Module "aa_aids",
// [aa_aids] of bsp_ultra.ini. Reads only; no field of the game is written. Ways in:
//   6394B0 InGameHudMarkersScreen_UpdateScreenHeading, once in every update of the HUD's marks (6435D0) before the game places its own: the lead mark
//          of the plane aimed at (the game's own mark, 63E950, made anew every frame as 640A20 does it for a player in a plane), binoculars up or not
//   BBD310 the sky step, once for every picture, paused or not: the far marks to the renderer (far_marks_packet.h)
//   4C40A0 Game_UpdateInMissionSubsystems, every game update: the warning. Known is what the lists of the side's reconnaissance hold; how it is held
//          (radar or eyes) comes from the recon pass itself (hooks.sensed, ships/detection.cpp)
//   aa_hooks.h: the text and the colour of a plane's label, the bursts of the flak
#include "../menu.h"
#include "../../shared/exe_fields.h"
#include "../../shared/mission_end.h"
#include "../../ai/units.h"
#include "../../ai/ai_calls.h"
#include "../../ships/detection.h"
#include "../../weapons/clock.h"
#include "../../weapons/scale_fire.h"
#include "../../weapons/aa/aa_layers_shots.h"                               // reachOf: how far a shell gets against a plane at this height, the crews' own rule ([aa] layers)
#include "../../weapons/parts/weapon_group_ids.h"
#include "../../scene/scene_walk.h"
#include "../../../../renderer/src/host_dx11/far_marks_packet.h"
#include "../../../../d3d9/ring.h"
#include "../../shared/player_text.h"
#include "aa_aids.h"
#include "../../shared/mesh_levels.h"
#include "aa_hooks.h"
#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <unordered_map>

namespace x32 { void glog(const char* format, ...); }
namespace x32::gfx { struct Lock { Lock(); ~Lock(); }; }                    // d3d9/facade.h: every ring call is made under it
namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }

namespace aa_aids {
namespace {
using namespace ::menu;
using ::game::ai::Squadron;
using AiUnit = ::game::ai::Unit;
struct Settings { bool lead, label, warning; float planeShare, puffShare, puffSeconds, puffMetres, body; int mostPuffs; float logSeconds; WarnRules warn; };
const Settings& settings() {
    static const Settings s = [] {
        const auto on = [](const char* key) { return ultra::IniInt("aa_aids", key, 0) != 0; };
        const auto number = [](const char* key, float usual, float least, float most) { const float v = ultra::IniFloat("aa_aids", key, usual); return v >= least && v <= most ? v : usual; };
        Settings v{on("lead"), on("label"), on("warning"), number("plane_px", 0.0f, 0.0f, 12.0f) / 1080.0f, number("puff_percent", 0.0f, 0.0f, 2.0f) / 100.0f,
                   number("puff_s", 4.0f, 0.5f, 20.0f), number("puff_m", 12.0f, 1.0f, 100.0f), number("body", 0.4f, 0.05f, 1.0f),
                   static_cast<int>(number("puffs_most", 96.0f, 0.0f, 256.0f)), number("log_s", 0.0f, 0.0f, 600.0f), {}};
        v.warn.gap = number("warn_gap_s", v.warn.gap, 1.0f, 600.0f);
        v.warn.farthest = number("warn_minutes", v.warn.farthest, 1.0f, 120.0f);
        v.warn.together = number("warn_group_m", v.warn.together, 0.0f, 20000.0f);
        return v;
    }();
    return s;
}
constexpr int kSelectionPlace = 80;
constexpr u32 kNarrativeOfGame = 8680;                                    // as weapons/parts/weapon_groups.cpp sayOnPlane
constexpr s32 kSides = 2;

template <class T> T* at(u32 address) { return reinterpret_cast<T*>(static_cast<uintptr_t>(address)); }
template <class T> T read(const void* of, u32 offset) { return field<T>(of, offset); }
V vec(const Vec3& v) { return {v.x, v.y, v.z}; }
V placeAt(const AiUnit* u) { return vec(::game::ai::positionOf(u)); }
V velocityOf(const AiUnit* u) { alignas(16) Vec3 v{}; return vec(*callVirtual<const Vec3*>(u, exe::slot::entity::velocityOf / 4, {&v})); }
bool isPlane(const AiUnit* u) { return ::game::ai::isKind(u, ::game::ai::kPlane); }
bool lives(const AiUnit* u) { return u && u->isActive(); }
const AiUnit* playerUnit() { const AiUnit* u = owners::playerObject<hot::Ref<AiUnit>>().get(); return lives(u) ? u : nullptr; }

// ---- the guns in hand: those of the AA group of the player's ship or battery
namespace gun_at {                                                          // weapons/game_types.h Gun, GunClass, Ammunition, ShotClass
constexpr u32 cls = 1012, kind = 128, addsOwnVelocity = 149, ammunition = 116, ammunitionSize = 72, shot = 52;
}
struct Shot { GAP(0, 50); float speed, lifeTime; GAP(58, 60); float range; };   // ShotClass, as aa_layers asks for it
static_assert(offsetof(Shot, speed) == 0x50 && offsetof(Shot, lifeTime) == 0x54 && offsetof(Shot, range) == 0x60);
constexpr s32 kGunKind = 32, kDualPurpose = 6;
struct Shell { const void* gun = nullptr; const Shot* shot = nullptr; float speed = 0, reach = 0; bool addsOwn = false; };   // reach: the longest it has
Shell shellAgainstPlanes(const void* gun) {                                 // as the crew chooses it (weapons/gun.h crewAcceptsTarget): these guns have shells and flak
    const u32 cls = read<u32>(gun, gun_at::cls), all = cls ? read<u32>(at<u8>(cls), gun_at::ammunition) : 0;
    const u32 shot = all ? read<u32>(at<u8>(all), (read<s32>(at<u8>(cls), gun_at::kind) == kDualPurpose ? gun_at::ammunitionSize : 0) + gun_at::shot) : 0;
    if (!shot) return {};
    const Shot* const view = at<const Shot>(shot);
    return {gun, view, view->speed, aa_layers::ceilingOf(view), read<u8>(at<u8>(cls), gun_at::addsOwnVelocity) != 0};
}
struct GunsInHand { const AiUnit* unit = nullptr; std::vector<Shell> shells; float time = -1.0f; };
// the player's unit when he holds its AA group, else null; the guns are counted twice a second (they are shot away)
GunsInHand heldGuns;
const GunsInHand& gunsInHand() {
    auto& g = heldGuns;
    const AiUnit* const own = playerUnit();
    const void* const view = owners::view<hot::Ref<void>>().get();
    const u32 screen = view ? read<u32>(view, kSelectionPlace) : 0;
    const bool holds = own && !isPlane(own) && exe_fields::plausible(screen) && read<u32>(at<u8>(screen), 68) == static_cast<u32>(weapon_groups::WeaponGroup::AntiAir);
    if (!holds) { g.unit = nullptr; g.shells.clear(); return g; }
    const float now = ::weapons::gameTime();
    if (g.unit == own && now >= g.time && now - g.time < 0.5f) return g;
    g = {own, {}, now};
    for (const AiUnit* part = own->firstPart.get(); part; part = part->nextPart.get())
        if (callVirtual<bool>(part, 23, {kGunKind}) && call<bool>(exe::fn::gun::isAntiAir, part) && call<bool>(exe::fn::gun::isOperational, part))
            if (const Shell s = shellAgainstPlanes(part); s.speed > 1.0f) g.shells.push_back(s);
    std::sort(g.shells.begin(), g.shells.end(), [](const Shell& a, const Shell& b) { return a.reach > b.reach; });
    return g;
}
// the meeting point of a shell of this gun with the plane: the crews' own lead
struct Meeting { V point; float distance = 0; };
Meeting meet(const Shell& s, const AiUnit* own, const AiUnit* plane) {
    const Vec3 muzzle = ::game::ai::positionOf(static_cast<const AiUnit*>(s.gun));
    alignas(16) Vec3 ownSpeed{}, point{};
    if (s.addsOwn) ownSpeed = *callVirtual<const Vec3*>(own, exe::slot::entity::velocityOf / 4, {&ownSpeed});
    Meeting m;
    callRegisters(exe::fn::crew::leadTarget, &muzzle, plane, {s.speed, &ownSpeed, &point, &m.distance});
    m.point = vec(point);
    return m;
}
// the first (longest) gun in hand whose shell gets there
const Shell* gunFor(const GunsInHand& hand, const AiUnit* plane, Meeting* where) {
    for (const Shell& s : hand.shells) {
        const Meeting m = meet(s, hand.unit, plane);
        if (m.distance > aa_layers::reachOf(s.shot, m.point.y)) continue;
        if (where) *where = m;
        return &s;
    }
    return nullptr;
}

// ---- what the side of the player knows. The planes of a squadron are known with it
struct KnownRecord { u32 unknown00; Ref<AiUnit> unit; };
struct KnownNode { u32 unknown00; Ref<KnownNode> next; Ref<KnownRecord> record; };
struct Knowledge { u8 unknown000[0xDE8]; Ref<KnownNode> contacts; };         // as ai/tactics.cpp and gun_ring.cpp read it
template <class F> void eachKnownSquadron(s32 side, F&& each) {
    if (side < 0 || side >= kSides) return;
    const auto* const k = callRegisters<const Knowledge*>(exe::fn::entity::knowledgeOf, side, 0);
    int guard = 0;
    for (const KnownNode* n = k ? k->contacts.get() : nullptr; n && ++guard < 6000; n = n->next.get()) {
        const AiUnit* const u = n->record ? n->record->unit.get() : nullptr;
        if (u && lives(u) && u->side != side && ::game::ai::isKind(u, ::game::ai::kSquadron)) each(static_cast<const Squadron*>(u));
    }
}
template <class F> void eachPlane(const Squadron* s, F&& each) {
    for (s32 i = 0; i < std::min(s->planeCount, 5); ++i) if (const AiUnit* const p = s->planes[i].get(); lives(p)) each(p);
}

// ---- the lead mark
struct FogMarker { u32 table; Ref<Widget> icon; };
struct MarkersScreen {                                                      // InGameHudMarkers (src/game/ui/gui/markers_support/markers.h)
    GAP(0, 1C);
    Ref<AiUnit> target; GAP(20, 28);
    u8 isHidden; GAP(29, 8C);
    Ref<Widget> page;
    Vector<Ref<FogMarker>> leads;                                           // the first usedLeads live until the next update, the others go at the end of this one
    s32 usedLeads;
};
static_assert(offsetof(MarkersScreen, target) == 0x1C && offsetof(MarkersScreen, isHidden) == 0x28 && offsetof(MarkersScreen, page) == 0x8C && offsetof(MarkersScreen, leads) == 0x90 && offsetof(MarkersScreen, usedLeads) == 0xA0);
bool project(const V& place, Vec3* onScreen) { const Vec3 p{place.x, place.y, place.z}; return callRegisters<bool>(exe::fn::hud::project, &p, onScreen); }
float fromMiddle(const V& place) { Vec3 s{}; return project(place, &s) ? std::hypot(s.x - 0.5f, s.y - 0.5f) : 9.0f; }

void drawLead(u32 screen) {
    static u32 before = 0;
    static float told = -1.0f;
    auto& all = *at<MarkersScreen>(screen);
    const GunsInHand& hand = gunsInHand();
    if (!settings().lead || !hand.unit || all.isHidden || !all.page || global<u8>(exe::var::data::showLeadMarkers) == 0) { before = 0; return; }
    struct One { const AiUnit* plane; Meeting m; };
    std::unordered_map<u32, One> found;
    std::vector<Candidate> candidates;
    const u32 ordered = all.target.address;
    eachKnownSquadron(hand.unit->side, [&](const Squadron* s) {
        eachPlane(s, [&](const AiUnit* p) {
            Meeting m;
            if (!gunFor(hand, p, &m)) return;                                // out of reach: no mark to aim at
            const u32 id = addressOf(p);
            found[id] = {p, m};
            candidates.push_back({id, fromMiddle(placeAt(p)), fromMiddle(m.point), id == ordered || (ordered && addressOf(s) == ordered)});
        });
    });
    before = aimedAt(candidates, before);
    const auto it = found.find(before);
    Vec3 mark{}, plane{};
    if (it == found.end() || !project(it->second.m.point, &mark)) return;
    void* const memory = ::game::allocate(sizeof(FogMarker));
    if (!memory) return;
    Ref<FogMarker> marker;
    marker.address = addressOf(call<FogMarker*>(exe::fn::render::BSP_HudBefogoMarker_Construct, memory, {all.page}));
    call(exe::fn::shared_library::appendPlain_640340, &all.leads, {&marker});
    ++all.usedLeads;
    call(exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, marker->icon.get(), {mark.x, mark.y});
    constexpr float kFullGap = 1.0f / 384.0f;                                // as 640A20: seen through while the plane stands in it
    const float gap = project(placeAt(it->second.plane), &plane) ? (mark.x - plane.x) * (mark.x - plane.x) + (mark.y - plane.y) * (mark.y - plane.y) : 0.0f;
    setAlpha(marker->icon.get(), std::min(1.0f, gap / kFullGap));
    if (const float now = ::weapons::gameTime(), every = settings().logSeconds; every > 0.0f && (now < told || now - told >= every)) {
        told = now;
        const V p = placeAt(it->second.plane), m = it->second.m.point, own = placeAt(hand.unit), v = velocityOf(it->second.plane);
        x32::glog("aa_aids: lead t %.1f plane %.0f %.0f %.0f speed %.0f %.0f %.0f own %.0f %.0f %.0f mark %.0f %.0f %.0f way %.0f on screen %.3f %.3f plane %.3f %.3f",
                  now, p.x, p.y, p.z, v.x, v.y, v.z, own.x, own.y, own.z, m.x, m.y, m.z, it->second.m.distance, mark.x, mark.y, plane.x, plane.y);
    }
}

// ---- the label
bool altitudeOf(const void* unit, char* to, std::size_t size) {
    const auto* const plane = static_cast<const AiUnit*>(unit);
    if (!settings().label || !lives(plane) || !isPlane(plane)) return false;
    altitudeText(to, size, placeAt(plane).y, ::scale_fire::settings().shownMetresPerKm, global<u8>(exe::var::settingsObject + 8) != 0);   // the game's switch of units, as the distance
    return true;
}
bool colourOf(const void* unit, float* rgb) {
    const auto* const plane = static_cast<const AiUnit*>(unit);
    if (!settings().label || !lives(plane) || !isPlane(plane)) return false;
    const GunsInHand& hand = gunsInHand();
    if (!hand.unit || hand.unit->side == plane->side) return false;           // no AA gun in hand, or a friend: the game's colour
    const Rgb c = gunFor(hand, plane, nullptr) ? kInReach : kOutOfReach;
    rgb[0] = c.r; rgb[1] = c.g; rgb[2] = c.b;
    return true;
}

// ---- the far marks
Puffs g_puffs;
std::mutex g_puffLock;
void burst(const float* place) {
    const std::lock_guard<std::mutex> guard(g_puffLock);
    g_puffs.add({place[0], place[1], place[2]}, ::weapons::gameTime(), settings().mostPuffs);
}
// the models of the planes marked in this picture: the walk over the scene (any thread) goes on drawing their smallest detail level where the game stops
// (at some 10 pixels).
// A reader can be descheduled. Rotating buffers alone gives no lifetime guarantee.
class MarkedModels {
    std::shared_mutex lock;
    std::vector<u32> models;
public:
    void publish(std::vector<u32>& next) {
        std::sort(next.begin(), next.end());
        std::unique_lock guard(lock);
        models.swap(next);
    }
    int level(const hot::Node& node) {
        std::shared_lock guard(lock);
        if (models.empty()) return -1;
        int up = 0;
        for (const hot::Node* n = &node; n && up < 16; n = n->parent.get(), ++up)
            if (std::binary_search(models.begin(), models.end(), addressOf(n))) return up;
        return -1;
    }
};
MarkedModels g_marked;
bool keepsLast(const hot::Node& node, float size, const ::game::MeshLevel& last) {
    const int up = g_marked.level(node);
    if (up >= 0) {
        static std::atomic<int> told{0};
        if (settings().logSeconds > 0.0f && told.load(std::memory_order_relaxed) < 60 && told.fetch_add(1) < 60) x32::glog("aa_aids: model kept: node %08X, %d under the plane, size %.5f, its last level %.5f .. %.5f", addressOf(&node), up, size, last.from, last.to);
        return true;
    }
    return false;
}
std::vector<u32> g_newModels;
void addPlane(std::vector<farmk::Mark>& to, const AiUnit* plane) {
    if (to.size() >= farmk::kMaxMarks) return;
    const u32 cls = read<u32>(plane, offsetof(exe_fields::Unit, unitClass));
    if (!cls) return;
    if (const u32 model = read<u32>(plane, offsetof(exe_fields::Ship, modelNode))) g_newModels.push_back(model);
    const float size = std::max(at<exe_fields::VehicleClass>(cls)->length, at<exe_fields::VehicleClass>(cls)->width);
    const V p = placeAt(plane);
    to.push_back({p.x, p.y, p.z, size * settings().body, settings().planeShare, size * 0.6f, 1.0f, farmk::kPlane});
}
void sendMarks() {
    static u32 lastFrame = ~0u, sent = 0;
    static bool some = false;
    if (settings().planeShare <= 0.0f && settings().puffShare <= 0.0f) return;
    if (!(*x32::ring::host_caps() & farmk::kHostCapFarMarks)) return;        // a renderer without them: nothing to send
    const u32 frame = x32::ring::frame();
    if (frame == lastFrame) return;                                          // the sky of another view of the same picture
    static std::vector<farmk::Mark> marks;
    marks.clear();
    g_newModels.clear();
    const auto* const game = owners::game<Ref<::game::ai::Game>>().get();
    const auto* const world = game ? game->world.get() : nullptr;
    const AiUnit* const own = playerUnit();
    if (world && own && settings().planeShare > 0.0f) {
        for (const AiUnit* u : world->chains[::game::ai::kSquadrons])
            if (lives(u) && u->side == own->side) eachPlane(static_cast<const Squadron*>(u), [&](const AiUnit* p) { if (p != own) addPlane(marks, p); });
        eachKnownSquadron(own->side, [&](const Squadron* s) { eachPlane(s, [&](const AiUnit* p) { addPlane(marks, p); }); });
    }
    const std::size_t planes = marks.size();
    g_marked.publish(g_newModels);
    if (world && settings().puffShare > 0.0f) {
        const float now = ::weapons::gameTime(), life = settings().puffSeconds;
        const std::lock_guard<std::mutex> guard(g_puffLock);
        for (const Puff& p : g_puffs.alive(now, life))
            if (marks.size() < farmk::kMaxMarks) marks.push_back({p.at.x, p.at.y, p.at.z, settings().puffMetres, settings().puffShare, 0.0f, puffShare(now - p.born, life), farmk::kPuff});
    }
    if (marks.empty() && !some) return;
    const farmk::Head head{static_cast<u32>(marks.size()), farmk::kVersion, frame, 0};
    const u32 bytes = static_cast<u32>(marks.size() * sizeof(farmk::Mark));
    {
        const x32::gfx::Lock lock;
        unsigned char* const p = x32::ring::begin(farmk::OP_FAR_MARKS, sizeof head + bytes, 0);
        if (!p) return;
        std::memcpy(p, &head, sizeof head);
        if (bytes) std::memcpy(p + sizeof head, marks.data(), bytes);
    }
    lastFrame = frame;
    some = !marks.empty();
    if (settings().logSeconds > 0.0f && sent++ % 600 == 0) x32::glog("aa_aids: far marks, frame %u: %u planes, %u bursts", frame, static_cast<u32>(planes), static_cast<u32>(marks.size() - planes));
}

// ---- the warning
struct Held { std::uint32_t senses; float time; };
std::unordered_map<const void*, Held>& g_held = *new std::unordered_map<const void*, Held>;                                // a target of the enemy in the air -> how the player's side holds it
std::mutex g_heldLock;
s32 g_ownSide = -1;
Warner g_warner;
bool g_anew = true;                                                          // another mission: the wait for the next look ends
void forgetMission() {
    heldGuns = {};
    g_newModels.clear();
    g_marked.publish(g_newModels);
    { const std::lock_guard<std::mutex> guard(g_heldLock); g_held.clear(); }
    { const std::lock_guard<std::mutex> guard(g_puffLock); g_puffs = Puffs{}; }
    g_warner = Warner{}; g_ownSide = -1; g_anew = true;
}
const ::game::mission_end::Registered kMissionEnd("aa aids", nullptr, &forgetMission);   // the clock need not go back over RESTART MISSION
void sensed(const detection::Pair& p, std::uint32_t senses) {                // any thread; no memory of the game is read
    if (p.observerSide != g_ownSide || p.observerSide == p.targetSide || p.targetState != 0) return;
    const std::lock_guard<std::mutex> guard(g_heldLock);
    Held& h = g_held[p.target];
    h = {(p.now >= h.time && p.now - h.time < 5.0f ? h.senses : 0u) | senses, p.now};
}
bool heldByRadar(const void* target, float now) {
    const auto it = g_held.find(target);
    return it != g_held.end() && now >= it->second.time && now - it->second.time < 10.0f && (it->second.senses >> ::realism::kRadar & 1);
}
struct GuestText { s32 length; u32 text; };
void say(const std::string& line) {                                         // behind what the mission says, never in its place
    static char text[256];                                                  // a static of the program: below 4 GB
    static GuestText said, empty;
    std::snprintf(text, sizeof text, "%s", line.c_str());
    said = {static_cast<s32>(std::strlen(text)), addressOf(&text[0])};
    empty = {0, addressOf(text + std::strlen(text))};
    void* const texts = ofGame<Ref<void>>(kNarrativeOfGame).get();
    if (texts) call(exe::fn::mission::appendNarrative, texts, {&said, &empty, 0});
}
void warn() {
    static float next = -1.0f, last = 0.0f;
    const float now = ::weapons::gameTime();
    const AiUnit* const own = playerUnit();
    g_ownSide = settings().warning && own ? own->side : -1;
    if (g_anew) { g_anew = false; next = -1.0f; last = now; }
    if (now < last) { next = -1.0f; const std::lock_guard<std::mutex> guard(g_heldLock); g_held.clear(); }
    last = now;
    if (!settings().warning || !own || isPlane(own) || now < next) return;
    next = now + 1.0f;
    std::vector<Found> known;
    {
        const std::lock_guard<std::mutex> guard(g_heldLock);
        eachKnownSquadron(own->side, [&](const Squadron* s) {
            const AiUnit* const leader = s->planes[0].get();
            if (s->planeCount <= 0 || !lives(leader)) return;
            bool radar = heldByRadar(s, now);
            eachPlane(s, [&](const AiUnit* p) { radar = radar || heldByRadar(p, now); });
            known.push_back({addressOf(s), placeAt(leader), velocityOf(leader), radar});
        });
        std::erase_if(g_held, [&](const auto& h) { return now < h.second.time || now - h.second.time > 30.0f; });
    }
    const Report r = g_warner.step(now, placeAt(own), known, settings().warn);
    if (!r.any) return;
    char bearing[8], height[24];
    std::snprintf(bearing, sizeof bearing, "%03d", r.bearing);
    altitudeText(height, sizeof height, r.height, ::scale_fire::settings().shownMetresPerKm, global<u8>(exe::var::settingsObject + 8) != 0);
    const std::string minutes = std::to_string(r.minutes);
    const std::string line = r.byRadar ? ::text::playerText("Radar: enemy aircraft, bearing %1, altitude %2, %3 min away.", {bearing, height, minutes})
                                       : ::text::playerText("Lookouts: enemy aircraft, bearing %1, altitude %2, %3 min away.", {bearing, height, minutes});
    say(line);
    const V o = placeAt(own);
    x32::glog("aa_aids: warning t %.1f \"%s\" plane %.0f %.0f %.0f own %.0f %.0f %.0f seconds %.0f known %u", now, ::text::inEnglish(line).c_str(), r.place.x, r.place.y, r.place.z,
              o.x, o.y, o.z, r.seconds, static_cast<u32>(known.size()));
}

// ---- round the functions of the game
x32::Fn g_headingNext = nullptr, g_skyNext = nullptr, g_updateNext = nullptr;
template <x32::Fn* NEXT, void (*DO)(u32)> void around(x32::Cpu& c) {
    const u32 self = c.ecx;
    (*NEXT)(c);
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    DO(self);
    c.eax = eax;
    c.ecx = ecx;
    c.edx = edx;
}
void afterSky(u32) { sendMarks(); }
// what the module sees, for test flights ([aa_aids] log_s)
void report() {
    static float told = -1.0f;
    const float now = ::weapons::gameTime(), every = settings().logSeconds;
    if (every <= 0.0f || (now >= told && now - told < every)) return;
    told = now;
    const AiUnit* const own = playerUnit();
    if (!own) return;
    int known = 0, radar = 0;
    float nearest = 1.0e9f;
    {
        const std::lock_guard<std::mutex> guard(g_heldLock);
        eachKnownSquadron(own->side, [&](const Squadron* s) {
            ++known;
            bool seen = heldByRadar(s, now);
            eachPlane(s, [&](const AiUnit* p) { seen = seen || heldByRadar(p, now); const V a = placeAt(p), b = placeAt(own); nearest = std::min(nearest, std::hypot(a.x - b.x, a.y - b.y, a.z - b.z)); });
            radar += seen ? 1 : 0;
        });
    }
    const GunsInHand& hand = gunsInHand();
    x32::glog("aa_aids: state t %.1f side %d plane %d, %d enemy groups known (%d by radar), the nearest plane at %.0f; %u guns in hand, longest %.0f; renderer draws far marks %d", now, own->side, isPlane(own), known, radar,
              nearest, static_cast<u32>(hand.shells.size()), hand.shells.empty() ? 0.0f : hand.shells[0].reach, (*x32::ring::host_caps() & farmk::kHostCapFarMarks) != 0);
}
void afterUpdate(u32) { warn(); report(); }
}  // namespace
}  // namespace aa_aids

namespace x32 {
// replace_install() calls it after the last row is in the table (clean\replace.cpp)
void aa_aids_install() {
    using namespace aa_aids;
    const Settings& s = settings();
    struct Hook { bool wanted; u32 va; Fn fn; Fn* next; };
    const Hook all[] = {{s.lead, ::game::exe::fn::hud::BSP_InGameHudMarkersScreen_UpdateScreenHeading, &around<&g_headingNext, &drawLead>, &g_headingNext},
                        {s.planeShare > 0.0f || s.puffShare > 0.0f, ::game::exe::fn::ocean::BSP_CloudManager_UpdateFrameAndInstances, &around<&g_skyNext, &afterSky>, &g_skyNext},
                        {s.warning, ::game::exe::fn::fx::updateInMission, &around<&g_updateNext, &afterUpdate>, &g_updateNext}};
    int on = 0, wanted = 0;
    for (const Hook& h : all) {
        if (!h.wanted) continue;
        ++wanted;
        const Fn f = wrap_fn(h.va, h.fn);
        if (f && f != h.fn) { *h.next = f; ++on; }
        else if (f) wrap_fn(h.va, f);                                        // our own wrap came back: put it back as it was
    }
    if (s.planeShare > 0.0f) hot::keepsLastLevel = &keepsLast;
    if (s.label) { hooks.altitude = &altitudeOf; hooks.colour = &colourOf; }
    if (s.puffShare > 0.0f && s.mostPuffs > 0) hooks.burst = &burst;
    if (s.warning) hooks.sensed = &sensed;
    glog("aa_aids: lead %d label %d warning %d, a far plane %.2f %% of the picture's height, a burst %.2f %%, at most %d; %d of %d functions wrapped", s.lead, s.label, s.warning, s.planeShare * 100.0f,
         s.puffShare * 100.0f, s.mostPuffs, on, wanted);
}
}  // namespace x32
extern "C" int x64_keep_aa_aids() { return 1; }
