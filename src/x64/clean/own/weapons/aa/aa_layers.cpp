// aa_layers.cpp - the ceiling of heavy anti-aircraft guns in the target lists ([aa] layers=1; rules: aa_layers.h). Module "aa_layers".
// UnitGunneryAi_Tick (864FE0) lists for a gun category only what is nearer than Unit::rangeOf[category], the reach of the tables: a high plane between
// that and the ceiling would never be offered to a gun. Goes ROUND the tick and says which unit asks; the list's first question about a target
// (ai/craft_guns.h craftGunAim) then raises the number for a high plane within reach of its height, for that one comparison (Listing::ask).
// Runs on the workers of the step's jobs, many units at once; the pilots steer round a ship by the same number (Bot_FlyToPointHeading 9FD570,
// Unit_LargestAaGunRange 7B5BE0).
// Also tells the shells the fuze of the day (aa_layers.h fuzeOfDay; the date: ships/mission_dates.h).
#include "own/shared/mission_end.h"
#include "../guns/guns_types.h"
#include "aa_layers_ini.h"
#include "../clock.h"                                                         // weapons::gameTime
#include "../../mission/day_clock.h"
#include "../../ships/mission_dates.h"
#include <algorithm>
#include <atomic>
#include <mutex>
#include <string>

namespace x32 { void glog(const char* format, ...); Fn wrap_fn(u32 va, Fn f); }

namespace aa_layers {
namespace {
using weapons::guns::Unit; using game::Ref; using game::s32; using game::u8; using game::u32;
struct GunneryAi { u8 unknown00[0x50]; Ref<Unit> unit; };
static_assert(offsetof(GunneryAi, unit) == 0x50);
constexpr s32 kCategories[2] = {5, 6};                                      // flak: its only ammunition; dual purpose: the second kind is for planes
constexpr s32 kUnitWithGuns = 5;

x32::Fn g_next = nullptr;
float ceilingOfList(const Unit* unit, int i) {
    float most = 0.0f;
    for (const auto* node = unit->guns[kCategories[i]].first.get(); node; node = node->next.get()) {
        const auto* cls = node->item->cls.get();
        if (!cls || i >= cls->ammunitionCount) continue;
        if (const auto* shot = cls->ammunition.get()[i].shot.get()) most = std::max(most, ceilingOf(shot));
    }
    return most;
}
// the fuze of the day of the battle: looked up again when another mission runs (its clock begins anew) and every few seconds, by whichever worker is first
std::atomic<float> last{-1.0f};
std::mutex dayLock;
std::string scene = "?";
const ::game::mission_end::Registered kDayEnd("AA date", nullptr, +[] {
    std::lock_guard guard(dayLock);
    last.store(-1.0f);
    scene = "?";
    known().fuze.store(1.0f);
});
void lookAtDay() {
    const float now = weapons::gameTime();
    const auto isFresh = [now] { const float t = last.load(std::memory_order_acquire); return t >= 0.0f && now >= t && now - t < 5.0f; };
    if (isFresh()) return;
    const std::lock_guard<std::mutex> hold(dayLock);
    if (isFresh()) return;
    const std::string key = day_clock::sceneKey();
    if (key != scene) {
        scene = key;
        const radar_date::MissionDate* const day = radar_date::dateOf(scene);
        const int date = ceilings().date ? ceilings().date : day && day->date != radar_date::kNotDated ? day->date : 0;
        known().fuze.store(fuzeOfDay(date), std::memory_order_relaxed);
        x32::glog("aa layers: scene %s, date %d: US heavy shells %.2f against high planes", scene.c_str(), date, fuzeOfDay(date));
    }
    last.store(now, std::memory_order_release);
}
void tick(x32::Cpu& c) {
    lookAtDay();
    const auto* const ai = reinterpret_cast<const GunneryAi*>(static_cast<uintptr_t>(c.ecx));
    Unit* const unit = ai ? ai->unit.get() : nullptr;
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;                          // isKindOf is a call of the game: the tick gets its registers back
    const bool hasGuns = unit && known().count.load(std::memory_order_acquire) != 0 && unit->isKindOf(kUnitWithGuns);
    c.eax = eax, c.ecx = ecx, c.edx = edx;
    if (!hasGuns) { g_next(c); return; }
    Listing now;
    bool any = false;
    for (int i = 0; i < 2; ++i) {
        now.reach[i] = &unit->rangeOf[kCategories[i]];
        now.low[i] = *now.reach[i];
        now.ceiling[i] = std::max(now.low[i], ceilingOfList(unit, i));
        any |= now.ceiling[i] > now.low[i];
    }
    if (!any) { g_next(c); return; }
    now.unit = unit;
    const Listing before = listing();
    listing() = now;
    g_next(c);
    listing().lower();
    listing() = before;
}
}  // namespace
}  // namespace aa_layers

namespace x32 {
// replace_install() calls it after the last row is in the table (clean\replace.cpp)
void aa_layers_install() {
    if (!aa_layers::ceilings().enabled) return;
    const Fn f = wrap_fn(::game::exe::fn::ai::UnitGunneryAi_Tick, &aa_layers::tick);
    if (f && f != &aa_layers::tick) { aa_layers::g_next = f; return; }
    if (f) wrap_fn(::game::exe::fn::ai::UnitGunneryAi_Tick, f);              // our own wrap came back: put it back as it was
    glog("aa layers: no UnitGunneryAi_Tick to wrap: planes beyond the tables' reach are not listed");
}
}  // namespace x32
extern "C" int x64_keep_aa_layers() { return 1; }
