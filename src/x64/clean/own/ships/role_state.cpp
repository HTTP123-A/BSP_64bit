// role_state.cpp - the place of the owner of RoleState: one for each object with the role owner layer, from its constructor 77EED0 to its destructor 77E380.
#include "own/ships/role_state.h"
#include "own/native64/embedded.h"
#include "own/shared/handles.h"
#include <cstdio>
#include <cstring>

namespace units {
namespace {
struct RoleStateShell {                                                      // the exe's role owner: the words that moved
    std::uint8_t before[0x284];
    std::uint32_t group;                                                     // +284
    std::uint8_t syncPriority;                                               // +288
    std::uint8_t afterPriority[0x28C - 0x289];
    std::int32_t spawnRequest;                                               // +28C
    std::uint8_t playerCommand;                                              // +290
    std::uint8_t afterCommand[0x294 - 0x291];
    std::int32_t activeStep;                                                 // +294
    std::uint8_t beforeAttacker[0x2C4 - 0x298];
    std::uint32_t attacker;                                                  // +2C4: the watched object of the target watcher at +2B0
    std::uint16_t attackerId;                                                // +2C8: its id
    std::uint8_t attackerPad[2];
    std::int32_t attackerCategory, attackerSide, weapon;                     // +2CC: the last hit
    std::uint32_t player;
    std::uint32_t owner;
    std::uint16_t attackerNumber;
    std::uint8_t lastHitPad[2];                                              // +2E2: nobody reads it
    float time;
    std::int32_t credit;
    std::int32_t quickSyncUntil;                                             // +2EC
    std::uint8_t forcedVisible;                                              // +2F0
    std::uint8_t afterForced[0x2F4 - 0x2F1];
    float visibility, visibilityTarget;                                      // +2F4, +2F8
    std::int32_t bestLevel;                                                  // +2FC
    float bestTime;                                                          // +300
    float cost;
    float sellTime;
    std::int32_t powerUpPlayer;                                              // +30C
};
}
}
#include "own/native64/marshal_role_state.h"

namespace units {
namespace {
using Record = game::native64::Embedded<RoleStateShell, RoleState, game::native64::RoleStateMarshal, 0>;
const bool twins = game::native64::registerTwin<RoleStateShell, RoleState, game::native64::RoleStateMarshal, Record::owners>();
}
RoleState& roleOf(std::uint32_t object) { return Record::read(object); }
RoleState& roleOf(const void* object) { return Record::read(Record::key(object)); }
void startRole(std::uint32_t object) {                                      // the constructor sets the sell time (0) and most of the last hit; the cost, the player command, the weapon, the owner and the
    RoleState& role = *Record::owners().make(object);                       // attacker's number it leaves as the memory was (the makers clear it)
    const auto* shell = reinterpret_cast<const RoleStateShell*>(std::uintptr_t(object));
    role.cost = shell->cost;
    role.playerCommand = shell->playerCommand;
    role.lastHit.weapon = shell->weapon;
    role.lastHit.owner = shell->owner;
    role.lastHit.attackerNumber = shell->attackerNumber;
}
void endRole(const void* object) { Record::owners().drop(Record::key(object)); }
void noteNetworkLists(const void* object) {                                 // DESIGN H1 section 12 A: the two lists are network state; a single player game should never fill them
    static bool said = false;
    const auto* shell = reinterpret_cast<const std::uint8_t*>(object);
    std::uint32_t holders, rows;
    std::memcpy(&holders, shell + 0x2A0, 4); std::memcpy(&rows, shell + 0x2AC, 4);   // the sizes of the lists at +298 and +2A4
    if (said || (holders == 0 && rows == 0)) return;
    said = true;
    char text[200];
    std::snprintf(text, sizeof text, "role owner: a network list holds nodes at its end (peer holders %u, queued rows %u): DESIGN H1 12 A", holders, rows);
    game::ownerSay(text, false);
}
}
