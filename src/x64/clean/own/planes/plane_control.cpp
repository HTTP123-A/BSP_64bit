// plane_control.cpp - stick and throttle of a plane, what damage leaves of them, planes flown by another machine, and the angles other code reads.
#include "../shared/owners.h"
#include "own/shared/attack_trace.h"
#include "planes_types.h"
#include "history.h"
#include "airframe.h"
#include "plane_storage.h"
#include "own/native64/marshal_history.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
template<class Real>
void follow(Follower& f, float wanted, float seconds) {
    if (seconds <= 0.0f) return;
    const float target = float((Real(wanted) - f.value) / std::max(seconds, 0.2f));
    const Real step = Real(f.acceleration) * seconds;
    f.rate = target >= f.rate ? std::min(target, float(f.rate + step)) : std::max(target, float(f.rate - step));
    // The lower bound wins when the limits overlap.
    if (f.rate < -f.mostRate) f.rate = -f.mostRate;
    else if (f.rate > f.mostRate) f.rate = f.mostRate;
    f.value = float(f.value + Real(f.rate) * seconds);
    if (f.value < f.low) f.value = f.low;
    else if (f.value > f.high) f.value = f.high;
}
void Follower::step(float wanted, float seconds) {
    if ((cpu().cw & 0x300) == 0) follow<float>(*this, wanted, seconds);
    else follow<double>(*this, wanted, seconds);
}
namespace {
using namespace native64;
using Address = std::uint32_t;
constexpr Address historyOffset = offsetof(Plane, history);

Owners<History>& histories() {
    static Owners<History> all;
    return all;
}

struct Marshal : HistoryMarshal {
    static constexpr auto kRows = [] {
        auto rows = std::to_array(HistoryMarshal::kRows);
        for (auto& row : rows)
            if (row.va == ::game::exe::fn::plane::construct || row.va == ::game::exe::fn::planes::BSP_PlaneUnitInstance_Destruct)
                row.via = "projectile";
        return rows;
    }();
    static bool live(Address self, Check& check) {
        if (self <= historyOffset || (self & 3) || self > UINT32_MAX - (sizeof(PoseHistory) - 1))
            return check.fail("History", self, "invalid embedded address");
        const Address body = self - historyOffset;
        if (!check.pointer(body, historyOffset + sizeof(PoseHistory), "Plane")) return false;
        const auto* plane = reinterpret_cast<const Plane*>(static_cast<std::uintptr_t>(body));
        if (plane->history.plane.address != body)
            return check.fail("History", self, "wrong plane link");
        namespace vt = ::game::exe::vtable;
        namespace data = ::game::exe::var::rdata;
        struct Pair { Address body, tick; };
        static constexpr Pair types[] = {
            {data::rdata_D05F20, data::rdata_D05EDC},
            {data::rdata_D00070, data::rdata_D0002C},
            {data::rdata_D00308, data::rdata_D002C4},
            {data::rdata_D0BA80, data::rdata_D0BA3C},
            {data::rdata_D06920, data::rdata_D068DC},
            {vt::LevelBomber, vt::LevelBomber_at310},
            {vt::DiveBomber, vt::DiveBomber_at310},
            {vt::TorpedoBomber, vt::TorpedoBomber_at310},
            {vt::Kamikaze, vt::Kamikaze_at310},
        };
        Address tick;
        std::memcpy(&tick, reinterpret_cast<const u8*>(plane) + 0x310, sizeof tick);
        for (const auto& type : types)
            if (plane->table == type.body && tick == type.tick) return true;
        return check.fail("History", self, "wrong plane tables");
    }
};

bool fromPlane(Address body, Check& check, std::vector<Address>& found) {
    if (body > UINT32_MAX - historyOffset || !Marshal::live(body + historyOffset, check)) return false;
    found.push_back(body + historyOffset);
    return true;
}
// Projectile already registers the plane constructor and destructor.
// Its constructor exports every owner. Its destructor needs both imports.
using PlaneTwin = ThroughTwin<PoseHistory, History, Marshal, histories, fromPlane>;
FsTwinRow projectileTwin{};
using Known = int (*)(Address, Address);
int checkPlane(Address self, Known known, char* why, Address size) {
    const int first = projectileTwin.check_shell(self, known, why, size);
    return first == 1 ? PlaneTwin::checkShell(self, known, why, size) : first;
}
int importPlane(Address self, Known known, char* why, Address size) {
    const int first = projectileTwin.import_shell(self, known, why, size);
    return first == 1 ? PlaneTwin::importShell(self, known, why, size) : first;
}
bool registerHistory() {
    static TwinExtension extra{::game::exe::fn::planes::BSP_PlaneUnitInstance_Destruct, [](FsTwinRow& row) {
        projectileTwin = row;
        row.check_shell = &checkPlane;
        row.import_shell = &importPlane;
    }};
    extendTwinRow(&extra);
    return registerTwin<PoseHistory, History, Marshal, histories>()
        && PlaneTwin::add("plane");
}
const bool historyTwins = registerHistory();

History& historyOf(PoseHistory* shell) {
    const Address address = shellAddress(shell);
    return *histories().adopt(address, [=](History& history) {
        Check check;
        if (!Marshal::live(address, check) || !Marshal::importFrom(*shell, history, check))
            ownerStop(check.why, shell);
    });
}
}

