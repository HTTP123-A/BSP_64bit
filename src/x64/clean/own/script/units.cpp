// units.cpp - script functions for every kind of unit: place, side, health, formation, think functions; entities that only run a script.
#include "call.h"
#include "calls.h"
#include "transform.h"
#include "own/ships/role_state.h"

namespace script {
namespace {
constexpr float kPi = 3.14159274f;

// ---- names and sides
void getGuiName(Call& call) {
    if (const Unit* const unit = call.object(0)) call.pushText(guiName(unit));
}
// SetGuiName(unit, text [, the game may not change it any more])
void setGuiNameOf(Call& call) {
    if (Unit* const unit = call.object(0)) setGuiName(unit, Text(call, 1), call.boolean(2, false));
}
void setNumbering(Call& call) {
    if (Unit* const unit = call.object(0)) setLineNumber(unit, call.integer(1));
}
struct NationMessage : Message {
    int32_t nation;
    explicit NationMessage(int32_t nation_) : Message(128, ::game::exe::vtable::SessionMessage3), nation(nation_) {}
};
struct SideMessage : Message {
    int32_t side;
    explicit SideMessage(int32_t side_) : Message(127, ::game::exe::vtable::LuaBinding8), side(side_) {}
};
void setRace(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    if (unit->is(Kind::Networked)) send(unit, NationMessage(call.integer(1)), kToAll);
    else setSideAndNation(unit, unit->side, call.integer(1));
}
void changeSide(Unit* unit, int32_t side) {
    constexpr int32_t kSides = 3;                                            // allied, japanese, neutral: tables of the AI and the guns are indexed by it
    if (unit == nullptr) return;
    if (side < 0 || side >= kSides) return x32::glog("script: a unit is given the side %d, there are 0, 1 and 2: it keeps its own", side);
    if (unit->is(Kind::Networked)) send(unit, SideMessage(side), kToAll);
    else setSideAndNation(unit, side, unit->nation);
}
// SetParty(unit, side), SetPartyID(number of the unit, side)
void setParty(Call& call) {
    changeSide(call.object(0), call.integer(1));
    call.push(call.integer(1));
}
void setPartyByNumber(Call& call) {
    changeSide(unitByNumber(call.integer(0)), call.integer(1));
    call.push(call.integer(1));
}

// ---- skill, health, failures
void setCrewLevel(Call& call) {
    if (Unit* const unit = call.object(0)) setSkill(unit, skillOfCrew(call.integer(1)));
}
void getCrewLevel(Call& call) {
    if (const Unit* const unit = call.object(0)) call.push(crewOfSkill(skill(unit)));
}
void setSkillLevel(Call& call) {
    if (Unit* const unit = call.object(0)) setSkill(unit, std::clamp(call.integer(1), 0, game::limits::kSkillLevels - 1));
}
void getSkillLevel(Call& call) {
    if (const Unit* const unit = call.object(0)) call.push(skill(unit));
}
// Squadrons have no damage slots. Only individual damageable objects do.
Unit* damageable(Call& call) {
    Unit* const unit = call.object(0);
    return unit && unit->is(Kind::Damageable) ? unit : nullptr;
}
void addDamageTo(Call& call) {
    if (Unit* const unit = damageable(call)) addDamage(unit, call.number(1));
}
void getHpPercentage(Call& call) {
    if (const Unit* const unit = call.object(0)) call.push(health(unit));
}
// SetInvincible(unit, true / false / share of the health that cannot be lost)
void setInvincibleOf(Call& call) {
    if (Unit* const unit = call.object(0)) setInvincible(unit, call.isBoolean(1) ? (call.boolean(1) ? 1.0f : 0.0f) : call.number(1));
}
void isInvincible(Call& call) {
    const Unit* const unit = call.object(0);
    call.push(unit != nullptr && unit->invincible > 0.0f);
}
void setDamagedGfxLevel(Call& call) {
    if (Unit* const unit = damageable(call)) setDamageLook(unit, call.integer(1));
}
void getDamagedGfxLevel(Call& call) {
    if (const Vehicle* const unit = call.object<Vehicle>(0)) call.push(unit->damageLook);
}
void setFailureOf(Call& call) {
    if (Unit* const unit = damageable(call)) setFailure(unit, Text(call, 1), &call.frame);
}
void isFailure(Call& call) {
    const Unit* const unit = damageable(call);
    call.push(unit != nullptr && hasFailure(unit, Text(call, 1), &call.frame));
}
void clearFailureOf(Call& call) {
    if (Unit* const unit = damageable(call)) clearFailure(unit, Text(call, 1), &call.frame);
}
void getProperty(Call& call) {
    if (const Unit* const unit = call.object(0)) pushProperty(unit, &call.frame, Text(call, 1));
}
// SetControlFactor(unit, name, factor) or (unit, name, number of the part, factor)
void setControlFactorOf(Call& call) {
    Unit* const unit = damageable(call);
    if (unit == nullptr) return;
    const bool onePart = call.count() != 3;
    setControlFactor(unit, Text(call, 1), onePart ? call.integer(2) : -1, call.number(onePart ? 3 : 2));
}
void inferiorIsDisabled(Call& call) {
    const Vehicle* const unit = call.object<Vehicle>(0);
    call.push(unit != nullptr && unit->isDisabled != 0);
}
void setAiControl(Call& call) {
    if (Vehicle* const unit = call.object<Vehicle>(0)) ::units::roleOf(unit).playerCommand = 0;      // "hasPlrCmd" lives in the owner of the role owner layer; the game never read the second argument
}

// ---- place and movement
void getDirection(Call& call) {
    if (Unit* const unit = call.object(0)) call.pushVector(axis(unit->matrix().forward));
}
// GetRotation(unit) -> degrees in x, y and z of a table
void getRotation(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    constexpr float kTurns = 42 * kPi;                                       // makes every angle positive before the rest is taken
    float angle[3];
    turnsOf(unit->matrix(), angle);
    for (float& a : angle) a = std::fmod(a + kTurns, 2 * kPi) / kPi * 180.0f;
    call.pushVector({angle[0], angle[1], angle[2]});
}
// RelativePosition(unit, place seen from the unit) -> place in the world
void relativePosition(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    const Vec3 p = call.vector(1);
    const Matrix& m = unit->matrix();
    call.pushVector(worldPoint(p, m));
}
// how fast the other one goes along the axis of unit, and the speed of unit itself. The game takes the first argument for both units, so the scripts know
// GetRelativeSpeed as twice the speed of the unit and GetETA as 0. ? to be corrected together with the scripts that use them
constexpr int32_t kOther = 0;
float closingSpeed(Unit* unit, const Unit* other) {
    if (unit->inverseIsFresh == 0) {
        invert(&unit->inverse, &unit->matrix());
        unit->inverseIsFresh = 1;
    }
    const Vec3 v = velocity(other);
    const Matrix& inverse = unit->inverse;
    // DIFFS1219: 42D0D0 turns the velocity by the inverse at the x87 precision and stores it as floats (42D14A); 8A8419 / 8A8619 add its THIRD word (the place
    // was taken at [esp+18] with two words still pushed: [esp+18] after `ret 8` is place + 8) to the speed asked after it
    const auto turned = [&]<class T>(T) { return static_cast<float>(T(v.x) * inverse.right[2] + T(v.y) * inverse.up[2] + T(v.z) * inverse.forward[2]); };
    const float along = (game::cpu().cw & 0x300) == 0 ? turned(0.0f) : turned(0.0);
    return speed(unit) + along;
}
void getRelativeSpeed(Call& call) {
    Unit* const unit = call.object(0);
    const Unit* const other = call.object(kOther);
    if (unit != nullptr && other != nullptr) call.push(closingSpeed(unit, other));
}
// GetETA(unit, other) -> seconds until they meet, nil when they do not come closer
void getEta(Call& call) {
    Unit* const unit = call.object(0);
    Unit* const other = call.object(kOther);
    if (unit == nullptr || other == nullptr) return call.pushNil();
    const float speed = closingSpeed(unit, other);
    if (!(speed > 0.001)) return call.pushNil();                             // DIFFS1219: 8A8621 compares with the DOUBLE 0.001 (CF3F30)
    const Vec3 a = unit->place(), b = other->place();
    const float x = b.x - a.x, y = b.y - a.y, z = b.z - a.z;
    call.push(std::sqrt(x * x + y * y + z * z) / speed);
}
// EntityTurnToEntity(unit, other [, up and down, too]), EntityTurnToPosition(unit, place [, up and down, too]): at once
void turnTowards(Unit* unit, const Vec3& place, bool level) {
    const Vec3 from = unit->place();
    const Vec3 direction{place.x - from.x, level ? 0.0f : place.y - from.y, place.z - from.z};
    Matrix turned = kNoTurn;
    turned.forward[0] = direction.x;
    turned.forward[1] = direction.y;
    turned.forward[2] = direction.z;
    makeUpright(&turned);
    if (owners::game<Ref<Game>>().get()->sessionMode != 0 && unit->is(Kind::Networked)) {           // 8A11B1: the unit turns on all machines, by a message; in a formation its leader turns it
        if (!followsInFormation(unit)) send(unit, PlaceMessage(-thiscall<float, ::game::exe::fn::other::BSP_Vector3_CompassHeading>(&direction)), kHere);
        return;
    }
    const auto turn = [&](Unit* one) {
        turned.place = one->place();
        setLocalMatrix(one, turned);
    };
    if (unit->is(Kind::Squadron)) {
        for (const Ref<Plane>& plane : *static_cast<Squadron*>(unit)) if (plane) turn(plane.get());
        return;
    }
    const bool isShip = unit->is(Kind::Ship);
    turn(unit);
    if (isShip) movePhysicsBody(parts(unit)->collisionShape.get(), turned);
}
void entityTurnToEntity(Call& call) {
    Unit* const unit = call.object(0);
    Unit* const other = call.object(1);
    if (unit != nullptr && other != nullptr) turnTowards(unit, other->place(), !(call.count() == 3 && call.boolean(2)));
}
void entityTurnToPosition(Call& call) {
    if (Unit* const unit = call.object(0)) turnTowards(unit, call.vector(1), !(call.count() == 3 && call.boolean(2)));
}
// GetBounding(unit) -> lowest corner, highest corner of its model
void getBounding(Call& call) {
    const Vehicle* const unit = call.object<Vehicle>(0);
    const ModelInfo* const model = unit != nullptr && unit->vehicleClass ? unit->vehicleClass->model.get() : nullptr;
    if (model == nullptr) return;
    Box box{};
    unitBoxOf(model, &box);
    call.pushVector(box.low);
    call.pushVector(box.high);
}

// ---- formations
void isInFormation(Call& call) {
    const Unit* const unit = call.object(0);
    call.push(unit != nullptr && static_cast<bool>(formationOf(unit)));
}
template <bool (*question)(const Unit*)> void askUnit(Call& call) {
    const Unit* const unit = call.object(0);
    call.push(unit != nullptr && question(unit));
}
void getFormationLeader(Call& call) {
    const Unit* const unit = call.object(0);
    call.pushUnit(unit != nullptr ? formationLeader(unit) : nullptr);
}
void getFormationShape(Call& call) {
    const Unit* const unit = call.object(0);
    if (unit != nullptr) call.push(formationOf(unit) ? formationOf(unit)->shape : -1);
}
void joinFormationOf(Call& call) {
    Unit* const unit = call.object(0);
    Unit* const leader = call.object(1);
    if (unit != nullptr && leader != nullptr) joinFormation(unit, leader);
}
template <void (*work)(Unit*)> void unitWork(Call& call) {
    if (Unit* const unit = call.object(0)) work(unit);
}
// IsInPosition(unit, metres): is it that near to its place in the formation
void isInPosition(Call& call) {
    const Unit* const unit = call.object(0);
    call.push(unit != nullptr && formationOf(unit) && isAtItsPlace(formationOf(unit), call.number(1)));
}

// ---- who plays it
void isPlayerControlled(Call& call) {
    const Unit* const unit = call.pointed(0);
    call.push(unit != nullptr && followsPlayer(unit));
}
// EnterPlayerToRole(unit, player, role)
struct RoleMessage : Message {
    uint8_t unknown1C = 0, unknown1D[3];
    uint8_t unknown20 = 0, unknown21[3];
    int32_t player, role, unknown2C = 1;
    uint8_t unknown30 = 1, unknown31[3];
    RoleMessage(int32_t player_, int32_t role_) : Message(75, ::game::exe::vtable::RoleMessage), player(player_), role(role_) {}
};
void enterPlayerToRole(Call& call) {
    if (const Unit* const unit = call.pointed(0)) send(unit, RoleMessage(call.integer(1), call.integer(2)), kUsual);
}

// ---- think functions: called again and again by the unit they belong to
// SetThink(unit, function): nil = none any more
void setThink(Call& call) {
    if (Unit* const unit = call.object(0)) setThinkFunction(unit, call.textOrNull(1));
}
void setThinkDelay(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    unit->thinkDelay = std::max(0.5f, call.number(1));
    unit->thinkWaits = 1;
}
void clearWait(Call& call) {
    if (Unit* const unit = call.object(0)) unit->thinkWaits = 0;
}
void clearThink(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    if (unit->thinkFunction) freeArray(unit->thinkFunction.get());
    unit->thinkFunction.address = 0;
    unit->thinkWaits = 0;
}
// Message(unit, ?, values ...): its think function runs once with these values
void message(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    const CallValues given(call.owner.state, 2, 4);
    think(unit, &given.values);
}

// ---- entities that only run a script
// CreateScript(function, values ...)
void createScript(Call& call) {
    void* const memory = allocate(kEntityBytes);
    if (memory == nullptr) return;
    std::memset(memory, 0, kEntityBytes);
    Unit* const entity = constructEntity(memory);
    becomeScript(entity);
    placeInWorld(entity, world(), kNoTurn);
    initNow(entity);
    callScript(entity, Text(call, 0), nullptr, call.has(1) ? 2 : 0, -1);
    call.pushUnit(entity);
}
void deleteScript(Call& call) {
    Unit* const entity = call.object(0);
    if (entity != nullptr && entity->isRemoved == 0) kill(entity, kRemoved);
}

// ---- search
void findEntity(Call& call) { call.pushUnit(unitByName(Text(call, 0))); }
void findEntityById(Call& call) { call.pushUnit(unitByNumber(call.integer(0))); }
void trulyDead(Call& call) { call.push(call.pointed(0) == nullptr); }        // the unit is gone from memory, too
void initAll(Call&) { initNewUnits(); }
// AddAnimatedPartEffect(unit, part, effect)
void addAnimatedPartEffect(Call& call) {
    const Unit* const unit = call.pointed(0);
    void* const model = unit != nullptr ? modelOf(unit) : nullptr;
    if (model != nullptr) startPartEffect(model, call.integer(1), Text(call, 2));
}
// KillTorpedoesFromUnit(unit): the ones that are in the water
void killTorpedoesFromUnit(Call& call) {
    const Unit* const unit = call.object(0);
    for (Unit* one = world()->projectiles->first.get(); one != nullptr;) {
        Unit* const next = one->nextPart.get();
        if (one->is(Kind::Torpedo) && static_cast<Torpedo*>(one)->launcher.get() == unit) kill(one, kRemoved);
        one = next;
    }
}
// ReplaceDeviceWithEntity(unit, number of the part, entity): the entity takes the place of the part
void replaceDeviceWithEntity(Call& call) {
    const Unit* const unit = call.object(0);
    Unit* const entity = call.pointed(2);
    if (unit == nullptr || entity == nullptr) return;
    const int32_t wanted = call.integer(1);
    Unit* part = unit->firstPart.get();
    while (part != nullptr && !(part->is(Kind::Device) && static_cast<Device*>(part)->index == wanted)) part = part->nextPart.get();
    if (part == nullptr) return;
    setWorldPose(entity, part->matrix());
    setVelocity(entity, velocity(unit));
    startToLive(static_cast<Device*>(entity));
    kill(part, kRemoved);
}

const Row kRows[] = {
    ROW(0x88DAA0, "GetGuiName", getGuiName),
    ROW(0x8A8F90, "SetGuiName", setGuiNameOf),
    ROW(0x88FE30, "SetNumbering", setNumbering),
    ROW(0x8A8720, "SetRace", setRace),
    ROW(0x8A8930, "SetParty", setParty),
    ROW(0x8A8B40, "SetPartyID", setPartyByNumber),
    ROW(0x894F20, "SetCrewLevel", setCrewLevel),
    ROW(0x8950D0, "GetCrewLevel", getCrewLevel),
    ROW(0x895250, "SetSkillLevel", setSkillLevel),
    ROW(0x8953F0, "GetSkillLevel", getSkillLevel),
    ROW(0x88E000, "AddDamage", addDamageTo),
    ROW(0x88E9D0, "GetHpPercentage", getHpPercentage),
    ROW(0x897A50, "SetInvincible", setInvincibleOf),
    ROW(0x897CB0, "IsInvincible", isInvincible),
    ROW(0x88F710, "SetDamagedGFXLevel", setDamagedGfxLevel),
    ROW(0x88FCC0, "GetDamagedGFXLevel", getDamagedGfxLevel),
    ROW(0x88EFF0, "SetFailure", setFailureOf),
    ROW(0x88F1D0, "IsFailure", isFailure),
    ROW(0x88F3C0, "ClearFailure", clearFailureOf),
    ROW(0x88BF80, "GetProperty", getProperty),
    ROW(0x88EB50, "SetControlFactor", setControlFactorOf),
    ROW(0x897E40, "InferiorIsDisabled", inferiorIsDisabled),
    ROW(0x8A91B0, "SetAiControl", setAiControl),
    ROW(0x8A7CB0, "GetDirection", getDirection),
    ROW(0x8A7E60, "GetRotation", getRotation),
    ROW(0x8A8070, "RelativePosition", relativePosition),
    ROW(0x8A8280, "GetRelativeSpeed", getRelativeSpeed),
    ROW(0x8A8480, "GetETA", getEta),
    ROW(0x8A0A10, "EntityTurnToEntity", entityTurnToEntity),
    ROW(0x8A0F10, "EntityTurnToPosition", entityTurnToPosition),
    ROW(0x89B4E0, "GetBounding", getBounding),
    ROW(0x8996A0, "IsInFormation", isInFormation),
    ROW(0x899810, "IsFormationLeader", askUnit<leadsFormation>),
    ROW(0x899980, "IsFormationFollower", askUnit<followsInFormation>),
    ROW(0x899AF0, "GetFormationLeader", getFormationLeader),
    ROW(0x8901C0, "GetFormationShape", getFormationShape),
    ROW(0x899D10, "JoinFormation", joinFormationOf),
    ROW(0x899EB0, "LeaveFormation", unitWork<leaveFormation>),
    ROW(0x89A020, "DisbandFormation", unitWork<disbandFormation>),
    ROW(0x89ED20, "IsInPosition", isInPosition),
    ROW(0x8A5EF0, "IsPlayerControlled", isPlayerControlled),
    ROW(0x8A6060, "EnterPlayerToRole", enterPlayerToRole),
    ROW(0x897FB0, "SetThink", setThink),
    ROW(0x898150, "SetThinkDelay", setThinkDelay),
    ROW(0x898320, "ClearWait", clearWait),
    ROW(0x898490, "ClearThink", clearThink),
    ROW(0x898C60, "Message", message),
    ROW(0x898750, "CreateScript", createScript),
    ROW(0x898AC0, "DeleteScript", deleteScript),
    ROW(0x898E30, "FindEntity", findEntity),
    ROW(0x8990B0, "FindEntityByID", findEntityById),
    ROW(0x899500, "TrulyDead", trulyDead),
    ROW(0x898610, "InitAll", initAll),
    ROW(0x8A5650, "AddAnimatedPartEffect", addAnimatedPartEffect),
    ROW(0x89BB70, "KillTorpedoesFromUnit", killTorpedoesFromUnit),
    ROW(0x89BEF0, "ReplaceDeviceWithEntity", replaceDeviceWithEntity),
};
}  // namespace
SCRIPT_MODULE(script_units, kRows)
}  // namespace script
