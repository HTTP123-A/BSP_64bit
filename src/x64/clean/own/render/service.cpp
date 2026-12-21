// service.cpp - the render service: numbers that other parts of the game leave there for the next picture, the queue of scenes to draw,
// and what vertices are made of.
#include "../shared/owners.h"
#include "render_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
namespace {
// ---- numbers for the next picture
struct Hdr { float numbers[9]; u8 isOn, a[3]; float last; };
struct Service {
    u8 a[0x30]; Ref<void> distortion; u8 b[0x84 - 0x34]; Hdr hdr; u8 c[0x1C0 - 0xB0]; u32 watched; u8 d[0x1D4 - 0x1C4]; u32 targets; u32 systemMatrix;
    u8 e[0x21B - 0x1DC]; u8 hasSightBlur, usesSmallPicture, e2[0x224 - 0x21D]; float blackBars; u8 f[0x230 - 0x228];
    float motionBlur[2], fadeFrom, fadeSpeed, fadeTime, fadeMore[3], sightBlurA, sightBlurB;
    u8 g[0x66C - 0x258]; Counted<Texture> remaps[4];
};
AT(Service, hdr, 0x84); AT(Service, watched, 0x1C0); AT(Service, targets, 0x1D4); AT(Service, systemMatrix, 0x1D8); AT(Service, hasSightBlur, 0x21B); AT(Service, blackBars, 0x224); AT(Service, motionBlur, 0x230);
AT(Service, sightBlurA, 0x250); AT(Service, remaps, 0x66C);
Hdr* hdrOf(Service* self) { return &self->hdr; }
void setHdr(Service* self, const Hdr* hdr) {
    std::copy(std::begin(hdr->numbers), std::end(hdr->numbers), self->hdr.numbers);
    self->hdr.isOn = hdr->isOn;
    self->hdr.last = hdr->last;
}
u32* systemMatrixOf(Service* self) { return &self->systemMatrix; }
u32 targetsOf(Service* self) { return self->targets; }
void setSightBlur(Service* self, float a, float b) {
    constexpr double kLeast = 0.0001;
    self->sightBlurA = a;
    self->sightBlurB = b;
    self->hasSightBlur = !(b < kLeast);
}
void setFade(Service* self, float from, float to, float time, float a, float b, float c) {
    self->fadeFrom = from;
    self->fadeTime = time;
    self->fadeSpeed = time > 0 ? (to - from) / time : 1;
    self->fadeMore[0] = a; self->fadeMore[1] = b; self->fadeMore[2] = c;
}
void getFade(Service* self, float* from, float* to, float* time) {
    *from = self->fadeFrom;
    *time = self->fadeTime;
    *to = self->fadeSpeed * self->fadeTime + self->fadeFrom;
}
void setMotionBlur(Service* self, const float* numbers) { std::memcpy(self->motionBlur, numbers, 8 * sizeof(float)); }
void setBlackBars(Service* self, float height) { self->blackBars = height; }
void setSmallPicture(Service* self, bool isOn) { self->usesSmallPicture = isOn; }
template <int I> void setRemap(Service* self, const String* name) {
    constexpr int kLoadTexture = 25;
    self->remaps[I].set(nullptr);
    self->remaps[I].address = callVirtual(owners::renderer<Ref<Renderer>>().get(), kLoadTexture, {name, 0});
}
void addDistortion(Service* self, u32 object, u32 more) { if (self->distortion) call(::game::exe::fn::render::add, self->distortion, {object, more}); }
void forgetDistortion(Service* self) { if (self->distortion) call(::game::exe::fn::render::forget, self->distortion); }
void releaseDistortion(Service* self) { if (self->distortion) call(::game::exe::fn::render::release, self->distortion); }
void setWatched(Service* self, u32 watched) { self->watched = watched; forgetDistortion(self); }
struct Distortion { u8 a[0x3C]; Ref<Scene> scene; u8 b[0x250 - 0x40]; u8 isOld; };
void emptyScene(Distortion* self) {                                       // a node that leaves its scene takes itself out of the list
    constexpr u32 kFirstNode = 0xC;
    self->isOld = 1;
    const Ref<Node>& first = global<Ref<Node>>(self->scene.address + kFirstNode);
    while (first) call(::game::exe::fn::ship::initModel, first, {0});
}

struct Grass { u8 a[0x44]; Array<Ref<Node>> shadowNodes; };
void clearShadowNodes(Grass* self) {
    for (Ref<Node>& node : self->shadowNodes) releaseNode(node);
    self->shadowNodes.count = 0;
}

// ---- the queue of scenes to draw
struct Label { u32 words[3]; };
struct Command { u32 table; u8 a[0x18]; Label label; };
struct SortRule { u8 isSorted, a[3]; u32 unknown4; };
struct Queue { u32 table; SortRule rules[2]; Array<Ref<Command>> commands; s32 mode; };
AT(Queue, commands, 0x14); AT(Queue, mode, 0x20);
enum QueueMode : s32 { kOff = 0, kSecondThread = 2 };
namespace slot { constexpr int kBeginFrame = 3, kEndFrame = 5, kStartThread = 70, kStopThread = 71; }
void howToSort(Queue* self, s32 kind, u8* isSorted, u32* unknown) { *isSorted = self->rules[kind].isSorted; *unknown = self->rules[kind].unknown4; }
void setLabel(Command* self, const Label* label) { self->label = *label; }
void setLastLabel(Queue* self, const Label* label) { setLabel(self->commands[self->commands.count - 1].get(), label); }
s32 modeOf(Queue* self) { return self->mode; }
void setMode(Queue* self, s32 mode) {
    if (self->mode == kSecondThread && mode == kOff) callVirtual(owners::renderer<Ref<Renderer>>().get(), slot::kStopThread);
    self->mode = mode;
}
u32 startThread(u32 work, u32 context, u32 priority) { return callVirtual(owners::renderer<Ref<Renderer>>().get(), slot::kStartThread, {work, context, priority}); }   // ? order and meaning of the last two
u32 resetMode(Queue* self) {
    setMode(self, kOff);
    callVirtual(owners::renderer<Ref<Renderer>>().get(), slot::kBeginFrame);
    return callVirtual(owners::renderer<Ref<Renderer>>().get(), slot::kEndFrame);
}
void drawLast(Queue* self) {
    Array<Ref<Command>>& all = self->commands;
    if (all.count == 0) return;
    callVirtual(all[all.count - 1].get(), 0);
    if (Command* done = all[all.count - 1].get()) {
        call(::game::exe::fn::render::endCommand, done);
        release(done);
    }
    if (all.count != 0) --all.count;
}
bool accept(Node*, u32, u32) { return true; }                             // a model without a wish of its own is always drawn
struct DebugFlags { u32 table; u8 a, isOn, b; };
DebugFlags* constructDebugFlags(DebugFlags* self) { self->table = ::game::exe::vtable::ConstructDebugFlagsTable; self->a = 0; self->isOn = 1; self->b = 0; return self; }

// ---- what a vertex is made of
struct Part { s32 offset, type, unknown8, meaning, unknown10; };
static_assert(sizeof(Part) == 0x14);
struct Declaration { u8 a[0xC]; Array<Part> parts; Array<Part> byMeaning[15]; u32 stride; };
AT(Declaration, byMeaning, 0x18); AT(Declaration, stride, 0xCC);
u32 sizeOfType(s32 type) { return global<u32>(::game::exe::var::render::sizeOfTypeValue + 4 * static_cast<u32>(type)); }
const Part& partOf(Declaration* self, s32 meaning, s32 i) { return self->byMeaning[meaning][i]; }
s32 typeOf(Declaration* self, s32 meaning, s32 i) { return partOf(self, meaning, i).type; }
s32 offsetOf(Declaration* self, s32 meaning, s32 i) { return partOf(self, meaning, i).offset; }
u32 sizeOf(Declaration* self, s32 meaning, s32 i) { return sizeOfType(partOf(self, meaning, i).type); }
s32 findPart(Declaration* self, s32 meaning, s32 which) {
    for (s32 i = 0; i < self->parts.count; ++i) if (self->parts[i].meaning == meaning && which-- == 0) return i;
    return -1;
}
bool hasPart(Declaration* self, s32 meaning, s32 which) { return findPart(self, meaning, which) >= 0; }
void computeStride(Declaration* self) {
    self->stride = 0;
    for (const Part& part : self->parts) self->stride += sizeOfType(part.type);
}
struct LayoutStream { Ref<Declaration> declaration; u32 unknown4, unknown8; };
struct LayoutFields : CountedObject { LayoutStream streams[4]; s32 count; u32 stride; u32 made; };
AT(LayoutFields, count, 0x38);
void computeLayoutStride(LayoutFields* self) {
    self->stride = 0;
    for (s32 i = 0; i < self->count; ++i) self->stride += self->streams[i].declaration->stride;
}
u32 madeLayout(LayoutFields* self) { return self->made; }
struct StreamFields { u8 a[0x50]; u32 packing, unknown54, unknown58; s32 place; u32 usage, count, declaration; };
AT(StreamFields, place, 0x5C); AT(StreamFields, declaration, 0x68);
u32 countOf(StreamFields* self) { return self->count; }
u32 declarationOf(StreamFields* self) { return self->declaration; }
s32 placeOf(StreamFields* self) { return self->place; }
void forgetPlace(StreamFields* self) { self->place = -1; }
void setPacking(StreamFields* self, u32 packing) { self->packing = packing; }
struct IndexFields { u8 a[0xC]; s32 place; };
void forgetIndexPlace(IndexFields* self) { self->place = -1; }
struct PictureFields { u8 a[0x28]; Size told; };
void setToldSize(PictureFields* self, u32 width, u32 height) { self->told = {width, height}; }
template <class T, u32 PLACE> T field(u8* self) { return *reinterpret_cast<T*>(self + PLACE); }
template <class T, u32 PLACE> void setField(u8* self, T value) { *reinterpret_cast<T*>(self + PLACE) = value; }
template <u32 PLACE> u8* partAt(u8* self) { return self + PLACE; }

x32::Rep rows[] = {
    {0xB0CF30, "render_service", "hdrOf", GAME_MEMBER(hdrOf)},
    {0xB0E9B0, "render_service", "setHdr", GAME_MEMBER(setHdr)},
    {0xB0D100, "render_service", "systemMatrixOf", GAME_MEMBER(systemMatrixOf)},
    {0xB0D0D0, "render_service", "targetsOf", GAME_MEMBER(targetsOf)},
    {0xB0CF80, "render_service", "setSightBlur", GAME_MEMBER(setSightBlur)},
    {0xB0D6A0, "render_service", "setFade", GAME_MEMBER(setFade)},
    {0xB0CFC0, "render_service", "getFade", GAME_MEMBER(getFade)},
    {0xB0EA20, "render_service", "setMotionBlur", GAME_MEMBER(setMotionBlur)},
    {0xB0D0B0, "render_service", "setBlackBars", GAME_MEMBER(setBlackBars)},
    {0xB0D160, "render_service", "setSmallPicture", GAME_MEMBER(setSmallPicture)},
    {0xB0FD70, "render_service", "setRemap0", GAME_MEMBER(setRemap<0>)},
    {0xB0FDC0, "render_service", "setRemap1", GAME_MEMBER(setRemap<1>)},
    {0xB0FE10, "render_service", "setRemap2", GAME_MEMBER(setRemap<2>)},
    {0xB0FE60, "render_service", "setRemap3", GAME_MEMBER(setRemap<3>)},
    {0xB0D170, "render_service", "addDistortion", GAME_MEMBER(addDistortion)},
    {0xB0D180, "render_service", "forgetDistortion", GAME_MEMBER(forgetDistortion)},
    {0xB0D190, "render_service", "releaseDistortion", GAME_MEMBER(releaseDistortion)},
    {0xB0D7B0, "render_service", "setWatched", GAME_MEMBER(setWatched)},
    {0xB4EC90, "render_service", "emptyScene", GAME_MEMBER(emptyScene)},
    {0xAE1C20, "render_service", "clearShadowNodes", GAME_MEMBER(clearShadowNodes)},
    {0xB1CB30, "render_queue", "howToSort", GAME_MEMBER(howToSort)},
    {0xB1BF50, "render_queue", "setLabel", GAME_MEMBER(setLabel)},
    {0xB1CB50, "render_queue", "setLastLabel", GAME_MEMBER(setLastLabel)},
    {0xB1BF90, "render_queue", "modeOf", GAME_MEMBER(modeOf)},
    {0xB1C460, "render_queue", "setMode", GAME_MEMBER(setMode)},
    {0xB1C4A0, "render_queue", "startThread", GAME_STDCALL(startThread)},
    {0xB1C4B0, "render_queue", "resetMode", GAME_MEMBER(resetMode)},
    {0xB1E6D0, "render_queue", "drawLast", GAME_MEMBER(drawLast)},
    {0x6EF890, "render_queue", "accept", GAME_MEMBER(accept)},
    {0xB854D0, "render_queue", "constructDebugFlags", GAME_MEMBER(constructDebugFlags)},
    {0xB47C20, "render_layouts", "typeOf", GAME_MEMBER(typeOf)},
    {0xB47C40, "render_layouts", "offsetOf", GAME_MEMBER(offsetOf)},
    {0xB47C60, "render_layouts", "sizeOf", GAME_MEMBER(sizeOf)},
    {0xB47CE0, "render_layouts", "findPart", GAME_MEMBER(findPart)},
    {0xB47C90, "render_layouts", "hasPart", GAME_MEMBER(hasPart)},
    {0xB47D20, "render_layouts", "computeStride", GAME_MEMBER(computeStride)},
    {0xB47D60, "render_layouts", "computeLayoutStride", GAME_MEMBER(computeLayoutStride)},
    {0xB5FF00, "render_layouts", "madeLayout", GAME_MEMBER(madeLayout)},
    {0xB48CD0, "render_layouts", "countOf", GAME_MEMBER(countOf)},
    {0xB48CE0, "render_layouts", "declarationOf", GAME_MEMBER(declarationOf)},
    {0xB48D10, "render_layouts", "placeOf", GAME_MEMBER(placeOf)},
    {0xB48D40, "render_layouts", "forgetPlace", GAME_MEMBER(forgetPlace)},
    {0xB48DD0, "render_layouts", "forgetIndexPlace", GAME_MEMBER(forgetIndexPlace)},
    {0xB61D90, "render_layouts", "setPacking", GAME_MEMBER(setPacking)},
    {0xB3CEB0, "render_layouts", "setToldSize", GAME_MEMBER(setToldSize)},
    {0xB3CE20, "render_fields", "setSampleCount", GAME_MEMBER((setField<u32, 0x24>))},
    {0xB3CE70, "render_fields", "savedWidth", GAME_MEMBER((field<u32, 0x34>))},
    {0xB400C0, "render_fields", "setUnknown13C", GAME_MEMBER((setField<u8, 0x13C>))},
    {0xB1FEB0, "render_fields", "sharedVertexBuffer", GAME_MEMBER((field<u32, 0x1974>))},
    {0xB1FEF0, "render_fields", "graphicsCard", GAME_MEMBER((field<u32, 0x1A10>))},
    {0xB1FED0, "render_fields", "boundViewport", GAME_MEMBER((field<u32, 0x1904>))},
    {0xB201C0, "render_fields", "unknown1908", GAME_MEMBER((field<u32, 0x1908>))},
    {0xB1FFC0, "render_fields", "unknown19DC", GAME_MEMBER((field<u32, 0x19DC>))},
    {0xB20090, "render_fields", "depthSurface", GAME_MEMBER((field<u32, 0x198C>))},
    {0xB1FFB0, "render_fields", "setTextureDetail", GAME_MEMBER((setField<u32, 0x1D84>))},
    {0xB1FF50, "render_fields", "abilities", GAME_MEMBER(partAt<0x1B18>)},
    {0xB1FF60, "render_fields", "viewportParameters", GAME_MEMBER(partAt<0x1A14>)},
    {0xB1FFF0, "render_fields", "resolutions", GAME_MEMBER(partAt<0x1C>)},
    {0xB20000, "render_fields", "smoothings", GAME_MEMBER(partAt<0x28>)},
    {0xB5B820, "render_fields", "constantName", GAME_MEMBER(partAt<0x14>)},
    {0xB5B890, "render_fields", "constantList", GAME_MEMBER(partAt<4>)},
    {0xA8FDA0, "render_fields", "shadowUnknown14", GAME_MEMBER((field<u32, 0x14>))},
    {0xA8FDB0, "render_fields", "shadowDepthTexture", GAME_MEMBER((field<u32, 0x18>))},
    {0xAD56D0, "render_fields", "terrainUnknown3C", GAME_MEMBER((field<u32, 0x3C>))},
    {0xAD5760, "render_fields", "hasBushShadows", GAME_MEMBER((field<u8, 0x10>))},
    {0xAD57D0, "render_fields", "bushTexture", GAME_MEMBER((field<u32, 0x9C>))},
    {0xAF0450, "render_fields", "setFoliageTime", GAME_MEMBER((setField<float, 0x2C>))},
    {0xBBCBC0, "render_fields", "setCausticsScale", GAME_MEMBER((setField<float, 0x30>))},
};
extern "C" const x32::Fn k3a_00B0CF80 = GAME_MEMBER(setSightBlur); extern "C" void k3_00B0CF80(x32::Cpu& c) { k3a_00B0CF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0CFC0 = GAME_MEMBER(getFade); extern "C" void k3_00B0CFC0(x32::Cpu& c) { k3a_00B0CFC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D0B0 = GAME_MEMBER(setBlackBars); extern "C" void k3_00B0D0B0(x32::Cpu& c) { k3a_00B0D0B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D190 = GAME_MEMBER(releaseDistortion); extern "C" void k3_00B0D190(x32::Cpu& c) { k3a_00B0D190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1BF90 = GAME_MEMBER(modeOf); extern "C" void k3_00B1BF90(x32::Cpu& c) { k3a_00B1BF90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1E6D0 = GAME_MEMBER(drawLast); extern "C" void k3_00B1E6D0(x32::Cpu& c) { k3a_00B1E6D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D180 = GAME_MEMBER(forgetDistortion); extern "C" void k3_00B0D180(x32::Cpu& c) { k3a_00B0D180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D7B0 = GAME_MEMBER(setWatched); extern "C" void k3_00B0D7B0(x32::Cpu& c) { k3a_00B0D7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1C460 = GAME_MEMBER(setMode); extern "C" void k3_00B1C460(x32::Cpu& c) { k3a_00B1C460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1C4A0 = GAME_STDCALL(startThread); extern "C" void k3_00B1C4A0(x32::Cpu& c) { k3a_00B1C4A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0CF30 = GAME_MEMBER(hdrOf); extern "C" void k3_00B0CF30(x32::Cpu& c) { k3a_00B0CF30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D0D0 = GAME_MEMBER(targetsOf); extern "C" void k3_00B0D0D0(x32::Cpu& c) { k3a_00B0D0D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D100 = GAME_MEMBER(systemMatrixOf); extern "C" void k3_00B0D100(x32::Cpu& c) { k3a_00B0D100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D6A0 = GAME_MEMBER(setFade); extern "C" void k3_00B0D6A0(x32::Cpu& c) { k3a_00B0D6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0E9B0 = GAME_MEMBER(setHdr); extern "C" void k3_00B0E9B0(x32::Cpu& c) { k3a_00B0E9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0EA20 = GAME_MEMBER(setMotionBlur); extern "C" void k3_00B0EA20(x32::Cpu& c) { k3a_00B0EA20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1BF50 = GAME_MEMBER(setLabel); extern "C" void k3_00B1BF50(x32::Cpu& c) { k3a_00B1BF50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1CB50 = GAME_MEMBER(setLastLabel); extern "C" void k3_00B1CB50(x32::Cpu& c) { k3a_00B1CB50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3CEB0 = GAME_MEMBER(setToldSize); extern "C" void k3_00B3CEB0(x32::Cpu& c) { k3a_00B3CEB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
extern "C" const x32::Fn k3a_00B0FD70 = &x32::FnT<decltype(&::game::render::setRemap<0>)>::adapt<x32::CC_THISCALL, &::game::render::setRemap<0>>; extern "C" void k3_00B0FD70(x32::Cpu& c) { k3a_00B0FD70(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B0FDC0 = &x32::FnT<decltype(&::game::render::setRemap<1>)>::adapt<x32::CC_THISCALL, &::game::render::setRemap<1>>; extern "C" void k3_00B0FDC0(x32::Cpu& c) { k3a_00B0FDC0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B0FE10 = &x32::FnT<decltype(&::game::render::setRemap<2>)>::adapt<x32::CC_THISCALL, &::game::render::setRemap<2>>; extern "C" void k3_00B0FE10(x32::Cpu& c) { k3a_00B0FE10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B0FE60 = &x32::FnT<decltype(&::game::render::setRemap<3>)>::adapt<x32::CC_THISCALL, &::game::render::setRemap<3>>; extern "C" void k3_00B0FE60(x32::Cpu& c) { k3a_00B0FE60(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B1FFF0 = &x32::FnT<decltype(&::game::render::partAt<28>)>::adapt<x32::CC_THISCALL, &::game::render::partAt<28>>; extern "C" void k3_00B1FFF0(x32::Cpu& c) { k3a_00B1FFF0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B20000 = &x32::FnT<decltype(&::game::render::partAt<40>)>::adapt<x32::CC_THISCALL, &::game::render::partAt<40>>; extern "C" void k3_00B20000(x32::Cpu& c) { k3a_00B20000(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B5B820 = &x32::FnT<decltype(&::game::render::partAt<20>)>::adapt<x32::CC_THISCALL, &::game::render::partAt<20>>; extern "C" void k3_00B5B820(x32::Cpu& c) { k3a_00B5B820(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B5B890 = &x32::FnT<decltype(&::game::render::partAt<4>)>::adapt<x32::CC_THISCALL, &::game::render::partAt<4>>; extern "C" void k3_00B5B890(x32::Cpu& c) { k3a_00B5B890(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A8FDA0 = &x32::FnT<decltype(&::game::render::field<unsigned int,20>)>::adapt<x32::CC_THISCALL, &::game::render::field<unsigned int,20>>; extern "C" void k3_00A8FDA0(x32::Cpu& c) { k3a_00A8FDA0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A8FDB0 = &x32::FnT<decltype(&::game::render::field<unsigned int,24>)>::adapt<x32::CC_THISCALL, &::game::render::field<unsigned int,24>>; extern "C" void k3_00A8FDB0(x32::Cpu& c) { k3a_00A8FDB0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AD56D0 = &x32::FnT<decltype(&::game::render::field<unsigned int,60>)>::adapt<x32::CC_THISCALL, &::game::render::field<unsigned int,60>>; extern "C" void k3_00AD56D0(x32::Cpu& c) { k3a_00AD56D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AD57D0 = &x32::FnT<decltype(&::game::render::field<unsigned int,156>)>::adapt<x32::CC_THISCALL, &::game::render::field<unsigned int,156>>; extern "C" void k3_00AD57D0(x32::Cpu& c) { k3a_00AD57D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B1FEF0 = &x32::FnT<decltype(&::game::render::field<unsigned int,6672>)>::adapt<x32::CC_THISCALL, &::game::render::field<unsigned int,6672>>; extern "C" void k3_00B1FEF0(x32::Cpu& c) { k3a_00B1FEF0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B1FFB0 = &x32::FnT<decltype(&::game::render::setField<unsigned int,7556>)>::adapt<x32::CC_THISCALL, &::game::render::setField<unsigned int,7556>>; extern "C" void k3_00B1FFB0(x32::Cpu& c) { k3a_00B1FFB0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B3CE20 = &x32::FnT<decltype(&::game::render::setField<unsigned int,36>)>::adapt<x32::CC_THISCALL, &::game::render::setField<unsigned int,36>>; extern "C" void k3_00B3CE20(x32::Cpu& c) { k3a_00B3CE20(c); }   // K3 direct target (batch 6: adapter of this module)
