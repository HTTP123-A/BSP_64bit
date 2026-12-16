// convex_file.cpp - the solid of a unit part, read from its model file: the corners, and around them the box.
#include "physics.h"
#include "../exe/addresses.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::physics {
namespace {
constexpr u32 kReadNumber = ::game::exe::fn::physics::readNumber, kReadFloat = ::game::exe::fn::physics::readFloat;              // File* (File, u32* / float*)
constexpr u32 kStartResource = ::game::exe::fn::physics::startResource, kEndResource = ::game::exe::fn::physics::endResource, kEndHull = ::game::exe::fn::physics::endHull;
constexpr u32 kCornerTable = ::game::exe::vtable::Corner, kSideTable = ::game::exe::vtable::Side, kSolidTable = ::game::exe::vtable::Solid, kKinds = ::game::exe::var::physics::kinds, kKindsEnd = ::game::exe::var::physics::kindsEnd;
constexpr u32 kParserInUse = ::game::exe::var::physics::parserInUse, kParserTable = ::game::exe::vtable::Parser, kParserBaseTable = ::game::exe::vtable::NoTable;

using Shorts = Ref<u16>;
struct Corner { u32 table; Vec3 place; Shorts sides, edges, corners; u16 count, unused; };
struct Side { u32 table; Vec3 normal; float distance; Shorts corners, edges; u16 count, unused; };
static_assert(sizeof(Corner) == 0x20 && sizeof(Side) == 0x20);
struct Edge { u16 numbers[4]; u8 unused[12]; };
static_assert(sizeof(Edge) == 0x14);
struct ConvexResource { Ref<u32> table; u32 users, version; Ref<Hull> hull; u32 unused; Vec3 middle, half; };
static_assert(sizeof(ConvexResource) == 0x2C);

u32 readNumber(void* file) {
    u32 room = 0;
    call(kReadNumber, file, {&room});
    return room;
}
Vec3 readVector(void* file) {
    Vec3 v;
    for (float* f : {&v.x, &v.y, &v.z}) call(exe::fn::physics::readFloat, file, {f});
    return v;
}
template <class T> T* blockFor(u32 count) { return static_cast<T*>(allocate(std::max(count * static_cast<u32>(sizeof(T)), 1u))); }
Shorts readShorts(void* file, u32& count) {
    count = readNumber(file);
    Shorts list;
    setRef(list, blockFor<u16>(count));
    for (u32 i = 0; i < count; ++i) list.get()[i] = static_cast<u16>(readNumber(file));
    return list;
}
// the number of elements stands in front of the first: the game deletes such a list through the table of its first element
template <class T> T* countedBlock(u32 count, u32 table) {
    u32* block = static_cast<u32*>(allocate(4 + count * static_cast<u32>(sizeof(T))));
    *block = count;
    T* items = reinterpret_cast<T*>(block + 1);
    std::memset(static_cast<void*>(items), 0, count * sizeof(T));
    for (u32 i = 0; i < count; ++i) items[i].table = table;
    return items;
}

void readShortsEntry(void* file, Shorts* list, u32* count) { *list = readShorts(file, *count); }
void* readEdge(void* file, Edge* edge) {
    for (u16& number : edge->numbers) number = static_cast<u16>(readNumber(file));
    readNumber(file);
    return file;
}
void readEdges(void* file, Ref<Edge>* list, u32* count) {
    *count = readNumber(file);
    setRef(*list, blockFor<Edge>(*count));
    for (u32 i = 0; i < *count; ++i) readEdge(file, list->get() + i);
}
void readVectors(void* file, Ref<Vec3>* list, u32* count) {
    *count = readNumber(file);
    setRef(*list, blockFor<Vec3>(*count));
    for (u32 i = 0; i < *count; ++i) list->get()[i] = readVector(file);
}
void readCorners(void* file, Ref<Corner>* list, u32* count) {
    *count = readNumber(file);
    setRef(*list, countedBlock<Corner>(*count, kCornerTable));
    for (u32 i = 0; i < *count; ++i) {
        Corner& corner = list->get()[i];
        u32 number, others;
        corner.place = readVector(file);
        corner.sides = readShorts(file, number);
        corner.count = static_cast<u16>(number);
        corner.edges = readShorts(file, others);
        corner.corners = readShorts(file, others);
    }
}
void readSides(void* file, Ref<Side>* list, u32* count) {
    *count = readNumber(file);
    setRef(*list, countedBlock<Side>(*count, kSideTable));
    for (u32 i = 0; i < *count; ++i) {
        Side& side = list->get()[i];
        u32 number, others;
        side.normal = readVector(file);
        side.corners = readShorts(file, number);
        side.count = static_cast<u16>(number);
        side.edges = readShorts(file, others);
    }
}

void endElement(Corner& c) { for (const Shorts& list : {c.sides, c.edges, c.corners}) release(list.get()); }
void endElement(Side& s) { for (const Shorts& list : {s.corners, s.edges}) release(list.get()); }
template <class T> void* deleteElements(T* first, u32 flags) {            // 1: free the memory, 2: it is a list
    if (!(flags & 2)) {
        endElement(*first);
        if (flags & 1) release(first);
        return first;
    }
    u32* block = reinterpret_cast<u32*>(first) - 1;
    for (u32 i = *block; i > 0; --i) endElement(first[i - 1]);
    if (flags & 1) release(block);
    return block;
}

void measure(ConvexResource* solid, const Vec3* corners, s32 count) {
    Box box = emptyBox();
    for (s32 i = 0; i < count; ++i) box.add({corners[i], corners[i]});
    solid->middle = box.middle();
    solid->half = box.half();
}
ConvexResource* startSolid(ConvexResource* solid) {
    call(kStartResource, solid);
    solid->table.address = kSolidTable;
    solid->hull.address = solid->unused = 0;
    return solid;
}
void endSolid(ConvexResource* solid) {
    solid->table.address = kSolidTable;
    call(kEndHull, &solid->hull);
    call(kEndResource, solid);
}
ConvexResource* deleteSolid(ConvexResource* solid, u32 flags) {
    endSolid(solid);
    if (flags & 1) release(solid);
    return solid;
}
bool isKindOf(const ConvexResource*, u32 kind) {
    for (u32 at = kKinds; at != kKindsEnd; at += 4) if (global<u32>(at) == kind) return true;
    return false;
}
u32* deleteParser(u32* parser, u32 flags) {
    global<u32>(kParserInUse) = 0;
    parser[0] = kParserTable;
    parser[1] = kParserBaseTable;
    if (flags & 1) release(parser);
    return parser;
}
u32* deleteParserFromBase(u32* base, u32 flags) { return deleteParser(base - 1, flags); }
}  // namespace

