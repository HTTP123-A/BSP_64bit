// objectives.h - the objectives of one side: names, targets (units or places), completed or failed, and what the player is told about it.
#pragma once
#include "mission_game.h"

namespace mission {
enum class ObjectiveType : s32 { kPrimary, kSecondary, kHidden };
enum class ObjectiveState : s32 { kOpen, kCompleted, kFailed };

struct Target { Ref<Unit> unit; Vec3 place; };                            // the place counts when there is no unit
static_assert(sizeof(Target) == 16);

struct Objective {
    u32 table;
    String name, text;
    u8 flag14, unknown15[3];                                              // ?
    ObjectiveType type;
    ObjectiveState state;
    List<Ref<Target>> targets;

    bool isOpen() const { return state == ObjectiveState::kOpen; }
    // a hidden objective has no marker before it is completed
    bool showsMarkers() const { return type != ObjectiveType::kHidden || state == ObjectiveState::kCompleted; }
    bool isAnnounced() const { return type == ObjectiveType::kPrimary || type == ObjectiveType::kSecondary; }
    void addUnit(Unit* unit);
    void addPlace(const Vec3& place);
    void removeUnit(const Unit* unit);
    void removePlace(const Vec3& place);
    bool hasUnit(const Unit* unit) const;
};
static_assert(sizeof(Objective) == 0x2C);

struct ObjectiveMessage;
struct ObjectiveSet {
    u32 table;
    u32 observerList[3];
    u8 unknown10, unknown11[3];
    s32 side;                                                             // also the number of the first player of the side
    Tree<Ref<Unit>> markedUnits;
    List<Ref<Objective>> objectives;

    ObjectiveSet* construct(s32 ofSide);
    void destruct();
    Objective* find(const String& name) const;
    bool isMarked(const Unit* unit) const;

    void add(const String& name, const String& text, ObjectiveType type, u32 isSilent);
    void addUnit(const String& name, Unit* unit);
    void removeUnit(const String& name, Unit* unit);
    void addPlace(const String& name, Vec3 place);
    void removePlace(const String& name, Vec3 place);
    void complete(const String& name, const String& text, u32 isSilent);
    void fail(const String& name, const String& text, u32 isSilent);
    void forgetUnit(Unit* unit);
    void clearMarkers(Objective* objective);
    void unmark(const Unit* unit);
    static u32 removeKey(Tree<Ref<Unit>>* units, const Unit* unit);     // how many were there
    void deleteObjectives();

    void announceAdded(const Objective* objective) const;
    void announceChange(const Objective* objective, const String& text, bool isCompleted, bool isSilent) const;

    // network game: what the host sent
    void receiveAll(const ObjectiveMessage* message);
    void receivePlace(const ObjectiveMessage* message);
    void receivePlaceGone(const ObjectiveMessage* message);
    void receiveCompleted(const ObjectiveMessage* message);
    void receiveFailed(const ObjectiveMessage* message);

private:
    struct UnitOrder {
        static u32 number(const Ref<Unit>& unit) { return unit.address; }
        static u32 number(const Unit* unit) { return addressOf(unit); }
        template <class A, class B> bool operator()(const A& a, const B& b) const { return number(a) < number(b); }
    };
    u32 peer() const;
    void finish(const String& name, const String& text, u32 isSilent, ObjectiveState state);
};
AT(ObjectiveSet, side, 0x14); AT(ObjectiveSet, markedUnits, 0x18); AT(ObjectiveSet, objectives, 0x24);

struct TargetEntry { String objective; u8 isUnit, unknown09[3]; Ref<Unit> unit; Vec3 place; };
static_assert(sizeof(TargetEntry) == 0x1C);
struct ObjectiveMessage {                                                 // one layout for all kinds, a kind uses a part of it
    u32 table;
    u8 unknown04[0x14];
    union {
        struct { List<Ref<Objective>> objectives; Vector<TargetEntry> targets; } all;
        struct { String name; Vec3 place; } at;
        struct { String name, text; u8 isSilent; } change;
        struct { String name, text; ObjectiveType type; u8 isSilent; } added;
    };
    bool isKind(u32 kind) const { return callVirtual<bool>(this, 3, {kind}); }
    void apply() const;
    ObjectiveMessage() = delete;
};
AT(ObjectiveMessage, all.targets, 0x24); AT(ObjectiveMessage, at.place, 0x20); AT(ObjectiveMessage, change.isSilent, 0x28); AT(ObjectiveMessage, added.type, 0x28);
}  // namespace mission
