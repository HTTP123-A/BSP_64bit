// world_data_test.cpp - numbers and names of scene, model and terrain files that do not fit: players and sides of a scene header (4F1D70, 4E82F0), a figure without its
// points (879AD0), tiles outside the ground (ADDA60), paths without points (7AED10, 7ADCC0), the collision mesh (727310), units whose class makes none (4F10B0, 46D930, 945450).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_scene/xscene4f0eb0e_01.cpp"
#include "../../own/generated_scene/xscene4e7ef0e_01.cpp"
#include "../../own/generated_scene/h879ad0_01.cpp"
#include "../../own/generated_scene/xsceneadd1b0e_01.cpp"
#include "../../own/generated_scene/xscene7ada60e_01.cpp"
#include "../../own/generated_scene/h727310_01.cpp"
#include "../../own/generated_scene/xscene46bd10e_01.cpp"
#include "../../own/generated_script/xscript945450e_01.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var; using ::game::pointer;
static u32 bits(float f) { u32 b; std::memcpy(&b, &f, 4); return b; }
struct Property { std::string name; u32 kind, value; };
static std::map<u32, std::vector<Property>> bags;
static u32 bag(std::vector<Property> p) { const u32 b = block(0x120); bags[b] = std::move(p); return b; }
static void findIn() {
    guest_test::lenient = true;
    stub(fn::scenePropertyBag::find, [](Cpu& c) { for (const Property& p : bags[c.ecx]) if (p.name == chars(arg(c, 0))) { const u32 r = block(0x38); word(r + 4) = p.kind; word(r + 12) = p.value; answer(c, r); return; } answer(c, 0); });
    stub(fn::other::BSP_ScenePropertyBag_Contains, [](Cpu& c) { bool has = false; for (int i = 0; i < 2; ++i) for (const Property& p : bags[c.ecx]) has |= arg(c, i) && p.name == chars(arg(c, i)); answer(c, has); });
}
TEST("a scene header for 16 players") {
    findIn(); namespace h = game::xscene4f0eb0e; setText(u32(h::kText_MaxPlayerNum), "MaxPlayerNum"); setText(u32(h::kText_CompetitiveModeParty), "CompetitiveModeParty"); word(v::theGame) = block(0x3000);
    for (const auto& [players, wanted] : {std::pair{4, 4}, {8, 8}, {9, 8}, {16, 8}, {0, 1}, {-3, 1}}) for (const auto& [side, wantedSide] : {std::pair{0, 0}, {1, 1}, {2, 2}, {7, 2}, {-1, 0}}) {
        const u32 record = block(0x1400); h::SceneRecord_ApplyHeaderProperties(pointer<h::SceneRecord>(bag({{"MaxPlayerNum", 0, u32(players)}, {"CompetitiveModeParty", 0, u32(side)}})), pointer<h::Object_19>(record), 0);
        CHECK(s32(word(record + 0x988)) == wanted); CHECK(s32(word(record + 0x98C)) == wantedSide);
    }
}
TEST("a player of a side that does not exist") {
    findIn(); namespace p = game::xscene4e7ef0e; setText(u32(p::kText_Party), "Party"); setText(u32(p::kText_Race), "Race"); const u32 name = text("Player3"); for (u32 i = 0; i < 8; ++i) x32::m32(u32(uintptr_t(&p::table_E082EC[i]))) = name;
    const u32 record = block(0x1400); for (const auto& [side, wanted] : {std::pair{1, 1}, {7, 2}, {-1, 0}}) { p::SceneRecord_ReadPlayerSlot(pointer<p::SceneRecord>(3), pointer<p::ScenePropertyBag>(bag({{"Player3", 6, bag({{"Party", 0, u32(side)}, {"Race", 0, 5}})}})), s32(record)); CHECK(s32(word(record + 3 * 288 + 4)) == wanted); CHECK(word(record + 3 * 288 + 8) == 5); }
}
TEST("a figure without its points in the model") {
    guest_test::lenient = true; namespace d = game::h879ad0; const u32 cls = block(0x200), resource = block(0x80), head = block(0x60), figure = block(0x60), pts = block(3 * 12), group = block(0x60); word(cls + 0x50) = resource; word(cls + 0x64) = head; word(head) = figure; word(figure + 0xC) = 3; word(resource + 0x68) = word(resource + 0x6C) = block(4);
    stub(fn::app::STL_DamageableFrameTree_Advance_008772b0, [=](Cpu& c) { word(c.ecx + 4) = head; }); static u32 found; stub(fn::files::BSP_GameResource_LookupNamedPointGroup, [](Cpu& c) { answer(c, found); found = 0; }); word(group + 0x48) = pts;   // the second question is for "fakeexplosion"
    for (const auto& [g, points, lines] : {std::tuple{0u, 0u, 1}, {group, 0u, 1}, {group, 2u, 1}, {group, 3u, 0}}) {
        found = g; word(group + 0x4C) = pts + 12 * points; for (u32 i = 0; i < 64; i += 4) word(figure + 0x10 + i) = 77; word(pts) = bits(6); guest_test::logged = 0; d::DamageableClass_BindModelPoints(pointer<d::DamageableClass>(cls));
        CHECK(guest_test::logged == lines); CHECK(word(figure + 0x40) == (points == 3 ? bits(6) : 0)); CHECK(word(figure + 0x4C) == bits(1)); if (points != 3) CHECK(word(figure + 0x10) == bits(1));
    }
}
static std::vector<u32> heights; static size_t next; static u32 tiles;      // the file of the heights: columns, rows, then x, y of every NODE
static s32 ground(bool there, std::vector<u32> numbers) {
    guest_test::lenient = true; x32::cur()->cw = 0x27F; heights = std::move(numbers); next = 0; const u32 field = block(0x100), table = block(0x20), files = block(8), filesTable = block(16), stream = block(8), streamTable = block(0x20), root = block(0x40), child = block(0x40), makers = block(8), makersTable = block(16), transform = block(0x80);
    word(field) = table; word(table + 8) = 0x101; word(field + 0x2C) = transform; word(transform + 0x5C) = 2; word(v::mission::fileSystem) = files; word(files) = filesTable; word(filesTable + 4) = 0x100; word(stream) = streamTable; word(streamTable + 0x18) = 0x101; word(v::imports::interlockedDecrement) = 0x102; word(v::data::data_F8C218) = makers; word(makers) = makersTable; word(makersTable + 4) = 0x103;
    stub(0x100, [=](Cpu& c) { answer(c, there ? stream : 0); }); stub(0x101, [](Cpu& c) { answer(c, 1); }); stub(0x102, [](Cpu& c) { if (arg(c, 0) == 4) { printf("FAIL counts down the users of the file at address 0\n"); fflush(stdout); _Exit(5); } answer(c, 1); }); stub(0x103, [](Cpu& c) { answer(c, block(16)); });
    stub(fn::scene::toMemory, [](Cpu& c) { answer(c, c.ecx); }); setText(v::text::NODE, "NODE"); word(root + 0x20) = 1; word(child + 0x14) = text("NODE");
    stub(fn::other::BSP_StructuredReader_CreateRoot, [=](Cpu& c) { word(arg(c, 0)) = root; }); stub(fn::nativeString::equalsCStringInsensitive, [](Cpu& c) { answer(c, 0); }); stub(fn::scene::fileReadCount, [=](Cpu& c) { answer(c, next < heights.size() ? heights[next++] : 0); if (next >= heights.size()) word(root + 0x20) = 0; });
    stub(fn::scene::fileOpenPart, [=](Cpu& c) { word(arg(c, 0)) = child; }); stub(fn::other::stricmp, [](Cpu& c) { answer(c, u32(strcasecmp(chars(arg(c, 0)), chars(arg(c, 1))))); });
    stub(fn::ocean::BSP_TerrainGrid_Resize, [](Cpu& c) { word(c.ecx) = arg(c, 0); word(c.ecx + 4) = arg(c, 1); word(c.ecx + 8) = tiles = block(4 * arg(c, 0) * arg(c, 1)); });
    const u32 name = block(8); return game::xsceneadd1b0e::TerrainHeightField_LoadTdt(pointer<game::xsceneadd1b0e::TerrainHeightField>(field), s32(name), 0, pointer<game::String>(name), 0, 0, 0, 0);
}
TEST("an island whose file of heights is missing") { CHECK(ground(false, {}) == 0); CHECK(guest_test::logged == 1); }
TEST("a tile outside of the ground") {
    CHECK(ground(true, {3, 2, 2, 1, 0, 0}) == 1); CHECK(word(tiles + 4 * 5) != 0); CHECK(word(tiles) != 0); CHECK(guest_test::logged == 0);
    for (const auto& [x, y] : {std::pair{3u, 1u}, {0u, 2u}, {500u, 0u}, {0xFFFFFFFFu, 0u}, {0x40000000u, 0u}}) { guest_test::logged = 0; ground(true, {3, 2, x, y, 1, 1}); CHECK(guest_test::logged == 1); CHECK(word(tiles + 4 * 4) != 0); }
    ground(true, {65537, 65536, 40000, 0}); CHECK(guest_test::logged == 3);
    static u32 depth; stub(fn::ocean::BSP_TerrainQuadtree_SetBounds, [](Cpu& c) { depth = arg(c, 3); });
    for (const u32 x : {2u, 500u}) { depth = 99; ground(true, {3, 2, x, 1}); CHECK(depth == 2); }       // the tree is as deep as the ground is wide, also with a bad tile at the end
}
TEST("a path without points") {
    namespace p = game::xscene7ada60e; static u32 count; stub(fn::script::pathPointCountCall, [](Cpu& c) { answer(c, count); }); const u32 path = block(0x20), list = block(4), point = block(12); word(list) = point; word(point) = bits(3);
    p::Vector4f from{}; float far = 9; count = 0; CHECK(p::Point3PtrArray_NearestPointIndex(pointer<p::Point3PtrArray>(path), &from, &far) == 0); CHECK(far == 0); count = 1; word(path + 8) = list; CHECK(p::Point3PtrArray_NearestPointIndex(pointer<p::Point3PtrArray>(path), &from, &far) == 0); CHECK(far == 3);
}
TEST("there and back on a path of one point") {
    namespace p = game::xscene7ada60e; static u32 count; const u32 cursor = block(0x20), source = block(8), table = block(0x20); word(cursor + 4) = source; word(source) = table; word(table + 12) = 0x100; stub(0x100, [](Cpu& c) { answer(c, count); }); word(cursor + 0xC) = 2;
    for (const auto& [n, wanted] : {std::pair{1, 0}, {2, 1}, {5, 1}}) { count = u32(n); word(cursor + 8) = 0; word(cursor + 0x10) = 0; CHECK(p::EntityCommand_PathCursorNextIndex(pointer<std::remove_pointer_t<decltype([]<class R, class A>(R (*)(A)) -> A { return A{}; }(&p::EntityCommand_PathCursorNextIndex))>>(cursor)) == wanted); }
}
static std::vector<double> mesh; static size_t place;                      // the "GeomMesh" part of a model file
static double number() { return place < mesh.size() ? mesh[place++] : 0; }
TEST("a collision mesh with corners and parts that are not there") {
    guest_test::lenient = true; namespace g = game::h727310; const u32 parser = block(0x40); static u32 parts, corners, triangles;
    stub(fn::other::BSP_StructuredNode_GetControlWord, [](Cpu& c) { answer(c, 6); }); const auto whole = [](Cpu& c) { answer(c, u32((long long)number())); }; stub(fn::scene::fileReadNumber, whole); stub(fn::physics::readNumber, [](Cpu& c) { word(arg(c, 0)) = u32((long long)number()); answer(c, c.ecx); }); stub(fn::scene::fileReadFloat, [](Cpu& c) { answerFloat(c, number()); });
    stub(fn::models::BSP_GeomMeshElementVector_PushBack, [=](Cpu& c) { const u32 at = word(parser + 0xC + 4); std::memcpy(chars(at), chars(arg(c, 0)), 44); word(parser + 0xC + 4) = at + 44; });
    stub(fn::effect::appendMuzzle, [](Cpu&) { ++corners; }); stub(fn::scene::fn_726670, [](Cpu& c) { ++triangles; word(c.ecx + 8) += 6; });
    static std::vector<std::pair<u32, u32>> of; stub(0x7263B0, [=](Cpu& c) { of.push_back({(c.ecx - parts) / 44, *x32::gp<u16>(arg(c, 3))}); });
    stub(fn::models::BSP_GeomMesh_BuildBoundsAndTrees, [](Cpu&) {});
    const auto read = [&](std::vector<double> t, u32 cornerCount) {        // t: part, three corners, three numbers of the corners' normals
        parts = block(2 * 44); word(parser + 0xC) = word(parser + 0x10) = parts; const u32 list = block(6 * 16); word(parser + 0x2C) = word(parser + 0x30) = list; corners = triangles = 0; of.clear(); mesh = {2, 1, 2, double(cornerCount)}; for (u32 i = 0; i < 3 * cornerCount; ++i) mesh.push_back(1);
        mesh.push_back(0); mesh.push_back(double(t.size() / 7)); mesh.insert(mesh.end(), t.begin(), t.end()); place = 0; guest_test::logged = 0; g::GeomMeshResourceParser_ParsePayload(pointer<g::GeomMeshResourceParser>(parser), pointer<g::StructuredNode>(block(8))); CHECK(triangles == t.size() / 7); CHECK(place == mesh.size()); return list;
    };
    u32 list = read({0, 0, 1, 2, 0, 0, 0, 1, 2, 1, 0, 0, 0, 0}, 3); CHECK((of == std::vector<std::pair<u32, u32>>{{0, 0}, {1, 1}})); CHECK(*x32::gp<u16>(list + 4) == 2); CHECK(*x32::gp<u16>(list + 6) == 2); CHECK(guest_test::logged == 0);
    for (const auto& bad : {std::vector<double>{2, 0, 1, 2, 0, 0, 0}, {900000, 0, 1, 2, 0, 0, 0}, {-1, 0, 1, 2, 0, 0, 0}, {0, 3, 1, 2, 0, 0, 0}, {0, 0, 65536, 2, 0, 0, 0}, {0, 0, 1, -1, 0, 0, 0}}) {
        auto t = bad; t.insert(t.end(), {1, 0, 1, 2, 0, 0, 0}); list = read(t, 3); CHECK((of == std::vector<std::pair<u32, u32>>{{1, 1}})); CHECK(word(list) == 0); CHECK(guest_test::logged == 1);
    }
    read({0, 32767, 1, 2, 0, 0, 0, 0, 32768, 1, 2, 0, 0, 0}, 40000); CHECK((of == std::vector<std::pair<u32, u32>>{{0, 0}})); CHECK(guest_test::logged == 1);
}
TEST("a unit whose class makes none") {
    guest_test::lenient = true; stub(0x100, [](Cpu& c) { answer(c, 0); }); stub(0x101, [](Cpu& c) { answer(c, 0); }); const u32 cls = block(8), table = block(0x40); word(cls) = table; word(table + 40) = 0x100; findIn(); namespace h = game::xscene4f0eb0e; setText(u32(h::kText_Type), "Type");
    stub(0x964790, [=](Cpu& c) { answer(c, cls); }); const u32 pool = block(0x40), inner = block(0x40); stub(fn::app::BSP_FrameJobPool_GetSingleton, [=](Cpu& c) { answer(c, pool); }); word(pool + 4) = inner; word(inner + 0x10) = 0x101; word(v::theGame) = block(0x3000);
    CHECK(h::SceneUnit_CreateCommandBuilding(0, 0, 0, pointer<h::ScenePropertyBag>(bag({{"Type", 0, 7}})), 0) == nullptr);
}
TEST("a hidden unit whose class makes none") {
    guest_test::lenient = true; namespace m = game::xscene46bd10e; const u32 scene = block(0x100), entry = block(0x60), node = block(0x20), kind = block(0x20), found = block(0x100); word(v::theGame) = block(0x3000); word(found + 0x14) = entry; word(node + 8) = kind; word(kind + 4) = 0x100; stub(0x100, [](Cpu& c) { answer(c, 0); });
    stub(0x468CD0, [=](Cpu& c) { word(arg(c, 0)) = c.ecx; word(arg(c, 0) + 4) = found; answer(c, arg(c, 0)); }); stub(fn::other::BSP_SceneClassMap_FindNode, [=](Cpu& c) { answer(c, node); }); stub(fn::other::BSP_SceneEntity_ShouldGenerate, [](Cpu& c) { answer(c, 1); });
    CHECK(m::SceneDatabase_CreateEntityByName(pointer<m::SceneDatabase>(scene), nullptr, chars(text("no class")), nullptr) == nullptr);
}
TEST("SpawnLight with a name that is not in the scene") {
    guest_test::lenient = true; namespace s = game::xscript945450e; word(v::data::data_F89B58) = 1; word(v::theGame) = block(0x3000); stub(fn::scriptArgs::argument, [](Cpu& c) { answer(c, arg(c, 0)); }); stub(fn::script::BSP_LuaObject_ReadVector3, [](Cpu& c) { answer(c, c.ecx); });
    const u32 lines = guest_test::logged; const u32 esp = x32::cur()->esp; x32::cur()->ecx = block(8); guest_test::rows()[u32(fn::script::lua_spawn_light)](*x32::cur()); x32::cur()->esp = esp; CHECK(guest_test::logged == int(lines) + 1);
}
TEST("an entity without a party") {
    guest_test::lenient = true; findIn(); const u32 matrix = block(0x40), empty = bag({}); word(v::theGame) = block(0x3000); guest_test::logged = 0;
    CHECK(game::call<u8>(fn::other::BSP_SceneEntity_ShouldGenerate, block(0x200), {0, 0, 0, matrix, empty, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}) == 1); CHECK(guest_test::logged == 1);
}
