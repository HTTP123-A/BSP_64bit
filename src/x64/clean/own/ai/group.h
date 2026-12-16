// group.h - the groups of the skirmish commander: who is in, what they are ordered to do, when groups join and split.
#pragma once
#include "ai_calls.h"

namespace game::ai {
inline float squareOfDistance(const Vec3& a, const Vec3& b) {                // on the map
    const float x = a.x - b.x, z = a.z - b.z;
    return x * x + z * z;
}
inline float mapDistance(const Vec3& a, const Vec3& b) { return std::sqrt(squareOfDistance(a, b)); }

template <class T> typename List<Ref<T>>::Node* find(const List<Ref<T>>& list, const T* item) {                        // null = not there
    for (auto* node = list.head->next.get(); node != list.head.get(); node = node->next.get()) if (node->value.get() == item) return node;
    return nullptr;
}
template <class T> void removeFrom(List<Ref<T>>& list, const T* item) { if (auto* node = find(list, item)) list.erase(node); }
template <class T> void appendTo(List<Ref<T>>& list, T* item) { list.append(Ref<T>{addressOf(item)}); }

// ---- members
// front() of the member list as the command ticks of the exe use it (A124E0, A14DD0, A11070, A11690): no count test, the checked library
// complains about an empty ring. leader() (count 0 = nobody) is the other way of the exe (leaderPoint A10C20); each caller takes the one its exe code takes.
inline Unit* frontMember(const Group* group) {
    if (group->firstNode() == group->members.head.get()) call(::game::exe::fn::crt::invalidParameter, 0);
    return group->firstNode()->value.get();
}
const Vec3& leaderPoint(const Group* group);                                 // (0, 0, 0) when nobody is left
void addMember(Group* group, Unit* unit);
void removeMember(Group* group, Unit* unit, bool dropWhenEmpty);             // dropWhenEmpty: a group without members is deleted soon
bool hasMember(const Group* group, const Unit* unit);
bool hasMobileMember(const Group* group);
bool hasBuilding(const Group* group);
bool hasAircraft(const Group* group);
bool hasShip(const Group* group);
Group* splitOffAircraft(Group* group);                                       // the new group, null when it does not split
float totalWeight(const Group* group);
float totalCost(const Group* group);
void mergeGroups(Group* group, Group* other);

// ---- orders
void setCommand(Group* group, Command* command);
void orderDefendPosition(Group* group);
void orderPatrolTo(Group* group, const Vec3* place);
bool isPatrollingTo(const Group* group, const Vec3* place);
bool isSelling(const Group* group);
bool isEngaged(const Group* group);
}  // namespace game::ai
