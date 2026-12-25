// flags: -fno-sanitize=address -D_GLIBCXX_ASSERTIONS
// shader_tables_test.cpp - a shader description (.mshd) with a combiner number outside its 14 places (render/shader_descriptor_read_combiner_entry.cpp) and more fixed
// textures for one pass than its 4 places (render/passes.cpp addBinding).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/native64/twin.cpp"
#define rows rows1
#define installed installed1
#include "../../own/render/shader_descriptor_read_combiner_entry.cpp"
#undef rows
#undef installed
#include "../../own/render/passes.cpp"
namespace fn = ::game::exe::fn; using game::String;
static s32 number, step;
TEST("a combiner number that does not exist") {
    guest_test::lenient = true; namespace e = game::render_shader_descriptor_read_combiner_entry; const u32 room = block(8 * 16); auto* names = x32::gp<String>(room + 8); String* const good = names; const auto key = [](Cpu& c) { answer(c, 1); };
    stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, step >= 2); }); stub(fn::mission::firstPair, [](Cpu&) { step = 0; }); stub(fn::mission::nextPair, [](Cpu&) { ++step; }); stub(fn::mission::isWhole, key);
    stub(fn::luaReference::getIntegerOrDefault, [](Cpu& c) { answer(c, u32(number)); }); stub(fn::script::BSP_LuaObject_ConstructStringOrDefault, [](Cpu& c) { auto* s = x32::gp<String>(arg(c, 0)); s->assign("blend"); answer(c, arg(c, 0)); });
    for (const s32 n : {0, 13, 14, -1, 1000000, -1000000}) { number = n; guest_test::logged = 0; e::ShaderDescriptor_ReadCombinerEntry(good, x32::gp<e::LuaObject>(block(0x14))); CHECK(guest_test::logged == (n < 0 || n > 13)); }
    CHECK(names[0].view() == "blend"); CHECK(names[13].view() == "blend"); CHECK(word(room) == 0); CHECK(word(room + 8 * 15) == 0);
}
TEST("five fixed textures") {
    auto* pass = x32::gp<game::render::Pass>(block(0x90)); const u32 texture = block(16); word(texture + 4) = 1; String name; name.assign("sky");
    for (int i = 0; i < 7; ++i) game::render::addBinding(pass, u32(i), x32::gp<game::CountedObject>(texture), &name);
    CHECK(pass->bindingCount == 4); CHECK(pass->bindings[3]->unknown0 == 3); CHECK(word(game::addressOf(pass) + 0x70) == 0); CHECK(word(texture + 4) == 5); CHECK(guest_test::logged == 3); name.destroy();
}