static x32::Rep rows[] = {
    {0x6F9AC0, "convex_file", "read_shorts", GAME_REGISTERS(readShortsEntry)},
    {0x6F9B20, "convex_file", "read_edge", GAME_REGISTERS(readEdge)},
    {0x6FACE0, "convex_file", "read_edges", GAME_REGISTERS(readEdges)},
    {0x6FAA20, "convex_file", "read_vectors", GAME_REGISTERS(readVectors)},
    {0x6FA7F0, "convex_file", "read_corners", GAME_REGISTERS(readCorners)},
    {0x6FA910, "convex_file", "read_sides", GAME_REGISTERS(readSides)},
    {0x6FAAA0, "convex_file", "delete_corners", GAME_MEMBER(deleteElements<Corner>)},
    {0x6FAB30, "convex_file", "delete_sides", GAME_MEMBER(deleteElements<Side>)},
    {0x6F9EE0, "convex_file", "measure", GAME_MEMBER(measure)},
    {0x6F9CD0, "convex_file", "start_solid", GAME_MEMBER(startSolid)},
    {0x6F9D70, "convex_file", "end_solid", GAME_MEMBER(endSolid)},
    {0x6F9DD0, "convex_file", "delete_solid", GAME_MEMBER(deleteSolid)},
    {0x6F9D40, "convex_file", "is_kind_of", GAME_MEMBER(isKindOf)},
    {0x7163C0, "convex_file", "delete_parser", GAME_MEMBER(deleteParser)},
    {0x716220, "convex_file", "delete_parser_from_base", GAME_MEMBER(deleteParserFromBase)},
};
extern "C" const x32::Fn k3a_006FAA20 = GAME_REGISTERS(readVectors); extern "C" void k3_006FAA20(x32::Cpu& c) { k3a_006FAA20(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_physics_convex_file() { return registered; }
}  // namespace game::physics
