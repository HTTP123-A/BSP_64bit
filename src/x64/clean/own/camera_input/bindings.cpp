// bindings.cpp - lists of the input bindings (a key, button or axis and the action it drives): copying them, comparing the
// codes of two bindings, and the end of an action listener.
#include "own/input/binding_bridge.h"
#include "own/input/action_owner/state.h"
#include "own/native64/marshal_input_code_vector.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace input {
using namespace game::native64;
game::Owners<NativeInputBindingVector>& bindingOwners() {
    static game::Owners<NativeInputBindingVector> owners;
    return owners;
}
const bool bindingTwins = registerTwin<BindingShell, NativeInputBindingVector, NativeInputBindingVectorMarshal, bindingOwners>();
BindingEdit::BindingEdit(BindingShell* list)
    : shell(list), value(*bindingOwners().adopt(shellAddress(list), [list](NativeInputBindingVector& owner) {
        Check check;
        if (!NativeInputBindingVectorMarshal::importFrom(*list, owner, check)) game::ownerStop(check.why, list);
    })) {
    ++value.edits;
}
BindingEdit::~BindingEdit() {
    NativeInputBindingVectorMarshal::exportTo(value, *shell);
    if (!--value.edits) bindingOwners().drop(shellAddress(shell));
}
}

namespace camera_input {
namespace {
using namespace ::game;
using namespace game::native64;
using BindingList = ::input::BindingShell;
using Codes = ::input::InputCodeVector;

// A one-past iterator need not point into a readable block.
struct CodeEnd {
    u32 address;
    explicit CodeEnd(const u32* p) : address(shellAddress(p)) {}
    explicit operator const u32*() const { return reinterpret_cast<const u32*>(static_cast<std::uintptr_t>(address)); }
};
struct CodeList {
    u32 allocator;
    Ref<u32> begin;
    CodeEnd end;
};
Owners<Codes>& codeOwners() {
    static Owners<Codes> owners;
    return owners;
}
const bool codeTwins = registerTwin<CodeList, Codes, InputCodeVectorMarshal, codeOwners>();

// A937E0
// makes this list a copy of another: empty, room for all, then each binding copied in turn
BindingList* assign(BindingList* self, const BindingList* from) {
    ::input::BindingEdit edit(self);
    call(::game::exe::fn::camera::BSP_InputBindingVector_Resize, self, {0});
    call(::game::exe::fn::binding::reserve, self, {from->count});
    for (s32 i = 0; i < from->count; ++i)
        call(::game::exe::fn::camera::BSP_NativeInputBindingVector_AppendCopy, self, {edit.element(from->items.get(), i)});
    return self;
}

// A93900
// a new list that copies another
BindingList* copyConstruct(BindingList* self, const BindingList* from) {
    self->items.address = 0;
    self->count = 0;
    self->capacity = 0;
    call(::game::exe::fn::camera::BSP_NativeInputBindingVector_Assign, self, {from});
    return self;
}

void destroyBindings(BindingList* self) {
    ::input::BindingEdit edit(self);
    call(::game::exe::fn::camera::BSP_InputBindingVector_Resize, self, {0});
    call(::game::exe::fn::crt::free, 0, {edit.value.items});
}

bool sameCodes(const CodeList* self, const CodeList* other) {
    const auto address = shellAddress(self);
    const Codes& mine = *codeOwners().adopt(address, [self](Codes& to) {
        Check check;
        if (!InputCodeVectorMarshal::importFrom(*self, to, check)) ownerStop(check.why, self);
    });
    Codes theirs;
    Check check;
    if (!InputCodeVectorMarshal::importFrom(*other, theirs, check)) ownerStop(check.why, other);
    const bool sameSize = mine.size() == theirs.size();
    codeOwners().drop(address);
    if (!sameSize) return false;
    const auto firstOther = shellAddress(theirs.begin);
    if (firstOther > other->end.address) call(::game::exe::fn::crt::invalidParameter, 0);
    const u32 end = self->end.address;
    if (self->begin.address > end) call(::game::exe::fn::crt::invalidParameter, 0);
    const u32 begin = self->begin.address;
    if (begin > self->end.address) call(::game::exe::fn::crt::invalidParameter, 0);
    return call<u8>(::game::exe::fn::camera_and_input::fn_69DD80, 0, {begin, end, other, firstOther, end, 0}) != 0;
}

struct Listener { u32 table; };

// A92150
// the action listener's "delete": back to the counted base, which lets go of its links; the memory too when asked
Listener* deleteListener(Listener* self, u32 flags) {
    self->table = ::game::exe::var::rdata::rdata_D5B610;
    ::input::endListener(self);
    call(::game::exe::fn::counted::end, self);
    if (flags & 1) call(::game::exe::fn::ship::deleteSlot, 0, {self});
    return self;
}

extern "C" const x32::Fn k3a_00A937E0 = GAME_MEMBER(assign); extern "C" void k3_00A937E0(x32::Cpu& c) { k3a_00A937E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069E860 = GAME_REGISTERS(sameCodes); extern "C" void k3_0069E860(x32::Cpu& c) { k3a_0069E860(c); }   // K3 direct target
x32::Rep rows[] = {
    {0xA938E0, "input_bindings", "destroyBindings", GAME_MEMBER(destroyBindings)},
    {0xA937E0, "input_bindings", "assign", k3a_00A937E0},
    {0xA93900, "input_bindings", "copyConstruct", GAME_MEMBER(copyConstruct)},
    {0x69E860, "input_bindings", "sameCodes", k3a_0069E860},
    {0xA92150, "input_bindings", "deleteListener", GAME_MEMBER(deleteListener)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace camera_input
