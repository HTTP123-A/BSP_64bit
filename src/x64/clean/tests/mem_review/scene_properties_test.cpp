// scene_properties_test.cpp - the { } of an entity in a scene file (.scn) or of a template (.props) with faults a writer can make: names of 128 letters
// and more, a value of another type than the template's, a list longer than the text, an enum or an enum word that does not exist.
// scd_port3.h (8F5A00), scd_port5.h (8F54F0), settings/scene_values.cpp (8F3370, 48E960), xscene48a650e (48E840) with the real tokenizer.
// flags: -DK3_VIA_DISPATCHER clean/own/shared/strings.cpp
#define GUEST_TEST_WITHOUT_TEXT                                            // own/text has a namespace of that name
#include "guest_env.h"
#include "../../own/scene/scene_tokenizer.cpp"
#include "../../own/text/scene_tokenizer.cpp"
#include "../../own/settings/scene_values.cpp"
#include "../../own/generated_scene/xscene48a650e_01.cpp"
#include "../../../../game/world/scene_data/src/scd_port.h"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static std::map<std::string, u32> bag; static u32 added, subBag;            // name -> property (0x38 bytes: +4 kind, +0xC value, +0x28 enum)
static std::string addedName;
static u32 property(const char* name, u32 kind, u32 value) { const u32 p = block(0x38); word(p + 4) = kind; word(p + 0xC) = value; bag[name] = p; return p; }
static bool same(u32 a, const char* s) { return !strcasecmp(chars(a), s); }
static void ground() {
    setText(0xCE4000, " \t\r\n"); word(v::text::blanksOfFiles) = 0xCE4000; bag.clear(); added = 0; addedName.clear();
    setText(v::rdata::rdata_CE5850, "("); setText(v::rdata::rdata_CE584C, ")"); setText(v::rdata::rdata_CE4D38, "{"); setText(v::rdata::rdata_CE4CD4, "}"); setText(v::rdata::rdata_CE5698, ";");
    setText(v::rdata::rdata_CE55BC, "="); setText(v::rdata::rdata_CF00B0, ":"); setText(v::rdata::rdata_D16528, "I"); setText(v::rdata::rdata_CFAD04, "F"); setText(v::rdata::rdata_D16524, "S");
    setText(v::rdata::rdata_CE60E4, "B"); setText(v::rdata::rdata_D162D4, "E"); setText(v::text::LUA_S, "LUA_S"); setText(v::rdata::rdata_D16520, "V3"); setText(v::text::BIN, "BIN"); setText(v::text::FA, "FA");
    setText(v::text::IA, "IA"); setText(v::text::V3A, "V3A"); setText(v::text::true_, "true"); setText(v::text::false_, "false");
    for (const u32 a : {v::text::RPath, v::rdata::rdata_CE60EC, v::text::RShip, v::text::RPlane, v::text::RPlnShp, v::text::RLand, v::text::RLPlnShp, v::text::RFort}) setText(a, "R?");
    stub(fn::other::strchr, [](Cpu& c) { const char* f = strchr(chars(arg(c, 0)), int(arg(c, 1))); answer(c, f ? u32(uintptr_t(f)) : 0); });
    stub(fn::cString::compareInsensitive, [](Cpu& c) { answer(c, u32(strcasecmp(chars(c.ecx), chars(c.edx)))); });
    stub(fn::text::skipBlanks, [](Cpu& c) { printf("FAIL the tokenizer complains at \"%s\"\n", chars(c.ecx + 5)); fflush(stdout); _Exit(6); });
    stub(fn::other::FID_conflict_sscanf, [](Cpu& c) { answer(c, u32(sscanf(chars(arg(c, 0)), "%d", reinterpret_cast<int*>(uintptr_t(arg(c, 2)))))); });
    stub(fn::text::acceptWord, [](Cpu& c) { const u32 t = c.ecx, k = arg(c, 0); const bool yes = same(game::call<u32>(fn::text::peekWord, t), chars(k));
        if (yes) game::call(fn::text::takeWord, t); answer(c, yes); });
    stub(fn::scene::SceneToken_Equals, [](Cpu& c) { const u32 k = arg(c, 0); answer(c, same(game::call<u32>(fn::text::peekWord, c.ecx), chars(k))); });
    stub(fn::scenePropertyBag::find, [](Cpu& c) { const auto f = bag.find(chars(arg(c, 0))); answer(c, f == bag.end() ? 0 : f->second); });
    stub(fn::bag::addInt, [](Cpu& c) { ++added; addedName = chars(arg(c, 0)); property(chars(arg(c, 0)), 0, arg(c, 1)); });
    stub(fn::scene::ScenePropertyBag_AddEnumPropertyFromSymbol, [](Cpu& c) { reads(arg(c, 1) + 4); ++added; });
    stub(fn::other::BSP_ScenePropertyBag_AddIntArrayProperty, [](Cpu& c) { ++added; property(chars(arg(c, 0)), 10, arg(c, 2)); });
    stub(fn::scene::ScenePropertyDecl_IsEnumLetter, [](Cpu& c) { reads(c.ecx + 0x118); answer(c, 1); }); stub(fn::script::ScenePropertyDecl_IsLuaSLetter, [](Cpu& c) { reads(c.ecx + 0x118); answer(c, 0); });
    stub(fn::other::BSP_NativeString_Assign, [](Cpu& c) { const char* s = chars(arg(c, 0)); const u32 n = u32(strlen(s)) + 1, to = take(n); std::memcpy(chars(to), s, n); word(c.ecx) = n - 1; word(c.ecx + 4) = to; answer(c, c.ecx); });
    stub(fn::other::BSP_SceneTokenizer_ReadQuotedStringRuns, [](Cpu& c) { const char* w = chars(game::call<u32>(fn::text::readWord, arg(c, 0))); const u32 n = u32(strlen(w)) + 1, to = take(n); std::memcpy(chars(to), w, n); answer(c, to); });
    stub(0xBF6989, [](Cpu&) {});                                           // free
    const auto known = [](const char* s) { return !strcasecmp(s, "ShipClasses") || !strcasecmp(s, "Fletcher"); };
    const auto node = [known](Cpu& c) { u32 n = 0; if (known(chars(word(arg(c, 0) + 4)))) { n = block(0x10); word(n + 8) = same(word(arg(c, 0) + 4), "Fletcher") ? 23 : block(0x19C); } answer(c, n); };
    stub(fn::namedTable::findNode, node); stub(fn::other::BSP_EnumSymbol_FindNode, node);
    stub(fn::other::BSP_EnumSymbol_Contains, [known](Cpu& c) { answer(c, known(chars(arg(c, 0)))); });
    stub(scd::kOperatorNew2, [](Cpu& c) { answer(c, arg(c, 0) > 1000000 ? 0 : take(arg(c, 0))); });
    stub(fn::namedTable::bucketOf, [](Cpu& c) { answer(c, 0); }); word(v::data::data_E1867C) = block(sizeof(settings::TableOwner)); subBag = block(0x114);
}
static bool parse(const std::string& s) {                                  // -> the word after the bag is reached
    const u32 at = block(0x838); auto* t = reinterpret_cast<scene_tokenizer::SceneTokenizer*>(uintptr_t(at)); const std::string all = s + " end";
    static u32 delimiters = 0; if (!delimiters) delimiters = guest_test::text("(){};,=:"); t->delimiters.address = delimiters; t->text.address = guest_test::text(all.c_str()); t->length = s32(all.size());
    GuestEnv<scd::CallRet> e; scd::bag_parse_8f5a00(e, block(0x114), at, 1, 0);
    return !strcmp(chars(game::call<u32>(fn::text::readWord, at)), "end");
}
TEST("sound properties") {
    ground(); property("Speed", 1, 0); const u32 count = property("Count", 0, 7), type = property("Type", 4, 5), flag = property("Flag", 3, 0); word(type + 0x28) = block(0x19C);
    CHECK(parse("{ Count = I 12 ; Type = E ShipClasses : Fletcher ; Flag = B true ; New = I 4 ; List = IA 3 1 2 3 ; }"));
    CHECK(word(count + 0xC) == 12); CHECK(word(type + 0xC) == 23); CHECK(word(flag + 0xC) == 1); CHECK(added == 2); CHECK(word(bag["List"] + 0xC) == 3); CHECK(guest_test::logged == 0);
}
TEST("a property name of 128 letters and more is cut") {
    ground(); CHECK(parse("{ " + std::string(127, 'n') + " = I 1 ; }")); CHECK(addedName.size() == 127);
    for (const size_t n : {128, 700, 1000}) { ground(); CHECK(parse("{ " + std::string(n, 'n') + " = I 1 ; }")); CHECK(addedName.size() == 127); }
}
TEST("an enum name of 128 letters and more is cut") { ground(); CHECK(parse("{ X = E " + std::string(600, 'n') + " : a ; }")); }
TEST("an enum that does not exist: the property holds 0") { ground(); CHECK(parse("{ X = E NoSuchEnum : a ; Y = I 3 ; }")); CHECK(bag.count("X") && word(bag["X"] + 0xC) == 0); CHECK(added == 2); }
TEST("an enum word that does not exist: the template's value stays") {
    ground(); const u32 type = property("Type", 4, 5); word(type + 0x28) = block(0x19C); CHECK(parse("{ Type = E ShipClasses : Fletcherr ; }")); CHECK(word(type + 0xC) == 5);
}
TEST("an enum word written as a text is looked up") { ground(); const u32 type = property("Type", 4, 5); word(type + 0x28) = block(0x19C); CHECK(parse("{ Type = S \"Fletcher\" ; }")); CHECK(word(type + 0xC) == 23); CHECK(guest_test::logged == 0); }
TEST("a text written as a number leaves the template's text") {
    ground(); const u32 t = guest_test::text("name"), p = property("GuiName", 2, t); CHECK(parse("{ GuiName = I 5 ; Y = I 3 ; }")); CHECK(word(p + 0xC) == t); CHECK(added == 1);
}
TEST("a group written as a value leaves the group") { ground(); const u32 p = property("MultiType", 6, subBag); CHECK(parse("{ MultiType = I 1 ; Y = I 3 ; }")); CHECK(word(p + 0xC) == subBag); CHECK(added == 1); }
TEST("a value written as a group is passed over") {
    ground(); const u32 p = property("Type", 0, 3); CHECK(parse("{ Type { A = I 1 ; B { C = I 2 ; } } Y = I 3 ; }")); CHECK(word(p + 0xC) == 3); CHECK(added == 1);
}
TEST("a list longer than the text stays empty") {
    for (const char* n : {"-1", "2000000000", "400"}) { ground(); CHECK(parse(std::string("{ List = IA ") + n + " ; Y = I 3 ; }")); CHECK(bag.count("List") && word(bag["List"] + 0xC) == 0); }
}
TEST("a template that does not exist brings nothing") { ground(); GuestEnv<scd::CallRet> e; scd::bag_merge_from_8f54f0(e, block(0x114), 0, 1); }
