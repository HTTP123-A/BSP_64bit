// view_kind.cpp - the view kind of the game object lives in one 64-bit owner, from the game's constructor to its destructor.
#include "view_kind.h"
#include "own/native64/embedded.h"

namespace view {
namespace {
struct ViewKindShell {                                                       // the exe's game object: the word that moved
    std::uint8_t before[0x1A04];
    std::int32_t index;
};
}
}
#include "own/native64/marshal_view_kind.h"

namespace view {
namespace {
using Record = game::native64::Embedded<ViewKindShell, Kind, game::native64::ViewKindMarshal, 0>;
const bool twins = game::native64::registerTwin<ViewKindShell, Kind, game::native64::ViewKindMarshal, Record::owners>();
}
std::int32_t& kindOf(const void* game) { return Record::read(Record::key(game)).index; }
void startKind(void* game) {                                                 // the constructor leaves the word as the memory is
    Record::owners().drop(Record::key(game));
    Record::read(Record::key(game));
}
void endKind(void* game) { Record::owners().drop(Record::key(game)); }
}
