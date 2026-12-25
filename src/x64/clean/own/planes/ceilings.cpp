// ceilings.cpp - the pilots and the player's orders use the heights of the plane's class (rules: ceiling_rules.h; numbers: ceilings.tsv).
// The game keeps one set of heights for all planes in its settings (PlaneGlobals) and reads them in some forty places of the pilots' code, always
// through 42E740. So this module goes ROUND the places where a plane is known: for that time 42E740 answers THIS THREAD with a copy of the settings
// that has the plane's heights (pilot_turn.h). The shared settings are never written: the pilots of a step run on several threads at once.
//   99ACD0 PilotBot_Tick                                 the pilot of one plane (AI, and the wingmen of the player)
//   5241D0 HudUnitPickScreen_IssueCommandToTarget        the player sends a squadron to a place of the map: how high it goes there
//   6C5050 AirOps_BuildLaunchSquadron                    a squadron that starts in the air: how high
//   60ABD0 HudPlaneEffectsScreen_Update                  its WPNCYCLE6 part wrote 5000 into the settings, for every AI pilot, while the player flew
//                                                        a jet: undone here, the jet has its ceiling from its class
// The flight law takes ceilingOf(plane) itself (own/motion.cpp).
#include <cstring>
#include "../shared/owners.h"
#include "../shared/game.h"
#include "../shared/memory.h"
#include "ceilings.h"
#include "pilot_turn.h"

namespace x32 { void glog(const char* format, ...); }

namespace ceilings {
namespace {
using ::game::u32;
using ::game::u8;
struct Settings {                                                           // PlaneGlobals (GameTuning_GetSingleton 42E740), the fields that differ by class
    u8 unknown000[0x210]; float ceiling;
    u8 unknown214[0x148]; float smallTravel, largeTravel;
    u8 unknown364[0xE0]; float bombCruise, bombDrop, bombDistance;
    u8 unknown450[0xEC]; float retreat;                                     // General.CruisingAlt
    u8 unknown540[0x190];
};
static_assert(offsetof(Settings, ceiling) == 0x210 && offsetof(Settings, smallTravel) == 0x35C && offsetof(Settings, largeTravel) == 0x360 && sizeof(Settings) == 0x6D0);
static_assert(offsetof(Settings, bombCruise) == 0x444 && offsetof(Settings, bombDrop) == 0x448 && offsetof(Settings, bombDistance) == 0x44C && offsetof(Settings, retreat) == 0x53C);
struct Pilot { u8 unknown00[0x50]; u32 plane; u8 unknown54[4]; u32 tasks; int taskCount; };   // tasks: the first one is under way
static_assert(offsetof(Pilot, plane) == 0x50 && offsetof(Pilot, tasks) == 0x58 && offsetof(Pilot, taskCount) == 0x5C);
struct PilotTask { u32 table; u8 unknown004[0x4A8]; u32 target; };          // of a dogfight: the plane it fights
static_assert(offsetof(PilotTask, target) == 0x4AC);
struct FlyingPlane { u8 unknown000[0x9D4]; u32 squadron; };
static_assert(offsetof(FlyingPlane, squadron) == 0x9D4);
struct Squadron { u8 unknown000[0x35C]; u32 planeClass; u8 unknown360[0x2D]; u8 travelHeightFixed; u8 unknown38E[6]; float travelHeight; };   // fixed: SquadronSetTravelAlt(squadron, metres, true)
static_assert(offsetof(Squadron, planeClass) == 0x35C && offsetof(Squadron, travelHeightFixed) == 0x38D && offsetof(Squadron, travelHeight) == 0x394);
namespace rdata = ::game::exe::var::rdata;                                 // tables of BotTask: D1F9B0 Dogfight, D210E0 Strafe, D05918 Rocket
bool isDogfight(u32 table) { return table == rdata::rdata_D1F9B0; }
bool isLowAttack(u32 table) { return table == rdata::rdata_D210E0 || table == rdata::rdata_D05918; }
constexpr int kIsKind = 23, kSquadronKind = 24;

// the shared settings, without a call: the registers of the game stay as they are. Null before the data is read
Settings* shared() { const u32 place = at<u32>(::owners::planeTuningPlace()); return place ? &at<Settings>(place) : nullptr; }
// their heights. The ceiling is the flight law's copy: the shared one is 5000 for a moment while the player's jet is drawn (60ABD0)
Orders heightsOf(const Settings& s) { return {generalCeiling(), s.smallTravel, s.largeTravel, s.retreat, s.bombCruise, s.bombDrop, s.bombDistance}; }
// this thread's copy: memory of the game, because its code holds addresses in 32 bits; made once per thread and kept (a follow state of a wingman
// remembers where the settings are and reads their first 0xA4 bytes later: they are the same in every copy)
// Two of them: a turn inside a turn has its own.
constexpr int kCopies = 2;
u32 ownCopy(int depth) {
    thread_local u32 copies[kCopies] = {};
    if (depth >= kCopies) return 0;
    u32& copy = copies[depth];
    if (!copy) {
        x32::Cpu& c = ::game::cpu();
        const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;                    // the call may change them, and the function we go round wants its own
        copy = static_cast<u32>(reinterpret_cast<uintptr_t>(::game::allocate(sizeof(Settings))));
        c.eax = eax;
        c.ecx = ecx;
        c.edx = edx;
    }
    return copy;
}
// for the life of this object the thread reads these heights
class Turn {
public:
    Turn() : before_(turn) {}
    ~Turn() { turn = before_; }
    Turn(const Turn&) = delete;
    Turn& operator=(const Turn&) = delete;
    void begin(const Settings& general, const Orders& o, float fightHeight = 0.0f) {
        const u32 copy = ownCopy(before_.depth);
        if (!copy) return;
        Settings& s = at<Settings>(copy);
        std::memcpy(&s, &general, sizeof s);
        s.ceiling = o.ceiling;
        s.smallTravel = o.smallTravel;
        s.largeTravel = o.largeTravel;
        s.retreat = o.retreat;
        s.bombCruise = o.bombCruise;
        s.bombDrop = o.bombDrop;
        s.bombDistance = o.bombDistance;
        turn = {copy, fightHeight, before_.depth + 1};
    }

private:
    const PilotTurn before_;
};

x32::Fn g_tickNext = nullptr, g_orderNext = nullptr, g_launchNext = nullptr, g_effectsNext = nullptr;

void pilotTick(x32::Cpu& c) {
    const Pilot& pilot = at<Pilot>(c.ecx);
    const u32 plane = pilot.plane;
    const PlaneClass* const cls = classOf(plane);
    const Settings* const general = shared();
    if (!cls || !general) { g_tickNext(c); return; }
    const u32 task = pilot.taskCount > 0 && pilot.tasks ? at<u32>(pilot.tasks) : 0;
    const u32 table = task ? at<PilotTask>(task).table : 0;
    const Orders all = heightsOf(*general);
    Orders orders = ordersFor(cls->number, cls->jetEngines != 0, all, isLowAttack(table) ? Task::kLowAttack : isDogfight(table) ? Task::kDogfight : Task::kOther);
    const u32 squadron = at<FlyingPlane>(plane).squadron;
    float height = 0.0f;
    if (isDogfight(table) && squadron) {
        const Squadron& flight = at<Squadron>(squadron);
        const u32 target = at<PilotTask>(task).target;
        height = target ? fightHeight(flight.travelHeight, at<exe_fields::Entity>(target).world.place.y, orders.ceiling, flight.travelHeightFixed != 0) : flight.travelHeight;
        orders.ceiling = fightCeiling(height, orders.ceiling, all.ceiling);
    }
    Turn mine;
    mine.begin(*general, orders, height);
    g_tickNext(c);
}
void playerOrder(x32::Cpu& c) {
    const u32 self = c.ecx, unit = owners::playerObject<u32>();
    const bool squadron = unit && ::game::callVirtual<bool>(&at<u8>(unit), kIsKind, {kSquadronKind});
    const u32 cls = squadron ? at<Squadron>(unit).planeClass : 0;
    c.ecx = self;
    const Settings* const general = shared();
    if (cls < 65536 || !general) { g_orderNext(c); return; }
    Orders orders = heightsOf(*general);
    orders.ceiling = orderCeiling(at<PlaneClass>(cls).number, orders.ceiling);
    Turn mine;
    mine.begin(*general, orders);
    g_orderNext(c);
}
void launch(x32::Cpu& c) {
    const Settings* const general = shared();
    if (!general) { g_launchNext(c); return; }
    Orders orders = heightsOf(*general);
    orders.ceiling = launchHeight(at<int>(c.esp + 12), orders.ceiling);     // third argument: the class
    Turn mine;
    mine.begin(*general, orders);
    g_launchNext(c);
}
void planeEffects(x32::Cpu& c) {
    Settings* const s = shared();
    const float ceiling = s ? s->ceiling : 0.0f;
    g_effectsNext(c);
    if (s && s == shared()) s->ceiling = ceiling;
}
}  // namespace
}  // namespace ceilings

