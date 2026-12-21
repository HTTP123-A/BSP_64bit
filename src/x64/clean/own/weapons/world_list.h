// world_list.h - the lists of things in the game's own layout: the world's, a party's, the guns of a unit, the loadouts of a plane.
#pragma once
#include "../shared/game.h"

namespace weapons {
template <class T> struct ListNode { game::Ref<ListNode> previous, next; game::Ref<T> item; };
template <class T> struct ItemList { game::s32 count; game::Ref<ListNode<T>> first, last; };
}  // namespace weapons
