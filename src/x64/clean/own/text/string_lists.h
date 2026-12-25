// string_lists.h - strings in rows: the game's own arrays (Array<String>, tables of rows of strings) and the containers of its library (Vector, List, Tree).
#pragma once
#include "own/menu/menu.h"

namespace text {
using namespace ::game;
namespace exe = ::game::exe;

using StringArray = Array<String>;
using StringTable = Array<StringArray>;                                   // rows of cells: a page of texts, a table read from a file
using StringVector = Vector<String>;
using StringList = List<String>;
struct NetworkName { String name; u32 unknown8, unknownC; };                // ? a name the network session keeps in a list; two of them are the same when all three are
using NetworkNames = List<NetworkName>;
void copyStrings(StringArray* to, const StringArray* from);               // over what is there
inline void complain() { call(exe::fn::crt::invalidParameter, 0); }       // a checked iterator of the library finds a fault: the game ends there
}  // namespace text

namespace game {
template <> struct Element<text::NetworkName> {
    static void copy(text::NetworkName& to, const text::NetworkName& from) { to.name.construct(from.name); to.unknown8 = from.unknown8; to.unknownC = from.unknownC; }
    static void end(text::NetworkName& item) { item.name.destroy(); }
};
template <> struct Element<text::StringArray> {
    static void begin(text::StringArray& row) { row = {}; }
    static void copy(text::StringArray& to, const text::StringArray& from) { begin(to); text::copyStrings(&to, &from); }
    static void end(text::StringArray& row) { row.destroy(); }
};
}  // namespace game