const History& samplesOf(void* plane) {
    return historyOf(&static_cast<Plane*>(plane)->history);
}

PoseHistory* beginHistory(PoseHistory* h, u32 plane) {
    History& history = *histories().make(native64::shellAddress(h));
    std::memcpy(&history.speed, &h->speed, sizeof history.speed);
    history.time = -1.0f;
    history.isNew = 1;
    h->plane.address = plane;
    history.plane = h->plane.get();
    std::memcpy(&history.pose, &h->pose, sizeof history.pose);
    history.yaw = history.pitch = history.roll = {0.0f, -1.0f, 1.0f, 0.0f, 1.0f, 1.0f};
    history.power = {0.0f, 0.1f, 1.0f, 0.0f, 1.0f, 1.0f};
    return h;
}

void endHistory(void* plane) {
    histories().drop(native64::shellAddress(plane) + historyOffset);
}

namespace {
// ---- the stick
void keepInput(Plane* p) {                                                   // what holds for the whole step
    const PilotInput& now = p->input;
    p->kept = {now.yaw, now.pitch, now.roll, now.power, now.unknown10, p->kept.yawShare, now.brakes, now.fires, now.turbo, p->kept.unknown1B};
}
void endTurbo(Plane* p) { p->input.turbo = 0; }
void setCommand(Plane* p, const PilotCommand* command) {
    p->command = *command;
    p->commandIsNew = 1;
}
void useCommand(Plane* p) {
    if (isSteeredFromElsewhere(p) || !p->commandIsNew) return;
    if (!isOutside(statusOf(p).state)) p->command.unknown10 = 1.0f;
    if (isKind(p, kKamikaze) && !p->isCommitted) p->command.power = 1.0f;
    call(::game::exe::fn::planes::roundControls, p, {&p->command});
    p->commandIsNew = 0;
}
void setCommandTime(Plane* p, u32 kind, float time) {                        // the leader tells his wingmen
    ai::Game* game = owners::game<Ref<ai::Game>>().get();
    if (game->sessionMode != 0 && game->sessionMode != 1) {
        Message m(0xCC, ::game::exe::var::planes::timeMessage);
        m.numbers[0] = time;
        m.words[1] = kind;
        call(::game::exe::fn::planes::sendBySecondWay, &at<u8>(game, calls::kPeersOfGame), {&m});
        return;
    }
    if (!p->squadron || statusOf(p).commandTime == time) return;
    p->commandTime = statusOf(p).commandTime = time;
    p->commandKind = statusOf(p).commandKind = kind;
    if (p->index != 0) return;
    const auto& planes = rosterOf(p->squadron.get());
    for (s32 i = 1; i < planes.count; ++i) call(::game::exe::fn::planes::setCommandTime, planes.items[i], {kind, time});
}
void setEngine(Plane* p, u32 on) {
    const bool starts = (on & 0xFF) != 0 && !p->engineIsOn;
    if (starts) p->input.power = p->isFlying() ? 1.0f : 0.0f;
    p->engineIsOn = static_cast<u8>(on);
}
void setSkill(Plane* p, u32 level) {
    if (attack_trace::listener) attack_trace::listener->event(reinterpret_cast<uintptr_t>(p), "event=skill level=%u", level);
    if (p->skill) callVirtual(p->skill.get(), 6, {level});
    call(::game::exe::fn::planes::setSkill, p, {level});
}

// ---- what damage has left of the controls. Names as in the Lua tables of the parts
void setEngineShare(ControlShares* shares, s32 engine, s32 engines, float share) {
    shares->engine[engine] = share;
    float sum = 0.0f;
    for (s32 i = 0; i < engines; ++i) sum += shares->engine[i];
    shares->power = sum / static_cast<float>(engines);
}
bool isName(const String* name, const char* wanted) { return name->characters && compareNames(name->text(), wanted) == 0; }
bool hasEngine(const Plane* p, s32 engine) { return engine >= 0 && engine < std::min<s32>(p->cls->engineCount, std::size(p->shares.engine)); }
bool setShare(Plane* p, const String* name, s32 engine, float share) {
    if (isName(name, "roll")) p->shares.roll = share;
    else if (isName(name, "pitch")) p->shares.pitch = share;
    else if (isName(name, "power")) {
        if (!hasEngine(p, engine)) return true;                              // memreview: any number of a script; the game wrote behind its four or stopped a thing that is no engine
        call(::game::exe::fn::planes::addShare, &p->shares, {engine, p->cls->engineCount, share});
        if (share <= 0.0f) call(::game::exe::fn::planes::stopEngine, &p->engines, {engine});
    } else return false;
    Message m(0xC9, ::game::exe::var::planes::sharesMessage);
    static_assert(sizeof m.words == sizeof p->shares);
    std::memcpy(m.words, &p->shares, sizeof m.words);
    notifyOthers(p, &m);
    return true;
}
bool getShare(const Plane* p, const String* name, s32 engine, float* out) {
    if (isName(name, "roll")) *out = p->shares.roll;
    else if (isName(name, "pitch")) *out = p->shares.pitch;
    else if (isName(name, "power")) *out = engine == -1 ? p->shares.power : hasEngine(p, engine) ? p->shares.engine[engine] : 0.0f;   // -1: the script named no engine
    else return false;
    return true;
}

// ---- a plane that another machine flies
struct Sample { Vec3 place, front, up; float time; };
void startHistory(History& history) {
    history.speed = 0.0f;
    history.isNew = 1;
    const PlaneClass* cls = history.plane ? history.plane->cls.get() : nullptr;
    if (!cls) return;
    const auto limit = [](Follower& f, float rate, float acceleration) { f.mostRate = rate; f.acceleration = acceleration; };
    limit(history.power, 1.5f, 3.0f);
    limit(history.yaw, cls->yawGain, cls->yawGain * 3.0f);
    limit(history.pitch, cls->pitchGain, cls->pitchGain * 3.0f);
    limit(history.roll, cls->rollGain, cls->rollGain * 3.0f);
}
// The length routine stores each square. Projection stores only the sum.
template<class Real>
struct SampleFrame {
    static float squares(Vec3 v) {
        return float(Real(v.x * v.x) + v.y * v.y + v.z * v.z);
    }
    static float project(Vec3 a, Vec3 b) {
        return float(Real(a.y) * b.y + Real(a.x) * b.x + Real(a.z) * b.z);
    }
    static Vec3 normal(Vec3 v) {
        const float length = std::sqrt(squares(v));
        return v * (length > 0 ? 1.0f / length : 0.0f);
    }
    static Vec3 perpendicular(Vec3 a, Vec3 b) {
        return {float(Real(a.y)*b.z - Real(a.z)*b.y), float(Real(a.z)*b.x - Real(a.x)*b.z),
                float(Real(a.x)*b.y - Real(a.y)*b.x)};
    }
    static Turn frame(Turn t) {
        const Vec3 front = normal(t.front);
        const float along = project(t.up, front);
        if (std::fabs(along) > 0.999f) {
            const Vec3 right = normal(t.right - front * project(t.right, front));
            return {right, normal(Vec3{-0.0f,-0.0f,-0.0f} - perpendicular(right, front)), front};
        }
        const Vec3 up = normal(t.up - front * along);
        return {normal(perpendicular(up, front)), up, front};
    }
    static Vec3 divide(Vec3 v, float d) {
        return {v.x/d, v.y/d, v.z/d};
    }
    static Vec3 axis(Vec3 v) {
        const float sum = project(v, v);
        return divide(v, sum > 1e-10 ? std::sqrt(sum) : 1e-5f);
    }
    static Angles change(Turn before, const Sample& now) {
        const auto local = [&](Vec3 v) {
            const auto component = [&](Vec3 a) { return project(v, divide(a, squares(a))); };
            return Vec3{component(before.right), component(before.up), component(before.front)};
        };
        const Turn t = frame({{1,0,0}, local(now.up), local(now.front)});
        const Vec3 right = axis(t.right), up = axis(t.up), front = axis(t.front);
        const float y = std::clamp(front.y, -1.0f, 1.0f);
        const float half = float(y / (Real(1) + std::sqrt(1.0f - y*y)));
        const float pitch = -2.0f * float(std::atan(double(half)));
        const float c = float(std::cos(double(pitch)));
        if (std::fabs(c) <= 1e-4f) return {pitch, float(std::atan2(double(up.x), double(right.x))), 0};
        return {pitch, float(std::atan2(double(front.x/c), double(front.z/c))),
                       float(std::atan2(double(right.y/c), double(up.y/c)))};
    }
};
void guessStick(History& history, const Sample& now, float seconds) {
    const Turn before = history.pose.turn();
    const Angles turned = (cpu().cw & 0x300) == 0 ? SampleFrame<float>::change(before, now)
                                                  : SampleFrame<double>::change(before, now);
    const PlaneClass* cls = history.plane->cls.get();
    const auto share = [seconds](float angle, float most) { return std::clamp(angle / seconds / most, -1.0f, 1.0f); };
    const Vec3 delta = history.pose.place.v - now.place;
    if ((cpu().cw & 0x300) == 0) history.measureSpeed<float>(delta.x, delta.y, delta.z, seconds);
    else history.measureSpeed<double>(delta.x, delta.y, delta.z, seconds);
    const std::pair<Follower*, float> wanted[] = {{&history.yaw, share(turned.heading, cls->yawRate)}, {&history.pitch, share(turned.pitch, cls->pitchRate)},
                                                  {&history.roll, share(turned.roll, cls->rollRate)}, {&history.power, std::clamp(history.speed / cls->topSpeed, 0.1f, 1.0f)}};
    for (const auto& [follower, value] : wanted) {
        if (history.isNew) follower->value = value;
        else follower->step(value, seconds);
    }
    history.isNew = 0;
}
void addSample(PoseHistory* h, const Sample& now) {
    History& history = historyOf(h);
    const float before = history.advanceTime(now.time);
    if (before < 0.0f) startHistory(history);
    else if (now.time > before) guessStick(history, now, now.time - before);
    const Turn input{history.pose.right.v, now.up, now.front};
    const Turn turn = (cpu().cw & 0x300) == 0 ? SampleFrame<float>::frame(input) : SampleFrame<double>::frame(input);
    history.pose.right.v = turn.right;
    history.pose.up.v = turn.up;
    history.pose.front.v = turn.front;
    history.pose.place.v = now.place;
}
void addSampleEntry(PoseHistory* h, float x, float y, float z, float fx, float fy, float fz, float ux, float uy, float uz, float time) { addSample(h, {{x, y, z}, {fx, fy, fz}, {ux, uy, uz}, time}); }
void placeFromElsewhere(Plane* p, float x, float y, float z, float fx, float fy, float fz, float ux, float uy, float uz, float time) {
    call(::game::exe::fn::planes::addSampleToHistory, &p->history, {x, y, z, fx, fy, fz, ux, uy, uz, time});
    call(::game::exe::fn::planes::placeInParent, p, {x, y, z, fx, fy, fz, ux, uy, uz, time});
}
void stepFollower(Follower* f, float wanted, float seconds) { f->step(wanted, seconds); }


// ---- after a push from outside the plane keeps a direction; the more it has to turn, the shorter
void holdDirection(Plane* p, const Vec3* direction, float seconds) {
    const float size = lengthAsExe(*direction);
    Vec3 way = *direction * (size > 0.0f ? 1.0f / size : 0.0f);
    if (std::fabs(way.x) + std::fabs(way.z) > 0.1f) {
        const float gap = std::fabs(turnBetween(float(std::atan2(double(way.x), double(way.z))), callVirtualFloat(p, 20)));
        seconds *= interpolateClamped(0.2617994f, 1.0f, 1.0471976f, 0.4f, gap);
    }
    call(::game::exe::fn::planes::holdDirection, &p->flight, {&way, seconds});
}

// ---- angles of the plane and of its way
float headingRaw(const Plane* p) { const Vec3 nose = worldPose(p).front.v; return -std::atan2(nose.x, nose.z); }
// as 7C18B0. Lengths as the exe takes them: a square sum of 1e-10 or less counts as length 0 (no root taken)
float lengthFromSquares(float squares) { return squares > 1e-10 ? std::sqrt(squares) : 0.0f; }
float climbOf(Vec3 way) { return std::atan2(way.y, lengthFromSquares(way.x * way.x + way.z * way.z)); }
void updateAngles(Plane* p, float seconds) {
    auto& angles = airframeOf(p).attitude;
    constexpr float kQuarterTurn = 1.57079637f, kLevelEnough = 0.001f, kWasPutElsewhere = 0.5f;
    const float heading = angles.heading, pitch = angles.pitch, roll = angles.roll;
    const Matrix& world = worldPose(p);
    const Vec3 front = world.front.v;
    angles.pitch = climbOf(front);
    // heading and roll: the pose turned about the side axis until the nose is level, then turned back about up by the heading;
    // nose straight up or down (no side axis): the last heading and roll stay
    const Vec3 side = cross(front, global<Vec3>(::game::exe::var::data::data_F8758C));   // the world's up, (0, 1, 0) from start-up
    const float squares = side.x * side.x + side.y * side.y + side.z * side.z;
    if (squares > 1e-10) {
        const float sideLength = std::sqrt(squares);
        if (sideLength > kLevelEnough) {
            Matrix level;
            callRegisters(::game::exe::fn::other::BSP_Matrix_RotateByAngularVelocity, &level, &world, {side.x / sideLength, side.y / sideLength, side.z / sideLength, angles.pitch});
            float compass = std::atan2(level.front.v.z, level.front.v.x);
            Matrix backAboutUp;
            callRegisters(::game::exe::fn::matrix::buildRotationY, &backAboutUp, &compass);
            const Matrix unturned = level.times(backAboutUp);
            angles.roll = std::atan2(unturned.up.v.z, unturned.up.v.y);
            angles.heading = turnBetween(kQuarterTurn, compass);
            if (seconds > 0.0f) {
                const float turned = turnBetween(angles.heading, heading);
                if (kWasPutElsewhere > std::fabs(turned)) angles.headingRate = turned / seconds;   // more: it was put somewhere else
            }
        }
    }
    if (seconds > 0.0f) {
        angles.pitchRate = turnBetween(angles.pitch, pitch) / seconds;
        angles.rollRate = turnBetween(angles.roll, roll) / seconds;
    }
    const float climb = angles.climb, climbBefore = angles.climbBefore;
    const Vec3 way = p->flight.velocity, wayBefore = p->flight.velocityBefore;
    if (lengthFromSquares(way.y * way.y + way.x * way.x + way.z * way.z) > 0.1) {   // 7C1C0B: (y*y + x*x) + z*z in this order   // the exe compares with the double 0.1
        angles.climb = climbOf(way);
        angles.climbBefore = climbOf(wayBefore);
    }
    if (seconds > 0.0f) {
        angles.climbRate = turnBetween(angles.climb, climb) / seconds;
        angles.climbBeforeRate = turnBetween(angles.climbBefore, climbBefore) / seconds;
    }
    // Other units read the published angles.
    p->pitch = angles.pitch;
    p->roll = angles.roll;
    p->heading = angles.heading;
    p->headingRate = angles.headingRate;
    p->pitchRate = angles.pitchRate;
    p->rollRate = angles.rollRate;
    p->climb = angles.climb;
    p->climbRate = angles.climbRate;
    p->climbBefore = angles.climbBefore;
    p->climbBeforeRate = angles.climbBeforeRate;
}
float speedOf(const Plane* p) { return p->flight.speed; }
float forwardSpeedOf(const Plane* p) { return p->flight.forwardBefore; }
bool isFasterThanLevelFlight(const u32* mode) {                              // asked through the second base of the plane
    const auto* p = reinterpret_cast<const Plane*>(reinterpret_cast<uintptr_t>(mode) - offsetof(Plane, controlMode));
    return unitSpeed(p) > p->cls->speedInLevelFlight;
}

// ---- heights below
constexpr s32 kLandscape = 0x44;                                             // ? kind, and number of the chain in the world
float landHeight(const ai::Game* game, float x, float z) {                  // the first landscape that has ground there; game = this of 7BA340
    constexpr float kNoGround = -1000.0f;
    for (const Unit* land : game->world->chains[kLandscape]) {
        if (!isKind(land, kLandscape)) continue;
        const float height = callFloat(::game::exe::fn::entity::groundHeight, land, {x, z});
        if (height > kNoGround) return height;
    }
    return kNoGround;
}
Vec3* releasePoint(const Plane* p, Vec3* out) {                              // where the nose points to on the sea or the land, for level bombers
    const Vec3 place = worldPose(p).place.v, nose = localPose(p).front.v;
    *out = place + nose * (place.y / 2.8f);
    out->y = callFloat(::game::exe::fn::sea::waveHeight, ownedByGame(calls::kSea), {out->x, out->z});
    for (const Unit* land : owners::game<Ref<ai::Game>>().get()->world->chains[kLandscape]) out->y = std::max(out->y, callFloat(::game::exe::fn::entity::groundHeight, land, {out->x, out->z}));
    return out;
}

// ---- the computer pilot
bool pilotAimsAt(const Plane* p, u32 target) { return p->pilot && at<u32>(p->pilot.get(), 0x98 + 0x1C * currentStep()) == target; }
void* taskTarget(const Plane* p, u8* out) {                                  // ? the task writes what it is about; byte 12 = there is something
    if (p->pilot && p->pilot->count != 0) callVirtual(p->pilot->tasks[0].get(), 3, {out});
    else out[12] = 0;
    return out;
}
void forgetTarget(const Plane* p) { if (p->neighbours) call(::game::exe::fn::planes::forgetTarget, p->neighbours.get()); }
void keepPlace(Plane* p, const Vec3* place) { at<Vec3>(p, 0xF0) = *place; }  // ?

// ---- what a guest was told last about a plane; -1 = nothing yet
struct SentState {
    u32 unknown00[3];
    float unknown0C;
    u32 unknown10[2];
    s32 sent18[5], unknown2C, unknown30, unknown34, unknown38, sent3C[3];
    Vec3 unknown48;
    s32 sent54[3];
    Vec3 unknown60;
    s32 sent6C[3];
    Vec3 unknown78;
};
static_assert(sizeof(SentState) == 0x84);
void resetSent(SentState* s) {
    for (s32& word : s->sent18) word = -1;
    for (int i = 0; i < 3; ++i) s->sent3C[i] = s->sent54[i] = s->sent6C[i] = -1;
    s->unknown2C = 10;
    s->unknown30 = 3;
    s->unknown34 = 1;
    s->unknown38 = 0;
    s->unknown48 = s->unknown60 = s->unknown78 = kNoVector;
}
struct Peer { u32 unknown00[3]; Ref<SentState> sent; };
SentState* sentTo(Peer* peer) {
    if (!peer) return nullptr;
    if (!peer->sent) {
        auto* state = planeStorage<SentState>();
        std::memset(state, 0, sizeof *state);
        state->unknown0C = 1.0f;
        resetSent(state);
        setRef(peer->sent, state);
    }
    return peer->sent.get();
}
struct Record64 { u8 bytes[64]; };
void reserveRecords(Array<Record64>* records, s32 count) { records->reserve(count); }

extern "C" const x32::Fn k3a_007BAF90 = GAME_MEMBER(beginHistory);
extern "C" void k3_007BAF90(x32::Cpu& c) { k3a_007BAF90(c); }
x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PlaneUnitInstance_InitControlBlock), "planes_control", "beginHistory", k3a_007BAF90},
    {0x7B8140, "planes_control", "setEngineShare", GAME_MEMBER(setEngineShare)},
    {0x7B8A90, "planes_control", "endTurbo", GAME_MEMBER(endTurbo)},
    {0x7B8AE0, "planes_control", "setSkill", GAME_MEMBER(setSkill)},
    {0x7B8C30, "planes_control", "setEngine", GAME_MEMBER(setEngine)},
    {0x7B8C90, "planes_control", "setCommand", GAME_MEMBER(setCommand)},
    {0x7B8E60, "planes_control", "speedOf", GAME_MEMBER(speedOf)},
    {0x7B8E70, "planes_control", "forwardSpeedOf", GAME_MEMBER(forwardSpeedOf)},
    {0x7B9080, "planes_control", "isFasterThanLevelFlight", GAME_MEMBER(isFasterThanLevelFlight)},
    {0x7B9740, "planes_control", "forgetTarget", GAME_MEMBER(forgetTarget)},
    {0x7B9770, "planes_control", "keepInput", GAME_MEMBER(keepInput)},
    {0x7BA340, "planes_control", "landHeight", GAME_MEMBER(landHeight)},
    {0x7BA600, "planes_control", "keepPlace", GAME_MEMBER(keepPlace)},
    {0x7BA7B0, "planes_control", "resetSent", GAME_MEMBER(resetSent)},
    {0x7BAE90, "planes_control", "stepFollower", GAME_MEMBER(stepFollower)},
    {0x7BB170, "planes_control", "setCommandTime", GAME_MEMBER(setCommandTime)},
    {0x7BB920, "planes_control", "useCommand", GAME_MEMBER(useCommand)},
    {0x7BBC10, "planes_control", "pilotAimsAt", GAME_MEMBER(pilotAimsAt)},
    {0x7BBDC0, "planes_control", "setShare", GAME_MEMBER(setShare)},
    {0x7BBF10, "planes_control", "getShare", GAME_MEMBER(getShare)},
    {0x7BCCF0, "planes_control", "releasePoint", GAME_MEMBER(releasePoint)},
    {0x7BD600, "planes_control", "reserveRecords", GAME_MEMBER(reserveRecords)},
    {0x7BE9B0, "planes_control", "addSample", GAME_MEMBER(addSampleEntry)},
    {0x7C07A0, "planes_control", "holdDirection", GAME_MEMBER(holdDirection)},
    {0x7C0C60, "planes_control", "placeFromElsewhere", GAME_MEMBER(placeFromElsewhere)},
    {0x7C18B0, "planes_control", "updateAngles", GAME_MEMBER(updateAngles)},
    {0x7C2050, "planes_control", "taskTarget", GAME_MEMBER(taskTarget)},
    {0x7C2810, "planes_control", "sentTo", GAME_STDCALL(sentTo)},
    {0x7C2AA0, "planes_control", "headingRaw", GAME_MEMBER(headingRaw)},
};
extern "C" const x32::Fn k3a_007B9740 = GAME_MEMBER(forgetTarget); extern "C" void k3_007B9740(x32::Cpu& c) { k3a_007B9740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BB170 = GAME_MEMBER(setCommandTime); extern "C" void k3_007BB170(x32::Cpu& c) { k3a_007BB170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BCCF0 = GAME_MEMBER(releasePoint); extern "C" void k3_007BCCF0(x32::Cpu& c) { k3a_007BCCF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BD600 = GAME_MEMBER(reserveRecords); extern "C" void k3_007BD600(x32::Cpu& c) { k3a_007BD600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C07A0 = GAME_MEMBER(holdDirection); extern "C" void k3_007C07A0(x32::Cpu& c) { k3a_007C07A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C18B0 = GAME_MEMBER(updateAngles); extern "C" void k3_007C18B0(x32::Cpu& c) { k3a_007C18B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C2810 = GAME_STDCALL(sentTo); extern "C" void k3_007C2810(x32::Cpu& c) { k3a_007C2810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8A90 = GAME_MEMBER(endTurbo); extern "C" void k3_007B8A90(x32::Cpu& c) { k3a_007B8A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8C90 = GAME_MEMBER(setCommand); extern "C" void k3_007B8C90(x32::Cpu& c) { k3a_007B8C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8E60 = GAME_MEMBER(speedOf); extern "C" void k3_007B8E60(x32::Cpu& c) { k3a_007B8E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B9770 = GAME_MEMBER(keepInput); extern "C" void k3_007B9770(x32::Cpu& c) { k3a_007B9770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BBC10 = GAME_MEMBER(pilotAimsAt); extern "C" void k3_007BBC10(x32::Cpu& c) { k3a_007BBC10(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
