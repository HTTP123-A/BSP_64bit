// model_draw_test.cpp - model files with more bones than the graphics card has registers, a bone or a texture place that is not there, and pictures of a
// sprite that run backwards (hot_draw.cpp, scene/resources.cpp, render/geometry.cpp, effects/sprite_jobs.h).
// flags: clean/own/render/vertices.cpp
#include "guest_test.h"
#include "../../own/hot_draw.cpp"
#include "../../own/effects/sprite_jobs.h"
#include "../../own/shared/strings.cpp"
#define rows rows2
#define installed installed2
#define VertexStream FileStream
#include "../../own/scene/resources.cpp"
#undef VertexStream
#undef rows
#undef installed
#define rows rows3
#define installed installed3
#include "../../own/render/geometry.cpp"
#undef rows
#undef installed
namespace fn = ::game::exe::fn; template <class T> static T* at(u32 a) { return x32::gp<T>(a); }
TEST("more bones than registers") {
    for (const u32 first : {0u, 20u, 200u, 254u}) for (const s32 count : {3, 85, 200}) {
        const u32 registers = take(4 + 256 * 16), map = block(sizeof(RegisterMap)), model = block(0x200), nodes = block(4 * 200), skin = block(0x60 * 200), node = block(0x174); at<Node>(node)->flags = hot::kWorldReady | hot::kInverseReady; at<Node>(model)->flags = hot::kWorldReady | hot::kInverseReady;
        for (int i = 0; i < 200; ++i) word(nodes + 4 * i) = word(skin + 0x60 * i) = node; for (int i = 0; i < 4; ++i) at<Node>(node)->world.row[i][i] = 1; auto* registerMap = at<RegisterMap>(map); auto* m = at<Model>(model); m->boneCount = count;
        const u32 pass = block(sizeof(MaterialPass)), entry = block(0x100); Draw d{*x32::cur(), *at<MaterialPass>(pass), *at<DrawEntry>(entry), Constants(registers), Constants(registers), *registerMap, *registerMap, *m};
        registerMap->skin = 0xFF; registerMap->bones = u8(first); m->bones = nodes; setBones(d); if (first < 254) CHECK(*at<float>(registers + 4 + 16 * first) == 1); registerMap->bones = 0xFF; registerMap->skin = u8(first); m->bones = skin; setSkin(d);
        const u32 animator = block(0x40), skeleton = block(16), table = block(0x40), frame = block(48 * 200); word(animator) = table; word(table + 12) = 0x100; stub(0x100, [](Cpu& c) { answer(c, 1); }); word(animator + 0x34) = skeleton; word(skeleton + 8) = u32(count); word(model + 0x130) = animator; m->skin.address = frame; setSkin(d);
    }
}
TEST("a model with a bone that is not there") {
    const u32 registers = take(4 + 256 * 16), map = block(sizeof(RegisterMap)), model = block(0x200), nodes = block(8), node = block(0x174); at<Node>(node)->flags = at<Node>(model)->flags = hot::kWorldReady | hot::kInverseReady; at<Node>(node)->world.row[0][0] = 1; at<Node>(model)->world.row[0][0] = 5;
    auto* registerMap = at<RegisterMap>(map); auto* m = at<Model>(model); m->boneCount = 2; m->bones = nodes; word(nodes + 4) = node; registerMap->bones = 20; const u32 pass = block(sizeof(MaterialPass)), entry = block(0x100); Draw d{*x32::cur(), *at<MaterialPass>(pass), *at<DrawEntry>(entry), Constants(registers), Constants(registers), *registerMap, *registerMap, *m};
    setBones(d); CHECK(*at<float>(registers + 4 + 16 * 20) == 5); CHECK(*at<float>(registers + 4 + 16 * 23) == 1);
}
TEST("a bone that the file has not") {
    using namespace game; guest_test::lenient = true; std::vector<u32> bones; const u32 node = block(0x174), model = block(0x200), table = block(0x40), name = block(8); at<String>(name)->assign("mast"); word(node) = word(model) = table; word(table + 12) = 0x100; stub(0x100, [=](Cpu& c) { answer(c, c.ecx == model); });
    stub(fn::node::nameOf, [=](Cpu& c) { answer(c, name); }); stub(fn::scene::setBone, [&](Cpu& c) { bones.push_back(arg(c, 1)); }); const u32 list = block(4); word(list) = node; auto* instance = at<ResourceInstance>(block(sizeof(ResourceInstance))); word(addressOf(&instance->nodes)) = list; 
    for (u32 i = 0; i < 16; i += 4) if (addressOf(&instance->nodes.first) == addressOf(&instance->nodes) + i) { word(addressOf(&instance->nodes) + i) = list; word(addressOf(&instance->nodes) + i + 4) = list + 4; }
    const u32 names = block(16); auto* all = at<Array<NamePart>>(block(sizeof(Array<NamePart>))); setRef(all->items, at<NamePart>(names)); all->count = all->capacity = 2; (*all)[0].name.assign("mast"); (*all)[1].name.assign("msat"); giveBones(*instance, at<void>(model), *all);
    CHECK((bones == std::vector<u32>{node, 0})); CHECK(guest_test::logged == 1);
}
static std::vector<s32> asked;
TEST("a vertex that names a bone the mesh has not") {
    using namespace game; const u32 stream = block(0x54), table = block(0x40), vertices = block(16 * 6), node = block(0x174), nodeTable = block(0x60); word(stream) = table; word(node) = nodeTable; for (u32 i = 0; i < 16; ++i) word(table + 4 * i) = 0x200 + i; word(nodeTable + 4 * 19) = 0x300;
    const float numbers[6] = {0, 2, 3, -1, 1e20f, NAN}; for (int i = 0; i < 6; ++i) *at<float>(vertices + 16 * i + 12) = numbers[i]; at<FileStream>(stream)->stride = 16; word(stream + 8) = vertices;   // the points are read from the bytes of the stream (vertices.cpp positionsOf)
    stub(0x209, [](Cpu& c) { answer(c, 1); }); stub(0x204, [=](Cpu& c) { answer(c, vertices); }); stub(0x205, [](Cpu&) {}); stub(0x208, [](Cpu& c) { answer(c, 6); }); stub(0x300, [](Cpu&) {});
    stub(fn::render::has, [](Cpu& c) { answer(c, 1); }); stub(fn::render::offsetOf, [](Cpu& c) { answer(c, 12); }); stub(fn::scene::bone, [=](Cpu& c) { asked.push_back(s32(arg(c, 0))); answer(c, node); });
    includeStream(at<void>(block(0x200)), at<FileStream>(stream), 3); CHECK((asked == std::vector<s32>{0, 2})); CHECK(guest_test::logged == 1);
}
TEST("a texture place") {
    const u32 material = block(0x10E), texture = block(16); word(texture + 4) = 1; auto* m = at<game::render::MaterialFields>(material); for (const u32 i : {8u, 9u, 10u, 0x8000u, 0xFFFFFFFFu}) game::call(0xB189F0, m, {i, texture}); CHECK(m->textureCount == 9); CHECK(word(material + 0x30) == texture); CHECK(word(material + 0x38) == 0); CHECK(word(texture + 4) == 2);
}
TEST("a series of pictures that runs backwards") {
    auto* kind = at<hot::sprite::SpriteKind>(block(sizeof(hot::sprite::SpriteKind))); const u32 pictures = block(28 * 4); word(addressOf(&kind->pictures)) = pictures; kind->firstPicture = 1; kind->lastPicture = 3; kind->picturesRepeat = 1;
    for (float number = -9; number < 9; number += 0.5f) { const u32 p = addressOf(&hot::sprite::pictureAt(*kind, number)); CHECK(p >= pictures && p < pictures + 28 * 4); }
}
