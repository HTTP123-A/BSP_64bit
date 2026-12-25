// effect_parts_test.cpp - an effect whose Particle = {} (a part without a model: effect_running_parts.cpp, particles.h) and an engine sound whose event is not in its .fev (sound_events.h A896E0, A89B80).
// flags: -I../game/ui/gui/support_rings
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../../../game/ui/gui/gui_abi.h"
#include "../../own/gui_call.cpp"
#include "../../own/effects/effect_running_parts.cpp"
#include "../../../../game/effects/effect/cpp/particles.h"
#include "../../../../game/effects/effect/cpp/sound_events.h"
#include "../../own/generated_effects/h4aed50_01.cpp"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
TEST("a part of an effect without a model") {
    const u32 part = block(0x40); CHECK(effects::isModelDone(x32::gp<effects::ModelPart>(part)) != 0); effects::stopModel(x32::gp<effects::ModelPart>(part)); auto* model = x32::gp<effect::ModelInstance>(part);
    effect::particles::setModelStrength(model, 0, 1.0f); effect::particles::setModelOpacity(model, 0, "a", 1.0f); effect::particles::updateModelPart(model, 0, 0.1f, x32::gp<effect::Camera>(block(0x100)));
}
static u32 options;
TEST("an engine sound without its event") {
    options = block(0x100); auto* o = x32::gp<effect::SoundOptions>(options); stub(fn::sound::BSP_SoundSample_GetOptions, [](Cpu& c) { answer(c, options); }); const u32 list = block(16); word(list) = 0x30001234; o->parameters = decltype(o->parameters)(x32::gp<effect::ParameterRange>(list)); auto* e = x32::gp<effect::SoundEvent>(block(0x100));
    effect::ParameterRange range; std::memset(&range, 0x55, sizeof range); effect::sound_events::findEventParameter(e, 0, &range, "rpm"); CHECK(range.index == 0xFFFFFFFF); CHECK(range.lowest == 0 && range.highest == 0);
    effect::sound_events::setEventParameter(e, 0, s32(range.index), 1.0f); effect::sound_events::setEventParameter(e, 0, 0x30001234, 1.0f); CHECK(e->parameters.count == 0);
}
TEST("a ship explosion with a number of ten digits") {
    guest_test::lenient = true; word(v::theGame) = block(0x3000); static std::string name; stub(fn::other::sprintf, [](Cpu& c) { std::sprintf(chars(arg(c, 0)), "%d", s32(arg(c, 2))); }); stub(fn::planes::luaIsNil, [](Cpu& c) { answer(c, 1); }); stub(fn::lua::byName, [](Cpu& c) { name = chars(arg(c, 1)); });
    CHECK(game::h4aed50::ShipExplosion_ReadPartsTable(-2147483647, 0) == nullptr); CHECK(name == "-2147483647");
}
