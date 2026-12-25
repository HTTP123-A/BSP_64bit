// lightning_test.cpp - the thunder of a storm (own/effects/lightning.cpp): the effect that sounds it belongs to nobody afterwards.
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
namespace ultra { int IniInt(const char*, const char*, int absent) { return absent; } }
#include "../../own/effects/lightning.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;

TEST("a thunder's effect is let go: the list of all effects drops it when it has faded") {
    const u32 theGame = block(0x2000), kind = block(0x20), effect = block(0x90), pictures = block(0x200), table = block(24 * 4);
    word(v::theGame) = theGame; word(theGame + 0x19E0) = kind; word(kind + 4) = 1;
    word(pictures) = table; word(table + 23 * 4) = 0x00100001; stub(0x00100001, [](Cpu&) {});   // its own step: nothing new
    static u32 made; made = effect;
    stub(fn::effect::startAtMatrix, [](Cpu& c) { word(c.ecx) = made; word(made + 4) = 2; answer(c, c.ecx); });   // one user is the list, one the caller
    effects::StormPart part{}; part.pictures.address = pictures;
    effects::g_thunder.push(part.pictures.get(), 0.0f, {1.0f, 2.0f, 3.0f});
    effects::stepStormPart(&part, 0.1f, 0);
    CHECK(word(effect + 4) == 1);                                          // only the list holds it now
    CHECK(x32::m8(effect + 9) == 1);                                       // 873DAE: released, or it stays in the list to the end of the mission (867F5A)
    CHECK(word(kind + 4) == 2);                                            // the start takes this one
}
