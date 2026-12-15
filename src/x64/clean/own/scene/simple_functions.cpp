// simple_functions.cpp - functions the compiler of the game made once per class: type tests, deleting, the one-of-a-kind parsers. One body each here, the classes are in simple_rows.inc.
#include "../shared/memory.h"
#include "game_calls.h"

namespace game {
namespace {
using namespace scene;
constexpr u32 kTableOfSingleton = 0xCE3818, kTableOfParser = 0xCFD7D0;

// the game numbers its classes; a class lists its own number, then those of its bases
template <u32 FIRST, u32 END> bool hasType(void*, u32 type) {
    for (u32 at = FIRST; at != END; at += 4) if (global<u32>(at) == type) return true;
    return false;
}
template <u32 AT> u32 typeNumber() { return global<u32>(AT); }

template <u32 AT> u32 partAt(u32 self) { return self + AT; }
// made when the first object of the class is made: own number, those of the BASES classes it is built on, name
template <u32 MADE, int BASES, u32 MAKE_BASE, u32 BASE, u32 NAME> void describeType(u32* self) {
    if (global<u8>(MADE)) return;
    global<u8>(MADE) = 1;
    self[1 + BASES] = NAME;
    call(MAKE_BASE, BASE);
    for (int i = 0; i < BASES; ++i) self[1 + i] = global<u32>(BASE + 4 * i);
    u32& next = x32::gp<u32>(call(kTypeCounter, 0))[1];
    self[0] = next++;
}

struct Parser { u32 table, singletonTable; };
template <u32 KEPT_AT, u32 TABLE, u32 SINGLETON_TABLE> Parser* theParser() {
    auto& kept = global<Ref<Parser>>(KEPT_AT);
    if (kept) return kept.get();
    const Guard guard(singletons().lock.get());                           // another thread may be faster
    if (!kept) {
        auto* parser = static_cast<Parser*>(allocate(sizeof(Parser)));
        *parser = {TABLE, SINGLETON_TABLE};
        setRef(kept, parser);
        call(kEndSingleton, &singletons(), {&parser->singletonTable});    // deleted at the end of the game
    }
    return kept.get();
}
template <u32 KEPT_AT, u32 TABLE> Parser* deleteParser(Parser* self, u32 flags) {
    global<u32>(KEPT_AT) = 0;
    *self = {TABLE, kTableOfSingleton};
    if (flags & 1) release(self);
    return self;
}
template <u32 KEPT_AT> u32* deleteSingleton(u32* self, u32 flags) {
    global<u32>(KEPT_AT) = 0;
    *self = kTableOfSingleton;
    if (flags & 1) release(self);
    return self;
}
template <u32 END_CONTENT, u32 TABLE = 0> u32* deleteWith(u32* self, u32 flags) {
    if (TABLE != 0) *self = TABLE;
    call(END_CONTENT, self);
    if (flags & 1) release(self);
    return self;
}
void tooLong() { x32::gstop(&cpu(), "a list of the game has grown too long"); }

#define TYPE_TEST(VA, ...) {VA, "scene_simple", "hasType", GAME_MEMBER((hasType<__VA_ARGS__>))},
#define DESCRIBE_TYPE(VA, ...) {VA, "scene_simple", "describeType", GAME_MEMBER((describeType<__VA_ARGS__>))},
#define PART_AT(VA, AT) {VA, "scene_simple", "partAt", GAME_MEMBER(partAt<AT>)},
#define TYPE_NUMBER(VA, AT) {VA, "scene_simple", "typeNumber", GAME_STDCALL(typeNumber<AT>)},
#define PARSER(VA, ...) {VA, "scene_simple", "theParser", GAME_STDCALL((theParser<__VA_ARGS__>))},
#define DELETE_PARSER(VA, ...) {VA, "scene_simple", "deleteParser", GAME_MEMBER((deleteParser<__VA_ARGS__>))},
#define DELETE_SINGLETON(VA, AT) {VA, "scene_simple", "deleteSingleton", GAME_MEMBER(deleteSingleton<AT>)},
#define DELETE_WITH(VA, ...) {VA, "scene_simple", "deleteWith", GAME_MEMBER((deleteWith<__VA_ARGS__>))},
#define TOO_LONG(VA) {VA, "scene_untested", "tooLong", GAME_STDCALL(tooLong)},
x32::Rep rows[] = {
#include "simple_rows.inc"
};
const bool installed = install(rows);
}  // namespace
}  // namespace game
