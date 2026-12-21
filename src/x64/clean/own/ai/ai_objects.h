// ai_objects.h - what the skirmish commander thinks with: groups of units, the command of a group, the planners of a party and their numbers.
#pragma once
#include "units.h"

namespace game::ai {
struct Planner;
struct Observer { u32 table; u32 unknown04[3]; u8 unknown10, unknown11[3]; };                                         // is told when the thing it watches goes
static_assert(sizeof(Observer) == 0x14);

// ---- why a group chose its target: the sum and its parts. The debug screen and scripts show it
struct ScorePart { float value; Ref<const char> name; };
struct ScoreParts { ScorePart parts[16]; };                                  // parts[0] = the sum, the list is ordered by it
struct ScoreEntry {
    float values[16];
    char names[16][6];
    u32 unknownA0;                                                           // ? given by the planner
    u8 isChosen, unknownA5[3];
    Ref<const Group> target;
};
static_assert(sizeof(ScoreEntry) == 0xAC);
constexpr s32 kMostScores = 128;
struct ScoreList { ScoreEntry entries[kMostScores]; s32 count; };
AT(ScoreList, count, 0x5600);

// ---- commands of a group
enum CommandKind : s32 {
    kNonControl = 0, kIdle = 1, kMove = 2, kMoveTo = 3, kCautiousMove = 4, kRegroupingMove = 5, kAttack = 6, kMoveToAttack = 7, kCautiousAttack = 8, kCloseAttack = 9,
    kDefend = 10, kDefendPosition = 11, kPatrolTo = 12, kRetreat = 13, kSelling = 14
};
struct Command { u32 table; Ref<Group> group; };
struct MoveCommand : Command { Vec3 place; };                                // also PatrolTo
struct Route { u32 table; u8 isRunning, unknown05[3]; s32 attemptsLeft; };   // how a group sneaks along the safer side
struct CautiousMoveCommand : MoveCommand { Route route; };
struct AttackCommand : Command { Observer observer; Ref<Group> target; };
struct CautiousAttackCommand : AttackCommand { Route route; };
AT(MoveCommand, place, 8); AT(CautiousMoveCommand, route, 0x14); AT(AttackCommand, observer, 8); AT(AttackCommand, target, 0x1C); AT(CautiousAttackCommand, route, 0x20);
static_assert(sizeof(CautiousMoveCommand) == 0x20 && sizeof(AttackCommand) == 0x20 && sizeof(CautiousAttackCommand) == 0x2C);

// ---- a group: units that share one command. The strongest one leads
using Members = List<Ref<Unit>>;
using Groups = List<Ref<Group>>;
struct Group {
    u32 table;
    u32 unknown0004[3];                                                      // the links array of the watched end: dead, the links are host objects (observers.h)
    Observer observer;                                                       // this part watches the members
    ScoreList scores;
    u32 unknown5628[3];
    s32 party, side;                                                         // party = -1: nobody's
    Members members;                                                         // strongest first
    u8 mayMerge, unknown5649[3];
    Ref<Command> command;
    float nextTick;                                                          // game time
    Ref<Planner> planner;
    s32 number;                                                              // 1 .. 999
    u8 unknown565C[4];
    Members::Node* firstNode() const { return members.head->next.get(); }
    Unit* leader() const { return members.isEmpty() || firstNode() == members.head.get() ? nullptr : firstNode()->value.get(); }   // as the exe: count 0 = nobody, the ring is not read
};
AT(Group, observer, 0x10); AT(Group, scores, 0x24); AT(Group, party, 0x5634); AT(Group, members, 0x563C); AT(Group, mayMerge, 0x5648); AT(Group, command, 0x564C);
AT(Group, planner, 0x5654); AT(Group, number, 0x5658);
static_assert(sizeof(Group) == 0x5660);
inline Group* groupOf(Observer* observer) { return reinterpret_cast<Group*>(reinterpret_cast<u8*>(observer) - offsetof(Group, observer)); }
inline AttackCommand* commandOf(Observer* observer) { return reinterpret_cast<AttackCommand*>(reinterpret_cast<u8*>(observer) - offsetof(AttackCommand, observer)); }

// ---- the numbers of the commander, one set per game mode: scripts\datatables\HighLvlAIGlobals.lua, whose names stand here
struct CommanderTuning {
    struct UnitWeights {
        float motherShip, battleShip, commandBuilding, landfort, cruiser, destroyer, submarine, landingShip, cargo, tBoat, levelBomber, kamikazePlane, torpedoBomber, diveBomber, fighter,
            reconPlaneSmall, reconPlaneLarge, otherShip, otherPlane, other;
    } weights;
    float valueRandomLeast, valueRandomMost;                                 // ValueRandomMul
    u8 unknown058[0x80];
    struct DistanceWeight { float arrived, soon, late, lateMul, soonMul; } shipDistance, planeDistance;                 // ShipDistWeight_*, PlaneDistWeight_*: metres, seconds, factors
    u8 unknown100[0x90];
    float presenceNear, presenceFar;                                         // PartyPresence_DistanceMin, _DistanceMax
    float captureArriveTime;                                                 // Capture_ArriveToRangeTime
    float capturePointCost;                                                  // Capture_CapturePointResourceValue
    u8 unknown1A0[0x44];
    float defendCollect, defendCostMul, defendLeastCost;                     // Defend_CollectEnemiesDist, _AgainstEnemyResourceMul, _MinimalResource
    u8 unknown1F0[4];
    float closeAttackCollect;                                                // CloseAttack_CollectDist: from here on a move becomes an attack
    float closeAttackNear, closeAttackFar, existingTargetMul, targetGroupMul;
    float mergeDistance, leaveDistance;                                      // AutoMerge_MergeDist, _LeaveDist
    float formationDistance;                                                 // Formation_UnitDist
    u8 unknown214[0x1C];
    float groupCostModifier, attackerMul, targetMul;                         // ComposeGroup_GroupCostModifier, _AttackerAgainstTargetMul, _TargetAgainstAttackerMul
};
AT(CommanderTuning, valueRandomLeast, 0x50); AT(CommanderTuning, presenceNear, 0x190); AT(CommanderTuning, closeAttackCollect, 0x1F4); AT(CommanderTuning, mergeDistance, 0x208);
AT(CommanderTuning, formationDistance, 0x210); AT(CommanderTuning, shipDistance, 0xD8); AT(CommanderTuning, planeDistance, 0xEC); AT(CommanderTuning, capturePointCost, 0x19C);
AT(CommanderTuning, defendCollect, 0x1E4); AT(CommanderTuning, groupCostModifier, 0x230);

struct FormationPlace { u8 unknown00[0x10]; float right; u8 unknown14[0xC]; float ahead; };                            // ? where a member stands, metres
AT(FormationPlace, right, 0x10); AT(FormationPlace, ahead, 0x20);
struct FormationMessage { u32 table; u8 unknown04[0x24]; Ref<void> offsets, members; };                               // ? two arrays
struct UnitMessage {                                                         // an order that also goes to the other players
    u32 table;
    s32 unknown04;
    u32 unknown08[4];
    u16 unitId;
    u8 isFromGuest, unknown1B, unknown1C, unknown1D[0x23];
};
AT(UnitMessage, unitId, 0x18); AT(UnitMessage, unknown1C, 0x1C);

// ---- a unit, or a class that could come, with its worth in a fight
struct UnitValue {
    Ref<const VehicleClass> type;
    Point place;
    u8 hasPlace, unknown0D[3];
    Ref<void> ordnance;
    float weight, whim;                                                      // whim: a little more or less, so that not all decide alike
    s32 isNeutral;
};
static_assert(sizeof(UnitValue) == 0x20);
using UnitValues = Vector<UnitValue>;
enum SpawnKind : s32 { kAnySpawn = -1, kSpawnDestroyer, kSpawnLightCruiser, kSpawnHeavyCruiser, kSpawnBattleShip, kSpawnTorpedoBoat, kSpawnSubmarine, kSpawnPlane };                         // ?

constexpr s32 kPowerupEffects = 16;
struct PowerupClass {
    struct Support { u8 unknown00[0x1C]; Ref<void> ordnance; Ref<const VehicleClass> type; u8 unknown24[0x14]; };
    u8 unknown00[8];
    s32 action;                                                              // 1 = units come, 2 = it changes units
    Support support[2];                                                      // who comes, per side
    u8 unknown7C[8];
    s32 scope;                                                               // whom it is for: 1 own unit, 2 enemy unit, 4 own party, 5 own side
    u32 unknown88;
    float factors[kPowerupEffects];                                          // 1 = no effect
};
AT(PowerupClass, support, 0xC); AT(PowerupClass, scope, 0x84); AT(PowerupClass, factors, 0x8C);

// ---- planners: each one looks after one aim of a party
struct PartyBrain;
struct Planner {
    u32 table;
    u32 unknown04[3];
    u8 unknown10, unknown11[3];
    String name;
    Ref<PartyBrain> brain;
    Groups groups;                                                           // it commands these
    u8 hasNews, unknown2D[3];                                                // a group came since the last plan
    s32 side, enemySide;
};
AT(Planner, name, 0x14); AT(Planner, brain, 0x1C); AT(Planner, groups, 0x20); AT(Planner, side, 0x30);
static_assert(sizeof(Planner) == 0x38);
struct CapturePlanner : Planner { u32 unknown38, unknown3C; float unknown40; };
static_assert(sizeof(CapturePlanner) == 0x44);
enum PlannerSlot : s32 { kDefendSlot, kAttackSlot, kSellSlot, kCaptureSlot, kDuelSlot, kEscortSlot, kSiegeSlot, kCompetitiveSlot, kPlannerSlots };
enum GameMode : s32 { kDuel = 4, kEscort = 5, kSiege = 6, kCompetitive = 7 };                                          // below 4: island capture
struct PartyBrain { Ref<Planner> planners[kPlannerSlots]; s32 party, side; };
static_assert(sizeof(PartyBrain) == 0x28);
constexpr s32 kParties = 8;
struct PartyMood { u8 isLed, unknown01[3]; float unknown04, boldness; u8 hasSpawnPlace, unknown0D[3]; Vec3 spawnPlace; };      // one record per party; spawnPlace: scripts say where units come
static_assert(sizeof(PartyMood) == 28);
}  // namespace game::ai
