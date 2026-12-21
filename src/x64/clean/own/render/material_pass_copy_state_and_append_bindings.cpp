// material_pass_copy_state_and_append_bindings.cpp - a material pass takes the state of another one: its three tables of states are
// made anew and copied, its pairs are copied, four counted parts are shared, and its bindings are appended as new ones.
#include "own/shared/game.h"
#include "own/auto/auto_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace render_material_pass_copy_state_and_append_bindings {
namespace {
using namespace ::game;

struct Counted { u32 table; s32 references; };
struct Rows { Ref<void> items; s32 count; s32 capacity; };
struct States { u32 table; s32 references; Rows rows; };                 // 0x14 bytes: a counted table of rows
struct Binding { s32 field0, field4, field8[2]; };
struct Pass {
    u8 unknown00[0x14];
    u32 effectOwner;                                                     // 14
    Ref<States> renderStates;                                            // 18
    Ref<States> thirdStates;                                             // 1C
    Ref<States> samplerStates;                                           // 20
    u8 pairs[0x30];                                                      // 24
    Ref<Counted> part54;                                                 // 54
    Ref<Counted> part58;                                                 // 58
    Ref<Binding> bindings[4];                                            // 5C
    u32 bindingCount;                                                    // 6C
    Ref<Counted> part70;                                                 // 70
    Ref<Counted> part74;                                                 // 74
    s32 word78, word7C;
};
static_assert(sizeof(States) == 0x14 && sizeof(Binding) == 0x10);
static_assert(offsetof(Pass, renderStates) == 0x18 && offsetof(Pass, samplerStates) == 0x20 && offsetof(Pass, pairs) == 0x24);
static_assert(offsetof(Pass, part54) == 0x54 && offsetof(Pass, bindings) == 0x5C && offsetof(Pass, bindingCount) == 0x6C);
static_assert(offsetof(Pass, part70) == 0x70 && offsetof(Pass, word7C) == 0x7C);

u32 windows(u32 import) { return x32::m32(import); }                       // a function of Windows, through the game's import table
void hold(Counted* counted) { call(windows(::game::exe::var::imports::interlockedIncrement), 0, {&counted->references}); }
// the last user of a counted object destroys it through its first virtual function
void release(Counted* counted) {
    if (call<s32>(windows(::game::exe::var::imports::interlockedDecrement), 0, {&counted->references}) == 0) callVirtual(counted, 0);
}

// the states table of the pass is dropped, a new one (counted once, with the given table) takes the other's reference count and
// is filled by the game's row copy from the other's rows
void renewStates(Ref<States>& mine, const Ref<States>& other, u32 table, u32 copyRows) {
    if (States* old = mine.get()) {
        release(reinterpret_cast<Counted*>(old));
        mine.address = 0;
    }
    States* made = call<States*>(::game::exe::fn::crt::newMemory, 0, {0x14});
    if (made != nullptr) {
        made->table = ::game::exe::vtable::EffectsCounted;
        made->references = 1;
        made->table = table;
        made->rows.items.address = 0;
        made->rows.count = 0;
        made->rows.capacity = 0;
    }
    mine.address = addressOf(made);
    States* from = other.get();
    made->references = from->references;
    call(copyRows, &made->rows, {&from->rows});
}

// one counted part is shared with the other pass: held once more, the old one released
void sharePart(Ref<Counted>& mine, const Ref<Counted>& other) {
    Counted* old = mine.get();
    Counted* shared = other.get();
    if (old == shared) return;
    mine.address = other.address;
    if (shared) hold(shared);
    if (old) release(old);
}

// B455C0
// `other` is the pass copied; the answer is what the effect owner's setter answers
u32 copyStateAndAppendBindings(Pass* self, const Pass* other) {
    using namespace ::game::exe::vtable;
    call(::game::exe::fn::render::BSP_MaterialPassPairs_Copy, self->pairs, {other->pairs});
    renewStates(self->renderStates, other->renderStates, RenderStates, ::game::exe::fn::render::BSP_MaterialRenderRows_Copy);
    renewStates(self->samplerStates, other->samplerStates, SamplerStates, ::game::exe::fn::render::BSP_MaterialSamplerRows_Copy);
    renewStates(self->thirdStates, other->thirdStates, ThirdStates, ::game::exe::fn::render::BSP_MaterialThirdRows_Copy_Provisional);
    sharePart(self->part54, other->part54);
    sharePart(self->part58, other->part58);
    sharePart(self->part70, other->part70);
    sharePart(self->part74, other->part74);
    self->word78 = other->word78;
    self->word7C = other->word7C;
    for (u32 index = 0; index < other->bindingCount; ++index) {
        if (self->bindingCount >= 4 || index >= 4) break;
        const Binding* from = other->bindings[index].get();
        Binding* made = call<Binding*>(::game::exe::fn::crt::newMemory, 0, {0x10});
        if (made != nullptr) call(::game::exe::fn::render::BSP_MaterialPassBinding_Construct, made, {from->field0, from->field4, &from->field8});
        self->bindings[self->bindingCount].address = addressOf(made);
        self->bindingCount += 1;
    }
    return call(::game::exe::fn::render::BSP_MaterialPass_SetEffectOwner, self, {other->effectOwner});
}

x32::Rep rows[] = {
    {0xB455C0, "render_material_pass_copy_state_and_append_bindings", "copyStateAndAppendBindings", GAME_MEMBER(copyStateAndAppendBindings)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00B455C0 = GAME_MEMBER(copyStateAndAppendBindings); extern "C" void k3_00B455C0(x32::Cpu& c) { k3a_00B455C0(c); }   // K3 direct target
}  // namespace
}  // namespace render_material_pass_copy_state_and_append_bindings
