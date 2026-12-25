// card.h - the renderer of the game as its own functions see it: what is bound in the graphics card, and all that was made on it.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../shared/memory.h"
#include "render_calls.h"
#include "../exe/addresses.h"

namespace game::render {
using CardObject = Ref<void>;                                             // an object of Direct3D: its functions take the object as the first value on the stack
template <class... A> u32 tell(CardObject object, int slot, A... a) { return callVirtual(object.get(), slot, {object, a...}); }
inline void letGoOfCard(CardObject& object) {
    constexpr int kRelease = 2;
    if (!object) return;
    tell(object, kRelease);
    object.address = 0;
}
struct StateBlock : CountedObject { Ref<u32> numbers; s32 count; };
struct CardSurface : CountedObject { u8 a[0x24]; CardObject made; };      // Surface, with what it is on the card
AT(CardSurface, made, 0x2C);
struct CardShader { u8 a[8]; u32 made; };

// ---- what the card was told last: nothing is told twice
constexpr int kCardStates = 210, kStageStates = 33, kSamplerStates = 14, kStages = 20, kSamplers = 20, kCardStreams = 4, kCardTargets = 4;
struct KnownStage { u8 isKnown[kStageStates], a[3]; u32 values[kStageStates]; Counted<CountedObject> texture; };
struct KnownSampler { u8 isKnown[kSamplerStates], a[2]; u32 values[kSamplerStates]; };
struct KnownStream { Counted<CountedObject> stream; u32 offset, stride, repeats; };
struct KnownCard {
    Counted<StateBlock> states, thirds, samplerStates;
    u8 isKnown[kCardStates], a[2]; u32 values[kCardStates];
    KnownStage stages[kStages]; KnownSampler samplers[kSamplers];
    Ref<CardShader> pixelShader, vertexShader;
    KnownStream streams[kCardStreams]; Counted<CountedObject> indexes, layout; s32 unknown1788;
    hot::PlaneSet viewPlanes; u32 viewport; Counted<CountedObject> targets; Vec4 clipPlanes[6]; float gamma;
};
static_assert(sizeof(KnownStage) == 0xAC && sizeof(KnownSampler) == 0x48 && sizeof(KnownCard) == 0x193C);
AT(KnownCard, stages, 0x428); AT(KnownCard, samplers, 0x1198); AT(KnownCard, streams, 0x1740); AT(KnownCard, viewPlanes, 0x178C); AT(KnownCard, targets, 0x18D4); AT(KnownCard, clipPlanes, 0x18D8);

struct FileDate { u32 parts[5]; };                                        // the greatest part first
struct MadeThing { String name; u32 unknown8[3]; FileDate date; Ref<CountedObject> object; };
struct Registry { u32 table; Array<MadeThing> made; u32 unknown10; };
struct FlatPoint { Vec4 place; u32 colour; };
struct SpacePoint { Vec3 place; u32 colour; };
struct DebugBall { Vec4 ball; u32 unknown10, unknown14; };
struct DebugSprite { Counted<CountedObject> texture; u32 values[9]; };
struct Screen { Size size; u32 format, buffers, samples, sampleQuality, swap; Ref<void> window; u32 isWindowed, hasDepth, depthFormat, flags, refresh, interval; };
static_assert(sizeof(MadeThing) == 0x2C && sizeof(FlatPoint) == 20 && sizeof(DebugBall) == 24 && sizeof(DebugSprite) == 40 && sizeof(Screen) == 0x38);

struct Device {                                                           // the object itself: Renderer is how others see it
    u32 table; Ref<Lock> lock; u32 unknown8, table2; u32 unknown10, pictures; float unknown18;
    Array<Size> sizes; Array<u32> sampleCounts; KnownCard known;
    Ref<void> worker; Ref<CountedObject> vertexBuffer, indexBuffer; Counted<CardSurface> colours[kCardTargets], depth;
    CardObject direct3d; u32 unknown1994, isInPicture; Ref<Lock> resetLock; Array<Ref<CountedObject>> queries; u32 unknown19AC;
    Array<Ref<CountedObject>> newStreams; u32 a[2]; Array<Ref<CountedObject>> newIndexes; u32 b[3];
    u32 sizeNow; Ref<Model> lines; u32 c[2], clipPlanesOn, cameraClipPlanes; u8 streamLock[0x1C];   // cameraClipPlanes: how many the camera brought, clipPlanesOn may hold more for a while
    CardObject card; u32 isWide, unknown1A18, unknown1A1C; Size shown; Screen screen; Registry unknown1A60, textures; u32 d[4]; Registry effects;
    Array<Ref<CountedObject>> vertexStreams, indexStreams, vertexShaders, pixelShaders, thirds, states, samplerStates, madeTextures, madeSurfaces;
    u8 e[0x39], hasClipPlanes, e2, hasGammaRamp, hasCalibration, f[0x23]; u32 counters[93]; u32 stateBlocks, thirdBlocks;
    Array<SpacePoint> spaceLines; Array<FlatPoint> flatLines; Array<DebugBall> balls; Array<DebugSprite> sprites;
    u32 g[25]; u8 isNvidia, h, isLost, isReady, areBuffersLent, i[3]; u32 pause;
    u32& counter(u32 place) { return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(this) + place); }                        // how often something was told in this picture
    bool canDraw() const { return pause == 0 && !isLost; }
};
AT(Device, known, 0x34); AT(Device, worker, 0x1970); AT(Device, direct3d, 0x1990); AT(Device, queries, 0x19A0); AT(Device, newIndexes, 0x19C4); AT(Device, lines, 0x19E0); AT(Device, card, 0x1A10); AT(Device, screen, 0x1A28); AT(Device, textures, 0x1A74); AT(Device, effects, 0x1A98);
AT(Device, clipPlanesOn, 0x19EC); AT(Device, vertexStreams, 0x1AAC); AT(Device, hasClipPlanes, 0x1B51); AT(Device, hasGammaRamp, 0x1B53); AT(Device, counters, 0x1B78); AT(Device, spaceLines, 0x1CF4); AT(Device, isNvidia, 0x1D88); AT(Device, pause, 0x1D90);


class OptionalGuard {                                                     // the renderer is only locked when a second thread draws
public:
    explicit OptionalGuard(Device* owner) : owner_(owner) { if (isUsed()) entered_ = callVia<u32>(k3_00B33AD0, ::game::exe::fn::renderer::enterOptionalGuard, owner) & 0xFF; }
    ~OptionalGuard() { if (isUsed()) call(::game::exe::fn::renderer::leaveOptionalGuard, owner_, {entered_}); }
    OptionalGuard(const OptionalGuard&) = delete;
    OptionalGuard& operator=(const OptionalGuard&) = delete;
private:
    static bool isUsed() { return global<u8>(::game::exe::var::render::guardFlag) != 0; }
    Device* owner_;
    u32 entered_ = 0;
};
u32 cardUsage(u32 flags, u32 kind, u32* memory);                          // flags of the game -> what Direct3D calls usage, and where the thing lives
void bindColour(Device* self, u32 place, CardSurface* surface);
void bindDepth(Device* self, CardSurface* surface);
void setCardState(Device* self, u32 state, u32 value);
void setSamplerState(Device* self, u32 sampler, u32 state, u32 value);
}  // namespace game::render
