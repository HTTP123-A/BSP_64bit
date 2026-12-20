// simple_functions.cpp - functions the compiler of the game made once per class: type tests, deleting, the one-of-a-kind parsers. One body each here, the classes are in simple_rows.inc.
#include "../shared/memory.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"

namespace game {
namespace {
using namespace scene;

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
    u32& next = x32::gp<u32>(call(::game::exe::fn::scene::typeCounter, 0))[1];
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
        call(::game::exe::fn::scene::endSingleton, &singletons(), {&parser->singletonTable});    // deleted at the end of the game
    }
    return kept.get();
}
template <u32 KEPT_AT, u32 TABLE> Parser* deleteParser(Parser* self, u32 flags) {
    global<u32>(KEPT_AT) = 0;
    *self = {TABLE, ::game::exe::vtable::NoTable};
    if (flags & 1) release(self);
    return self;
}
template <u32 KEPT_AT> u32* deleteSingleton(u32* self, u32 flags) {
    global<u32>(KEPT_AT) = 0;
    *self = ::game::exe::vtable::NoTable;
    if (flags & 1) release(self);
    return self;
}
void releaseOrderedMap(void* block) {
    callVirtual(global<Ref<void>>(exe::var::data::data_F8AF18).get(), 3, {block});
}
template <u32 END_CONTENT, u32 TABLE = 0, void (*freeBlock)(void*) = release> u32* deleteWith(u32* self, u32 flags) {
    if (TABLE != 0) *self = TABLE;
    call(END_CONTENT, self);
    if (flags & 1) freeBlock(self);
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
extern "C" const x32::Fn k3a_00716FE0 = (GAME_STDCALL((theParser<::game::exe::var::geomMeshResourceParser::keptAt, ::game::exe::vtable::GeomMeshResourceParser, ::game::exe::vtable::GeomMeshResourceParserSingleton>))); extern "C" void k3_00716FE0(x32::Cpu& c) { k3a_00716FE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00717180 = (GAME_STDCALL((theParser<::game::exe::var::noteResourceParser::keptAt, ::game::exe::vtable::NoteResourceParser, ::game::exe::vtable::NoteResourceParserSingleton>))); extern "C" void k3_00717180(x32::Cpu& c) { k3a_00717180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00717320 = (GAME_STDCALL((theParser<::game::exe::var::auxResourceParser::keptAt, ::game::exe::vtable::AuxResourceParser, ::game::exe::vtable::AuxResourceParserSingleton>))); extern "C" void k3_00717320(x32::Cpu& c) { k3a_00717320(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00736B60 = (GAME_STDCALL((theParser<::game::exe::var::mpakProviderFactory::keptAt, ::game::exe::vtable::MpakProviderFactory, ::game::exe::vtable::MpakProviderFactorySingleton>))); extern "C" void k3_00736B60(x32::Cpu& c) { k3a_00736B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00736DD0 = (GAME_STDCALL((theParser<::game::exe::var::animationChannelsParser::keptAt, ::game::exe::vtable::AnimationChannelsParser, ::game::exe::vtable::AnimationChannelsParserSingleton>))); extern "C" void k3_00736DD0(x32::Cpu& c) { k3a_00736DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00736EA0 = (GAME_STDCALL((theParser<::game::exe::var::boneParser::keptAt, ::game::exe::vtable::BoneParser, ::game::exe::vtable::BoneParserSingleton>))); extern "C" void k3_00736EA0(x32::Cpu& c) { k3a_00736EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B74F90 = (GAME_MEMBER((describeType<::game::exe::var::describeType::made2, 2, ::game::exe::fn::typeInfo::initialize3dNode, ::game::exe::var::describeType::base, ::game::exe::var::scene::textC3dObject>))); extern "C" void k3_00B74F90(x32::Cpu& c) { k3a_00B74F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BED990 = (GAME_STDCALL((theParser<::game::exe::var::physicalDirectoryFactory::keptAt, ::game::exe::vtable::PhysicalDirectoryFactory, ::game::exe::vtable::PhysicalDirectoryFactorySingleton>))); extern "C" void k3_00BED990(x32::Cpu& c) { k3a_00BED990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F9A80 = (GAME_STDCALL(typeNumber<::game::exe::var::physics::kinds>)); extern "C" void k3_006F9A80(x32::Cpu& c) { k3a_006F9A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721C90 = (GAME_STDCALL(typeNumber<::game::exe::var::data::collisionTypeNumber>)); extern "C" void k3_00721C90(x32::Cpu& c) { k3a_00721C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00737090 = (GAME_MEMBER((deleteParser<::game::exe::var::mpkgFactory::keptAt, ::game::exe::vtable::FileStoreFactory>))); extern "C" void k3_00737090(x32::Cpu& c) { k3a_00737090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6F110 = (GAME_MEMBER((describeType<::game::exe::var::describeType::made, 1, ::game::exe::fn::scene::rootType, ::game::exe::var::scene::rootTypeId, ::game::exe::var::scene::textC3dNode>))); extern "C" void k3_00B6F110(x32::Cpu& c) { k3a_00B6F110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B74310 = (GAME_STDCALL(typeNumber<::game::exe::var::describeType::base2>)); extern "C" void k3_00B74310(x32::Cpu& c) { k3a_00B74310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B8A120 = (GAME_STDCALL(typeNumber<::game::exe::var::data::data_1090278>)); extern "C" void k3_00B8A120(x32::Cpu& c) { k3a_00B8A120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B8F920 = (GAME_STDCALL(typeNumber<::game::exe::var::data::data_1090344>)); extern "C" void k3_00B8F920(x32::Cpu& c) { k3a_00B8F920(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
