// scene_groups_test.cpp - groups of a scene file without one of their keys ("Point02" without Pos, "Stock 3" without Type), numbers of unit classes that do not exist,
// long names in the enum and property library. files/scene_paths.cpp (7B34F0), xscene46bd10e (46BF70), xscene4e7ef0e (4E82F0, 4EA080, 4E96D0), xmission947900e (95BA60),
// xscene95ba30e (95C4D0), enum_read_symbols (8F31A0), xscene8f5670e (8F67B0).
// flags: -DK3_VIA_DISPATCHER clean/own/shared/strings.cpp
#define GUEST_TEST_WITHOUT_TEXT                                            // own/text has a namespace of that name
#include "guest_test.h"
#include "../../own/scene/scene_tokenizer.cpp"
#include "../../own/text/scene_tokenizer.cpp"
#include "../../own/units/unit_common.cpp"
#include "../../own/files/scene_paths.cpp"
#include "../../own/generated_scene/xscene46bd10e_01.cpp"
#include "../../own/generated_scene/xscene4e7ef0e_01.cpp"
#include "../../own/generated_scene/xscene95ba30e_01.cpp"
#include "../../own/generated_scene/xscene8f5670e_01.cpp"
#include "../../own/generated_mission/xmission947900e_01.cpp"
#include "../../own/scene/enum_read_symbols.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var; using ::game::pointer;
struct Property { std::string name; u32 kind, value; };                    // a small bag: number -> properties; the group of a property is a bag again
static std::map<u32, std::vector<Property>> bags;
static u32 bag(std::vector<Property> p) { const u32 b = block(0x120); bags[b] = std::move(p); return b; }
static u32 bits(float f) { u32 b; std::memcpy(&b, &f, 4); return b; }
static void findIn() {
    guest_test::lenient = true;
    stub(fn::scenePropertyBag::find, [](Cpu& c) {
        if (!bags.count(c.ecx)) { printf("FAIL a lookup in no bag (%08X)\n", c.ecx); fflush(stdout); _Exit(5); }
        for (const Property& p : bags[c.ecx]) if (p.name == chars(arg(c, 0))) { const u32 r = block(0x38); word(r + 4) = p.kind; word(r + 12) = p.value; word(r + 16) = p.kind == 7 ? bits(2) : 0; answer(c, r); return; }
        answer(c, 0);
    });
    const auto say = [](Cpu& c) { snprintf(chars(arg(c, 0)), 32, chars(arg(c, 1)), arg(c, 2)); }; stub(fn::other::BSP_FormatToBuffer32, say); stub(fn::other::BSP_FormatString128, say);
}
static int points;
TEST("a path with a point that has no place") {
    findIn(); setText(v::text::Point_002i, "Point%02i");
    const u32 path = block(sizeof(files::PointPath)), table = block(0x40), source = block(sizeof(files::Source)); word(path) = table; word(table + 8) = 0x100;
    static files::PointPath* p; p = pointer<files::PointPath>(path); p->isStraight = 1; p->points.first.address = block(4 * 8); word(source + 4) = files::Source::kMissionFile;
    stub(0x100, [](Cpu& c) { ++points; p->points.last.address += 4; CHECK(word(arg(c, 0)) == bits(5)); });
    const auto good = [] { return bag({{"Pos", 7, bits(5)}}); };
    for (const auto& [points_, wanted, lines] : {std::tuple{bag({{"PathPoints", 6, bag({{"Point00", 6, good()}, {"Point01", 6, good()}})}}), 2, 0}, {bag({{"PathPoints", 6, bag({{"Point00", 6, good()}, {"Point01", 6, bag({})}, {"Point02", 6, good()}})}}), 1, 1}, {bag({}), 0, 1}}) {
        points = 0; guest_test::logged = 0; p->points.last = p->points.first; word(source + 8) = points_; files::loadPoints(p, pointer<files::Source>(source)); CHECK(points == wanted); CHECK(guest_test::logged == lines);
    }
    auto* entity = pointer<files::Path>(block(sizeof(files::Path))); entity->source.address = source; entity->side = 9; entity->path.table = table; entity->path.isStraight = 1; word(source + 8) = bag({}); files::beginPath(entity); CHECK(entity->side == 0);
}
static std::vector<s32> asked;
TEST("a stock without its type or number") {
    findIn(); namespace m = game::xscene46bd10e; for (const auto [at, t] : {std::pair{u32(m::kText_AirField), "AirField"}, {u32(m::kText_MotherShipGen), "MotherShipGen"}, {u32(m::kText_PlaneStock_d), "PlaneStock %d"}, {u32(m::kText_Type), "Type"}, {u32(m::kText_Count), "Count"},
        {u32(m::kText_Hidden), "Hidden"}, {u32(m::kText_NumSlots), "NumSlots"}, {u32(m::kText_Slot_d), "Slot %d"}, {u32(m::kText_Shipyard), "Shipyard"}, {u32(m::kText_Stock_d), "Stock %d"}, {u32(m::kText_SpawnPoint), "SpawnPoint"}, {u32(m::kText_JapanList), "JapanList"}, {u32(m::kText_AlliedList), "AlliedList"}}) setText(at, t);
    stub(fn::cString::compareInsensitive, [](Cpu& c) { answer(c, u32(strcasecmp(chars(c.ecx), chars(c.edx)))); }); stub(fn::other::BSP_NativeString_Assign, [](Cpu& c) { pointer<game::String>(c.ecx)->construct(chars(arg(c, 0))); answer(c, c.ecx); });
    stub(0x425850, [](Cpu& c) { answer(c, !strcasecmp(pointer<game::String>(c.ecx)->text(), chars(arg(c, 0)))); }); stub(fn::other::stricmp, [](Cpu& c) { answer(c, u32(strcasecmp(chars(arg(c, 0)), chars(arg(c, 1))))); });
    stub(fn::other::BSP_NativeString_Resize, [](Cpu& c) { pointer<game::String>(c.ecx)->resize(s32(arg(c, 0)), false); }); word(v::theGame) = block(0x3000);
    stub(fn::other::BSP_VehicleClassStockQueue_Append, [](Cpu& c) { asked.push_back(s32(c.ecx)); });
    const u32 noCount = bag({{"Type", 0, 7}}), noType = bag({{"Count", 0, 3}}), whole = bag({{"Type", 0, 9}, {"Count", 0, 2}});
    const auto read = [](u32 b, const char* kind) { asked.clear(); m::SceneEntity_RegisterMultiplayerStock(nullptr, pointer<m::ScenePropertyBag>(b), pointer<m::EntityPose>(guest_test::text(kind))); };
    read(bag({{"PlaneStock 1", 6, whole}, {"PlaneStock 5", 6, noCount}, {"PlaneStock 6", 6, noType}}), "AirField"); CHECK((asked == std::vector<s32>{9, 0}));
    read(bag({{"Stock 1", 6, whole}, {"Stock 2", 6, noType}}), "Shipyard"); CHECK((asked == std::vector<s32>{9}));
    read(bag({}), "SpawnPoint"); CHECK(asked.empty()); read(bag({{"JapanList", 6, bag({{"Stock 1", 6, noCount}, {"Stock 2", 6, whole}})}}), "SpawnPoint"); CHECK((asked == std::vector<s32>{9}));
}
TEST("a unit class that does not exist") {
    guest_test::lenient = true; const u32 classes = block(0x4100); stub(fn::mission::unitClasses, [=](Cpu& c) { answer(c, classes); }); word(classes + 0x4010) = block(12); word(classes + 0x4014) = 4; word(classes + 0x10 + 4 * 2047) = 3;
    for (const u32 n : {2047u, 2048u, 5000u, 0xFFFFFFFFu, 0x80000000u}) game::xmission947900e::VehicleClass_MarkPartyRequired(pointer<game::xmission947900e::VehicleClass>(n), 1);
    CHECK(chars(word(classes + 0x4010))[3 * 3 + 1] == 1); CHECK(guest_test::logged == 4); const u32 queue = block(12); word(v::data::data_F8A0B0) = queue; word(queue) = queue; word(queue + 4) = queue; static int added = 0;
    stub(0x4857F0, [](Cpu& c) { ++added; const u32 n = block(12); word(n + 4) = block(4); answer(c, n); });
    for (const u32 n : {2047u, 2048u, 5000u, 0xFFFFFFFFu}) game::xscene95ba30e::VehicleClassStockQueue_Append(pointer<game::xscene95ba30e::VehicleClassStockQueue>(n)); CHECK(added == 1);
}
static std::map<std::string, s32> symbols; static std::string enumName, bagName; static int parsed;
static void library(const std::string& content) {
    findIn(); symbols.clear(); parsed = 0; setText(0xCE5000, " \t\r\n"); word(v::text::blanksOfFiles) = 0xCE5000; namespace l = game::xscene8f5670e; namespace o = fn::other;
    stub(o::strchr, [](Cpu& c) { const char* s = chars(arg(c, 0)); const char* f = strchr(s, int(arg(c, 1))); answer(c, f ? u32(uintptr_t(f)) : 0); }); stub(o::fn_BFB7B0, [](Cpu& c) { strncat(chars(arg(c, 0)), chars(arg(c, 1)), arg(c, 2)); });
    for (const auto [at, t] : {std::pair{u32(l::kText_enum), "enum"}, {u32(l::kText_properties), "properties"}, {u32(v::rdata::rdata_CE4D38), "{"}, {u32(v::rdata::rdata_CE4CD4), "}"}, {u32(v::rdata::rdata_CE55BC), "="}, {u32(v::rdata::rdata_CE5698), ";"}}) setText(at, t);
    stub(fn::cString::compareInsensitive, [](Cpu& c) { answer(c, u32(strcasecmp(chars(c.ecx), chars(c.edx)))); }); stub(fn::text::readInteger, [](Cpu& c) { answer(c, u32(atoi(chars(game::call<u32>(fn::text::readWord, c.ecx))))); });
    stub(o::BSP_SceneEnum_InsertID, [](Cpu& c) { symbols[chars(arg(c, 0))] = s32(arg(c, 1)); }); stub(o::BSP_CEnum_ConstructStorage, [](Cpu& c) { answer(c, c.ecx); });
    stub(fn::namedTable::replaceValue, [](Cpu& c) { enumName = chars(arg(c, 0)); CHECK(enumName == chars(arg(c, 1) + 284)); }); stub(o::BSP_NativeString_Resize, [](Cpu& c) { pointer<game::String>(c.ecx)->resize(s32(arg(c, 0)), false); });
    stub(o::BSP_SceneNameHash_InsertOrReplace, [](Cpu& c) { bagName = pointer<game::String>(arg(c, 0))->text(); }); stub(o::BSP_ScenePropertyBag_Parse, [](Cpu& c) { ++parsed; for (const char* t : {"{", "}"}) game::call(fn::text::expectWord, arg(c, 0), {guest_test::text(t)}); });
    stub(fn::text::skipBlanks, [](Cpu&) {}); stub(o::BSP_NativeString_Concat, [](Cpu& c) { word(arg(c, 0)) = word(arg(c, 0) + 4) = 0; answer(c, arg(c, 0)); });
    static u32 tokenizer; tokenizer = block(0x838); auto* t = pointer<scene_tokenizer::SceneTokenizer>(tokenizer); t->delimiters.address = guest_test::text("(){};,="); t->text.address = guest_test::text(content.c_str()); t->length = s32(content.size()); word(tokenizer) = block(8); word(word(tokenizer)) = 0x100; stub(0x100, [](Cpu&) {});
    stub(fn::text::constructTokenizer, [](Cpu& c) { answer(c, tokenizer); }); l::CPropTreeLibrary_Load(pointer<l::CPropTreeLibrary>(block(0x100)), s32(guest_test::text("file")));
}
TEST("an enum library with ordinary names") { library("enum Colour { Red = 1 ; Blue = 2 ; } properties Common { }"); CHECK(symbols.size() == 2); CHECK(symbols["Blue"] == 2); CHECK(enumName == "Colour"); CHECK(parsed == 1); CHECK(bagName == "Common"); CHECK(guest_test::logged == 0); }
TEST("a symbol of 900 letters") { library("enum Colour { " + std::string(900, 'x') + " = 1 ; Blue = 2 ; }"); CHECK(symbols.count(std::string(255, 'x'))); CHECK(symbols["Blue"] == 2); }
TEST("names of 700 letters") { library("enum " + std::string(700, 'e') + " { Red = 1 ; } properties " + std::string(700, 'p') + " { }"); CHECK(enumName == std::string(127, 'e')); CHECK(bagName == std::string(127, 'p')); CHECK(symbols.count("Red")); }
TEST("an enum without its closing brace") { library("enum Colour { Red = 1 ; Blue = 2 ;"); CHECK(symbols.size() == 2); }
