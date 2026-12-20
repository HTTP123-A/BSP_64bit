// unit_common.cpp - what several files of this folder need.
#include "../shared/owners.h"
#include "units.h"
#include "../exe/addresses.h"

namespace units {
const Property* Properties::find(const char* name) const { return this ? call<const Property*>(exe::fn::scenePropertyBag::find, this, {name}) : nullptr; }

// the function of the game takes over one use of the class, and puts its result into a Counted of ours
static Word given(EffectClass* type) {
    Counted<EffectClass> argument{};
    argument.set(type);
    return argument.address;
}
void explode(Entity* unit, UnitClass* type) {
    if (EffectClass* effect = type->explosion.get()) {
        const Vec3 place = placeOf(unit);
        Counted<Effect> made{};
        callRegisters(exe::fn::effect::startAtPlace, &made, owners::game<Ref<Game>>().get()->effectRoot, {given(effect), &place, 0, 0});
        if (made) made->isLeftAlone = 1;
        made.set(nullptr);
    }
    if (void* sound = type->explosionSound.get(); sound && owners::game<Ref<Game>>().get()->sounds) callVirtual(sound, 2, {unit});
}
Counted<Effect> startSmoke(EffectClass* type, const Entity* at, Vec3 local) {
    const Matrix place = Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, local});
    Counted<Effect> made{};
    callRegisters(exe::fn::effect::startOnNode, &made, at, {given(type), &place, 1, 0, 0});
    return made;
}
void stopEffects(Array<Counted<Effect>>& effects) {
    for (Counted<Effect>& effect : effects) {
        if (!effect) continue;
        call(exe::fn::pointEffect::stopAllParts, effect);
        effect->isLeftAlone = 1;
        effect.set(nullptr);
    }
    effects.resize(0);
}
}  // namespace units
