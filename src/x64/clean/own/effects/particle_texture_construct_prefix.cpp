// by hand: fix_scene, 15.12.2026; the judge: proven
#include "particle_texture_construct_prefix_calls.h"

namespace game::effects_particle_texture_construct_prefix {
namespace {
// AF3960
// "smoke000" -> "smoke": cuts at the third zero from behind; without three zeros the name stays whole
String* ParticleTexture_ConstructPrefix(const char* name, String* result) {
    std::string text(name);                                                  // a copy first: the name may lie where the result goes
    s32 zeros = 0;
    for (s32 i = s32(text.size()) - 1; i > 0; --i) {
        if (text[i] == '0' && ++zeros == 3) {
            text.resize(i);
            break;
        }
    }
    result->construct(text);
    return result;
}

// ---- functions whose arguments come in registers
void enter_AF3960(Cpu& c) { enterPrivate(c, 0, [&] { return ParticleTexture_ConstructPrefix(incoming<const char*>(c.eax), incoming<String*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_ParticleTexture_ConstructPrefix), "effects_particle_texture_construct_prefix", "ParticleTexture_ConstructPrefix", enter_AF3960},
};
const bool installed = install(rows);
}  // namespace
}
