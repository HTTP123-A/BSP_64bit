// gunnery_ai.h - the gunnery of a unit: the part that finds the targets of all its guns (ships, forts, coast guns). The memory is the game's.
// Every gun of the unit belongs to one of 12 categories; the captain (or the player) says for each category whether it may fire and at what.
//   gunnery_step.cpp    the step: which targets there are, and which gun gets which
//   gunnery_rules.cpp   may this category fire at that target at all, and is it in range
#pragma once
#include "ai_calls.h"

namespace game::ai {
constexpr s32 kGunCategories = 12, kUnitKinds = 97;
enum GunCategory : s32 {
    kPlaneGuns = 0, kMachineGuns = 1, kLightArtillery = 2, kMediumArtillery = 3, kHeavyArtillery = 4, kFlakGuns = 5, kDualPurposeGuns = 6, kTorpedoTubes = 7,
    kDepthCharges = 8, kDepthChargeThrowers = 9,                             // ? the first one
};

inline bool isKind(const Unit* unit, ClassId kind) { return isKind(unit, static_cast<UnitKind>(kind)); }   // both are numbers of one list

// ---- a unit with guns
struct GunClass { u8 unknown00[0x80]; s32 category; };
AT(GunClass, category, 0x80);
struct Gun { u8 unknown000[0x3F4]; Ref<GunClass> type; };
AT(Gun, type, 0x3F4);
struct GunNode { u32 unknown00; Ref<GunNode> next; Ref<Gun> gun; };
struct GunList { s32 count; Ref<GunNode> first; u32 unknown08; };
static_assert(sizeof(GunList) == 0xC);
struct ArmedUnit : Unit {
    u8 unknown30C[0x88];
    GunList guns[kGunCategories];
    u8 unknown424[0xC];
    float range[kGunCategories];                                             // m, of the guns of a category
    bool isInMovie() const { return unknown061[0] != 0; }
};
AT(ArmedUnit, guns, 0x394); AT(ArmedUnit, range, 0x430);

// ---- its gunnery
struct TargetRecord {                                                        // how well the unit knows where a target of its artillery is: the spotting of its shells
    u32 table;
    u8 unknown04[0x14];
    Ref<Unit> shooter, target;                                               // null when it is gone
};
AT(TargetRecord, shooter, 0x18); AT(TargetRecord, target, 0x1C);
struct TargetEntry { Ref<Unit> target; Ref<TargetRecord> record; };
struct GunneryAi {
    u8 unknown00[0x50];
    Ref<ArmedUnit> unit;
    u8 unknown54[4];
    u8 isOn, firesAtOrderedOnly, unknown5A[2];                               // firesAtOrderedOnly: a film has said "TargetOnly"
    Ref<void> orders;                                                        // answers the target that was ordered
    Ref<void> limits;                                                        // answers whether a category can fire now (a submarine under water)
    Ref<void> directorBridge;                                                // the switches of the director are copied through it
    Ref<void> visibility;                                                    // what the unit sees, with the age of the answers
    float sinceStep;                                                         // s
    u8 categoryIsOn[kGunCategories];
    u8 unknown7C, tubesTakeOrdered, unknown7E[2];                            // tubesTakeOrdered: torpedo tubes may fire at the ordered target
    s32 firesAt[kGunCategories];                                             // 1 planes, 2 all others, 0 nothing
    Tree<TargetEntry> records;
    Vector<Ref<Unit>> parts;                                                 // of a target: filled anew for each one
    u8 mayFireAt[kGunCategories][kUnitKinds];
};
AT(GunneryAi, unit, 0x50); AT(GunneryAi, isOn, 0x58); AT(GunneryAi, orders, 0x5C); AT(GunneryAi, visibility, 0x68); AT(GunneryAi, sinceStep, 0x6C); AT(GunneryAi, categoryIsOn, 0x70);
AT(GunneryAi, tubesTakeOrdered, 0x7D); AT(GunneryAi, firesAt, 0x80); AT(GunneryAi, records, 0xB0); AT(GunneryAi, parts, 0xBC); AT(GunneryAi, mayFireAt, 0xCC);

// the kinds of targets that a category takes, best first: 1 is the best, 0 = never (made from the game's lists when it starts)
inline s32 rankOf(s32 category, const Unit* target) { return global<s32>(::game::exe::var::targetRanks + 4 * (category * kUnitKinds + target->classId)); }
}  // namespace game::ai
