// bindings.cpp - lists of the input bindings (a key, button or axis and the action it drives): copying them, comparing the
// codes of two bindings, and the end of an action listener.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace camera_input {
namespace {
using namespace ::game;

struct BindingList {                                                       // the game's array of bindings, 52 bytes each
    Ref<u8> first;
    s32 count;
    s32 capacity;
};
static_assert(offsetof(BindingList, first) == 0x0 && offsetof(BindingList, count) == 0x4 && offsetof(BindingList, capacity) == 0x8);
constexpr u32 kBindingSize = 52;

struct CodeList {                                                          // std::vector of input codes (4 bytes each)
    u32 allocator;
    Ref<u32> begin;
    Ref<u32> end;
};
static_assert(offsetof(CodeList, begin) == 0x4 && offsetof(CodeList, end) == 0x8);

// A937E0
// makes this list a copy of another: empty, room for all, then each binding copied in turn
BindingList* assign(BindingList* self, const BindingList* from) {
    call(::game::exe::fn::camera::BSP_InputBindingVector_Resize, self, {0});
    call(::game::exe::fn::binding::reserve, self, {from->count});
    for (s32 i = 0; i < from->count; ++i)
        call(::game::exe::fn::camera::BSP_NativeInputBindingVector_AppendCopy, self, {from->first.address + static_cast<u32>(i) * kBindingSize});
    return self;
}

// A93900
// a new list that copies another
BindingList* copyConstruct(BindingList* self, const BindingList* from) {
    self->first.address = 0;
    self->count = 0;
    self->capacity = 0;
    call(::game::exe::fn::camera::BSP_NativeInputBindingVector_Assign, self, {from});
    return self;
}

// 69E860
// the same codes in the same order? (the checked iterators of the exe's std::equal: a range that runs backwards is reported first)
bool sameCodes(const CodeList* self, const CodeList* other) {
    const s32 mine = self->begin.address ? static_cast<s32>(self->end.address - self->begin.address) >> 2 : 0;
    const u32 theirs = other->begin.address;
    const s32 count = theirs ? static_cast<s32>(other->end.address - theirs) >> 2 : 0;
    if (mine != count) return false;
    if (theirs > other->end.address) call(::game::exe::fn::crt::invalidParameter, 0);
    const u32 end = self->end.address;
    if (self->begin.address > end) call(::game::exe::fn::crt::invalidParameter, 0);
    const u32 begin = self->begin.address;
    if (begin > self->end.address) call(::game::exe::fn::crt::invalidParameter, 0);
    return call<u8>(::game::exe::fn::camera_and_input::fn_69DD80, 0, {begin, end, other, theirs, end, 0}) != 0;
}

struct Listener { u32 table; };

// A92150
// the action listener's "delete": back to the counted base, which lets go of its links; the memory too when asked
Listener* deleteListener(Listener* self, u32 flags) {
    self->table = ::game::exe::var::rdata::rdata_D5B610;
    call(::game::exe::fn::counted::end, self);
    if (flags & 1) call(::game::exe::fn::ship::deleteSlot, 0, {self});
    return self;
}

x32::Rep rows[] = {
    {0xA937E0, "input_bindings", "assign", GAME_MEMBER(assign)},
    {0xA93900, "input_bindings", "copyConstruct", GAME_MEMBER(copyConstruct)},
    {0x69E860, "input_bindings", "sameCodes", GAME_REGISTERS(sameCodes)},
    {0xA92150, "input_bindings", "deleteListener", GAME_MEMBER(deleteListener)},
};
extern "C" const x32::Fn k3a_00A937E0 = GAME_MEMBER(assign); extern "C" void k3_00A937E0(x32::Cpu& c) { k3a_00A937E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069E860 = GAME_REGISTERS(sameCodes); extern "C" void k3_0069E860(x32::Cpu& c) { k3a_0069E860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace camera_input
