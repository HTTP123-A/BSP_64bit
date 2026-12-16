// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb455c0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hb455c0 {
namespace {
// B455C0
void drop(Ref<MaterialStates>& states) {
    if (!states) return;
    letGo(states.get());
    states.address = 0;
}
// the number of references is copied as well, as in the original
MaterialStates* makeStates(Ref<MaterialStates>& to, s32 vtable, const MaterialStates* other) {
    drop(to);
    auto* states = as<MaterialStates>(allocate(sizeof(MaterialStates)));
    if (states) *states = {vtable, 1, {}};
    to.address = addressOf(states);
    states->references = other->references;
    return states;
}
void share(Ref<Counted>& to, const Ref<Counted>& from) {
    Counted* before = to.get();
    if (before == from.get()) return;
    to = from;
    hold(to.get());
    letGo(before);
}

void MaterialPass_CopyStateAndAppendBindings(MaterialPass* self, const MaterialPass* other) {
    exe::MaterialPassPairs_Copy(self->pairs, other->pairs);
    MaterialStates* states = makeStates(self->renderStates, kTable_MaterialRenderStates, other->renderStates.get());
    exe::MaterialRenderRows_Copy(&states->rows, &other->renderStates->rows);
    states = makeStates(self->samplerStates, kTable_MaterialSamplerStates, other->samplerStates.get());
    exe::MaterialSamplerRows_Copy(&states->rows, &other->samplerStates->rows);
    states = makeStates(self->thirdStates, kTable_MaterialThirdStates, other->thirdStates.get());
    exe::MaterialThirdRows_Copy_Provisional(&states->rows, &other->thirdStates->rows);
    share(self->field_54, other->field_54);
    share(self->field_58, other->field_58);
    share(self->field_70, other->field_70);
    share(self->field_74, other->field_74);
    self->field_78 = other->field_78;
    self->field_7C = other->field_7C;
    for (u32 i = 0; i < other->bindingCount; ++i) {
        const MaterialPassBinding* binding = other->bindings[i].get();
        auto* room = as<MaterialPassBinding>(allocate(sizeof(MaterialPassBinding)));
        const u32 copy = room ? exe::MaterialPassBinding_Construct(room, binding->field_0, binding->field_4, binding->field_8) : 0;
        self->bindings[self->bindingCount++].address = copy;
    }
    exe::MaterialPass_SetEffectOwner(self, other->effectOwner);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_MaterialPass_CopyStateAndAppendBindings), "auto_render", "MaterialPass_CopyStateAndAppendBindings", GAME_MEMBER(MaterialPass_CopyStateAndAppendBindings)},
};
extern "C" const x32::Fn k3a_00B455C0 = GAME_MEMBER(MaterialPass_CopyStateAndAppendBindings); extern "C" void k3_00B455C0(x32::Cpu& c) { k3a_00B455C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