namespace x32 {
Fn wrap_fn(u32 va, Fn f);
// replace_install() calls it after the last row is in the table (clean\replace.cpp)
void ceilings_install() {
    using namespace ceilings;
    struct Hook { u32 va; Fn fn; Fn* next; const char* name; };
    const Hook hooks[] = {{::game::exe::fn::ai::PilotBot_Tick, &pilotTick, &g_tickNext, "PilotBot_Tick"},
                          {::game::exe::fn::ai::BSP_HudUnitPickScreen_IssueCommandToTarget, &playerOrder, &g_orderNext, "HudUnitPickScreen_IssueCommandToTarget"},
                          {::game::exe::fn::ai::BSP_AirOps_BuildLaunchSquadron, &launch, &g_launchNext, "AirOps_BuildLaunchSquadron"},
                          {::game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update, &planeEffects, &g_effectsNext, "HudPlaneEffectsScreen_Update"}};
    int on = 0;
    for (const Hook& h : hooks) {
        const Fn f = wrap_fn(h.va, h.fn);
        if (f && f != h.fn) { *h.next = f; ++on; continue; }
        if (f) wrap_fn(h.va, f);                                             // our own wrap came back: put it back as it was
        glog("ceilings: no %s to wrap", h.name);
    }
    glog("ceilings: %d of 4 functions wrapped, %d classes with their own ceiling", on, static_cast<int>(sizeof kRows / sizeof kRows[0]));
}
}  // namespace x32
extern "C" int x64_keep_ceilings() { return 1; }
