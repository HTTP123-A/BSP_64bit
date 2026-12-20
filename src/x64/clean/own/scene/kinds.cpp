// kinds.cpp - the class of a game object: which kinds it counts as, its name, the lists of the world it stands in, and the ends of simple objects. One body each; the classes are in kind_rows.inc.
#include "../shared/owners.h"
#include "../shared/memory.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../shared/containers.h"
#include "game_calls.h"
#include "../weapons/object_kinds.h"   // the numbers of the kinds (one table for weapons and scene)

namespace game {
namespace {
using namespace scene;
using namespace ::weapons::kinds;
constexpr int kIsKind = 23;

struct UnitNode { Ref<void> list; Ref<UnitNode> next; Ref<void> object; };
struct UnitList { u32 allocator; Ref<UnitNode> first; };
struct WorldObject { u32 table; u8 a[0x2C]; u32 world; u8 b[0xC4 - 0x34]; s32 ownKind; };
static_assert(offsetof(WorldObject, world) == 0x30 && offsetof(WorldObject, ownKind) == 0xC4);

// an object counts as its own kind, as those it is built on, and as kind 0 = anything
template <s32... KINDS> bool objectIsKind(WorldObject* self, s32 kind) { return ((kind == KINDS) || ...) || kind == 0 || kind == self->ownKind; }
template <s32... KINDS> bool classIsKind(void*, s32 kind) { return ((kind == KINDS) || ...); }
template <s32 KIND> void* castTo(void* object) { return object && callVirtual<bool>(object, kIsKind, {KIND}) ? object : nullptr; }

template <u32 BASE, u32... LISTS> void enterLists(WorldObject* self) {
    if (BASE != 0) call(BASE, self);
    (call(::game::exe::fn::list::append, self->world + LISTS, {self}), ...);
}
void leaveList(WorldObject* self, u32 listAt) {
    auto* list = x32::gp<UnitList>(listAt);
    for (UnitNode* node = list->first.get(); node; node = node->next.get())
        if (node->object.get() == self) { call(::game::exe::fn::list::erase, list, {node}); return; }
}
template <u32 BASE, u32... LISTS> void leaveLists(WorldObject* self) {
    call(BASE, self);
    (leaveList(self, self->world + LISTS), ...);
}

template <u32 TEXT> String* typeName(void*, String* to) { to->construct(x32::gp<char>(TEXT)); return to; }
template <u32 VALUE> u32 constant() { return VALUE; }
template <u32 KEPT_AT> void endSingleton(u32* self) { global<u32>(KEPT_AT) = 0; *self = ::game::exe::vtable::NoTable; }
template <u32 TABLE, u32 END> u32 endAsBase(u32* self) { *self = TABLE; return call(END, self); }
template <u32 RESIZE> void endArray(Ref<void>* self) { call(RESIZE, self, {0}); release(self->get()); }
template <u32 ERASE> void endTree(Tree<u32>* self) {
    u32 next[2];
    call(ERASE, self, {next, self, self->head->left, self, self->head});
    release(self->head.get());
    self->head.address = 0;
    self->count = 0;
}

#define ROW(VA, NAME, ENTRY) {VA, "scene_kinds", NAME, ENTRY},
#define OBJECT_KIND(VA, ...) ROW(VA, "objectIsKind", GAME_MEMBER((objectIsKind<__VA_ARGS__>)))
#define CLASS_KIND(VA, ...) ROW(VA, "classIsKind", GAME_MEMBER((classIsKind<__VA_ARGS__>)))
#define CAST_KIND(VA, KIND) ROW(VA, "castTo", GAME_MEMBER(castTo<KIND>))
#define ENTER_LISTS(VA, ...) ROW(VA, "enterLists", GAME_MEMBER((enterLists<__VA_ARGS__>)))
#define LEAVE_LISTS(VA, ...) ROW(VA, "leaveLists", GAME_MEMBER((leaveLists<__VA_ARGS__>)))
#define TYPE_NAME(VA, TEXT) ROW(VA, "typeName", GAME_MEMBER(typeName<TEXT>))
#define CONSTANT(VA, VALUE) ROW(VA, "constant", GAME_STDCALL(constant<VALUE>))
#define END_SINGLETON(VA, AT) ROW(VA, "endSingleton", GAME_MEMBER(endSingleton<AT>))
#define END_AS_BASE(VA, ...) ROW(VA, "endAsBase", GAME_MEMBER((endAsBase<__VA_ARGS__>)))
#define END_ARRAY(VA, F) ROW(VA, "endArray", GAME_MEMBER(endArray<F>))
#define END_TREE(VA, F) ROW(VA, "endTree", GAME_MEMBER(endTree<F>))
x32::Rep rows[] = {
#include "kind_rows.inc"
    ENTER_LISTS(0x928560, 0, 0x24)
};
const bool installed = install(rows);
}  // namespace
}  // namespace game
extern "C" const x32::Fn k3a_007B1BD0 = &x32::FnT<decltype(&::game::endAsBase<13652952,8067712>)>::adapt<x32::CC_THISCALL, &::game::endAsBase<13652952,8067712>>; extern "C" void k3_007B1BD0(x32::Cpu& c) { k3a_007B1BD0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00928560 = &x32::FnT<decltype(&::game::enterLists<0,36>)>::adapt<x32::CC_THISCALL, &::game::enterLists<0,36>>; extern "C" void k3_00928560(x32::Cpu& c) { k3a_00928560(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0093CC80 = &x32::FnT<decltype(&::game::endAsBase<13735716,9686048>)>::adapt<x32::CC_THISCALL, &::game::endAsBase<13735716,9686048>>; extern "C" void k3_0093CC80(x32::Cpu& c) { k3a_0093CC80(c); }   // K3 direct target (batch 6: adapter of this module)
