// failures.cpp - an airfield breaks and is repaired: runway and hangar are its own, all other names go to the failures that every unit has.
#include "units.h"
#include "../exe/addresses.h"

namespace units { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace units {
namespace {
struct Airfield : Unit { u8 unknown53C[0x20C]; u8 isRunwayBroken, isHangarBroken; };
AT(Airfield, isRunwayBroken, 0x748);
enum Part { kRunway, kHangar, kOther };
Part partOf(const String& name) { return sameName(name, "RunwayFailure") ? kRunway : sameName(name, "HangarFailure") ? kHangar : kOther; }

struct Message {                                                          // all machines of a session carry it out, also if there is only one
    u32 table, importance, unknown08[2];
    u8 kind, unknown11[7];
    u16 unit;
    u8 isRelayed, unknown1B, unknown1C, unknown1D[3];
    float unknown20;
};
static_assert(sizeof(Message) == 0x24);
void send(Airfield* airfield, u8 kind, u32 table) {
    constexpr u32 kToAll = 7;
    Message message;
    call(exe::fn::message::construct, &message, {kind});
    message.table = table;
    message.importance = 1;
    message.unit = 0;
    message.isRelayed = message.unknown1C = 0;
    message.unknown20 = 256.0f;
    call(exe::fn::message::sendToHost, airfield, {&message, kToAll, 0});
}
bool breakPart(Airfield* airfield, const String* name, u32 how) {
    switch (partOf(*name)) {
        case kRunway: send(airfield, 0x72, ::game::exe::vtable::RunwayBreaksNote); return true;
        case kHangar: send(airfield, 0x74, ::game::exe::vtable::HangarBreaksNote); return true;
        default: return call<bool>(exe::fn::units::beginFailure, airfield, {name, how});
    }
}
bool repairPart(Airfield* airfield, const String* name, u32 how) {
    switch (partOf(*name)) {
        case kRunway: send(airfield, 0x73, ::game::exe::vtable::RunwayIsMendedNote); return true;
        case kHangar: send(airfield, 0x75, ::game::exe::vtable::HangarIsMendedNote); return true;
        default: return call<bool>(exe::fn::units::endFailure, airfield, {name, how});
    }
}
bool isBroken(const Airfield* airfield, const String* name, u32 how, u8* answer) {              // false: it has no such part
    const Part part = partOf(*name);
    if (part == kOther) return call<bool>(exe::fn::failure::unitHasFailure, airfield, {name, how, answer});
    *answer = part == kRunway ? airfield->isRunwayBroken : airfield->isHangarBroken;
    return true;
}
}  // namespace

static x32::Rep rows[] = {
    {0x6D2210, "units_failures", "break_part", GAME_MEMBER(breakPart)},
    {0x6D23D0, "units_failures", "repair_part", GAME_MEMBER(repairPart)},
    {0x6D2350, "units_failures", "is_broken", GAME_MEMBER(isBroken)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_units_failures() { return registered; }
}  // namespace units
