// crews_test.cpp - one step of each gun crew (own/weapons/gunners.h, artillery_crew.h) against the exe on a made-up world: a gun on a ship, its crew, a target.
// Linux: linux/crews.sh (builds only this test). Our own additions ([aa] ciws, [realism] open_fire) are off here: with them off a crew is the exe's crew.
#undef BSP_X86
#include "own/gui_rows.h"
#include "notes.h"
#include "own/weapons/gunners.h"
#include "own/weapons/artillery_crew.h"
#include "own/weapons/turret.h"
#include <algorithm>
#include <cstring>
using namespace test;
using namespace weapon_cpp;
using test::u32; using test::u8; using test::s32; using test::Random;
namespace at = ::game::exe;

namespace ultra {                                                          // no bsp_ultra.ini in this test: what the code gives as default, our fire control and [ddshore] off (sight_test holds the line of fire against the exe)
int IniInt(const char* section, const char* key, int v) { if (std::string(section) == "ddshore") return std::getenv("DDSHORE") != nullptr; return std::string(section) == "aa" && std::string(key) == "ciws" ? std::getenv("CIWS") != nullptr : v; }
float IniFloat(const char*, const char*, float v) { return v; }
void Log(const char*, ...) {}
}  // namespace ultra

namespace {
using gui::Vec3; using ::game::addressOf; using weapon_cpp::Matrix;
std::string aboutPoint(const Vec3& v) { return about(v.x) + about(v.y) + about(v.z); }
const x32::GuiRow kRows[] = {
    X64_GUI_ROW(0x8FBB00, CC_FASTCALL, weapon_cpp::aiming::meetingPoint, "Math_SolveInterceptPoint", 0, 0x00),
    X64_GUI_ROW(0x901C20, CC_FASTCALL, weapon_cpp::aiming::leadPoint, "GunBot_InterceptSolution", 0, 0x00),
    X64_GUI_ROW(0x955630, CC_FASTCALL, weapon_cpp::aiming::gravityArc, "Gun_SolveGravityArc", 0, 0x00),
    X64_GUI_ROW(0x902920, CC_FASTCALL, weapon_cpp::gunners::bulletCrewStep, "GunBot_LeadAimTick", 0, 0x00),
    X64_GUI_ROW(0x9030C0, CC_FASTCALL, weapon_cpp::gunners::shellCrewStep, "GunBot_BallisticAimAndFireTick", 0, 0x00),
    X64_GUI_ROW(0x8FC080, CC_FASTCALL, weapon_cpp::gunners::depthChargeCrewStep, "GunBot_DepthChargeTick", 0, 0x00),
    X64_GUI_ROW(0x8FFA20, CC_FASTCALL, weapon_cpp::gunners::spotCrewStep, "GunBot_TurretAimAndFireTick", 0, 0x00),
    X64_GUI_ROW(0x8FEF40, CC_FASTCALL, weapon_cpp::gunners::holdTriggerFor, "GunBot_DebouncedTrigger", 0, 0x00),
    X64_GUI_ROW(0x6DEF30, CC_FASTCALL, weapon_cpp::artillery_crew::accepts, "ArtilleryGunnerBot_AcceptsTarget", 0, 0x00),
    X64_GUI_ROW(0x6DF520, CC_FASTCALL, weapon_cpp::artillery_crew::step, "GunBot_MuzzleSolutionAimTick", 0, 0x00),
};
const bool registered = x32::gui_register("crews_test", kRows, sizeof kRows / sizeof kRows[0]);

constexpr int kLevels = 4;
constexpr u32 kHeapUsed = 0x0D000000;
template <class Row> struct Skills { u32 head[3]; Row rows[kLevels]; };
struct World {
    alignas(16) u8 target[0xC00];                                         // read as a plane when it says it is one
    alignas(16) u8 ship[0xC00];
    alignas(16) Gun gun;
    alignas(16) u8 crew[0x100];
    Node muzzle;
    GunClass cls;
    Ammunition ammunition;
    ShotClass shot;
    Settings settings;
    Skills<BulletSkill> bullet;
    Skills<DepthChargeSkill> depthCharge;
    Skills<SpotSkill> spot;
    Skills<ArtillerySkill> artillery;
    SideKnowledge knowledge; SeenNode node; SeenUnit seen; char name[16];
    UnitClass unitClass; Ptr32<Mount> mountAt; Mount mount; Sector sector; // of the CIWS drill
    Vec3 velocity[3];                                                     // of target, ship, gun
};
World* world = nullptr;
u32 tableOfObjects, tableOfCrews, draws, kindSeed;
bool forgotten, hasEntity, hasPlace;
bool drill;                                                               // the CIWS drill: the target is a plane or a boat, the gun obeys at once
int drillKind = kPlane;
std::vector<weapons::missile::ShotView> missiles;

// ---- what the crews call. The same call in the same order gets the same answer, however little the numbers it hands over differ
u32 draw() {
    u32 h = seed ^ (++draws * 0x9E3779B9u);
    h ^= h >> 15; h *= 0x2C1B3CE5; h ^= h >> 12; h *= 0x297A2D39; h ^= h >> 15;
    return h;
}
float drawNumber(float low, float high) { return low + (high - low) * static_cast<float>(draw() % 10001) * 0.0001f; }
int fired, ordersGiven, spotsChosen, forgot;                                // of both sides: a test in which nobody fires says little
void write(const std::string& text) {
    notes += text + "; ";
    fired += text == "trigger 1" || text.starts_with("launch"); ordersGiven += text.starts_with("order"); spotsChosen += text.starts_with("spot"); forgot += text.starts_with("forget");
}
std::string aboutAngle(float a) { return about(std::sin(a)) + about(std::cos(a)); }
int indexOf(u32 object) { return object == addressOf(world->target) ? 0 : object == addressOf(world->ship) ? 1 : object == addressOf(&world->gun) ? 2 : -1; }

void isKindOf(Cpu& c) {                                                   // each object is a few kinds for the whole case
    const u32 kind = argument(c, 1);
    const int object = indexOf(c.ecx);
    if (object < 0) write("isKind asked of something else");
    u32 h = (kindSeed ^ static_cast<u32>(object + 1) * 0x01000193u ^ kind * 0x9E3779B9u);
    h ^= h >> 15; h *= 0x2C1B3CE5; h ^= h >> 13;
    const bool yes = kind == kUnit ? (object == 2 ? h % 100 < 25 : h % 100 < 92) : h % 100 < 40;
    leaveStub(c, 1, 0xABCDEF00 | (drill ? object == 0 && (kind == kUnit || kind == static_cast<u32>(drillKind)) : yes));
}
void velocityIs(Cpu& c) {
    const u32 out = argument(c, 1);
    const int object = indexOf(c.ecx);
    if (object < 0) write("velocity asked of something else"); else *x32::gp<Vec3>(out) = world->velocity[object];
    leaveStub(c, 1, out);
}
void hullPoint(Cpu& c) {
    const u32 out = argument(c, 1);
    write(say("spot of %s box ", nameOf(c.ecx).c_str()) + aboutPoint(*x32::gp<Vec3>(argument(c, 2))) + aboutPoint(*x32::gp<Vec3>(argument(c, 3))) + about(floatArgument(c, 4)) +
          about(floatArgument(c, 5)) + about(floatArgument(c, 6)) + about(floatArgument(c, 7)));
    const float x = drawNumber(-15, 15), y = drawNumber(0, 12), z = drawNumber(-90, 90);
    *x32::gp<Vec3>(out) = {x, y, z};
    leaveStub(c, 7, out);
}
void unexpected(Cpu& c) { write("a virtual function that no crew calls"); leaveStub(c, 0, 0); }
void noGuard(Cpu& c) { leaveStub(c, 0, 0); }
void triggerSet(Cpu& c) { write(say("trigger %u", argument(c, 1) & 0xFF)); leaveStub(c, 1, 0); }
void launched(Cpu& c) { write("launch " + nameOf(c.ecx)); leaveStub(c, 0, draw()); }
void forgets(Cpu& c) { write(say("forget %u", argument(c, 1))); forgotten = true; leaveStub(c, 1, draw()); }
void targetIs(Cpu& c) { leaveStub(c, 0, hasEntity && !forgotten ? addressOf(world->target) : 0); }
void targetKnown(Cpu& c) { leaveStub(c, 0, 0xABCDEF00 | ((hasEntity || hasPlace) && !forgotten)); }
int canReachIt, mayShootIt;                                                 // of both sides
void reaches(Cpu& c) { const bool yes = draw() % 100 < 70; canReachIt += yes; write("reach " + nameOf(c.ecx) + aboutAngle(floatArgument(c, 1)) + aboutAngle(floatArgument(c, 2))); leaveStub(c, 2, 0xABCDEF00 | yes); }
void lineIsFree(Cpu& c) { if (drill) return leaveStub(c, 1, 1); const bool yes = draw() & 1; mayShootIt += yes; write("line to " + nameOf(argument(c, 1))); leaveStub(c, 1, 0xABCDEF00 | yes); }
void refreshes(Cpu& c) { x32::m8(c.ecx + 0xC8) = 1; leaveStub(c, 0, 0); }
void hostile(Cpu& c) { leaveStub(c, 0, c.ecx != c.edx); }
void computers(Cpu& c) { leaveStub(c, 1, 0xABCDEF00 | (argument(c, 1) % 2)); }
void holds(Cpu& c) { if (argument(c, 1) != 0) write(say("seat %d", argument(c, 1))); leaveStub(c, 1, 0xABCDEF00 | (seed >> 9 & 1)); }
void rests(Cpu& c) { write("rest " + about(floatArgument(c, 1)) + nameOf(argument(c, 2))); leaveStub(c, 2, 0); }
void between(Cpu& c) { const float low = floatArgument(c, 1), high = floatArgument(c, 2); write("between " + about(low) + about(high)); leaveStubFloat(c, 2, drawNumber(low, high)); }
void bell(Cpu& c) { const float middle = floatArgument(c, 1), spread = floatArgument(c, 2); write("bell " + about(middle) + about(spread)); leaveStubFloat(c, 2, middle + spread * drawNumber(-2, 2)); }
void settingsAre(Cpu& c) { leaveStub(c, 0, addressOf(&world->settings)); }
void shellError(Cpu& c) { write("new error"); auto* crew = x32::gp<ShellCrew>(c.ecx); crew->errorSince = 1e6f; crew->errorYaw = drawNumber(-0.03f, 0.03f); crew->errorPitch = drawNumber(-0.03f, 0.03f); leaveStub(c, 0, 0); }
void ordered(Cpu& c) {                                                    // the gun follows: at once, nearly, or not at all
    const float yaw = floatArgument(c, 1), pitch = floatArgument(c, 2);
    write("order " + aboutAngle(yaw) + aboutAngle(pitch));
    if (drill) { world->gun.now = {yaw, pitch}; return leaveStub(c, 2, 1); }
    static const float beside[] = {0, 0, 0.0008f, 0.0012f, 0.004f, 0.012f, 0.03f, 0.06f, 0.12f, 1};
    if (draw() % 3) world->gun.now = {yaw + beside[draw() % 10], pitch - beside[draw() % 8]};
    leaveStub(c, 2, 0xABCDEF00 | (draw() % 100 < 88));
}
void makeTables() {
    const u32 other = addressFor(unexpected);
    u32* objects = fresh<u32>(140); std::fill(objects, objects + 140, other);
    u32* crews = fresh<u32>(40); std::fill(crews, crews + 40, other);
    objects[at::slot::entity::isKind / 4] = addressFor(isKindOf);
    objects[at::slot::entity::velocityOf / 4] = addressFor(velocityIs);
    objects[at::slot::entity::pointOnHull / 4] = addressFor(hullPoint);
    objects[at::slot::entity::guardOf / 4] = addressFor(noGuard);
    objects[at::slot::gun::trigger / 4] = addressFor(triggerSet);
    objects[at::slot::gun::launch / 4] = addressFor(launched);
    objects[at::slot::gun::mayShootAt / 4] = addressFor(lineIsFree);
    crews[at::slot::crew::targetOf / 4] = addressFor(targetIs);
    crews[at::slot::crew::hasTarget / 4] = addressFor(targetKnown);
    crews[at::slot::crew::forgetTarget / 4] = addressFor(forgets);
    tableOfObjects = addressOf(objects); tableOfCrews = addressOf(crews);
    const std::pair<u32, x32::Fn> replaced[] = {
        {at::fn::entity::refreshWorld, refreshes}, {at::fn::entity::areHostile, hostile}, {at::fn::entity::isComputerPlayer, computers}, {at::fn::entity::computerHolds, holds},
        {at::fn::crew::rest, rests}, {at::fn::crew::newError, shellError}, {at::fn::random::between, between}, {at::fn::random::bell, bell}, {at::fn::settings::get, settingsAre},
        {at::fn::turningGun::orderAngles, ordered}, {at::fn::weapons::BSP_TurningGun_CanReachAngles, reaches}};
    for (const auto& [address, f] : replaced) x32::set_fn(address, f, "note");
}

// ---- the world
Matrix anyPose(Random& r, float x, float y, float z) {                    // turned about the vertical, then a little about its own length
    const float a = r.number(-3.1f, 3.1f), b = r.number(-0.25f, 0.25f), s = std::sin(a), c = std::cos(a), t = std::sin(b), u = std::cos(b);
    return {{c, 0, -s}, 0, {s * t, u, c * t}, 0, {s * u, -t, c * u}, 0, {x, y, z}, 1};
}
template <class T> T& put(u8* room) { return *reinterpret_cast<T*>(room); }
void pose(Entity& e, Random& r, float x, float y, float z) { e.vtable = tableOfObjects; e.world = anyPose(r, x, y, z); e.worldIsFresh = r.chance(60); e.inverseIsFresh = 0; }
template <class T> T& makeWorld(Random& r, float farthest) {
    if (!world) { world = fresh<World>(); worldFirst = addressOf(world); worldEnd = addressOf(world + 1); makeTables(); }
    static const u32 heapUsed = x32::m32(kHeapUsed);
    x32::m32(kHeapUsed) = heapUsed;
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next()); draws = 0; kindSeed = r.next(); forgotten = false;
    World& w = *world;
    Unit& ship = put<Unit>(w.ship);
    Plane& target = put<Plane>(w.target);
    pose(ship, r, r.number(-300, 300), r.number(0, 30), r.number(-300, 300));
    pose(w.gun, r, ship.world.place.x + r.number(-20, 20), ship.world.place.y + r.number(2, 20), ship.world.place.z + r.number(-60, 60));
    const float bearing = r.number(-3.1f, 3.1f), way = farthest * r.number(0.005f, 1.0f);
    pose(target, r, ship.world.place.x + way * std::sin(bearing), r.chance(50) ? r.number(-60, 10) : r.number(0, 900), ship.world.place.z + way * std::cos(bearing));
    ship.side = 1; target.side = r.chance(94) ? 2 : 1; ship.dead = r.chance(3); target.dead = r.chance(4);
    ship.lockedWeaponsMoved = r.chance(70) ? 0 : static_cast<u32>(r.below(16));
    for (Vec3& v : w.velocity) v = r.chance(15) ? Vec3{0, 0, 0} : Vec3{r.number(-60, 60), r.number(-10, 10), r.number(-60, 60)};
    if (r.chance(50)) target.turning = {r.number(-0.3f, 0.3f), r.number(-0.3f, 0.3f), r.number(-0.3f, 0.3f)};
    Gun& g = w.gun;
    g.side = 1; g.parent.address = r.chance(97) ? addressOf(&ship) : 0; g.unit.address = r.chance(95) ? addressOf(&ship) : 0;
    g.controllingPlayer = r.chance(80) ? 8 : r.below(8);
    g.cls.address = addressOf(&w.cls); g.ammunition.address = addressOf(&w.ammunition); w.ammunition.shot.address = addressOf(&w.shot);
    g.muzzleNode.address = addressOf(&w.muzzle);
    w.muzzle.flags = 0xFFFFFFFF; w.muzzle.world = anyPose(r, g.world.place.x + r.number(-9, 9), g.world.place.y + 1, g.world.place.z + r.number(-9, 9));
    w.cls.addsOwnVelocity = r.chance(50);
    g.now = {r.number(-3, 3), r.number(-0.3f, 1)}; g.lastShotTime = r.number(0, 100);
    ShotClass& s = w.shot;
    static const s32 kinds[] = {4, 5, 6, 7, 10, 11, 16};
    s.kind = kinds[r.below(7)]; s.speed = r.chance(4) ? r.number(0.5f, 40) : r.number(80, 900); s.timeFactor = r.number(0.5f, 3); s.range = farthest * r.number(0.3f, 1.2f);
    s.minRange = r.chance(50) ? 0 : farthest * r.number(0, 0.2f); s.sinkSpeed = r.number(1, 20);
    w.settings.errorAgainstComputer = r.number(0.5f, 3); w.settings.errorAgainstPlayer = r.number(0.5f, 3); w.settings.leadExtraTime = r.number(0, 0.4f); w.settings.leadExtraTimePerKm = r.number(0, 0.3f);
    for (int i = 0; i < kLevels; ++i) {
        w.bullet.rows[i] = {r.chance(20) ? 0 : r.number(0, 2), 0, r.number(0, 3), 0};
        w.depthCharge.rows[i] = {r.number(0, 300), 0, r.number(-1, 0), r.number(0, 2), r.number(2, 6)};
        w.spot.rows[i] = {{0, 0, 0, 0, 0}, {r.number(-1, 0), r.number(0, 1), r.number(-1, 0), r.number(0, 1)}};
        w.artillery.rows[i] = {r.number(0, 0.05f), r.number(0.3f, 3), r.number(0.02f, 9), {r.number(-1, 0), r.number(0, 1), r.number(-1, 0), r.number(0, 1)}};
    }
    x32::m32(at::var::skills::bullet) = addressOf(&w.bullet); x32::m32(at::var::skills::depthCharge) = addressOf(&w.depthCharge);
    x32::m32(at::var::skills::spot) = addressOf(&w.spot); x32::m32(at::var::skills::artillery) = addressOf(&w.artillery);
    T& crew = put<T>(w.crew);
    crew.vtable = tableOfCrews; crew.level = r.below(kLevels);
    crew.unit.address = addressOf(&g);                                    // every crew of a gun sits in its gun
    crew.gun.address = r.chance(97) ? addressOf(&g) : 0;
    const int told = r.below(100);                                        // an object, a place, nothing
    hasEntity = told < 85; hasPlace = !hasEntity && told < 97;
    ::weapons::OrderTarget t{};
    t.isEntity = hasEntity; t.isPlace = hasPlace; t.id = 77; t.entity.address = hasEntity ? addressOf(&target) : 0;
    t.place = {target.world.place.x, target.world.place.y, target.world.place.z};
    std::memcpy(w.crew + 0x38, &t, sizeof t);                             // the shell's word: the exe reads it, our owner is made from it
    return crew;
}
float anyStep(Random& r) { return r.chance(70) ? 0.05f : r.number(0.005f, 0.2f); }
std::string aim(const Vec3& v) { return "at " + aboutPoint(v); }
template <class T> using Say = std::string (*)(const T&);
template <class T> void crewTest(const char* name, u32 address, float farthest, void (*prepare)(T&, Random&), Say<T> sayCrew) {
    fired = ordersGiven = spotsChosen = forgot = 0;
    compare(name, address, std::getenv("ROUNDS") ? std::atoi(std::getenv("ROUNDS")) : 4000, [=](Run& run, Random& r) {
        T& crew = makeWorld<T>(r, farthest);
        prepare(crew, r);
        std::string text;
        for (int i = 0; i < 8; ++i) {                                     // some steps in a row, everybody moves on
            run(address, &crew, {anyStep(r)});
            text += say("[%d] ", i) + sayCrew(crew) + aim(world->gun.shotPlace);
            for (Entity* e : {static_cast<Entity*>(&put<Unit>(world->target)), static_cast<Entity*>(&world->gun)}) {
                const Vec3& v = world->velocity[e == &world->gun ? 2 : 0];
                e->world.place = {e->world.place.x + v.x * 0.05f, e->world.place.y + v.y * 0.05f, e->world.place.z + v.z * 0.05f};
                e->inverseIsFresh = 0;
            }
            if (r.chance(20)) world->gun.lastShotTime += 1e6f;
        }
        return text + notes;
    });
    if (ordersGiven + fired + forgot > 0) std::printf("         exe and ours together: %d orders to a gun, %d shots or trigger held, %d spots chosen, %d targets dropped\n", ordersGiven, fired, spotsChosen, forgot);
}
void run() {
    crewTest<BulletCrew>("light gun crew", 0x902920, 3000, [](BulletCrew& c, Random& r) {
        c.error = {r.chance(60) ? r.number(0, 0.2f) : r.number(0, 6), r.number(-0.05f, 0.05f), r.number(-0.05f, 0.05f), r.number(-0.05f, 0.05f), r.number(-0.05f, 0.05f)};
    }, [](const BulletCrew& c) { return about(c.error.left) + about(c.error.yaw) + about(c.error.pitch) + about(c.error.yawRate) + about(c.error.pitchRate); });
    crewTest<ShellCrew>("naval gun crew", 0x9030C0, 12000, [](ShellCrew& c, Random& r) {
        c.errorYaw = r.number(-0.03f, 0.03f); c.errorPitch = r.number(-0.03f, 0.03f); c.errorSince = r.number(0, 100);
    }, [](const ShellCrew& c) { return about(c.errorYaw) + about(c.errorPitch) + about(c.errorSince); });
    crewTest<ArtilleryCrew>("artillery crew", 0x6DF520, 15000, [](ArtilleryCrew& c, Random& r) {
        for (Angles* a : {&c.error, &c.errorFrom, &c.errorTo}) *a = {r.number(-0.03f, 0.03f), r.number(-0.03f, 0.03f)};
        c.errorTime = r.chance(5) ? 0 : r.number(3, 8); c.errorLeft = r.chance(50) ? r.number(0, 0.2f) : r.number(0, c.errorTime);
        c.mayFireSoon = r.chance(25); c.fireDelay = r.number(0, 0.1f);
        c.correction = r.chance(40) ? Vec3{0, 0, 0} : Vec3{r.number(-80, 80), r.number(-9, 9), r.number(-80, 80)};
        c.corrected = {r.number(-80, 80), r.number(-9, 9), r.number(-80, 80)};
        c.spot = {r.number(-15, 15), r.number(0, 9), r.number(-90, 90)}; c.untilNextSpot = r.chance(50) ? r.number(0, 0.2f) : r.number(-1, 9);
    }, [](const ArtilleryCrew& c) { return about(c.error.yaw) + about(c.error.pitch) + about(c.errorFrom.yaw) + about(c.errorFrom.pitch) + about(c.errorTo.yaw) + about(c.errorTo.pitch) + about(c.errorLeft) + about(c.errorTime) +
        say("%u ", c.mayFireSoon) + about(c.fireDelay) + aboutPoint(c.corrected) + aboutPoint(c.spot) + about(c.untilNextSpot); });
    canReachIt = mayShootIt = 0;
    compare("artillery crew accepts", 0x6DEF30, std::getenv("ROUNDS") ? std::atoi(std::getenv("ROUNDS")) : 4000, [](Run& run, Random& r) {
        ArtilleryCrew& crew = makeWorld<ArtilleryCrew>(r, 15000);
        crew.gun.address = addressOf(&world->gun);                        // the exe takes a crew without a gun for granted
        if (r.chance(3)) crew.unit.address = 0;
        const u32 yes = run(0x6DEF30, &crew, {r.chance(96) ? addressOf(world->target) : 0u});
        return say("= %u ", yes & 0xFF) + notes;
    });
    std::printf("         exe and ours together: the gun can bear %d times, the line is free %d times\n", canReachIt, mayShootIt);
    crewTest<DepthChargeCrew>("depth charge crew", 0x8FC080, 400, [](DepthChargeCrew& c, Random& r) { c.untilLook = r.number(-0.1f, 0.2f); c.pause = r.number(-1, 1); },
        [](const DepthChargeCrew& c) { return about(c.untilLook) + about(c.pause); });
    crewTest<SpotCrew>("spot crew", 0x8FFA20, 2500, [](SpotCrew& c, Random& r) {
        c.firing = r.chance(50); c.wishesToFire = r.chance(50); c.wishLeft = r.number(-0.1f, 0.3f); c.untilNextSpot = r.number(-0.1f, 1); c.wanted = {r.number(-3, 3), r.number(0, 1)};
        c.spot = {r.number(-15, 15), r.number(0, 9), r.number(-90, 90)}; c.errorDegrees = r.number(0, 3); c.spotTimeMin = r.number(0, 1); c.spotTimeMax = r.number(1, 3); c.range = r.number(200, 2500);
    }, [](const SpotCrew& c) { return say("%u %u ", c.firing, c.wishesToFire) + about(c.wishLeft) + about(c.untilNextSpot) + aboutAngle(c.wanted.yaw) + aboutAngle(c.wanted.pitch) + aboutPoint(c.spot); });
}
Group group("crews", run);

