// lights.cpp - lights of a scene: their colours, which models a point light reaches, and the light that comes from everywhere.
#include "render_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
namespace {

struct Light {                                                            // also a Node
    u32 table; u8 a[0x174 - 4]; Counted<CountedObject> shadows; Array<Ref<CountedObject>> scenes;
    Vec4 diffuse, specular, baseDiffuse;                                  // the first two: the base times the strength
    u8 b[0x1C4 - 0x1B4]; Vec4 baseSpecular; float hardness, diffuseStrength, specularStrength;
};
AT(Light, shadows, 0x174); AT(Light, diffuse, 0x184); AT(Light, baseDiffuse, 0x1A4); AT(Light, baseSpecular, 0x1C4); AT(Light, specularStrength, 0x1DC);
struct PointLight : Light { Array<Ref<Node>> reached; };
AT(PointLight, reached, 0x1E0);
struct LitNode { u8 a[0x3C]; Ref<LitNode> next; u8 b[0x164 - 0x40]; Array<Ref<PointLight>> lights; };
AT(LitNode, lights, 0x164);
struct LitScene;
struct Ambient : CountedObject { Array<Ref<LitScene>> scenes; u32 unknown14; Vec4 colour, thirdColour, faces[6]; };
AT(Ambient, colour, 0x18); AT(Ambient, faces, 0x38);
struct LitScene { u8 a[0xC]; Ref<LitNode> firstNode; Counted<Ambient> ambient; u8 lights[1]; };
AT(LitScene, lights, 0x14);

Vec4 scaled(const Vec4& c, float by) { return {c.x * by, c.y * by, c.z * by, c.w * by}; }
template <u32 PLACE> u32 wordAt() { return global<u32>(PLACE); }
template <u32 FIRST, u32 END> bool isType(u32 type) {                     // the list of a type: itself and all it is made from
    for (u32 at = FIRST; at != END; at += 4) if (global<u32>(at) == type) return true;
    return false;
}

// ---- colours
void setDiffuseStrength(Light* self, float strength) { self->diffuseStrength = strength; self->diffuse = scaled(self->baseDiffuse, strength); }
void setSpecularStrength(Light* self, float strength) { self->specularStrength = strength; self->specular = scaled(self->baseSpecular, strength); }
void setBaseDiffuse(Light* self, const Vec4* colour) { self->baseDiffuse = *colour; self->diffuse = scaled(*colour, self->diffuseStrength); }
u32 shadowsOf(Light* self) { return self->shadows.address; }
Vec3* directionFromAngles(Vec3* out, float height, float round) {
    *out = {std::sin(round) * std::cos(height), std::sin(height), std::cos(round) * std::cos(height)};
    return out;
}
Vec4* ambientColour(Ambient* self) { return &self->colour; }
Vec4* ambientFace(Ambient* self, s32 face) { return &self->faces[face]; }
void setAmbientColour(Ambient* self, const Vec4* colour) { self->colour = *colour; }
void setThirdColour(Ambient* self, const Vec4* colour) { self->thirdColour = *colour; }
void setAmbientFace(Ambient* self, const Vec4* colour, s32 face) { self->faces[face] = *colour; }

// ---- who knows whom: light <-> models it reaches, ambient light <-> scenes
template <class T> void add(Array<Ref<T>>& all, T* one) { all.append({addressOf(one)}); }
template <class T> void forget(Array<Ref<T>>& all, const T* one) {
    for (const Ref<T>& item : all) if (item.get() == one) return all.removeUnordered(static_cast<s32>(&item - all.begin()));    // B7B620: a loop over the addresses
}
void addReached(PointLight* self, Node* model) { add(self->reached, model); }
void forgetReached(PointLight* self, Node* model) { forget(self->reached, model); }
void addLight(LitNode* self, PointLight* light) {
    add(self->lights, light);
    addReached(light, reinterpret_cast<Node*>(self));
}
void forgetLight(LitNode* self, PointLight* light) { forget(self->lights, light); }
void forgetAllReached(PointLight* self) {
    for (const Ref<Node>& model : self->reached) forgetLight(reinterpret_cast<LitNode*>(model.get()), self);
    self->reached.count = 0;
}
void reachNodes(LitScene* self, PointLight* light) {                      // every node near enough learns of the light
    for (LitNode* node = self->firstNode.get(); node; node = node->next.get()) call(::game::exe::fn::render::reach, node, {light});
}
void reachNodesOnce(PointLight* self, LitScene* scene) { if (self->reached.isEmpty()) reachNodes(scene, self); }
void addScene(Ambient* self, LitScene* scene) { add(self->scenes, scene); }
void forgetScene(Ambient* self, LitScene* scene) { forget(self->scenes, scene); }
void setAmbient(LitScene* self, Ambient* light) {
    if (self->ambient) forgetScene(self->ambient.get(), self);
    self->ambient.set(light);
    if (light) addScene(light, self);
}
template <u32 CHANGE> void changeLightList(LitScene* self, Node* node, bool hasResult) {
    constexpr int kIsKind = 3;
    if (!(callVirtual(node, kIsKind, {global<u32>(::game::exe::var::render::lightType)}) & 0xFF)) return;
    u32 result[3];                                                        // insertUnique returns pair<iterator (2 words), bool>: 12 bytes (it writes the bool at +8; [2] was 4 short, memguard ASan 24.12)
    if (hasResult) call(CHANGE, self->lights, {result, &node}); else call(CHANGE, self->lights, {&node});
}
void enlistLight(LitScene* self, Node* node) { changeLightList<::game::exe::fn::sceneRegistry::insertUnique>(self, node, true); }
void delistLight(LitScene* self, Node* node) { changeLightList<::game::exe::fn::sceneRegistry::eraseKey>(self, node, false); }

// ---- life
Light* constructLight(Light* self, const String* name) {
    const Vec4 white{1, 1, 1, 1};
    call(::game::exe::fn::node::construct, self, {name});
    self->table = ::game::exe::vtable::Lights;
    self->shadows.address = 0;
    self->scenes = {};
    self->diffuse = self->baseDiffuse = white;
    self->baseSpecular = {0, 0, 0, 1};
    self->hardness = 64;
    self->diffuseStrength = 1;
    return self;
}
Node* asNode(Light* light) { return reinterpret_cast<Node*>(light); }
LitScene* asScene(const Ref<CountedObject>& scene) { return reinterpret_cast<LitScene*>(scene.get()); }
void destructLight(Light* self) {
    self->table = ::game::exe::vtable::Lights;
    while (self->scenes.count > 0) {
        const Ref<CountedObject> last = self->scenes[self->scenes.count - 1];
        delistLight(asScene(last), asNode(self));
        letGo(last.get());
        --self->scenes.count;
    }
    self->shadows.set(nullptr);
    self->scenes.destroy();
    call(::game::exe::fn::render::endNode, self);
}
template <int SLOT> void tellChildren(Light* self, CountedObject* scene, bool isForChildren) {
    if (!isForChildren) return;
    for (Node* child = asNode(self)->firstChild.get(); child; child = child->next.get()) callVirtual(child, SLOT, {scene, 1});
}
s32 placeIn(const Array<Ref<CountedObject>>& all, const CountedObject* one) {
    for (s32 i = 0; i < all.count; ++i) if (all[i].get() == one) return i;
    return -1;
}
void enterScene(Light* self, CountedObject* scene, bool isForChildren) {
    constexpr int kEnter = 20;
    if (placeIn(self->scenes, scene) < 0) {
        add(self->scenes, scene);
        enlistLight(reinterpret_cast<LitScene*>(scene), asNode(self));
        ++scene->users;
    }
    tellChildren<kEnter>(self, scene, isForChildren);
}
void leaveScene(Light* self, CountedObject* scene, bool isForChildren) {
    constexpr int kLeave = 21;
    if (const s32 i = placeIn(self->scenes, scene); i >= 0) {
        self->scenes.removeUnordered(i);
        delistLight(reinterpret_cast<LitScene*>(scene), asNode(self));
        letGo(scene);
    }
    tellChildren<kLeave>(self, scene, isForChildren);
}
Light* constructSun(Light* self, const String* name) {
    constructLight(self, name);
    self->table = ::game::exe::vtable::DirectLight;
    return self;
}
PointLight* constructPoint(PointLight* self, const String* name) {
    constructLight(self, name);
    self->table = ::game::exe::vtable::RenderPoint;
    self->reached = {};
    return self;
}
void destructPoint(PointLight* self) {
    self->table = ::game::exe::vtable::RenderPoint;
    forgetAllReached(self);
    self->reached.destroy();
    call(::game::exe::fn::render::endLight, self);
}
void destructAmbient(Ambient* self) {
    self->scenes.destroy();
    self->table = ::game::exe::vtable::CountedObject;
    call(::game::exe::fn::counted::end, self);
}

x32::Rep rows[] = {
    {0xB7AA00, "render_lights", "ambientType", GAME_STDCALL(wordAt<::game::exe::var::render::ambientType>)},
    {0xB7AA10, "render_lights", "ambientName", GAME_STDCALL(wordAt<::game::exe::var::render::ambientName>)},
    {0xB7AA70, "render_lights", "lightType", GAME_STDCALL(wordAt<::game::exe::var::render::lightType>)},
    {0xB7AAA0, "render_lights", "lightName", GAME_STDCALL(wordAt<::game::exe::var::render::lightName>)},
    {0xB7AAE0, "render_lights", "sunType", GAME_STDCALL(wordAt<::game::exe::var::render::sunType>)},
    {0xB7AB10, "render_lights", "sunName", GAME_STDCALL(wordAt<::game::exe::var::render::sunName>)},
    {0xB7AB40, "render_lights", "pointType", GAME_STDCALL(wordAt<::game::exe::var::render::pointType>)},
    {0xB7AB50, "render_lights", "pointName", GAME_STDCALL(wordAt<::game::exe::var::render::pointName>)},
    {0xB8F9C0, "render_lights", "roomName", GAME_STDCALL(wordAt<::game::exe::var::render::ambientNameOfRoom>)},
    {0xB7C420, "render_lights", "isAmbient", GAME_STDCALL((isType<::game::exe::var::render::ambientType, ::game::exe::var::render::ambientName>))},
    {0xB7C580, "render_lights", "isLight", GAME_STDCALL((isType<::game::exe::var::render::lightType, ::game::exe::var::render::lightName>))},
    {0xB7C6D0, "render_lights", "isSun", GAME_STDCALL((isType<::game::exe::var::render::sunType, ::game::exe::var::render::sunName>))},
    {0xB7C740, "render_lights", "isPoint", GAME_STDCALL((isType<::game::exe::var::render::pointType, ::game::exe::var::render::pointName>))},
    {0xB7AF90, "render_lights", "setDiffuseStrength", GAME_MEMBER(setDiffuseStrength)},
    {0xB7B010, "render_lights", "setSpecularStrength", GAME_MEMBER(setSpecularStrength)},
    {0x4B62E0, "render_lights", "setBaseDiffuse", GAME_MEMBER(setBaseDiffuse)},
    {0xB7AAB0, "render_lights", "shadowsOf", GAME_MEMBER(shadowsOf)},
    {0x4B4D80, "render_lights", "directionFromAngles", GAME_MEMBER(directionFromAngles)},
    {0xB7AA20, "render_lights", "ambientColour", GAME_MEMBER(ambientColour)},
    {0xB7AA40, "render_lights", "ambientFace", GAME_MEMBER(ambientFace)},
    {0xB7AF20, "render_lights", "setAmbientColour", GAME_MEMBER(setAmbientColour)},
    {0xB7AF40, "render_lights", "setThirdColour", GAME_MEMBER(setThirdColour)},
    {0xB7AF60, "render_lights", "setAmbientFace", GAME_MEMBER(setAmbientFace)},
    {0xB7BE40, "render_lights", "addReached", GAME_MEMBER(addReached)},
    {0xB7C1A0, "render_lights", "forgetReached", GAME_MEMBER(forgetReached)},
    {0xB6EED0, "render_lights", "addLight", GAME_MEMBER(addLight)},
    {0xB6F3C0, "render_lights", "forgetLight", GAME_MEMBER(forgetLight)},
    {0xB7C160, "render_lights", "forgetAllReached", GAME_MEMBER(forgetAllReached)},
    {0xB72140, "render_lights", "reachNodes", GAME_MEMBER(reachNodes)},
    {0xB7B090, "render_lights", "reachNodesOnce", GAME_MEMBER(reachNodesOnce)},
    {0xB7BF90, "render_lights", "addScene", GAME_MEMBER(addScene)},
    {0xB7BD50, "render_lights", "forgetScene", GAME_MEMBER(forgetScene)},
    {0xB825D0, "render_lights", "setAmbient", GAME_MEMBER(setAmbient)},
    {0xB83D50, "render_lights", "enlistLight", GAME_MEMBER(enlistLight)},
    {0xB83EC0, "render_lights", "delistLight", GAME_MEMBER(delistLight)},
    {0xB7C4C0, "render_lights", "constructLight", GAME_MEMBER(constructLight)},
    {0xB7C5B0, "render_lights", "destructLight", GAME_MEMBER(destructLight)},
    {0xB7C020, "render_lights", "enterScene", GAME_MEMBER(enterScene)},
    {0xB7BD60, "render_lights", "leaveScene", GAME_MEMBER(leaveScene)},
    {0xB7C6B0, "render_lights", "constructSun", GAME_MEMBER(constructSun)},
    {0xB7C710, "render_lights", "constructPoint", GAME_MEMBER(constructPoint)},
    {0xB7C770, "render_lights", "destructPoint", GAME_MEMBER(destructPoint)},
    {0xB7C450, "render_lights", "destructAmbient", GAME_MEMBER(destructAmbient)},
};
extern "C" const x32::Fn k3a_004B4D80 = GAME_MEMBER(directionFromAngles); extern "C" void k3_004B4D80(x32::Cpu& c) { k3a_004B4D80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B62E0 = GAME_MEMBER(setBaseDiffuse); extern "C" void k3_004B62E0(x32::Cpu& c) { k3a_004B62E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7AAB0 = GAME_MEMBER(shadowsOf); extern "C" void k3_00B7AAB0(x32::Cpu& c) { k3a_00B7AAB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7AF90 = GAME_MEMBER(setDiffuseStrength); extern "C" void k3_00B7AF90(x32::Cpu& c) { k3a_00B7AF90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7C6B0 = GAME_MEMBER(constructSun); extern "C" void k3_00B7C6B0(x32::Cpu& c) { k3a_00B7C6B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B825D0 = GAME_MEMBER(setAmbient); extern "C" void k3_00B825D0(x32::Cpu& c) { k3a_00B825D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7AA20 = GAME_MEMBER(ambientColour); extern "C" void k3_00B7AA20(x32::Cpu& c) { k3a_00B7AA20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7AA40 = GAME_MEMBER(ambientFace); extern "C" void k3_00B7AA40(x32::Cpu& c) { k3a_00B7AA40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7AF20 = GAME_MEMBER(setAmbientColour); extern "C" void k3_00B7AF20(x32::Cpu& c) { k3a_00B7AF20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7AF40 = GAME_MEMBER(setThirdColour); extern "C" void k3_00B7AF40(x32::Cpu& c) { k3a_00B7AF40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7AF60 = GAME_MEMBER(setAmbientFace); extern "C" void k3_00B7AF60(x32::Cpu& c) { k3a_00B7AF60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7B010 = GAME_MEMBER(setSpecularStrength); extern "C" void k3_00B7B010(x32::Cpu& c) { k3a_00B7B010(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
extern "C" const x32::Fn k3a_00B7AAE0 = &x32::FnT<decltype(&::game::render::wordAt<17367452>)>::adapt<x32::CC_STDCALL, &::game::render::wordAt<17367452>>; extern "C" void k3_00B7AAE0(x32::Cpu& c) { k3a_00B7AAE0(c); }   // K3 direct target (batch 6: adapter of this module)
