// stage.h - a small made-up battle for the tests of the commander: a game object, units of our own classes, groups with members, lists, numbers.
// Functions of the game that reach further (orders, messages, observers, land) are replaced by ones that write down how they were called.
#pragma once
#include "../writer/harness.h"
#include <map>
#include "../../own/ai/planners.h"
#include "../../own/ai/judgement.h"

namespace stage {
using namespace game;
using namespace game::ai;
using test::Random; using test::Run; using test::compare; using test::say; using test::fresh;

struct Stage {
    Random& random;
    std::vector<Unit*> units;
    std::vector<Group*> groups;
    std::vector<VehicleClass*> types;
    std::vector<Ref<Powerup>> powerups;                                      // what the party may use
    std::vector<std::pair<u32, std::string>> names;                          // what an address stands for in the report
    CommanderTuning* tuning;
    Game* game;

    explicit Stage(Random& random);
    ~Stage();
    Unit* unit(s32 kind, s32 side, float spread = 4000.0f);                  // kind = a UnitKind
    Unit* anyUnit(s32 side) { static const s32 kinds[] = {6, 6, 6, 0x18, 0x18, 0x1B, 0x1C, 0xF}; return unit(kinds[random.below(8)], side); }
    Group* group(s32 side, s32 members, s32 kind = 0);                       // kind 0 = mixed
    void command(Group* group, s32 kind, Group* target = nullptr);           // a CommandKind; attacks need a target
    void addTo(Group* group) { Unit* u = unit(kShip, group->side); setRef(u->group, group); group->members.append(Ref<Unit>{addressOf(u)}); }
    Planner* planner(PartyBrain* brain);                                     // of a class of our own
    void note(u32 function);                                                 // this function only writes down its call from now on, two arguments
    Vec3* place(float spread = 4000.0f);
    void spread();                                                           // some units of every kind around
    std::string name(u32 address) const;
    std::string log() const;                                                 // the calls, then all groups and lists
    std::string describe(const Group* group) const;
    std::string describe(const UnitValue& value) const;
    std::string describe(const UnitValues& list) const;
};
extern Stage* now;
void ori_put(u32 address, x32::Fn function);                                  // code of our own at an address
u32 makeTable(u32 code, std::initializer_list<std::pair<int, x32::Fn>> functions, u32 slots);                        // a table of functions, its code at these made-up addresses
std::string vec(u32 point);
std::string number(float value);                                             // four digits, 0 for very small ones
extern std::map<u32, x32::Fn> moreStubs;                                      // besides the usual ones
extern std::vector<u32> stubsOff;                                             // these functions stay real in the next cases
extern std::string written;                                                  // the calls so far
}  // namespace stage
