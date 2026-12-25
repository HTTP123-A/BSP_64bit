// passes.cpp - a pass of a material: the states of the graphics card it wants, its shaders and textures; shaders and questions about hidden things.
#include "../shared/owners.h"
#include "render_calls.h"
#include "own/shared/handles.h"
#include "own/native64/marshal_occlusion_query.h"   // the twin marshaller of Query <-> QueryOwner (tools/native64/types/OcclusionQuery.tsv)
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
namespace {
// ---- lists of states
struct StateValue { u32 state, value; };
struct SamplerValue { u32 sampler, state, value; };
struct TextureUse { Ref<Texture> texture; u8 flag, a[3]; };
static_assert(sizeof(StateValue) == 8 && sizeof(SamplerValue) == 12 && sizeof(TextureUse) == 8);
template <class T> struct States : CountedObject { Array<T> values; };

bool isSame(const StateValue& a, const StateValue& b) { return a.state == b.state && a.value == b.value; }
bool isSame(const SamplerValue& a, const SamplerValue& b) { return a.sampler == b.sampler && a.state == b.state && a.value == b.value; }
template <class T> bool hasSameStates(const States<T>* self, const States<T>* other) {                                      // in any order
    if (self->values.count != other->values.count) return false;
    return std::all_of(self->values.begin(), self->values.end(), [&](const T& mine) { return std::any_of(other->values.begin(), other->values.end(), [&](const T& its) { return isSame(mine, its); }); });
}
// B41BD0: the lists of plain values end as resize(0) (a capacity below 0 first takes a block of one) and the free of the block; the elements
// are not touched and the fields keep their words
template <class T> void destroyArray(Array<T>* self) {
    if (self->capacity < 0) self->reserve(0);
    self->count = 0;
    release(self->items.get());
}
template <class T> void destructStates(States<T>* self) {
    destroyArray(&self->values);
    call(::game::exe::fn::counted::end, self);
}
template <class T> States<T>* newStates(u32 table) {
    auto* states = static_cast<States<T>*>(allocate(sizeof(States<T>)));
    *states = {{table, 1}, {}};
    return states;
}
template <class T> Array<T>* copyArray(Array<T>* self, const Array<T>* from) {
    if (self->capacity < 0) self->reserve(0);                              // as B41CE0: resize(0) first makes room when the capacity is below 0 (the old elements move)
    self->count = 0;
    self->reserve(from->count);
    for (const T& value : *from) self->append(value);
    return self;
}
// the third kind of list (pairs of a state and a value) has its own growth: at least 10 places when made, its resize zeroes new places
void reservePairs(Array<StateValue>* self, s32 count) { self->reserve(std::max(count, 10)); }
Array<StateValue>* copyPairs(Array<StateValue>* self, const Array<StateValue>* from) {
    self->resize(0);                                                      // B41E80 -> B40E00: room when the capacity is below 0; places below a count under 0 are zeroed
    self->reserve(from->count);
    for (s32 i = 0; i < from->count; ++i) self->append(from->items[i]);
    return self;
}
void destroyPairs(Array<StateValue>* self) {                              // B41F40: as destroyArray, the room of a capacity below 0 by reservePairs
    if (self->capacity < 0) reservePairs(self, 0);
    self->count = 0;
    release(self->items.get());
}
void addOnce(Array<StateValue>* self, u32 state, u32 value) {            // as B567B0: by index while below the count (unsigned), 32-bit places
    constexpr s32 kMore = 5;
    for (u32 i = 0, count = static_cast<u32>(self->count); i < count; ++i) {
        Ref<StateValue> known; known.address = self->items.address + i * sizeof(StateValue);
        if (known->state == state) return;
    }
    if (self->count == self->capacity) call(::game::exe::fn::render::BSP_ShaderStatePairs_Reserve, self, {std::max(self->capacity + kMore, 10)});
    if (StateValue* to = self->place(self->count)) *to = {state, value};
    ++self->count;
}

// ---- passes
struct Binding { u32 unknown0; Counted<CountedObject> unknown4; String name; };
static_assert(sizeof(Binding) == 0x10);
struct Pass : CountedObject {
    u32 unknown8[4]; Counted<States<StateValue>> states; Counted<States<SamplerValue>> thirds, samplers;
    Array<TextureUse> textures; Array<StateValue> moreStates; Array<SamplerValue> moreThirds, moreSamplers;
    Counted<CountedObject> vertexShader, pixelShader;
    Ref<Binding> bindings[4]; u32 bindingCount; Counted<CountedObject> unknown70, unknown74; s32 unknown78, unknown7C; u8 unknown80, a[3]; Counted<Texture> white;
};
AT(Pass, states, 0x18); AT(Pass, textures, 0x24); AT(Pass, moreSamplers, 0x48); AT(Pass, vertexShader, 0x54); AT(Pass, bindings, 0x5C); AT(Pass, bindingCount, 0x6C); AT(Pass, white, 0x84);
enum State : u32 {                                                        // as Direct3D 9 counts them
    kDepthTest = 7, kFillMode = 8, kDepthWrite = 14, kAlphaTest = 15, kSourceBlend = 19, kTargetBlend = 20, kCulling = 22, kDepthCompare = 23, kAlphaLimit = 24, kAlphaCompare = 25,
    kBlending = 27, kFog = 28, kFogTable = 35, kStencil = 52, kFirstStencil = 53, kLastStencil = 59, kFogVertex = 140, kPointSize = 154, kManySamples = 161, kColourWrite = 168,
    kBlendHow = 171, kDepthSlope = 175, kCoverage = 181, kColourWrite1 = 190, kColourWrite2 = 191, kColourWrite3 = 192, kDepthBias = 195, kAlphaBlending = 206,
    kAlphaSource = 207, kAlphaTarget = 208, kAlphaBlendHow = 209
};
enum SamplerState : u32 { kWrapU = 1, kWrapV = 2, kLarger = 5, kSmaller = 6, kSteps = 7, kStepBias = 8 };

void setState(Pass* self, u32 state, u32 value) {                         // B5EC40: until the index equals the count; a known one is written when it changes
    auto& values = self->states->values;
    const s32 count = values.count;
    if (count != 0) for (s32 i = 0; i != count; ++i) {
        StateValue& known = values[i];
        if (known.state != state) continue;
        if (known.value != value) known = {state, value};
        return;
    }
    values.append({state, value});
}
void setSamplerState(Pass* self, u32 sampler, u32 state, u32 value) {
    auto& values = self->samplers->values;                                // as B5ED60: until the index equals the count; a new one by the array's own growth
    if (values.count != 0) for (s32 i = 0;;) {
        SamplerValue& known = values[i];
        if (known.sampler == sampler && known.state == state) { if (known.value != value) known = {sampler, state, value}; return; }
        if (++i == values.count) break;
    }
    if (values.count == values.capacity) values.reserve(std::max(2 * values.capacity, 1));
    if (SamplerValue* to = values.place(values.count)) *to = {sampler, state, value};
    ++values.count;
}
// B5EE00 / B5EFF0: the first element with that key (its first word) takes the value of the last one, then the array is resized to one
// less (which may first take a larger block, if the count was above the room). The search runs until the index equals the count.
template <class T> bool removeFirst(Array<T>& all, u32 key) {
    const s32 count = all.count;
    if (count == 0) return false;
    for (s32 i = 0; i != count; ++i) {
        if (*reinterpret_cast<const u32*>(&all[i]) != key) continue;
        if (count - 1 != i) all[i] = all[count - 1];
        const s32 wanted = all.count - 1;                                 // the game's inline resize: no lower bound at 0
        if (wanted > all.capacity) all.reserve(wanted);
        all.count = wanted;
        return true;
    }
    return false;
}
void removeState(Pass* self, u32 state) { removeFirst(self->states->values, state); }
void removeSampler(Pass* self, u32 sampler) { while (removeFirst(self->samplers->values, sampler)) {} }
bool isOn(const Pass& pass, u32 state) {
    for (const StateValue& known : pass.states->values) if (known.state == state) return known.value != 0;
    return false;
}
void removeUnused(Pass* self) {                                           // what a state that is off makes meaningless, and what only a card without shaders needs
    constexpr int kAbilitiesOf = 65;
    constexpr size_t kIsOtherMaker = 0x3D;
    struct Rule { u32 state; std::initializer_list<u32> needIt; };
    static const Rule rules[] = {
        {kBlending, {kSourceBlend, kTargetBlend, kBlendHow}}, {kAlphaBlending, {kAlphaSource, kAlphaTarget, kAlphaBlendHow}}, {kAlphaTest, {kAlphaCompare, kAlphaLimit}}, {kDepthTest, {kDepthCompare, kDepthWrite}},
        {kStencil, {54, 55, 56, 57, 58, 59, 53}}, {kFog, {kFogTable, kFogVertex}}};
    for (const Rule& rule : rules) if (!isOn(*self, rule.state)) for (u32 state : rule.needIt) removeState(self, state);
    removeState(self, callVirtual<const u8*>(owners::renderer<Ref<Renderer>>().get(), kAbilitiesOf)[kIsOtherMaker] != 0 ? kPointSize : kCoverage);        // two makers of cards, two ways to say "alpha as coverage"
    for (u32 state : {128, 129, 130, 131, 137, 142, 141, 146, 145, 147, 148, 139, 143}) removeState(self, state);
}
void setVertexShader(Pass* self, CountedObject* shader) { self->vertexShader.set(shader); }
void setPixelShader(Pass* self, CountedObject* shader) { self->pixelShader.set(shader); }
void addTexture(Pass* self, Texture* texture, bool flag) { self->textures.append({{addressOf(texture)}, flag, {}}); }
Binding* constructBinding(Binding* self, u32 unknown0, CountedObject* unknown4, const String* name) {
    *self = {};
    self->unknown0 = unknown0;
    self->name.assign(name->view());
    self->unknown4.set(unknown4);
    return self;
}
void destructBinding(Binding* self) {
    self->unknown4.set(nullptr);
    self->name.destroy();
}
void addBinding(Pass* self, u32 unknown0, CountedObject* unknown4, const String* name) {
    if (self->bindingCount >= std::size(self->bindings)) {                // memreview: a .mshd may name more fixed textures than there are places
        x32::glog("shader description: more than %u fixed textures for a pass, \"%s\" is left out", static_cast<u32>(std::size(self->bindings)), name->text());
        return;
    }
    auto* memory = static_cast<Binding*>(allocate(sizeof(Binding)));
    Binding* binding = memory ? constructBinding(memory, unknown0, unknown4, name) : nullptr;
    // B44CF0: the place first (by 32-bit address), then the count
    Ref<Ref<Binding>> place;
    place.address = addressOf(&self->bindings[0]) + self->bindingCount * 4u;
    setRef(*place.get(), binding);
    ++self->bindingCount;
}
Pass* constructPassBase(Pass* self) {
    constexpr u32 kSamplers = 16, kAlphaToCoverage = 0x304D3241; // the last: "A2M0", understood by one maker's cards
    call(::game::exe::fn::render::startRoot, self);
    self->table = ::game::exe::vtable::PassBase;
    self->textures = {}; self->moreStates = {}; self->moreThirds = self->moreSamplers = {};
    self->vertexShader.address = self->pixelShader.address = 0;
    setRef(self->states, newStates<StateValue>(::game::exe::vtable::RenderStates));
    setRef(self->samplers, newStates<SamplerValue>(::game::exe::vtable::SamplerStates));
    setRef(self->thirds, newStates<SamplerValue>(::game::exe::vtable::ThirdStates));
    const StateValue states[] = {{kDepthBias, 0}, {kDepthSlope, 0}, {kDepthTest, 1}, {kDepthWrite, 1}, {kDepthCompare, 2}, {kAlphaTest, 0}, {kBlending, 0}, {kBlendHow, 1}, {kAlphaBlending, 0},
        {kAlphaBlendHow, 1}, {kCulling, 3}, {kFillMode, 3}, {kColourWrite, 15}, {kColourWrite1, 15}, {kColourWrite2, 15}, {kColourWrite3, 15}, {kCoverage, 0}, {kPointSize, kAlphaToCoverage}, {kManySamples, 1}};
    for (const StateValue& s : states) setState(self, s.state, s.value);
    const StateValue samplerStates[] = {{kSmaller, 2}, {kLarger, 2}, {kSteps, 1}, {kWrapU, 1}, {kWrapV, 1}, {kStepBias, 0}};
    for (u32 sampler = 0; sampler < kSamplers; ++sampler) for (const StateValue& s : samplerStates) setSamplerState(self, sampler, s.state, s.value);
    setState(self, kStencil, 0);
    return self;
}
void destructPassBase(Pass* self) {
    self->table = ::game::exe::vtable::PassBase;
    self->states.set(nullptr);
    clearAll(self->samplers, self->thirds);
    clearAll(self->vertexShader, self->pixelShader);
    destroyArray(&self->moreSamplers);                                    // B5F510: the lists of values end without touching their places,
    destroyArray(&self->moreThirds);
    destroyArray(&self->moreStates);
    self->textures.destroy();                                             // the textures by resize(0) (which zeroes places below a count under 0)
    call(::game::exe::fn::counted::end, self);
}
Pass* constructPass(Pass* self) {
    constructPassBase(self);
    self->table = ::game::exe::vtable::RenderPass;
    self->bindingCount = 0;
    self->unknown70.address = self->unknown74.address = 0;
    self->unknown78 = self->unknown7C = -1;
    self->unknown80 = 0;
    const OwnedString white("white.tga");
    self->white.address = addressOf(owners::renderer<Ref<Renderer>>().get()->loadTexture(white));
    return self;
}
void destructPass(Pass* self) {
    self->table = ::game::exe::vtable::RenderPass;
    for (u32 i = 0; i < self->bindingCount; ++i) {
        if (!self->bindings[i]) continue;
        destructBinding(self->bindings[i].get());
        release(self->bindings[i].get());
        self->bindings[i].address = 0;
    }
    self->white.set(nullptr);
    clearAll(self->unknown70, self->unknown74);
    destructPassBase(self);
}
void shareStates(Pass* self) {                                            // equal lists of all passes become one
    removeUnused(self);
    self->states.address = call(::game::exe::fn::render::shareStates, owners::renderer<Ref<Renderer>>().get(), {self->states});
    self->thirds.address = call(::game::exe::fn::render::shareThirds, owners::renderer<Ref<Renderer>>().get(), {self->thirds});
    self->samplers.address = call(::game::exe::fn::render::shareSamplers, owners::renderer<Ref<Renderer>>().get(), {self->samplers});
}

// ---- shaders: when the card is lost they keep their code
template <class... A> u32 tell(Ref<void> object, int slot, A... a) { return callVirtual(object.get(), slot, {object, a...}); }
constexpr u32 kCardAt = 0x1A10;
Ref<void> graphicsCard() { return *reinterpret_cast<const Ref<void>*>(reinterpret_cast<const u8*>(owners::renderer<Ref<Renderer>>().get()) + kCardAt); }
void letGoOfCard(Ref<void>& object) {
    constexpr int kRelease = 2;
    if (!object) return;
    tell(object, kRelease);
    object.address = 0;
}
struct Shader : CountedObject { Ref<void> made; Ref<u8> code; };
void keepCode(Shader* self) {
    constexpr int kGetFunction = 4;
    if (!self->made) return;
    u32 size = 0;
    tell(self->made, kGetFunction, 0u, &size);
    setRef(self->code, static_cast<u8*>(allocate(size)));
    tell(self->made, kGetFunction, self->code, &size);
    letGoOfCard(self->made);
}
template <int MAKE> void makeAgain(Shader* self) {
    if (self->made || !self->code) return;
    tell(graphicsCard(), MAKE, self->code, &self->made);
    release(self->code.get());
    self->code.address = 0;
}
template <u32 TABLE, u32 FORGET, bool SUPPORT_FIRST> void destructShader(Shader* self) {   // the pixel shader asks for the resource support before it is forgotten (B5F43B), the vertex shader after (B5F4C7)
    constexpr bool kSupportFirst = SUPPORT_FIRST;
    const auto support = [] { call(::game::exe::fn::files::bsp_resource_support_get_singleton, 0); };
    self->table = TABLE;
    if (kSupportFirst) support();
    call(FORGET, owners::renderer<Ref<Renderer>>().get(), {self});
    if (!kSupportFirst) support();
    letGoOfCard(self->made);
    call(::game::exe::fn::counted::end, self);
}

// ---- how many points of a thing were seen
// The query's state lives in a 64-bit owner (shared/handles.h), found by the query's address; the game object keeps only its
// class table and users. The words at +8..+13h are no longer written by the game. The judge runs the rows below as twins (s2a_s1): the generated
// marshaller (own/native64/marshal_occlusion_query.h) imports the shell into the owner before a row and exports it after, and the shell is compared
// with the exe. Whatever the card writes for us goes to a word on the stack first (the stack is below 4 GB, the owner is not).
enum QueryState : u32 { kAsked = 0, kNew = 1, kAnswered = 2 };
struct Query : CountedObject { u32 oldState, oldSeen; Ref<void> oldMade; };   // the layout the exe used: read once, to adopt a query made before us
static_assert(offsetof(Query, oldState) == 0x8 && offsetof(Query, oldSeen) == 0xC && offsetof(Query, oldMade) == 0x10);
struct QueryOwner { QueryState state = kNew; u32 seen = 0; Ref<void> made{}; };
Owners<QueryOwner>& queries() { static Owners<QueryOwner> owners; return owners; }
QueryOwner& ownerOf(Query* self) {
    return *queries().adopt(addressOf(self), [self](QueryOwner& o) { native64::Check game; native64::OcclusionQueryMarshal::importFrom(*self, o, game); });
}
const bool twinned = native64::registerTwin<Query, QueryOwner, native64::OcclusionQueryMarshal, &queries>();   // the rows the judge runs as twins (kRows)
namespace query { constexpr int kMake = 118, kIssue = 6, kGetData = 7, kForget = 10; constexpr u32 kOcclusion = 9, kEnd = 1, kBegin = 2; }
void makeQuery(Query* self) {
    Ref<void> made{};
    tell(graphicsCard(), query::kMake, query::kOcclusion, &made);
    ownerOf(self).made = made;
}
Query* constructQuery(Query* self) {
    self->table = ::game::exe::vtable::RenderQuery;
    self->users = 1;
    queries().make(addressOf(self));
    makeQuery(self);
    return self;
}
void destructQuery(Query* self) {
    self->table = ::game::exe::vtable::RenderQuery;
    letGoOfCard(ownerOf(self).made);
    callVirtual(owners::renderer<Ref<Renderer>>().get(), query::kForget, {self});
    self->table = ::game::exe::vtable::QueryBase;
    queries().drop(addressOf(self));
    call(::game::exe::fn::counted::end, self);
}
void loseQuery(Query* self) { letGoOfCard(ownerOf(self).made); }
bool beginQuery(Query* self) {
    const QueryOwner& o = ownerOf(self);
    return o.state == kAsked || !o.made || tell(o.made, query::kIssue, query::kBegin) == 0;
}
bool endQuery(Query* self) {
    QueryOwner& o = ownerOf(self);
    if (!o.made || o.state == kAsked) return true;
    const u32 result = tell(o.made, query::kIssue, query::kEnd);
    o.state = static_cast<QueryState>(result != 0);
    return result == 0;
}
bool askQuery(Query* self) {
    constexpr u32 kFlush = 1;
    QueryOwner& o = ownerOf(self);
    if (!o.made) return true;
    u32 seen = o.seen;
    if (tell(o.made, query::kGetData, &seen, 4u, kFlush) != 0) return false;
    o.seen = seen;
    o.state = kAnswered;
    return true;
}
u32 seenOf(Query* self) { return ownerOf(self).seen; }                     // the points seen at the last answer

x32::Rep rows[] = {
    {0xB41BD0, "render_passes", "destroyStateArray", GAME_MEMBER(destroyArray<StateValue>)},
    {0xB41CA0, "render_passes", "destroySamplerArray", GAME_MEMBER(destroyArray<SamplerValue>)},
    {0xB41F40, "render_passes", "destroyPairArray", GAME_MEMBER(destroyPairs)},
    {0xB41C10, "render_passes", "copyStateArray", GAME_MEMBER(copyArray<StateValue>)},
    {0xB41CE0, "render_passes", "copySamplerArray", GAME_MEMBER(copyArray<SamplerValue>)},
    {0xB41E80, "render_passes", "copyPairArray", GAME_MEMBER(copyPairs)},
    {0xB40CF0, "render_passes", "reservePairs", GAME_MEMBER(reservePairs)},
    {0xB567B0, "render_passes", "addOnce", GAME_MEMBER(addOnce)},
    {0xB420C0, "render_passes", "destructStates", GAME_MEMBER(destructStates<StateValue>)},
    {0xB42140, "render_passes", "destructSamplers", GAME_MEMBER(destructStates<SamplerValue>)},
    {0xB421C0, "render_passes", "destructThirds", GAME_MEMBER(destructStates<SamplerValue>)},
    {0xB5EA10, "render_passes", "hasSameStates", GAME_MEMBER(hasSameStates<StateValue>)},
    {0xB5EAA0, "render_passes", "hasSameSamplers", GAME_MEMBER(hasSameStates<SamplerValue>)},
    {0xB5EB40, "render_passes", "hasSameThirds", GAME_MEMBER(hasSameStates<SamplerValue>)},
    {0xB5EC40, "render_passes", "setState", GAME_MEMBER(setState)},
    {0xB5ED60, "render_passes", "setSamplerState", GAME_MEMBER(setSamplerState)},
    {0xB5EE00, "render_passes", "removeState", GAME_MEMBER(removeState)},
    {0xB5EFF0, "render_passes", "removeSampler", GAME_MEMBER(removeSampler)},
    {0xB5F160, "render_passes", "removeUnused", GAME_MEMBER(removeUnused)},
    {0xB5F0C0, "render_passes", "setVertexShader", GAME_MEMBER(setVertexShader)},
    {0xB5F080, "render_passes", "setPixelShader", GAME_MEMBER(setPixelShader)},
    {0xB5F100, "render_passes", "addTexture", GAME_MEMBER(addTexture)},
    {0xB44690, "render_passes", "constructBinding", GAME_MEMBER(constructBinding)},
    {0xB42250, "render_passes", "destructBinding", GAME_MEMBER(destructBinding)},
    {0xB44CF0, "render_passes", "addBinding", GAME_MEMBER(addBinding)},
    {0xB5F720, "render_passes", "constructPassBase", GAME_MEMBER(constructPassBase)},
    {0xB5F510, "render_passes", "destructPassBase", GAME_MEMBER(destructPassBase)},
    {0xB44B10, "render_passes", "constructPass", GAME_MEMBER(constructPass)},
    {0xB454E0, "render_passes", "destructPass", GAME_MEMBER(destructPass)},
    {0xB5F6A0, "render_passes", "shareStates", GAME_MEMBER(shareStates)},
    {0xB5E750, "render_shaders", "keepPixelCode", GAME_MEMBER(keepCode)},
    {0xB5E890, "render_shaders", "makePixelAgain", GAME_MEMBER(makeAgain<106>)},
    {0xB5E8E0, "render_shaders", "makeVertexAgain", GAME_MEMBER(makeAgain<91>)},
    {0xB5F410, "render_shaders", "destructPixel", GAME_MEMBER((destructShader<0xD62A60, 0xB268C0, true>))},
    {0xB5F490, "render_shaders", "destructVertex", GAME_MEMBER((destructShader<0xD62A70, 0xB268A0, false>))},
    {0xB5FE90, "render_queries", "constructQuery", GAME_MEMBER(constructQuery)},
    {0xB5FDA0, "render_queries", "destructQuery", GAME_MEMBER(destructQuery)},
    {0xB5FE20, "render_queries", "loseQuery", GAME_MEMBER(loseQuery)},
    {0xB5FE60, "render_queries", "makeQuery", GAME_MEMBER(makeQuery)},
    {0xB5FC30, "render_queries", "beginQuery", GAME_MEMBER(beginQuery)},
    {0xB5FC60, "render_queries", "endQuery", GAME_MEMBER(endQuery)},
    {0xB5FCA0, "render_queries", "askQuery", GAME_MEMBER(askQuery)},
    {0xB5FCE0, "render_queries", "seenOf", GAME_MEMBER(seenOf)},
};
extern "C" const x32::Fn k3a_00B5EFF0 = GAME_MEMBER(removeSampler); extern "C" void k3_00B5EFF0(x32::Cpu& c) { k3a_00B5EFF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B40CF0 = GAME_MEMBER(reservePairs); extern "C" void k3_00B40CF0(x32::Cpu& c) { k3a_00B40CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B44690 = GAME_MEMBER(constructBinding); extern "C" void k3_00B44690(x32::Cpu& c) { k3a_00B44690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B44B10 = GAME_MEMBER(constructPass); extern "C" void k3_00B44B10(x32::Cpu& c) { k3a_00B44B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B44CF0 = GAME_MEMBER(addBinding); extern "C" void k3_00B44CF0(x32::Cpu& c) { k3a_00B44CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B567B0 = GAME_MEMBER(addOnce); extern "C" void k3_00B567B0(x32::Cpu& c) { k3a_00B567B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5E750 = GAME_MEMBER(keepCode); extern "C" void k3_00B5E750(x32::Cpu& c) { k3a_00B5E750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5EC40 = GAME_MEMBER(setState); extern "C" void k3_00B5EC40(x32::Cpu& c) { k3a_00B5EC40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5ED60 = GAME_MEMBER(setSamplerState); extern "C" void k3_00B5ED60(x32::Cpu& c) { k3a_00B5ED60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5F080 = GAME_MEMBER(setPixelShader); extern "C" void k3_00B5F080(x32::Cpu& c) { k3a_00B5F080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5F0C0 = GAME_MEMBER(setVertexShader); extern "C" void k3_00B5F0C0(x32::Cpu& c) { k3a_00B5F0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5F100 = GAME_MEMBER(addTexture); extern "C" void k3_00B5F100(x32::Cpu& c) { k3a_00B5F100(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
extern "C" const x32::Fn k3a_00B41C10 = &x32::FnT<decltype(&::game::render::copyArray<game::render::StateValue>)>::adapt<x32::CC_THISCALL, &::game::render::copyArray<game::render::StateValue>>; extern "C" void k3_00B41C10(x32::Cpu& c) { k3a_00B41C10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B41CE0 = &x32::FnT<decltype(&::game::render::copyArray<game::render::SamplerValue>)>::adapt<x32::CC_THISCALL, &::game::render::copyArray<game::render::SamplerValue>>; extern "C" void k3_00B41CE0(x32::Cpu& c) { k3a_00B41CE0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B41E80 = GAME_MEMBER(::game::render::copyPairs); extern "C" void k3_00B41E80(x32::Cpu& c) { k3a_00B41E80(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B5E890 = &x32::FnT<decltype(&::game::render::makeAgain<106>)>::adapt<x32::CC_THISCALL, &::game::render::makeAgain<106>>; extern "C" void k3_00B5E890(x32::Cpu& c) { k3a_00B5E890(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B5E8E0 = &x32::FnT<decltype(&::game::render::makeAgain<91>)>::adapt<x32::CC_THISCALL, &::game::render::makeAgain<91>>; extern "C" void k3_00B5E8E0(x32::Cpu& c) { k3a_00B5E8E0(c); }   // K3 direct target (batch 6: adapter of this module)
