// roster.cpp - the seven places of a squadron in its 64-bit owner: the planes, and behind them the words the game keeps there
// (formation +3E4 = word 5, tightness +3E8 = word 6). Writers go through setWord, so the next export does not undo them.
#include "own/planes/planes_types.h"
#include "own/planes/squadron_record.h"
#include "own/native64/marshal.h"

namespace game::planes {
Roster::Roster(const PlaneList& list) : count(list.count) {
    for (int i = 0; i < capacity; ++i) setWord(i, list.items[i].address);
}
Roster::operator PlaneList() const {
    PlaneList list{};
    list.count = count;
    for (int i = 0; i < capacity; ++i) list.items[i].address = wordAt(i);
    return list;
}
std::uint32_t Roster::wordAt(int i) const {
    return i < count ? native64::shellAddress(items[i]) : inactive[i];
}
void Roster::setWord(int i, std::uint32_t bits) {
    if (i < count) native64::setPointer(items[i], bits);
    else inactive[i] = bits;
}
}  // namespace game::planes
