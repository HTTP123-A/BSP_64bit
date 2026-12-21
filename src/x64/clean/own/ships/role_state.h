// role_state.h - the state of the role owner layer (exe constructor 77EED0, words +1D8..+30F): every unit, squadron, bomb and torpedo has it.
// One owner per object, made in the layer's constructor and ended in its destructor (77E380). The words move group by group (H1 U4).
#pragma once
#include <cstdint>

namespace units {
struct LastHit {                                                             // who hit the object last (77CE60, after each hit that does damage)
    std::int32_t attackerCategory = 19;                                      // the category of the attacker's unit (0 .. 18); 12 for a kamikaze, 19 = none yet
    std::int32_t attackerSide = 2;                                           // the side of the shot
    std::int32_t weapon = 0;                                                 // the weapon kind of the shot (10 = torpedo); the constructor leaves it as the memory was
    std::uint32_t player = 0xFFFFFFFFu;                                      // the player who gets the score ("lastBantoPlayerIndex"); above 7 = nobody
    std::uint32_t owner = 0;                                                 // the player whose unit fired; the constructor leaves it as the memory was
    std::uint16_t attackerNumber = 0;                                        // the attacker's unit number; the constructor leaves it as the memory was
    float time = -1e10f;                                                     // game time of the hit
    std::int32_t credit = -1;                                                // -1: no hit since the object was whole (877B90 sets it back); 1: one attacker only; 0: several
    std::uint32_t attacker = 0;                                              // the attacker (guest address of the entity, its watched end), a weak link: it is forgotten when the attacker goes
                                                                             // (DESIGN H1 12 B3: the exe's TargetWatcher at +2B0 is a host watcher of the registry, key = the object + 0x2B0)
    std::uint16_t attackerId = 0;                                            // the attacker's unit number as the shot's watcher had it ("id" in the saves and the network); 0 = none
};
struct RoleState {
    float cost = 0.0f;                                                       // resource points the object takes from its side: the mission's "ResourceUsage" (77E830) or the create message (77F0E0); 0 = free
    float sellTime = 0.0f;                                                   // game time at which a sold unit (or squadron) leaves the game; 0 = not sold
    LastHit lastHit;                                                         // +2CC..+2EB
    std::uint32_t group = 0;                                                 // the unit group the object belongs to (guest address of a UnitGroup, 0 = none): set by UnitGroup_InitWithLeader / AddMember / ReadSceneFields
                                                                             // and the load (77FAD0), cleared by DetachMember / HandOverLeadership; the group dies with its last member (70E4C0), so it never outlives the word
    std::uint8_t syncPriority = 0;                                           // the replication bucket of the next network update (77B280): 0 = none, 64 = at once; the constructor's 0
    std::uint8_t playerCommand = 0;                                          // "hasPlrCmd": the object follows a command of the player; the script's SetAiControl (8A91B0) clears it, the saves keep it; the constructor leaves it as the memory was
    std::int32_t spawnRequest = 0;                                           // the number of the spawn request that made the object (SpawnRequest +7C, 9483D0; or the create message +40); 0 = none
    std::int32_t activeStep = 0;                                             // the step number (F876B0) at which the object came into the game (77F0E0); its age is counted from it (779AD0)
    std::int32_t powerUpPlayer = -1;                                         // the player whose power-up called the object up (an air support flight: 8EABB0, 8EAC80); its power-up starts again when the
                                                                             // object is destroyed (8E9510). -1 = none (the constructor's)
    std::int32_t quickSyncUntil = -1;                                        // a step number (F876B0): up to it the network's sync delta of the object (77B280) looks at most three samples back;
                                                                             // a squadron raises its planes' to its own (7F3BA0). -1 = never (the constructor's; 7EDF80, the only other raiser, is never called)
    std::uint8_t forcedVisible = 0;                                          // the script's Force3dVisibility(unit, on) (8B2AD0): drawn whole whatever the enemy sees; the constructor's 0
    float visibility = 0.0f;                                                 // how much of the object is drawn (0 hidden .. 1 seen): moves toward visibilityTarget at 0.5 a second (956600), read by the
                                                                             // draw and the effects (6FF270, 815AA0, 95E5B0, 6FF2F0); a part takes its carrier's (779C60), a movie sets it (459020)
    float visibilityTarget = 0.0f;                                           // what the sight code wants it to be (779C60); a kamikaze squadron takes the bomb's (953A80); the recon level (77B0C0) sets 1 or 0
    std::int32_t bestLevel = 0;                                              // the best sight level the enemy had, seen at bestTime: what it once knew counts for 30 s (779D00). The recon level of the
    float bestTime = -1e10f;                                                 // other side (77B0C0, through the base at +1E4) writes them; the constructor's 0 and -1e10 never count
};

RoleState& roleOf(std::uint32_t object);
RoleState& roleOf(const void* object);
void startRole(std::uint32_t object);                                        // in the constructor 77EED0
void endRole(const void* object);                                            // in the destructor 77E380
void noteNetworkLists(const void* object);
// the attacker of the last hit (role_attacker.cpp): a link of the observer registry with the object + 0x2B0 as the watcher's key
std::uint32_t attackerOf(std::uint32_t object);
std::uint32_t attackerOf(const void* object);
void setAttacker(std::uint32_t object, std::uint32_t attacker, std::uint16_t id);   // 77CC80 on the owner: the old one lets go, the new one is watched; the id always
void takeAttacker(std::uint32_t object, std::uint32_t watcher);              // 77CC80 from a guest watcher (the shot's, +98): its watched object and id
void adoptAttacker(std::uint32_t object, std::uint32_t watcher);             // a guest watcher made by attackerWatcherAt and filled by the exe (a save): taken, its own link goes
void attackerWatcherAt(std::uint32_t at, std::uint32_t object);              // a guest TargetWatcher (0x1C bytes at `at`) that holds the attacker and its id, not registered: for exe readers
void forgetAttacker(std::uint32_t object);                                  // 6F4D10: no attacker, id 0
void endAttackerWatch(std::uint32_t object);                                // the destructor 77E380 (was 6E0860 on +2B0)
void forgetAttacker(const void* object);
void endAttackerWatch(const void* object);
void attackerWatcherAt(const void* at, const void* object);                                   // in the destructor 77E380: says once when a network list of the object (+298 peer holders, +2A4 queued rows) holds a node
}
