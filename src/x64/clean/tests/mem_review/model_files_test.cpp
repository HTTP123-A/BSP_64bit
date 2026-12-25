// model_files_test.cpp - model files (.mmod) whose numbers do not fit together: resource and parent numbers of a node (vfsa_r4_7_res.h B891A0), a detail level that begins
// below 0, a texture that is no picture (scene/mesh.cpp), a packed animation with too few matrices or an impossible number of bones (scene/models.cpp).
#include "guest_env.h"
extern "C" volatile long vfsa_diag = 0;
#include "../../../../game/core/vfs_asset/src/vfsa_r2.h"
#include "../../../../game/core/vfs_asset/src/vfsa_r4_7_res.h"
#define rows rows1
#define installed installed1
#include "../../own/shared/strings.cpp"
#undef rows
#undef installed
#include "../../own/scene/node_file.cpp"
#include "../../own/scene/models.cpp"
#define rows rows2
#define installed installed2
#define MeshItem MeshItem2
#include "../../own/scene/mesh.cpp"
#undef rows
#undef installed
#undef MeshItem
namespace vfsa { inline void crt_memcpy(GuestEnv<CallRet>&, u32 to, u32 from, u32 n) { std::memcpy(chars(to), chars(from), n); } }
namespace game::scene { Texture* loadTexture(const String& name) { return callVirtual<Texture*>(owners::renderer<Ref<Renderer>>().get(), 0, {&name, 0}); } }
namespace fn = ::game::exe::fn; template <class T> static T* pointer(u32 a) { return x32::gp<T>(a); }
static std::vector<double> numbers; static size_t place;                   // the file: numbers one after the other
static game::NodeFile* file(std::vector<double> n) {
    numbers = std::move(n); place = 0; const auto next = [] { return place < numbers.size() ? numbers[place++] : 0; };
    stub(fn::scene::fileHasMore, [](Cpu& c) { answer(c, place < numbers.size()); }); stub(fn::scene::fileReadNumber, [=](Cpu& c) { answer(c, u32(s32(next()))); }); stub(fn::scene::fileReadCount, [=](Cpu& c) { answer(c, u32(s32(next()))); });
    stub(fn::scene::fileReadFloat, [=](Cpu& c) { answerFloat(c, next()); }); stub(fn::scene::fileReadText, [](Cpu& c) { pointer<game::String>(arg(c, 0))->assign("walk"); answer(c, arg(c, 0)); });
    return pointer<game::NodeFile>(block(8));
}
TEST("a node names resources and parents that the file has not") {
    const u32 resource = block(0x44), nodes = block(16); word(resource + 0x14) = 3; word(resource + 0x1C) = nodes; word(resource + 0x20) = 4; std::vector<u32> list;
    const auto node = [&](u32 i, s32 parent, std::vector<s32> items) { const u32 n = block(0x84), l = block(u32(items.size()) * 4 + 4); word(nodes + 4 * i) = n; word(n) = u32(parent); word(n + 0x4C) = l; word(n + 0x50) = u32(items.size()); for (size_t k = 0; k < items.size(); ++k) word(l + 4 * u32(k)) = u32(items[k]); return n; };
    const u32 a = node(0, -1, {0, 1}), b = node(1, 0, {2, 3, -1, 1}), d = node(2, 900, {}), f = node(3, 3, {100000}); GuestEnv<vfsa::CallRet> e; vfsa::w7::leave_out_missing_items(e, resource);
    CHECK(word(a + 0x50) == 2); CHECK(word(b + 0x50) == 2); CHECK(word(word(b + 0x4C)) == 2); CHECK(word(word(b + 0x4C) + 4) == 1); CHECK(word(f + 0x50) == 0); CHECK(word(b) == 0); CHECK(word(d) == 0xFFFFFFFFu); CHECK(word(f) == 0xFFFFFFFFu); CHECK(guest_test::logged == 5);
}
TEST("a detail level that begins below 0") {
    auto* mesh = pointer<game::Mesh>(block(0x100)); game::readLevels(mesh, file({2, 0, 0.5, -3, 4, 0.5, 1, 5, 6})); const auto all = game::levelsOf(mesh); CHECK(all.size() == 2); CHECK(all[0].firstSection == 0); CHECK(all[0].lastSection == 4); CHECK(all[1].firstSection == 5);
}
static u32 pictures; static std::vector<std::string> loaded;
TEST("a texture that is no picture") {
    guest_test::lenient = true; pictures = block(16); word(pictures + 4) = 2; const u32 renderer = block(4), table = block(0x400); word(renderer) = table; owners::renderer<u32>() = renderer; for (u32 i = 0; i < 0x100; ++i) word(table + 4 * i) = 0x100;
    stub(0x100, [](Cpu& c) { loaded.push_back(pointer<game::String>(arg(c, 0))->text()); answer(c, loaded.back() == "error.tga" ? pictures : 0); }); stub(fn::material::setTextureSlot, [](Cpu& c) { CHECK(arg(c, 1) == pictures); });
    game::readTexture(nullptr, pointer<game::CountedObject>(block(0x100)), file({0})); CHECK((loaded == std::vector<std::string>{"walk", "error.tga"})); CHECK(word(pictures + 4) == 1);
    pictures = 0; game::readTexture(nullptr, pointer<game::CountedObject>(block(0x100)), file({}));   // error.tga is not there either
}
static std::vector<double> movement(int matrices, int said) { std::vector<double> m{1.5, double(said)}; for (int i = 0; i < 12 * matrices; ++i) m.push_back(1); return m; }
TEST("a packed animation that is cut") {
    for (const auto [bones, matrices, said, wantedBones, wantedMatrices] : {std::array{4, 8, 8, 4, 8}, {4, 3, 8, 4, 4}, {4, 7, 7, 4, 4}, {0, 5, 5, 1, 5}, {-6, 0, 0, 1, 1}, {4000, 200, 200, 85, 170}}) {
        auto* item = pointer<game::PackedItem>(block(sizeof(game::PackedItem))); std::vector<double> n{double(bones)}; for (const double d : movement(matrices, said)) n.push_back(d);
        game::readPacked(item, file(n)); CHECK(item->number == u32(wantedBones)); CHECK(item->movements.count == 1); CHECK(item->movements[0].frames.count == wantedMatrices);
    }
}
TEST("a model file that is not there") {
    guest_test::lenient = true; namespace fs = fn::files; const u32 manager = block(0x40), head = block(0x20), factory = block(4), table = block(0x40), files = block(4), clock = block(4), resource = block(0x44), item = block(0x84), name = block(8); static u32 added, read; added = read = 0;
    word(manager + 0x18) = head; stub(fn::scene::loadedFind, [=](Cpu& c) { word(arg(c, 0)) = manager + 0x14; word(arg(c, 0) + 4) = head; }); word(::game::exe::var::data::data_109CEFC) = clock; word(::game::exe::var::mission::fileSystem) = files; for (const u32 o : {factory, clock}) word(o) = table;
    const u32 filesTable = block(16); word(files) = filesTable; word(filesTable + 4) = 0x101; stub(0x101, [](Cpu& c) { answer(c, 0); }); word(table + 4) = 0x100; stub(0x100, [=](Cpu& c) { answer(c, c.ecx == factory ? resource : 0); });
    stub(fn::scene::takeHierarchyItem, [=](Cpu& c) { CHECK(c.ecx == 0x84); std::memset(chars(item), 0x55, 0x84); answer(c, item); }); stub(0xB87AE0, [=](Cpu& c) { CHECK(c.ecx == resource); CHECK(arg(c, 0) == item); ++added; }); stub(fs::BSP_ResourceManager_DispatchRoot, [](Cpu&) { ++read; });
    stub(fn::scene::ResourceCachePair_ConstructFromOwnedName, [=](Cpu& c) { word(c.ecx + 8) = resource; answer(c, c.ecx); });
    pointer<game::String>(name)->construct("models/trees/Tree01.mmod"); GuestEnv<vfsa::CallRet> e; CHECK(vfsa::w7::resman_load_and_cache_b80720(e, manager, name, factory) == resource); CHECK(added == 1); CHECK(read == 0); CHECK(guest_test::lastLog.find("Tree01") != std::string::npos);
    CHECK(s32(word(item)) == -1); CHECK(word(item + 4) == 0); CHECK(word(item + 8) == 0); CHECK(word(item + 0x50) == 0); for (u32 i = 0; i < 16; ++i) CHECK(word(item + 0xC + 4 * i) == (i % 5 ? 0 : 0x3F800000u));
}
