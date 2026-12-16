// render_world.h - a made-up renderer, scene nodes, textures and streams for tests; what the drawing code calls is recorded.
#pragma once
#include "recorder.h"
#include "../../own/render/render_calls.h"

namespace test::rec {
using namespace game::render;

struct Kinds { u32 counted, surface, texture, vertices, indexes, renderer, node, queue; };
inline Kinds kinds;
constexpr u32 kPixelRoom = 0x1000;
struct Thing { u32 table; s32 users; u32 other[0x1C0]; };
static_assert(sizeof(Thing) == 0x708);
// users 0: one or two, after its address, so that letting go of it is sometimes the end of it. The address is the same for both versions
inline u32 thing(u32 table, s32 users = 0) {
    Thing* t = make<Thing>();
    t->table = table;
    t->users = users ? users : 1 + static_cast<s32>(addressOf(t) / sizeof(Thing) & 1);
    return addressOf(t);
}
template <class T> T* as(u32 address) { return x32::gp<T>(address); }
// an object may miss some of the things it can hold, and be the only user of others
inline void loseSome(void* object, u32 size, Random& r, int percent = 20) {
    for (u32 at = addressOf(object) & ~3u, end = at + size; at < end; at += 4) {
        u32& field = global<u32>(at);
        if (field < 0x0D000000 || field >= 0x0F000000 || (field & 3) != 0) continue;
        const u32 table = global<u32>(field);
        if (table != kinds.counted && table != kinds.surface && table != kinds.texture && table != kinds.vertices && table != kinds.indexes && table != kinds.node) continue;
        if (r.chance(percent)) field = 0;
        else global<s32>(field + 4) = 1 + r.below(2);
    }
}
template <class T> Counted<T> counted(u32 address) { return Counted<T>{{address}}; }
// places the test keeps for itself in a Thing, behind all fields of the game
inline u32& wide(u32 t) { return as<Thing>(t)->other[0x180]; }
inline u32& high(u32 t) { return as<Thing>(t)->other[0x181]; }
inline u32& bytes(u32 t) { return as<Thing>(t)->other[0x182]; }
inline u32& child(u32 t) { return as<Thing>(t)->other[0x183]; }
inline u32 makeSurface(u32 w, u32 h) { const u32 s = thing(kinds.surface); wide(s) = w; high(s) = h; return s; }
inline u32 makeTexture(u32 w, u32 h, u32 levels = 1) { const u32 t = thing(kinds.texture, 5); wide(t) = w; high(t) = h; as<Texture>(t)->levels = levels; return t; }
inline u32 makeStream(u32 count = 8, u32 room = kPixelRoom) { const u32 s = thing(kinds.vertices); high(s) = count; bytes(s) = addressOf(make(room)); return s; }
inline u32 makeIndexes(u32 room = kPixelRoom) { const u32 s = thing(kinds.indexes); bytes(s) = addressOf(make(room)); return s; }
inline u32 makeNode() {
    const u32 n = thing(kinds.node);
    Matrix& m = as<Node>(n)->world;
    m = Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {static_cast<float>(n >> 4 & 63), 20, 7}});
    return n;
}
inline Section* makeSection() {
    auto* s = as<Section>(thing(kinds.counted, 3));
    s->material.address = thing(kinds.counted);
    s->streamCount = 2;
    for (int i = 0; i < 2; ++i) s->streams[i].address = makeStream(8, 0x100);
    s->layout.address = thing(kinds.counted);
    s->primitive = 5; s->vertexCount = 77; s->primitiveCount = 75;
    return s;
}
inline u32 makeModel(int sections = 1) {
    const u32 m = makeNode();
    auto* g = as<Geometry>(thing(kinds.counted));
    setRef(as<Node>(m)->geometry, g);
    setRef(g->sections, make<Counted<Section>>(16 * 4));
    g->sectionCount = static_cast<u32>(sections);
    for (int i = 0; i < sections; ++i) setRef(g->sections[i], makeSection());
    g->streams[0].address = makeStream(8, 0x1000);
    g->indexes.address = makeIndexes();
    return m;
}
template <u32 Kinds::*KIND> void answerNew(Call& c) { c.leave(thing(kinds.*KIND)); }
inline void answerSelf(Call& c) { c.leave(c.self()); }
inline void answerMatrix(Call& c) {                                       // a matrix that belongs to the object
    float* m = reinterpret_cast<float*>(&as<Thing>(c.self())->other[0x190]);
    for (int i = 0; i < 16; ++i) m[i] = static_cast<float>((c.self() >> 4 & 15) + static_cast<u32>(i));
    c.leave(m);
}
inline void lockPicture(Call& c, int at) { auto* p = c.at<LockedPixels>(at); p->pitch = static_cast<s32>(wide(c.self()) * 4); p->pixels.address = bytes(c.self()); }
inline void makeRenderWorld(bool onlyObjects = false) {                   // once in a test program; onlyObjects: the functions of the game stay, they are the ones under test
    kinds.counted = makeTable({{0, "delete", "T"}, {1, "deleteWith", "Tw"}});
    kinds.surface = makeTable({{0, "deleteSurface", "T"}, {7, "", "", [](Call& c) { c.leave(wide(c.self())); }}, {8, "", "", [](Call& c) { c.leave(high(c.self())); }},
        {11, "lockSurface", "Txww", [](Call& c) { lockPicture(c, 1); }}, {12, "unlockSurface", "T"}, {14, "copySurface", "Twww"}});
    kinds.texture = makeTable({{0, "deleteTexture", "T"}, {12, "surfaceOf", "Tww", [](Call& c) {
            if (!child(c.self())) { const u32 s = makeSurface(wide(c.self()) >> c.word(1), high(c.self()) >> c.word(1)); bytes(s) = bytes(c.self()); child(c.self()) = s; }
            ++as<Surface>(child(c.self()))->users; c.leave(child(c.self())); }},
        {13, "lockTexture", "Twxww", [](Call& c) { lockPicture(c, 2); }}, {14, "unlockTexture", "Tw"}, {15, "", "", [](Call& c) { c.leave(wide(c.self())); }}, {16, "", "", [](Call& c) { c.leave(high(c.self())); }}});
    kinds.vertices = makeTable({{0, "deleteVertices", "T"}, {4, "lockVertices", "Twww", [](Call& c) { as<VertexStream>(c.self())->bytes.address = bytes(c.self()); c.leave(bytes(c.self())); }}, {5, "unlockVertices", "T"}, {8, "", "", [](Call& c) { c.leave(high(c.self())); }}});
    kinds.indexes = makeTable({{0, "deleteIndexes", "T"}, {3, "lockIndexes", "Twww", [](Call& c) { c.leave(bytes(c.self())); }}, {4, "unlockIndexes", "T"}});
    kinds.node = makeTable({{0, "deleteNode", "T"}, {3, "isKind", "Tw", [](Call& c) { c.leave(as<Node>(c.self())->geometry ? 1 : 0); }}, {12, "place", "Tv"}, {13, "placeMatrix", "TM"}, {14, "placeAll", "TM"}});
    kinds.queue = addressOf(keep(0x100));
    kinds.renderer = makeTable({{14, "vertexFormat", "s", [](Call& c) { c.leave(thing(kinds.counted)); as<VertexLayout>(c.result)->stride = 28; }}, {16, "layoutOf", "i", answerNew<&Kinds::counted>},
        {23, "newVertices", "www", [](Call& c) { c.leave(makeStream(c.word(1), std::max(kPixelRoom, 28 * c.word(1)))); }}, {24, "newIndexes", "www", [](Call& c) { c.leave(makeIndexes(std::max(kPixelRoom, 4 * c.word(1)))); }}, {25, "loadTexture", "sw", [](Call& c) { c.leave(makeTexture(64, 64)); as<Texture>(c.result)->users = 1; }},
        {32, "", "x", [](Call& c) { *c.at<Size>(1) = {640, 400}; c.leave(c.word(1)); }},
        {34, "newTexture", "wwwww", [](Call& c) { const u32 t = makeTexture(c.word(1), c.word(2)); as<Texture>(t)->users = 1; bytes(t) = addressOf(make(0x400)); for (u32 i = 0; i < 0x400; ++i) as<u8>(bytes(t))[i] = static_cast<u8>(i * 7); c.leave(t); }},
        {37, "newDepth", "wwwwww", [](Call& c) { c.leave(makeSurface(c.word(1), c.word(2))); }}});
    if (onlyObjects) return;
    replaceCalls({{::game::exe::fn::node::refreshWorld, "refreshWorld", "T", [](Call& c) { as<Node>(c.self())->flags |= kWorldIsFresh; }}, {::game::exe::fn::effects::endNode, "releaseNode", "T"}, {::game::exe::fn::node::putBelow, "setParent", "Tw"}, {::game::exe::fn::ship::initModel, "setScene", "Tw"},
        {::game::exe::fn::node::setVisibility, "show", "Tww"}, {::game::exe::fn::render::modelBounds, "bounds", "TV"}, {::game::exe::fn::render::modelType, "", "", [](Call& c) { c.leave(0x1234); }}, {::game::exe::fn::menu::hasGeometry, "", "", [](Call& c) { c.leave(1); }},
        {::game::exe::fn::menu::setCorners, "setStream", "Tww"}, {::game::exe::fn::menu::setNumbers, "setIndexes", "Tw"}, {::game::exe::fn::menu::appendSection, "addSection", "Tw"}, {::game::exe::fn::mesh::forgetSections, "forgetSections", "T"},
        {::game::exe::fn::render::readPosition, "readPosition", "Txw", [](Call& c) { *c.at<Vec3>(1) = {static_cast<float>(c.word(2) * 13 % 7), 1, static_cast<float>(c.word(2) * 5 % 9)}; c.leave(c.word(1)); }},
        {::game::exe::fn::render::clearStreams, "clearStreams", "T"}, {::game::exe::fn::render::setLayout, "setLayout", "Tw"}, {::game::exe::fn::render::addStream, "addStream", "Tw"}, {::game::exe::fn::menu::rebuildLayout, "rebuildLayout", "Tw"}, {::game::exe::fn::section::setMaterial, "setMaterial", "Tw"},
        {::game::exe::fn::section::take, "takeSection", "", answerNew<&Kinds::counted>}, {::game::exe::fn::render::startSection, "startSection", "T", answerSelf}, {::game::exe::fn::material::setTextureSlot, "setTexture", "Tww"}, {::game::exe::fn::render::floats4, "floats4", "TsVw"}, {::game::exe::fn::effects::vectorOfMaterial, "floats3", "Tsv"},
        {::game::exe::fn::render::matrix, "matrix", "TsM"}, {::game::exe::fn::menu::setOwner, "materialOwner", "Tww"}, {::game::exe::fn::render::effectName, "", "", [](Call& c) { c.leave(c.self()); }}, {::game::exe::fn::planes::viewOfCamera, "viewProjection", "T", answerMatrix},
        {::game::exe::fn::render::projection, "projection", "T", answerMatrix}, {::game::exe::fn::cameraInput::viewOfCamera, "view", "T", answerMatrix}, {::game::exe::fn::render::setProjection, "setProjection", "TM"}, {::game::exe::fn::render::setView, "setView", "TM"}, {::game::exe::fn::render::farCorners, "farCorners", "ww"},
        {::game::exe::fn::render::clearFlags, "clearFlags", "Tw"}, {::game::exe::fn::render::clearColour, "clearColour", "Tw"}, {::game::exe::fn::render::setViewport, "setViewport", "Tw"}, {::game::exe::fn::render::viewport, "viewport", "T", [](Call& c) { c.leave(addressOf(&as<Thing>(c.self())->other[0x1A0])); }},
        {::game::exe::fn::render::takeCamera, "takeCamera", "", answerNew<&Kinds::node>}, {::game::exe::fn::render::startCamera, "startCamera", "Ts", answerSelf}, {::game::exe::fn::render::startViewport, "startViewport", "T", [](Call& c) { as<Thing>(c.self())->table = kinds.counted; as<Thing>(c.self())->users = 1; c.leave(c.self()); }},
        {::game::exe::fn::render::viewportSize, "viewportSize", "T2"}, {::game::exe::fn::render::startTargets, "startTargets", "T", answerSelf}, {::game::exe::fn::render::colourTarget, "colourTarget", "Tww"}, {::game::exe::fn::render::depthTarget, "depthTarget", "Tw"},
        {::game::exe::fn::render::commandQueue, "", "", [](Call& c) { c.leave(kinds.queue); }}, {::game::exe::fn::render::submitScene, "submitScene", "TwwwwS"}, {::game::exe::fn::render::copyTarget, "copyTarget", "Tww"}, {::game::exe::fn::render::setTextureSize, "textureSize", "Tww"},
        {::game::exe::fn::menu::allocateNode, "takeModel", "", [](Call& c) { c.leave(makeModel()); }}, {::game::exe::fn::effects::generatedModel, "startModel", "Ts", answerSelf}, {::game::exe::fn::menu::setMesh, "giveGeometry", "Twwff"}, {::game::exe::fn::menu::allocateMesh, "takeGeometry", "", answerNew<&Kinds::counted>},
        {::game::exe::fn::menu::constructMesh, "startGeometry", "T", answerSelf}, {::game::exe::fn::menu::createMaterial, "newMaterial", "", answerNew<&Kinds::counted>}, {::game::exe::fn::menu::createSection, "newSection", "", answerNew<&Kinds::counted>},
        {::game::exe::fn::counted::end, "endCounted", "T"}, {::game::exe::fn::render::startLinked, "startLinked", "T"}, {::game::exe::fn::render::endLinked, "endLinked", "T"},
        {::game::exe::fn::cameraInput::perspective, "perspective", "ffff", [](Call& c) { for (int i = 0; i < 16; ++i) as<float>(c.self())[i] = static_cast<float>(i) + c.real(1); c.leave(c.self()); }},
        {::game::exe::fn::cameraInput::lookAt, "lookAt", "vfff", [](Call& c) { for (int i = 0; i < 16; ++i) as<float>(c.self())[i] = static_cast<float>(i) + as<float>(c.c.edx)[1]; c.leave(c.self()); }}});
}
inline void startRenderer() { global<u32>(::game::exe::var::mission::renderer) = thing(kinds.renderer); }
}  // namespace test::rec
