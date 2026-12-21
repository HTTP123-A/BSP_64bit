// commands.h - the orders a group can have. A command is an object of its group; when it ends, the group gets another one.
#pragma once
#include "group.h"

namespace game::ai {
Command* newPlainCommand(u32 table, Group* group);                           // the kinds without a goal: non-control, idle, selling, defend position, retreat
Command* newMove(u32 table, Group* group, const Vec3& place);                // move to, regrouping move, patrol to
Command* newCautiousMove(Group* group, const Vec3& place);
Command* newMoveToAttack(Group* group, Group* target);
Command* newCautiousAttack(Group* group, Group* target);
Command* newCloseAttack(Group* group, Group* target);

// ---- what several commands do with their members (formation.cpp)
void releaseStragglers(Command* command);                                    // who lags too far behind its leader leaves the group
void followLeader(Command* command);
void standInBlock(Command* command);                                         // the ships in rows around their leader
void standInWedge(Command* command);                                         // in a wedge towards the greatest danger
void landTroops(Command* command, const Group* target);
void sellFinished(Unit* unit);                                                // the unit leaves the game, its party gets the money back
Vec3 wayToStrongerEnemy(const Command* command);                                 // 750 m towards the place where the enemy is strongest compared with us
void runRoute(Route* route, const Group* group, const Vec3* goal);           // on the safer side of the straight way
}  // namespace game::ai