// ---- ours: [aa] ciws (gunners.h ciwsStep). No exe to compare with: what must happen is written down here. CIWS=1 ./crews ciws
void knows(Cpu& c) { leaveStub(c, 0, addressOf(&world->knowledge)); }
struct Drill {
    const char* name;
    bool missile = false, plane = false, boat = false;
    int side = 2; float metres = 800; bool away = false;                      // of what is there
    bool locked = false, dead = false, blocked = false;                      // blocked: the free sector of the mount looks the other way
    const char* bullet = "CIWS"; float turn = 0;                             // turn: the plane stands this many radians beside the missile, half as far
    const char* expected = "";                                               // of the steps at 0, 0.5 and 1 s
};
const char *const kFires = "off on on ", *const kIdle = "rest off rest off rest off ";
const Drill kDrills[] = {
    {.name = "nothing there: goes to rest", .expected = kIdle},
    {.name = "enemy missile", .missile = true, .expected = kFires},
    {.name = "our own missile", .missile = true, .side = 1, .expected = kIdle},
    {.name = "missile seen, out of reach: aims, does not fire", .missile = true, .metres = 4000, .expected = "off off off aimed "},
    {.name = "missile too far", .missile = true, .metres = 7000, .expected = kIdle},
    {.name = "enemy plane", .plane = true, .expected = kFires},
    {.name = "enemy plane that flies away", .plane = true, .away = true, .expected = kIdle},
    {.name = "our own plane", .plane = true, .side = 1, .expected = kIdle},
    {.name = "plane shot down", .plane = true, .dead = true, .expected = kIdle},
    {.name = "guns forbidden by the captain", .missile = true, .locked = true, .expected = "off off off aimed "},
    {.name = "a missile before a nearer plane", .missile = true, .plane = true, .turn = 1.5f, .expected = "off on on aimed "},
    {.name = "behind the superstructure", .missile = true, .blocked = true, .expected = kIdle},
    {.name = "a boat is nothing for a Phalanx", .boat = true, .expected = kIdle},
    {.name = "a boat for a 30 mm", .boat = true, .bullet = "CIWS 30mm", .expected = kFires},
};
void toRest(Cpu& c) { write("goes to rest"); leaveStub(c, 0, 0); }
void ciws() {
    if (!std::getenv("CIWS")) return;
    static float clock = 100;
    static double id = 1;
    for (const Drill& d : kDrills) for (const bool ofPlayer : {false, true})
        compare((std::string(d.name) + (ofPlayer ? ", player's ship" : "")).c_str(), 0x902920, 40, [&](Run& run, Random& r) -> std::string {
            if (!run.own) return d.expected;
            BulletCrew& crew = makeWorld<BulletCrew>(r, 1000);
            World& w = *world;
            x32::set_fn(at::fn::entity::knowledgeOf, knows, "note");
            x32::set_fn(at::fn::weapons::BSP_TurningGun_AimToRestAngles, toRest, "note");
            drill = true; drillKind = d.boat ? kFlyingE : kPlane;
            Unit& ship = put<Unit>(w.ship); Plane& plane = put<Plane>(w.target);
            ship.dead = 0; ship.lockedWeaponsMoved = d.locked ? kLockGuns : 0; w.gun.unit.address = w.gun.parent.address = addressOf(&ship); w.gun.controllingPlayer = ofPlayer ? 0 : 8;
            ship.cls.address = addressOf(&w.unitClass); w.unitClass.mounts.data.address = addressOf(static_cast<void*>(&w.mountAt)); w.unitClass.mounts.count = 1; w.mountAt.address = addressOf(&w.mount);
            w.mount.sectors.address = addressOf(&w.sector); w.mount.sectorCount = 1; w.gun.mountIndex = 0; w.cls.yawSpeed = w.cls.pitchSpeed = 2;
            crew.gun.address = addressOf(&w.gun); hasEntity = hasPlace = false; std::memset(w.crew + 0x38, 0, 0x18);
            w.shot.kind = 2; w.shot.speed = 1000; w.shot.range = 2000; std::strcpy(w.name, d.bullet); x32::m32(addressOf(&w.shot) + kShotNameAt) = addressOf(w.name);
            const Vec3 here = w.gun.world.place;
            const float a = r.number(-3, 3), to = d.away ? 1.0f : -1.0f, b = a + d.turn, there = d.turn != 0 ? d.metres / 2 : d.metres;
            const Vec3 missileAt{here.x + d.metres * std::sin(a), here.y + 20, here.z + d.metres * std::cos(a)};
            plane.world.place = {here.x + there * std::sin(b), here.y + 20, here.z + there * std::cos(b)}; plane.side = d.side; plane.dead = d.dead; plane.turning = {0, 0, 0}; plane.inverseIsFresh = 0;
            w.velocity[0] = {to * 60 * std::sin(b), 0, to * 60 * std::cos(b)}; w.velocity[1] = w.velocity[2] = {0, 0, 0};
            if (d.plane || d.boat) { w.seen.unit.address = addressOf(&plane); w.node.seen.address = addressOf(&w.seen); w.knowledge.flying.address = addressOf(&w.node); }
            missiles.clear();
            if (d.missile) { weapons::missile::ShotView m{}; m.id = id++; m.side = d.side; m.x = missileAt.x; m.y = missileAt.y; m.z = missileAt.z; m.fx = -std::sin(a); m.fz = -std::cos(a); missiles.push_back(m); }
            const Angles seen = aiming::anglesFromMuzzle(&w.gun, d.missile ? missileAt : plane.world.place);
            const float free = wrapped(d.blocked ? seen.yaw + 3.1f : seen.yaw); w.sector = {kMayTurn | kMayFire, free - 2.0f, free + 2.0f, -1.5f, 1.5f};
            if (!d.blocked) w.sector.yawMin = -4.0f, w.sector.yawMax = 4.0f;
            clock += 100;                                                     // the mount of the case before is forgotten after a minute
            std::string text;
            for (const float when : {0.0f, 0.5f, 1.0f}) {
                ::game::global<float>(at::var::gameTime) = clock + when;
                notes.clear();
                run(0x902920, &crew, {0.05f}, 0, false);
                text += std::string(notes.find("goes to rest") != std::string::npos ? "rest " : "") + (notes.find("trigger 1") != std::string::npos ? "on " : "off ");
            }
            if (std::string(d.expected).find("aimed") != std::string::npos)
                text += gapBetween(w.gun.now.yaw, seen.yaw) < 0.1f && gapBetween(w.gun.now.pitch, larger(seen.pitch, -0.05f)) < 0.1f ? "aimed " : "aims elsewhere ";
            drill = false; missiles.clear();
            return text;
        });
}
Group group2("ciws", ciws);
}  // namespace
namespace weapons::missile {
int missilesInFlight(ShotView* out, int max) { const int n = std::min<int>(max, static_cast<int>(missiles.size())); std::copy_n(missiles.begin(), n, out); return n; }
}  // namespace weapons::missile
