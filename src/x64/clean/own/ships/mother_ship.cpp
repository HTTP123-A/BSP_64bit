// mother_ship.cpp - an aircraft carrier: a ship that is an air base too, its two own failures, its deck and the lift.
#include "site_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace ships {
namespace {
constexpr u32 kVehiclePart = 0x310;                                          // the second base class of a ship starts there
Carrier* carrierOf(u8* vehiclePart) { return reinterpret_cast<Carrier*>(vehiclePart - kVehiclePart); }

// ---- both at once: ship and air base
void fillInPlaces(Carrier* ship) {
    thiscall<void, ::game::exe::fn::ship::bindSectionPoints>(ship);
    ship->isReady = 1;
}
void update(Carrier* ship, float seconds) {
    thiscall<void, ::game::exe::fn::unit::update>(ship, seconds);
    stepAirBase(ship, seconds);
}
void move(u8* vehiclePart, float seconds) {
    Carrier* const ship = carrierOf(vehiclePart);
    thiscall<void, ::game::exe::fn::vehicle::move>(vehiclePart, seconds);
    thiscall<void, ::game::exe::fn::airBase::move>(&ship->airBase, seconds);
    if (ship->runway) thiscall<void, ::game::exe::fn::runway::move>(ship->runway.get(), seconds);
}
void showPlace(u8* vehiclePart, float seconds) {
    const Carrier* const ship = carrierOf(vehiclePart);
    thiscall<void, ::game::exe::fn::vehicle::showPlace>(vehiclePart, seconds);
    if (ship->runway) thiscall<void, ::game::exe::fn::runway::followOwner>(ship->runway.get(), seconds);
}
bool mayFollow(Carrier* ship, const void* command, const Unit* target) {
    return thiscall<bool, ::game::exe::fn::airBase::mayFollow>(&ship->airBase, command, target) || thiscall<bool, ::game::exe::fn::ship::mayFollow>(ship, command, target);
}
bool knowsCommand(Carrier* ship, const char* command) {
    if (isSameWord(command, "attackmove")) return false;
    return isSameWord(command, "launchairstrike") || thiscall<bool, ::game::exe::fn::ship::knowsCommand>(ship, command);
}
bool getProperty(Carrier* ship, const void* name, void* answer) {
    thiscall<void, ::game::exe::fn::ship::getProperty>(ship, name, answer);
    return thiscall<bool, ::game::exe::fn::airBase::getProperty>(&ship->airBase, name, answer);
}
float approachSpeed(const void*) { return 25.0f; }                          // ? of planes, an air base on land has another
const u8* planesOfClass(const u8* airBase) {
    const auto* const ship = reinterpret_cast<const Carrier*>(airBase - 0x1188);
    return &reinterpret_cast<const CarrierClass*>(ship->shipClass.get())->planes;
}
bool turnsTooMuch(Carrier* ship) {                                           // ? for the planes that wait or fly
    constexpr float kRudder = 0.05f, kSpeed = 1.0f;
    if (std::fabs(controlsOf(ship).rudder) <= kRudder || std::fabs(thiscall<float, ::game::exe::fn::body::axisSpeed>(ship->body.get())) <= kSpeed) return false;
    return thiscall<bool, ::game::exe::fn::airOpsBlock::hasQueueRecords>(&ship->airBase) || ship->planesInAir != 0;
}
void placeLift(Carrier* ship, float depth) {                                 // metres below the deck
    Matrix pose = ship->liftPose;
    pose.place = plus(pose.place, axis(pose.up), -depth);
    vcall<void, exe::slot::node::setPose>(ship->liftNode.get(), &pose);
}

// ---- failures: "RunwayFailure", "HangarFailure" and those of every ship
enum CarrierNote : u8 { kRunwayBreaks = 114, kRunwayIsMended = 115, kHangarBreaks = 116, kHangarIsMended = 117 };
constexpr float kDefaultSeconds = 256.0f;                                    // ?
bool isRunway(const String* name) { return game::sameName(*name, "RunwayFailure"); }
bool isHangar(const String* name) { return game::sameName(*name, "HangarFailure"); }
template <u32 FOR_SHIPS> bool startFailure(Carrier* ship, const String* name, const void* arguments) {
    if (isRunway(name)) send(ship, Note<float>(kRunwayBreaks, exe::vtable::RunwayBreaksNote, kDefaultSeconds), kToAll);
    else if (isHangar(name)) send(ship, Note<float>(kHangarBreaks, exe::vtable::HangarBreaksNote, kDefaultSeconds), kToAll);
    else return thiscall<bool, FOR_SHIPS>(ship, name, arguments);
    return true;
}
bool failureIsMended(Carrier* ship, const String* name, u32 value) {
    if (isRunway(name)) send(ship, Note<float>(kRunwayIsMended, exe::vtable::RunwayIsMendedNote, kDefaultSeconds), kToAll);
    else if (isHangar(name)) send(ship, Note<float>(kHangarIsMended, exe::vtable::HangarIsMendedNote, kDefaultSeconds), kToAll);
    else return thiscall<bool, ::game::exe::fn::ship::failureIsMended>(ship, name, value);
    return true;
}
bool getFailure(Carrier* ship, const String* name, u32 value, u8* answer) {
    if (isRunway(name)) *answer = ship->runwayIsBroken;
    else if (isHangar(name)) *answer = ship->hangarIsBroken;
    else return thiscall<bool, ::game::exe::fn::ship::getFailure>(ship, name, value, answer);
    return true;
}
void mendAll(Carrier* ship) {
    thiscall<void, ::game::exe::fn::ship::mendAll>(ship);
    ship->runwayIsBroken = ship->hangarIsBroken = 0;
}
void startFromMessage(Carrier* ship, const void* note) {
    if (isKind(note, kRunwayBreaks)) ship->runwayIsBroken = 1;
    else if (isKind(note, kHangarBreaks)) ship->hangarIsBroken = 1;
    else thiscall<void, ::game::exe::fn::ship::startFromMessage>(ship, note);
}
void endFromMessage(Carrier* ship, const void* note) {
    if (isKind(note, kRunwayIsMended)) ship->runwayIsBroken = 0;
    else if (isKind(note, kHangarIsMended)) ship->hangarIsBroken = 0;
    else thiscall<void, ::game::exe::fn::ship::endFromMessage>(ship, note);
}
struct PlaneNote { union { FIELD(0x0C, s32, step); FIELD(0x22, u8, slot); }; };                       // a plane came to the deck ?
bool handleMessage(Carrier* ship, const PlaneNote* note) {
    constexpr s32 kPlaneNote = 135;
    if (isKind(note, kRunwayBreaks)) vcall<void, exe::slot::ship::startFromMessage>(ship, note);              // asked in this order: 758EBD, 758EE0, 758F03, 758F12
    else if (isKind(note, kRunwayIsMended)) vcall<void, exe::slot::ship::endFromMessage>(ship, note);
    else if (isKind(note, kHangarBreaks)) vcall<void, exe::slot::ship::startFromMessage>(ship, note);
    else if (isKind(note, kHangarIsMended)) vcall<void, exe::slot::ship::endFromMessage>(ship, note);
    else if (isKind(note, kPlaneNote)) {
        const float late = static_cast<float>(stepNumber() - note->step);
        vcall<void, exe::slot::deck::planeArrived>(ship->deck.get(), static_cast<u32>(note->slot), thiscall<void*, ::game::exe::fn::deck::planeOfNote>(note), late);   // late: only a guest looks at it
    } else return thiscall<bool, ::game::exe::fn::airBase::handleMessage>(&ship->airBase, note) || handleShipMessage(ship, note);
    return true;
}

// ---- the deck
DeckTraffic* createDeck(Carrier* ship) {
    constexpr u32 kSize = 192;
    void* const memory = game::allocate(kSize);
    return memory ? thiscall<DeckTraffic*, ::game::exe::fn::deck::construct>(memory, ship) : nullptr;
}
void destructDeck(DeckTraffic* deck) {
    *reinterpret_cast<u32*>(deck) = exe::var::rdata::rdata_CF8A58;
    if (CountedObject* const sound = deck->liftSound.get()) {
        stopEffect(sound);
        reinterpret_cast<u8*>(sound)[9] = 1;                                 // ? it may go when it is silent
    }
    deck->liftSound.set(nullptr);
    endWatcher(&deck->lastLifted);
    thiscall<void, ::game::exe::fn::ship::destructDeck>(&deck->lift);
    thiscall<void, ::game::exe::fn::deck::destructBase>(deck);
}
u8* airBaseOfDeck(const DeckTraffic* deck) { return deck->ship ? &deck->ship->airBase : nullptr; }
s32 isNearLift(const DeckTraffic* deck, const Unit* plane) {
    constexpr float kNear = 20.0f;                                           // metres
    return thiscall<float, ::game::exe::fn::deck::distanceToLift>(deck, plane) < kNear;
}
s32 mayTakeOff(const DeckTraffic* deck, const Unit* plane) {                 // nobody of the others is before it
    const Runway* const runway = deck->ship->runway.get();
    float own = -0.5f * runway->length, others = 9999.0f;
    for (s32 i = 0; i < deck->planeCount; ++i) {
        Unit* const other = deck->planes.get()[i].get();
        const float along = onRunway(runway, other->place()).z;
        if (other == plane) own = along;
        else others = std::min(others, along);
    }
    return others >= own;
}
bool liftIsBlocked(const DeckTraffic* deck) {
    if (deck->lift.plane.target) return true;
    const float room = global<float>(::game::exe::var::liftRoom), lift = reinterpret_cast<const CarrierClass*>(deck->ship->shipClass.get())->liftPlace.z;
    // the exe walks the list by 32-bit address (6D0316: end = first + count * 4, wraps like the exe's pointers; a count that wraps to the start = empty)
    for (u32 at = deck->planes.address, end = at + static_cast<u32>(deck->planeCount) * 4u; at != end; at += 4u) {
        const float z = reinterpret_cast<const Ref<Unit>*>(static_cast<uintptr_t>(at))->get()->placeInParent.place.z;
        if (z > lift - 2.0f * room && z < lift + room) return true;
    }
    return false;
}

// ---- the lift
Lift* constructLift(Lift* lift) {
    lift->vtable = exe::vtable::Lift;
    lift->ownerVtable = exe::vtable::LiftOwner;
    lift->owner.address = game::addressOf(&lift->ownerVtable);
    lift->plane = {};
    lift->plane.unknown00[0] = exe::vtable::Watcher;
    reinterpret_cast<u8&>(lift->plane.unknown00[4]) = 1;
    lift->share = 1.0f;
    lift->sound.address = 0;
    return lift;
}
void destructLift(Lift* lift) {
    lift->vtable = exe::vtable::Lift;
    if (lift->owner && lift->owner.get() != &lift->ownerVtable) vcall<void, exe::slot::object::destruct>(lift->owner.get(), 1);
    lift->sound.set(nullptr);
    endWatcher(&lift->plane);
    lift->ownerVtable = exe::vtable::NoOwner;
}
void setUpLift(Lift* lift, const Vec3* place, float seconds, float depth, CountedObject* given) {  // the caller gave us the sound: it is ours to give back
    lift->place = *place;
    lift->seconds = seconds;
    lift->depth = depth;
    lift->margin = 0.1f * depth;
    lift->height = -lift->margin;
    lift->state = kLiftEmpty;
    lift->sound.set(given);
    if (lift->sound) setVolume(lift->sound.get(), 0.0f);
    Counted<CountedObject> ours{game::addressOf(given)};
    ours.set(nullptr);
}
void startLift(Lift* lift, u8 goesUp, float waveSpeed) {                     // ? the share of the way that it has behind it, as seconds
    const float evenSpeed = (2.0f * lift->margin + lift->depth) / lift->seconds;
    const float speed = std::max(evenSpeed - std::max(waveSpeed, 0.0f), 0.4f * evenSpeed);
    const float way = goesUp ? lift->margin + lift->height : lift->margin + lift->depth - lift->height;
    lift->share = std::max(std::max(way, 0.0f) / speed / lift->seconds, 0.01f);
}
void sendLiftEmpty(Lift* lift, float height, LiftState state, bool planeStays) {
    lift->state = kLiftEmpty;
    lift->height = height;
    if (lift->plane.target) {
        carryPlane(lift);
        if (planeStays) setOnLift(lift->plane.target.get(), nullptr);
        watch(&lift->plane, nullptr);
    }
    lift->state = state;
    if (lift->sound) setVolume(lift->sound.get(), 1.0f);
}
void sendLiftDown(Lift* lift) { sendLiftEmpty(lift, -lift->margin, kLiftDown, false); }
void sendLiftUp(Lift* lift) { sendLiftEmpty(lift, lift->depth + lift->margin, kLiftUp, true); }

x32::Rep rows[] = {
    {0x758210, "ship_mother_ship", "fillInPlaces", GAME_MEMBER(fillInPlaces)},
    {0x758240, "ship_mother_ship", "update", GAME_MEMBER(update)},
    {0x758270, "ship_mother_ship", "move", GAME_MEMBER(move)},
    {0x758E80, "ship_mother_ship", "showPlace", GAME_MEMBER(showPlace)},
    {0x7582B0, "ship_mother_ship", "mayFollow", GAME_MEMBER(mayFollow)},
    {0x7582F0, "ship_mother_ship", "knowsCommand", GAME_MEMBER(knowsCommand)},
    {0x758340, "ship_mother_ship", "getProperty", GAME_MEMBER(getProperty)},
    {0x758200, "ship_mother_ship", "approachSpeed", GAME_MEMBER(approachSpeed)},
    {0x758230, "ship_mother_ship", "planesOfClass", GAME_MEMBER(planesOfClass)},
    {0x758630, "ship_mother_ship", "turnsTooMuch", GAME_MEMBER(turnsTooMuch)},
    {0x7586D0, "ship_mother_ship", "placeLift", GAME_MEMBER(placeLift)},
    {0x758750, "ship_mother_ship", "startFailure", GAME_MEMBER(startFailure<0x8132C0>)},
    {0x758890, "ship_mother_ship", "startFailureAtOnce", GAME_MEMBER(startFailure<0x827B90>)},
    {0x758A50, "ship_mother_ship", "failureIsMended", GAME_MEMBER(failureIsMended)},
    {0x7589D0, "ship_mother_ship", "getFailure", GAME_MEMBER(getFailure)},
    {0x758370, "ship_mother_ship", "mendAll", GAME_MEMBER(mendAll)},
    {0x7583A0, "ship_mother_ship", "startFromMessage", GAME_MEMBER(startFromMessage)},
    {0x7583F0, "ship_mother_ship", "endFromMessage", GAME_MEMBER(endFromMessage)},
    {0x758EB0, "ship_mother_ship", "handleMessage", GAME_MEMBER(handleMessage)},
    {0x6D0A10, "ship_mother_ship", "createDeck", GAME_MEMBER(createDeck)},
    {0x6D0470, "ship_mother_ship", "destructDeck", GAME_MEMBER(destructDeck)},
    {0x6CFE10, "ship_mother_ship", "airBaseOfDeck", GAME_MEMBER(airBaseOfDeck)},
    {0x6CFFC0, "ship_mother_ship", "isNearLift", GAME_MEMBER(isNearLift)},
    {0x6D01C0, "ship_mother_ship", "mayTakeOff", GAME_MEMBER(mayTakeOff)},
    {0x6D02F0, "ship_mother_ship", "liftIsBlocked", GAME_MEMBER(liftIsBlocked)},
    {0x6FC2A0, "ship_mother_ship", "constructLift", GAME_MEMBER(constructLift)},
    {0x6FC2E0, "ship_mother_ship", "destructLift", GAME_MEMBER(destructLift)},
    {0x6FC380, "ship_mother_ship", "setUpLift", GAME_MEMBER(setUpLift)},
    {0x6FBCE0, "ship_mother_ship", "startLift", GAME_MEMBER(startLift)},
    {0x6FC640, "ship_mother_ship", "sendLiftDown", GAME_MEMBER(sendLiftDown)},
    {0x6FC6B0, "ship_mother_ship", "sendLiftUp", GAME_MEMBER(sendLiftUp)},
};
extern "C" const x32::Fn k3a_006D0A10 = GAME_MEMBER(createDeck); extern "C" void k3_006D0A10(x32::Cpu& c) { k3a_006D0A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FC380 = GAME_MEMBER(setUpLift); extern "C" void k3_006FC380(x32::Cpu& c) { k3a_006FC380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FC640 = GAME_MEMBER(sendLiftDown); extern "C" void k3_006FC640(x32::Cpu& c) { k3a_006FC640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FC6B0 = GAME_MEMBER(sendLiftUp); extern "C" void k3_006FC6B0(x32::Cpu& c) { k3a_006FC6B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007586D0 = GAME_MEMBER(placeLift); extern "C" void k3_007586D0(x32::Cpu& c) { k3a_007586D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FBCE0 = GAME_MEMBER(startLift); extern "C" void k3_006FBCE0(x32::Cpu& c) { k3a_006FBCE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FC2A0 = GAME_MEMBER(constructLift); extern "C" void k3_006FC2A0(x32::Cpu& c) { k3a_006FC2A0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
