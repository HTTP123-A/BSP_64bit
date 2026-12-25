// card.cpp - the life of the graphics card: what is made on it, lists of all that, a new picture, losing the card and getting it back.
#include "../shared/owners.h"
#include "card.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
u32 cardUsage(u32 flags, u32 kind, u32* memory) {       // flags of the game: 4 bits of memory, 1 bit of target, then three numbers of 4 bits
    enum Kind : u32 { kPicture = 3, kCube = 5, kVertices = 6, kIndexes = 7 };
    constexpr u32 kTarget = 0x10, kRare = 0x1000, kWriteOnly = 0x10000;
    const bool isBuffer = kind == kVertices || kind == kIndexes;
    if (const u32 place = flags & 15; place < 4) *memory = place;
    if ((flags & 15) == 0 && isBuffer) flags |= kWriteOnly;
    u32 all = flags & kTarget ? 1 : 0;
    constexpr u32 kSpecial[] = {0, 2, 0x4000, 0x40, 0x100, 0x80};
    if (const u32 special = flags >> 8 & 15; special < std::size(kSpecial)) all |= kSpecial[special];
    if ((flags & 0xF000) == kRare) all |= 0x200;
    if (isBuffer && (flags & 0xF0000) == kWriteOnly) all |= 8;
    if ((kind == kPicture || kind == kCube) && (flags & 0xFF000000) == ::game::exe::var::render::makesSteps) all |= 0x400;
    return all;
}
namespace {
namespace slots {                                                         // of the renderer itself
constexpr int kMakeLayoutFor = 14, kLayoutOf = 16, kIsForPicture = 22, kFindChanged = 72, kBindTexture = 76, kBindStream = 77, kBindIndexes = 78;
}


// ---- lists of all that was made, to lose it and make it again
template <auto LIST> void forget(Device* self, CountedObject* object) {
    auto& all = self->*LIST;
    for (const auto& one : all) if (one.get() == object) return all.removeUnordered(static_cast<s32>(&one - all.begin()));    // B25370: a loop over the addresses
}
template <auto LIST> void remember(Device* self, CountedObject* object) {
    forget<LIST>(self, object);
    (self->*LIST).append({addressOf(object)});
}
template <class LIST> CountedObject* keep(LIST& list, CountedObject* object) {
    list.append({addressOf(object)});
    return object;
}
bool isForPicture(Device* self) { return (callVirtual(self, slots::kIsForPicture) & 0xFF) == 1; }
CountedObject* makeVertexStream(Device* self, u32 count, u32 usage, VertexLayout* format) {
    void* memory = callRegisters<void*>(::game::exe::fn::render::take, 0x74, 0);
    CountedObject* stream = memory ? call<CountedObject*>(::game::exe::fn::render::construct, memory, {count, format, usage}) : nullptr;
    keep(self->vertexStreams, stream);
    return isForPicture(self) ? keep(self->newStreams, stream) : stream;
}
CountedObject* makeIndexStream(Device* self, u32 count, u32 usage, u32 format) {
    void* memory = callRegisters<void*>(::game::exe::fn::render::take2, 0x24, 0);
    CountedObject* stream = memory ? call<CountedObject*>(::game::exe::fn::render::construct2, memory, {count, format, usage}) : nullptr;
    keep(self->indexStreams, stream);
    return isForPicture(self) ? keep(self->newIndexes, stream) : stream;
}
CountedObject* makeQuery(Device* self) {
    constexpr u32 kSize = 0x14;
    const OptionalGuard guard(self);
    void* room = allocate(kSize);
    return keep(self->queries, room ? call<CountedObject*>(::game::exe::fn::render::constructQuery, room) : nullptr);
}
void forgetQuery(Device* self, CountedObject* query) {
    const OptionalGuard guard(self);
    forget<&Device::queries>(self, query);
}
CountedObject* constructSurface(CardObject made, u32 usage, u32 isTarget) {
    void* memory = callRegisters<void*>(::game::exe::fn::render::take3, 0x34, 0);
    return memory ? call<CountedObject*>(::game::exe::fn::render::construct3, memory, {made, usage, isTarget}) : nullptr;
}
CountedObject* makeMemorySurface(Device* self, u32 width, u32 height, u32 format, u32 usage) {
    constexpr int kCreateOffscreenPlainSurface = 36;
    constexpr u32 kSystemMemory = 2;
    CardObject made{};
    if (tell(self->card, kCreateOffscreenPlainSurface, width, height, format, kSystemMemory, &made, 0u) != 0) return nullptr;
    CountedObject* surface = constructSurface(made, usage, 0);
    letGoOfCard(made);
    return surface;
}
CountedObject* layoutFor(Device* self, const String* name) {              // the layout of one stream, by the name of what its vertices are made of
    struct { Ref<CountedObject> parts[4]; u32 count; } key{};
    Counted<CountedObject> format;
    format.address = callVirtual(self, slots::kMakeLayoutFor, {name});
    key.parts[0].address = format.address;
    key.count = 1;
    auto* layout = callVirtual<CountedObject*>(owners::renderer<Ref<Renderer>>().get(), slots::kLayoutOf, {&key});
    format.set(nullptr);
    return layout;
}

// ---- equal lists of states are shared: each answer has one user more
template <u32 IS_SAME, auto LIST, u32 COUNTER> CountedObject* share(Device* self, CountedObject* states) {
    auto& all = self->*LIST;
    for (s32 i = 0; i < all.count; ++i) {
        if ((call(IS_SAME, all[i], {states}) & 0xFF) == 0) continue;
        if (states && --states->users == 0) callVirtual(states, 0);
        // Releasing the old state can move the array.
        ++all[i]->users;
        return all[i].get();
    }
    all.append({addressOf(states)});
    if (COUNTER != 0) ++self->counter(COUNTER);
    ++states->users;
    return states;
}

// ---- questions about the card
constexpr u32 kTexture2d = 3, kAlwaysCard = 1, kNormalColours = 22;
namespace direct3d { constexpr int kGetAdapterModeCount = 6, kEnumAdapterModes = 7, kCheckDeviceFormat = 10, kCheckMultiSample = 11, kGetDeviceCaps = 14, kCreateDevice = 16; }
template <u32 USAGE> bool canBeTarget(Device* self, u32 format) { return tell(self->direct3d, direct3d::kCheckDeviceFormat, 0u, kAlwaysCard, kNormalColours, USAGE, kTexture2d, format) == 0; }
void translateUsage(u32* usage, u32* memory, u32 flags, u32 kind) { *usage = cardUsage(flags, kind, memory); }
bool isPossible(Device* self, u32 screenFormat, u32 flags, u32 kind, u32 format) {
    u32 usage = flags, memory = screenFormat;
    translateUsage(&usage, &memory, flags, kind);
    return static_cast<s32>(tell(self->direct3d, direct3d::kCheckDeviceFormat, 0u, 1u, screenFormat, usage, kind, format)) >= 0;
}
u32 bitsOf(u32 format) {                                                  // for one point, to count memory. Two bytes count as eight here: so does the game
    constexpr auto letters = [](const char (&name)[5]) { return static_cast<u32>(name[0]) | static_cast<u32>(name[1]) << 8 | static_cast<u32>(name[2]) << 16 | static_cast<u32>(name[3]) << 24; };
    switch (format) {
    case letters("DXT1"): return 4;
    case letters("DXT2"): case letters("DXT3"): case letters("DXT4"): case letters("DXT5"): case letters("YUY2"): case letters("UYVY"): case 27: case 28: case 41: case 50: case 52: return 8;
    case 80: case 81: case 111: case 117: return 16;
    case 20: return 24;
    case letters("GRGB"): case letters("RGBG"): case 21: case 22: case 31: case 32: case 33: case 34: case 35: case 62: case 63: case 64: case 67: case 71: case 75: case 77: case 79: case 82: case 83: case 112: case 114: return 32;
    case letters("MET1"): case 23: case 24: case 25: case 26: case 29: case 30: case 36: case 40: case 51: case 60: case 61: case 70: case 73: case 110: case 113: case 115: return 64;
    case 116: return 128;
    default: return 0;
    }
}
void findSizes(Device* self) {                                            // of the screen: not below 640 x 480, each once, small to great
    struct Mode { Size size; u32 refresh, format; };
    self->sizeNow = 0;
    const u32 count = tell(self->direct3d, direct3d::kGetAdapterModeCount, 0u, kNormalColours);
    for (u32 i = 0; i < count; ++i) {
        Mode mode{};
        if (tell(self->direct3d, direct3d::kEnumAdapterModes, 0u, kNormalColours, i, &mode) != 0 || mode.size.width < 640 || mode.size.height < 480) continue;
        if (std::none_of(self->sizes.begin(), self->sizes.end(), [&](const Size& s) { return s.width == mode.size.width && s.height == mode.size.height; })) self->sizes.append(mode.size);
    }
    std::sort(self->sizes.begin(), self->sizes.end(), [](const Size& a, const Size& b) { return a.width != b.width ? a.width < b.width : a.height < b.height; });
}
s32 compareSizes(const Size* a, const Size* b) { return a->width != b->width ? static_cast<s32>(a->width - b->width) : static_cast<s32>(a->height - b->height); }
void findSampleCounts(Device* self, u32 format) {
    self->sampleCounts.count = 0;
    self->sampleCounts.append(0);
    for (u32 samples = 2; samples < 16; ++samples) {
        u32 qualities = 0;
        if (tell(self->direct3d, direct3d::kCheckMultiSample, 0u, 1u, format, 0u, samples, &qualities) == 0) self->sampleCounts.append(samples);
    }
}
u32 memoryOfTextures(Device* self) {
    constexpr int kSizeOf = 3;
    u32 sum = 0;
    for (const MadeThing& texture : self->textures.made) sum += callVirtual(texture.object.get(), kSizeOf);
    return sum;
}
bool isInPicture(Device* self) { return self->isInPicture != 0; }
bool isBusy(Device* self) { return self->resetLock->depth > 0; }
bool canDraw(Device* self) { return self->canDraw(); }
CountedObject* screenSurface(Device* self, u32) { return self->colours[0].get(); }
const Size* sizeOfScreen(Device* self, Size* out) { return *out = self->screen.size, out; }
u32 showPointer(Device* self, u32 isShown) { return tell(self->card, 12, isShown & 0xFF); }
void readTarget(Device* self, CardSurface* from, CardSurface* to) { tell(self->card, 32, from->made, to->made); }
u32 fillSurface(Device* self, CardSurface* surface, const u32* colour) { return tell(self->card, 35, surface->made, 0u, *colour); }
void setGammaRamp(Device* self, float gamma) {                            // -10..10 of the settings: darker or brighter
    constexpr int kSetGammaRamp = 21, kSteps = 256;
    const OptionalGuard guard(self);
    if (!self->hasGammaRamp || self->known.gamma == gamma) return;
    self->known.gamma = gamma;
    const float power = 1 / (2 * std::clamp(static_cast<float>((static_cast<double>(gamma) + 10) / 20), 0.0f, 1.0f));
    u16 ramp[3][kSteps];
    for (int i = 0; i < kSteps; ++i) {
        const double bright = std::pow(static_cast<double>(static_cast<float>(i) / 255), static_cast<double>(power));
        ramp[0][i] = ramp[1][i] = ramp[2][i] = static_cast<u16>(static_cast<s32>(static_cast<double>(static_cast<float>(bright)) * 65535));
    }
    tell(self->card, kSetGammaRamp, 0u, self->hasCalibration ? 1u : 0u, ramp);
}

// ---- files that changed while the game runs
bool isOlder(const FileDate& a, const FileDate& b) { return std::lexicographical_compare(std::begin(a.parts), std::end(a.parts), std::begin(b.parts), std::end(b.parts)); }
void readChanged(Registry* self) {
    constexpr int kReadAgain = 2;
    for (MadeThing& thing : self->made) {
        FileDate now{};
        call(::game::exe::fn::effects::fileDate, owners::fileSystem<Ref<void>>(), {&now, &thing.name});
        if (!isOlder(thing.date, now)) continue;
        thing.date = now;
        callVirtual(thing.object.get(), kReadAgain);
    }
}
void readAllChanged(Device* self) {
    if (global<u8>(::game::exe::var::render::mayRead) == 0) return;
    readChanged(&self->effects);
    callVirtual(self, slots::kFindChanged);
    readChanged(&self->textures);
}
template <u32 FUNCTION> void tellEffects(Device* self) { for (const MadeThing& effect : self->effects.made) call(FUNCTION, effect.object); }
void refreshEffects(Device* self) { for (const MadeThing& effect : self->effects.made) callVirtual(effect.object.get(), 6); }
void releaseSourcePictures(Device* self) {
    constexpr u32 kIsRead = 0xB4;
    call(::game::exe::fn::render::forgetSources, call<void*>(::game::exe::fn::render::clock, 0));
    for (const MadeThing& effect : self->effects.made) global<u8>(effect.object.address + kIsRead) = 0;
}

// ---- nothing bound, nothing known
void forgetKnown(KnownCard* self) {                                       // the pictures of the last 4 stages stay: those are the stages of vertex shaders
    constexpr int kPixelStages = 16;
    self->states.set(nullptr);
    self->thirds.set(nullptr);
    self->samplerStates.set(nullptr);
    std::fill(std::begin(self->isKnown), std::end(self->isKnown), u8{0});
    self->pixelShader.address = self->vertexShader.address = 0;
    self->indexes.set(nullptr);
    self->layout.set(nullptr);
    self->unknown1788 = -1;
    for (KnownStream& stream : self->streams) {
        stream.stream.set(nullptr);
        stream.offset = stream.stride = stream.repeats = 0;
    }
    for (int i = 0; i < kPixelStages; ++i) {
        std::fill(std::begin(self->stages[i].isKnown), std::end(self->stages[i].isKnown), u8{0});
        self->stages[i].texture.set(nullptr);
    }
    for (KnownSampler& sampler : self->samplers) std::fill(std::begin(sampler.isKnown), std::end(sampler.isKnown), u8{0});
    self->targets.set(nullptr);
    std::fill(std::begin(self->clipPlanes), std::end(self->clipPlanes), Vec4{});
}
void constructStages(KnownStage* self) {
    for (int i = 0; i < kStages; ++i) {
        std::fill(std::begin(self[i].isKnown), std::end(self[i].isKnown), u8{0});
        self[i].texture.address = 0;
    }
}
KnownCard* constructKnown(KnownCard* self) {
    self->states.address = self->thirds.address = self->samplerStates.address = 0;
    constructStages(self->stages);
    call(::game::exe::fn::render::startPlanes, &self->viewPlanes);
    self->gamma = 0;
    for (KnownStream& stream : self->streams) stream = {};
    self->indexes.address = self->layout.address = self->targets.address = 0;
    self->viewport = 0;
    forgetKnown(self);
    return self;
}
enum class Streams { kAll, kFirst };
void unbindStreams(Device* self, Streams which) {
    for (int i = 0; i < kStages; ++i) callVirtual(self, slots::kBindTexture, {i, 0});
    for (int i = 0; i < kCardStreams; ++i) callVirtual(self, slots::kBindStream, {which == Streams::kAll ? i : 0, 0});
    callVirtual(self, slots::kBindIndexes, {0, 0});
}
void stopPipeline(Device* self) {
    unbindStreams(self, Streams::kAll);
    forgetKnown(&self->known);
    bindColour(self, 0, self->colours[0].get());
    bindDepth(self, nullptr);
}
template <u32 COUNTER, int SLOT> void unbindShader(Device* self, Ref<CardShader>& bound) {
    const OptionalGuard guard(self);
    if (!bound) return;
    bound.address = 0;
    tell(self->card, SLOT, 0u);
    ++self->counter(COUNTER);
}
void unbindAll(Device* self) {
    constexpr int kSetVertexShader = 92, kSetPixelShader = 107, kBindLayout = 56;
    unbindStreams(self, Streams::kFirst);
    unbindShader<0x1BBC, kSetPixelShader>(self, self->known.pixelShader);
    unbindShader<0x1BC0, kSetVertexShader>(self, self->known.vertexShader);
    callVirtual(self, kBindLayout, {0});
    for (u32 i = 0; i < kCardTargets; ++i) bindColour(self, i, nullptr);
    bindDepth(self, nullptr);
}
void bindTargets(Device* self, CountedObject* targets) {
    constexpr u32 kGammaWrite = 0xC2;
    const OptionalGuard guard(self);
    if (targets == self->known.targets.get()) return;
    self->known.targets.set(targets);
    if (!targets) return;
    if (global<u8>(::game::exe::var::ocean::hasHalfFloats) != 0) setCardState(self, kGammaWrite, call(::game::exe::fn::render::hasGamma, targets) & 0xFF);
    for (u32 i = 1; i < kCardTargets; ++i) bindColour(self, i, nullptr);   // all away first: two targets of different sizes are never bound together
    for (u32 i = 0; i < kCardTargets; ++i) bindColour(self, i, call<CardSurface*>(::game::exe::fn::render::colourOf, targets, {i}));
    bindDepth(self, call<CardSurface*>(::game::exe::fn::render::depthOf, targets));
}
struct StateValue { u32 state, value; };
void setFirstStates(Device* self) {
    constexpr u32 kAll = 15;
    constexpr StateValue states[] = {{26, 1}, {28, 0}, {35, 0}, {7, 1}, {14, 1}, {23, 2}, {52, 0}, {185, 0}, {174, 0}, {15, 0}, {27, 0}, {22, 3}, {29, 0}, {8, 3}, {168, kAll}, {190, kAll}, {191, kAll}, {192, kAll}, {194, 0}};
    constexpr StateValue samplerStates[] = {{6, 2}, {5, 2}, {7, 1}, {1, 1}, {2, 1}, {3, 1}, {4, 0xFFFFFFFF}};
    for (const StateValue& s : states) setCardState(self, s.state, s.value);
    for (u32 i = 0; i < kSamplers; ++i) for (const StateValue& s : samplerStates) setSamplerState(self, i, s.state, s.value);
}

// ---- the screen itself, lost and found
namespace surface { constexpr int kTake = 5, kLose = 15; }
namespace texture { constexpr int kMakeAgain = 9, kLose = 8; }
namespace query { constexpr int kLose = 6, kAskAgain = 7; }
CardObject askCard(Device* self, int slot) {
    CardObject answer{};
    if (slot == 38) tell(self->card, slot, 0u, &answer); else tell(self->card, slot, &answer);
    return answer;
}
constexpr int kGetRenderTarget = 38, kGetDepthStencil = 40;
template <int SLOT> void takeScreen(Device* self, Counted<CardSurface>& out) {
    // B238F8, B23906, B2392C, B239E2: the card and the surface are each held by a pointer of their own for a moment (AddRef, Release)
    constexpr int kAddRef = 1, kRelease = 2;
    const auto touch = [](CardObject object) { if (object) { tell(object, kAddRef); tell(object, kRelease); } };
    touch(self->card);
    CardObject made = askCard(self, SLOT);
    if constexpr (SLOT == kGetRenderTarget) {                              // B23930, B2394F: only this one is held and asked for its description (the answer is not used)
        constexpr int kDescription = 12;
        u32 description[8]{};
        touch(made);
        tell(made, kDescription, description);
    }
    auto* surface = static_cast<CardSurface*>(constructSurface(made, 0, 0));
    out.set(surface);
    if (surface && --surface->users == 0) callVirtual(surface, 0);
    if constexpr (SLOT == kGetRenderTarget) touch(made); else if (made) { tell(made, kRelease); touch(made); return; }                           // B23AC7: let go before the last look (the surface holds it)
    letGoOfCard(made);
}
void takeScreens(Device* self) {
    takeScreen<kGetRenderTarget>(self, self->colours[0]);
    takeScreen<kGetDepthStencil>(self, self->depth);
    bindDepth(self, self->depth.get());
}
void restoreCard(Device* self) {
    if (self->isReady || self->isLost) return;
    self->isReady = 1;
    for (const auto& [slot, screen] : {std::pair{kGetRenderTarget, self->colours[0].get()}, {kGetDepthStencil, self->depth.get()}}) {
        CardObject made = askCard(self, slot);
        callVirtual(screen, surface::kTake, {made});
        letGoOfCard(made);
    }
    for (const auto& one : self->madeTextures) callVirtual(one.get(), texture::kMakeAgain, {self->card});
    for (const auto& one : self->madeSurfaces) callVirtual(one.get(), 16, {self->card});
    for (const auto& one : self->queries) callVirtual(one.get(), query::kAskAgain);
}
void loseCard(Device* self) {
    const OptionalGuard guard(self);
    if (!self->isReady) return;
    self->isReady = 0;
    unbindStreams(self, Streams::kFirst);
    if (self->depth) callVirtual(self->depth.get(), surface::kLose);
    for (const auto& colour : self->colours) if (colour) callVirtual(colour.get(), surface::kLose);
    for (const auto& one : self->queries) callVirtual(one.get(), query::kLose);
    for (const auto& one : self->madeTextures) callVirtual(one.get(), texture::kLose);
    for (const auto& one : self->madeSurfaces) callVirtual(one.get(), surface::kLose);
    forgetKnown(&self->known);
}
void showBackBuffer(Device* self, CountedObject* on) {
    constexpr int kGetBackBuffer = 18;
    CardObject buffer{};
    {
        const OptionalGuard guard(self);
        tell(self->card, kGetBackBuffer, 0u, 0u, 0u, &buffer);
        callVirtual(on, surface::kTake, {buffer});
    }
}
CountedObject* makeDepth(Device* self, u32 width, u32 height, u32 format, u32 samples, float quality, u32 canDiscard) {
    constexpr int kCreateDepthStencilSurface = 29;
    constexpr u32 kLost = 0x8876017C, kNoMemory = 0x8007000E, kDepthUsage = 0x100;
    const OptionalGuard guard(self);
    CardObject made{};
    const auto make = [&] { return tell(self->card, kCreateDepthStencilSurface, width, height, format, samples, static_cast<u32>(static_cast<s32>(quality)), canDiscard & 0xFF, &made, 0u); };
    const u32 result = make();
    if (!made && result != 0 && result != kLost && result != kNoMemory) {
        call(::game::exe::fn::render::recreate, self);
        make();
    }
    CountedObject* surface = constructSurface(made, kDepthUsage, 1);
    global<u32>(::game::exe::var::render::memoryUsed) += width * height * (bitsOf(format) / 8);
    self->madeSurfaces.append({addressOf(surface)});
    letGoOfCard(made);
    return surface;
}

// ---- one picture
u32 beginPicture(Device* self) {
    constexpr int kBeginScene = 41;
    if (self->isInPicture) return 1;
    self->isInPicture = 1;
    if (self->pause != 0) --self->pause;
    call(::game::exe::fn::render::checkCard, self);
    if (self->canDraw()) tell(self->card, kBeginScene);
    if (void* service = owners::renderService<Ref<void>>().get()) call(::game::exe::fn::render::forgetRecords, service);
    return 1;
}
void endPicture(Device* self, CountedObject* unknown) {
    constexpr int kEndScene = 42, kPresent = 17, kDrawFlatLines = 49, kUnknown = 68, kClear = 2, kShowQuery = 4, kIsWaiting = 11;
    constexpr u32 kLost = 0x88760868;
    if (!self->isInPicture) return;
    global<u8>(::game::exe::var::render::isEnding) = 1;
    {
        const OptionalGuard guard(self);
        call(::game::exe::fn::render::drawQueue, call<void*>(::game::exe::fn::render::commandQueue, 0));
        unbindStreams(self, Streams::kAll);
        {
            const Guard streams(reinterpret_cast<Lock*>(self->streamLock));
            call(::game::exe::fn::render::rewind, self->vertexBuffer);
        }
        call(::game::exe::fn::render::rewind, self->indexBuffer);
        if (unknown) callVirtual(self, kUnknown, {unknown});
        call(::game::exe::fn::render::drawBalls, self);
        callVirtual(self, kDrawFlatLines);
        call(::game::exe::fn::render::drawSprites, self);
        constexpr StateValue states[] = {{26, 0}, {26, 0}, {28, 0}, {7, 0}, {14, 0}, {23, 2}, {52, 0}, {15, 0}, {27, 0}, {22, 3}, {29, 0}, {8, 3}, {168, 15}, {52, 0}, {174, 0}, {194, 0}};
        for (const StateValue& s : states) setCardState(self, s.state, s.value);
        call(::game::exe::fn::render::liveDraw, 0);
        if (self->canDraw()) tell(self->card, kEndScene);
        forgetKnown(&self->known);
        call(::game::exe::fn::render::publishCounters, self->counters);
        self->isInPicture = 0;
        for (const auto& query : self->queries) if (*reinterpret_cast<const u32*>(query.get() + 1) == 0) callVirtual(query.get(), kShowQuery);
        if (global<u8>(::game::exe::var::render::mustClear) != 0) {
            constexpr u32 kColours = 1;
            const u32 black = 0;
            callVirtual(self, kClear, {0, 0, kColours, &black, 1.0f, 0});
            global<u8>(::game::exe::var::render::mustClear) = 0;
        }
        if (self->canDraw() && (callVirtual(self, kIsWaiting) & 0xFF) == 0 && tell(self->card, kPresent, 0u, 0u, 0u, 0u) == kLost) global<u8>(::game::exe::var::render::wasHung) = 1;
        *reinterpret_cast<u32*>(owners::renderEntries<Ref<u8>>().get() + 8) = 0;
        ++self->pictures;
        global<u8>(::game::exe::var::render::isEnding) = 0;
    }
}

// B2F4C0: takes one vertex layout out of the game's map of hardware layouts (the first entry that holds it). The exe walks with an iterator
// {map, node} in its own frame (entry esp - 8) and answers with that iterator's address, or with the first node when the map is empty;
// the iterator is kept in the same guest place here so the answer is the same word.
u32 forgetVertexLayout(u32 layout) {
    constexpr u32 kLayoutAt = 32;                                         // in a node of the map
    auto& c = cpu();
    const u32 keep = c.esp, end = x32::m32(::game::exe::var::render::vertexLayouts + 4), spot = keep - 8;   // the map: head node at +4
    c.esp = spot;                                                         // the frame: what the game's functions push goes below the iterator
    u32 node = x32::m32(end), answer = node;
    x32::m32(spot) = ::game::exe::var::render::vertexLayouts; x32::m32(spot + 4) = node;
    while (node != end) {
        if (x32::m32(node + kLayoutAt) == layout) { answer = call(::game::exe::fn::render::BSP_HardwareVertexLayoutTree_EraseIterator, ::game::exe::var::render::vertexLayouts, {spot, ::game::exe::var::render::vertexLayouts, node}); break; }
        answer = call(::game::exe::fn::render::BSP_HardwareVertexLayoutTree_AdvanceIterator, spot);
        node = x32::m32(spot + 4);
    }
    c.esp = keep;
    return answer;
}
x32::Rep rows[] = {
    {EXE_ROW(fn::render::HardwareVertexLayoutTree_RemoveFirstValue), "render_card", "forgetVertexLayout", GAME_STDCALL(forgetVertexLayout)},
    {0xB268C0, "render_card", "forgetPixelShader", GAME_MEMBER(forget<&Device::pixelShaders>)},
    {0xB268A0, "render_card", "forgetVertexShader", GAME_MEMBER(forget<&Device::vertexShaders>)},
    {0xB268E0, "render_card", "forgetVertexStream", GAME_MEMBER(forget<&Device::vertexStreams>)},
    {0xB26900, "render_card", "forgetIndexStream", GAME_MEMBER(forget<&Device::indexStreams>)},
    {0xB27D40, "render_card", "forgetTexture", GAME_MEMBER(forget<&Device::madeTextures>)},
    {0xB27D60, "render_card", "forgetSurface", GAME_MEMBER(forget<&Device::madeSurfaces>)},
    {0xB27CF0, "render_card", "forgetQuery", GAME_MEMBER(forgetQuery)},
    {0xB289A0, "render_card", "rememberVertexShader", GAME_MEMBER(remember<&Device::vertexShaders>)},
    {0xB289F0, "render_card", "rememberPixelShader", GAME_MEMBER(remember<&Device::pixelShaders>)},
    {0xB28A40, "render_card", "rememberVertexStream", GAME_MEMBER(remember<&Device::vertexStreams>)},
    {0xB287C0, "render_card", "makeVertexStream", GAME_MEMBER(makeVertexStream)},
    {0xB288B0, "render_card", "makeIndexStream", GAME_MEMBER(makeIndexStream)},
    {0xB27C20, "render_card", "makeQuery", GAME_MEMBER(makeQuery)},
    {0xB215D0, "render_card", "makeMemorySurface", GAME_MEMBER(makeMemorySurface)},
    {0xB2A9A0, "render_card", "makeDepth", GAME_MEMBER(makeDepth)},
    {0xB264A0, "render_card", "layoutFor", GAME_MEMBER(layoutFor)},
    {0xB26500, "render_card", "shareStates", GAME_MEMBER((share<0xB5EA10, &Device::states, 0x1CEC>))},
    {0xB265C0, "render_card", "shareThirds", GAME_MEMBER((share<0xB5EAA0, &Device::thirds, 0x1CF0>))},
    {0xB26680, "render_card", "shareSamplers", GAME_MEMBER((share<0xB5EB40, &Device::samplerStates, 0>))},
    {0xB20160, "render_card", "canBlend", GAME_MEMBER(canBeTarget<0x80001>)},
    {0xB20190, "render_card", "canReadInVertexShader", GAME_MEMBER(canBeTarget<0x100001>)},
    {0xB20A80, "render_card", "translateUsage", GAME_REGISTERS(translateUsage)},
    {0xB21EC0, "render_card", "isPossible", GAME_MEMBER(isPossible)},
    {0xB21210, "render_card", "bitsOf", GAME_MEMBER(bitsOf)},
    {0xB27D80, "render_card", "findSizes", GAME_MEMBER(findSizes)},
    {0xB1FFD0, "render_card", "compareSizes", GAME_CDECL(compareSizes)},
    {0xB295C0, "render_card", "findSampleCounts", GAME_MEMBER(findSampleCounts)},
    {0xB23D40, "render_card", "memoryOfTextures", GAME_MEMBER(memoryOfTextures)},
    {0xB1FE20, "render_card", "isInPicture", GAME_MEMBER(isInPicture)},
    {0xB20220, "render_card", "isBusy", GAME_MEMBER(isBusy)},
    {0xB20240, "render_card", "canDraw", GAME_MEMBER(canDraw)},
    {0xB24DC0, "render_card", "screenSurface", GAME_MEMBER(screenSurface)},
    {0xB21F10, "render_card", "sizeOfScreen", GAME_MEMBER(sizeOfScreen)},
    {0xB1FF20, "render_card", "showPointer", GAME_MEMBER(showPointer)},
    {0xB1FF70, "render_card", "readTarget", GAME_MEMBER(readTarget)},
    {0xB201D0, "render_card", "fillSurface", GAME_MEMBER(fillSurface)},
    {0xB21960, "render_card", "setGammaRamp", GAME_MEMBER(setGammaRamp)},
    {0xB21F70, "render_card", "readChangedTextures", GAME_MEMBER(readChanged)},
    {0xB22030, "render_card", "readChangedEffects", GAME_MEMBER(readChanged)},
    {0xB24FB0, "render_card", "readAllChanged", GAME_MEMBER(readAllChanged)},
    {0xB24DD0, "render_card", "refreshTexturesOfEffects", GAME_MEMBER(tellEffects<0xB19000>)},
    {0xB24E20, "render_card", "unloadTexturesOfEffects", GAME_MEMBER(tellEffects<0xB188A0>)},
    {0xB24FF0, "render_card", "refreshEffects", GAME_MEMBER(refreshEffects)},
    {0xB33A10, "render_card", "releaseSourcePictures", GAME_MEMBER(releaseSourcePictures)},
    {0xB241C0, "render_frame", "forgetKnown", GAME_MEMBER(forgetKnown)},
    {0xB27E80, "render_frame", "constructStages", GAME_MEMBER(constructStages)},
    {0xB29430, "render_frame", "constructKnown", GAME_MEMBER(constructKnown)},
    {0xB26920, "render_frame", "stopPipeline", GAME_MEMBER(stopPipeline)},
    {0xB24BF0, "render_frame", "unbindAll", GAME_MEMBER(unbindAll)},
    {0xB24E70, "render_frame", "bindTargets", GAME_MEMBER(bindTargets)},
    {0xB26170, "render_frame", "setFirstStates", GAME_MEMBER(setFirstStates)},
    {0xB238D0, "render_frame", "takeScreens", GAME_MEMBER(takeScreens)},
    {0xB23B10, "render_frame", "restoreCard", GAME_MEMBER(restoreCard)},
    {0xB262C0, "render_frame", "loseCard", GAME_MEMBER(loseCard)},
    {0xB214E0, "render_frame", "showBackBuffer", GAME_MEMBER(showBackBuffer)},
    {0xB2B200, "render_frame", "beginPicture", GAME_MEMBER(beginPicture)},
    {0xB2D8E0, "render_frame", "endPicture", GAME_MEMBER(endPicture)},
};
extern "C" const x32::Fn k3a_00B20240 = GAME_MEMBER(canDraw); extern "C" void k3_00B20240(x32::Cpu& c) { k3a_00B20240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B241C0 = GAME_MEMBER(forgetKnown); extern "C" void k3_00B241C0(x32::Cpu& c) { k3a_00B241C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B262C0 = GAME_MEMBER(loseCard); extern "C" void k3_00B262C0(x32::Cpu& c) { k3a_00B262C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B27D80 = GAME_MEMBER(findSizes); extern "C" void k3_00B27D80(x32::Cpu& c) { k3a_00B27D80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B2D8E0 = GAME_MEMBER(endPicture); extern "C" void k3_00B2D8E0(x32::Cpu& c) { k3a_00B2D8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1FF70 = GAME_MEMBER(readTarget); extern "C" void k3_00B1FF70(x32::Cpu& c) { k3a_00B1FF70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B238D0 = GAME_MEMBER(takeScreens); extern "C" void k3_00B238D0(x32::Cpu& c) { k3a_00B238D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B23B10 = GAME_MEMBER(restoreCard); extern "C" void k3_00B23B10(x32::Cpu& c) { k3a_00B23B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B24BF0 = GAME_MEMBER(unbindAll); extern "C" void k3_00B24BF0(x32::Cpu& c) { k3a_00B24BF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B24FB0 = GAME_MEMBER(readAllChanged); extern "C" void k3_00B24FB0(x32::Cpu& c) { k3a_00B24FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B26170 = GAME_MEMBER(setFirstStates); extern "C" void k3_00B26170(x32::Cpu& c) { k3a_00B26170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B26920 = GAME_MEMBER(stopPipeline); extern "C" void k3_00B26920(x32::Cpu& c) { k3a_00B26920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B29430 = GAME_MEMBER(constructKnown); extern "C" void k3_00B29430(x32::Cpu& c) { k3a_00B29430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B295C0 = GAME_MEMBER(findSampleCounts); extern "C" void k3_00B295C0(x32::Cpu& c) { k3a_00B295C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B20220 = GAME_MEMBER(isBusy); extern "C" void k3_00B20220(x32::Cpu& c) { k3a_00B20220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B20A80 = GAME_REGISTERS(translateUsage); extern "C" void k3_00B20A80(x32::Cpu& c) { k3a_00B20A80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
extern "C" const x32::Fn k3a_00B20160 = &x32::FnT<decltype(&::game::render::canBeTarget<524289>)>::adapt<x32::CC_THISCALL, &::game::render::canBeTarget<524289>>; extern "C" void k3_00B20160(x32::Cpu& c) { k3a_00B20160(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B20190 = &x32::FnT<decltype(&::game::render::canBeTarget<1048577>)>::adapt<x32::CC_THISCALL, &::game::render::canBeTarget<1048577>>; extern "C" void k3_00B20190(x32::Cpu& c) { k3a_00B20190(c); }   // K3 direct target (batch 6: adapter of this module)
