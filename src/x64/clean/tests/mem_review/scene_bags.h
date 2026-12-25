// scene_bags.h - for the tests: the properties of a scene as maps, behind ScenePropertyBag_Find (8F2260) and its sisters; nobody knows a unit class.
#pragma once
#include "guest_env.h"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var; using ::game::pointer;
struct Key { const char* name; u32 kind, value; };                         // kind 0 a whole number, 1 a number, 6 a group
static std::map<u32, std::map<std::string, u32>> bags;
static u32 bag(std::initializer_list<Key> keys) { const u32 b = block(16); auto& in = bags[b]; for (const Key& k : keys) { const u32 p = block(16); word(p + 4) = k.kind; word(p + 0xC) = k.value; in[k.name] = p; } return b; }
static void findIn() {
    guest_test::lenient = true; setText(v::planes::nameType, "Type"); setText(v::planes::nameParty, "Party"); setText(v::text::Stock_d, "Stock %d"); setText(v::text::Count, "Count"); setText(v::text::Names, "Names"); setText(v::text::NumSlots, "NumSlots"); word(v::theGame) = block(0x3000);
    for (const u32 f : {u32(fn::scenePropertyBag::find), u32(fn::scenePropertyBag::findByTextToo), u32(fn::scenePropertyBag::findByText), u32(fn::other::BSP_ScenePropertyBag_Contains)})
        stub(f, [](Cpu& c) { CHECK(bags.count(c.ecx) == 1); const auto& b = bags[c.ecx]; const auto k = b.find(chars(arg(c, 0))); answer(c, k == b.end() ? 0 : k->second); });
    stub(fn::other::BSP_FormatToBuffer32, [](Cpu& c) { std::snprintf(chars(arg(c, 0)), 32, chars(arg(c, 1)), arg(c, 2)); });
    stub(fn::unitClass::byNumber, [](Cpu& c) { answer(c, 0); });           // nobody knows any class
}
