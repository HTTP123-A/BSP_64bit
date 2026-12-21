// water_drops.cpp - drops of water on the glass of the camera: they sit still, lose hold, run down and are pushed aside when the camera moves.
#include "../shared/owners.h"
#include "effect_parts.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace effects {
namespace {
struct Point {                                                            // on the screen: -1..1, y up
    float x, y;
    Point operator+(Point o) const { return {x + o.x, y + o.y}; }
    Point operator*(float f) const { return {x * f, y * f}; }
};
Point unitOrNothing(Point p) { const float size = std::sqrt(p.x * p.x + p.y * p.y); return size == 0.0f ? Point{0, 0} : p * (1.0f / size); }
struct Drop {
    Point place;
    float width, height, speed;
    Point outwards;                                                       // away from the middle of the screen
    float life, left;
    Point way;                                                            // its lower end points there
    float hold;                                                           // 1: sits still, 0: runs
    s32 picture;
};
static_assert(sizeof(Drop) == 0x34);
struct DropView : SceneNode { u8 unknown14C[0x7C]; float aspect; };       // the camera
FIELD_AT(DropView, aspect, 0x1C8);
struct WaterDrops : SceneNode {
    u8 unknown14C[0x38];
    Array<Drop> drops;
    s32 wanted;
    float smallest, largest, shortestLife, longestLife;
    float stickyPercent;                                                  // of the drops hold on for very long
    s32 alive;
    Vec3 lastCamera, moved;                                               // moved: against the way of the camera
    float gravity;
    Counted<CountedObject> texture;                                       // square pictures side by side
    s32 pictures;
    float pictureWidth;
    u8 coversEdges, startsAboveScreen, onlyAtTop, ignoresCamera;
    void start(const DropView& camera);
    void step(SceneNode* camera, Vec3 place, float seconds);
    void draw();
private:
    Point startPlace(float roll) const;
    void begin(Drop& drop, s32 number, float roll, float aspect) const;
};
FIELD_AT(WaterDrops, drops, 0x184); FIELD_AT(WaterDrops, wanted, 0x190); FIELD_AT(WaterDrops, alive, 0x1A8); FIELD_AT(WaterDrops, moved, 0x1B8);
FIELD_AT(WaterDrops, texture, 0x1C8); FIELD_AT(WaterDrops, coversEdges, 0x1D4);
s32& dropsInAll() { return global<s32>(::game::exe::var::effects::all); }

// ---- a new shower
Point WaterDrops::startPlace(float roll) const {
    Point p;
    p.x = randomBetween(-1.0f, 1.0f);
    if (!coversEdges) {
        p.y = startsAboveScreen ? randomBetween(1.0f, 1.1f) : onlyAtTop ? randomBetween(0.5f, 0.8f) : randomBetween(-1.0f, 1.0f);
        return p;
    }
    constexpr float kToCorner = 1.4142f;                                  // more of them near the upper edge, whichever edge of the screen that is
    const float down = randomBetween(0.0f, 1.0f);
    p = Point{p.x, 1.0f - down * down} * kToCorner;
    return {std::cos(roll) * p.x + std::sin(roll) * p.y, std::sin(roll) * p.x - std::cos(roll) * p.y};
}
void WaterDrops::begin(Drop& drop, s32 number, float roll, float aspect) const {
    constexpr float kMiddle = 0.01f, kHoldsOn = 1000.0f;
    drop.place = startPlace(roll);
    drop.width = randomBetween(smallest, largest);
    drop.height = drop.width * aspect;
    drop.speed = std::hypot(drop.width, drop.height) * randomBetween(0.5f, 1.0f);
    drop.life = drop.left = randomBetween(shortestLife, longestLife);
    drop.outwards = unitOrNothing(drop.place + Point{-kMiddle, -kMiddle});
    drop.way = {0.0f, 0.0f};
    drop.hold = 1.0f;
    if (static_cast<float>(number) < static_cast<float>(wanted) * stickyPercent / 100.0f) {
        drop.hold = kHoldsOn;
        drop.life = drop.left = 2.0f * drop.life;
    }
    drop.picture = std::max(static_cast<s32>(randomBetween(0.0f, 1000.0f)) & (pictures - 1), 0);
}
void WaterDrops::start(const DropView& camera) {
    constexpr int kBuildGeometry = 23;
    constexpr s32 kMostInAll = 3000;
    constexpr float kHalfTurn = 3.14f;
    const Matrix& view = camera.world();
    lastCamera = view.place.v;
    callVirtual(this, kBuildGeometry);
    call(exe::fn::effects::showDistortion, owners::renderService<Ref<void>>().get(), {this, 0});
    call(exe::fn::node::setVisibility, this, {0.0f, 0});
    wanted = std::clamp(wanted, 0, std::max(kMostInAll - dropsInAll(), 0));
    dropsInAll() += wanted;
    if (wanted > drops.capacity) drops.reserve(wanted);
    drops.count = wanted;
    float roll = -std::asin(std::clamp(view.right.v.y, -1.0f, 1.0f));
    if (view.up.v.y < 0.0f) roll = kHalfTurn - roll;
    s32 number = 0;
    for (Drop& drop : drops) begin(drop, ++number, roll, camera.aspect);
    alive = wanted;
}

// ---- a step
Point onScreen(Vec3 v, const Matrix& view) { const auto t = view.turn(); return {dot(v, {t.right.x, t.up.x, t.front.x}), dot(v, {t.right.y, t.up.y, t.front.y})}; }
void WaterDrops::step(SceneNode* camera, Vec3 place, float seconds) {
    constexpr float kWobble = 0.628318548f, kLosesHold = 0.2f;
    moved = (place - lastCamera) * -1.0f;
    lastCamera = place;
    const Matrix& view = *call<const Matrix*>(exe::fn::cameraInput::viewOfCamera, camera);
    const Point push = onScreen(moved, view), down = onScreen({0.0f, -1.0f, 0.0f}, view);
    const float distance = lengthAsExe(moved);
    call(exe::fn::node::setVisibility, this, {alive == 0 ? 0.0f : 1.0f, 0});
    alive = 0;
    for (Drop& drop : drops) {
        drop.left = std::max(drop.left - seconds, 0.0f);
        if (drop.left == 0.0f) continue;
        ++alive;
        if (drop.hold <= 1.0f && !ignoresCamera) {
            Point shake;
            shake.x = randomBetween(-1.0f, 1.0f);
            shake.y = randomBetween(-1.0f, 1.0f);
            shake = unitOrNothing(shake) * randomBetween(0.001f, 0.005f);
            drop.place = drop.place + shake * distance * drop.hold + (drop.outwards + push) * distance * drop.speed * seconds;
        }
        drop.hold = std::max(0.0f, drop.hold - seconds * kLosesHold);
        drop.way = {0.0f, -1.0f};
        const float angle = randomBetween(-kWobble, kWobble), s = std::sin(angle), c = std::cos(angle);
        const Point fall{c * down.x - s * down.y, c * down.y + s * down.x};
        drop.place = drop.place + fall * seconds * gravity * drop.speed * std::clamp(1.0f - drop.hold, 0.0f, 1.0f);
    }
}

// ---- drawing
struct DropCorner { Point place; float depth; u32 colour; float u, v; };
static_assert(sizeof(DropCorner) == 0x18);
struct MeshPart { u8 unknown00[0x10]; s32 corners; u32 unknown14; s32 triangles; };
DropCorner* writeDrop(DropCorner* corner, const Drop& drop, const float& pictureWidth) {
    constexpr float kMostOpacity = 204.0f;
    const Point up = unitOrNothing(drop.way * -1.0f), right{up.y, -up.x};
    DropCorner* const first = corner;
    for (const float y : {1.0f, -1.0f})
        for (const float x : {1.0f, -1.0f}) {
            corner->place = drop.place + (right * (x * drop.width) + up * (y * drop.height));
            corner->depth = 0.5f;
            ++corner;
        }
    const float width = pictureWidth;
    const float u = static_cast<float>(static_cast<double>(drop.picture) * width);
    for (int i = 0; i < 4; ++i) {
        first[i].u = i & 1 ? u + width : u;
        first[i].v = i < 2 ? 0.0f : 1.0f;
    }
    const u32 colour = static_cast<u32>(static_cast<u8>(static_cast<s32>(drop.left / drop.life * kMostOpacity))) << 24 | 0xFFFFFF;
    for (int i = 0; i < 4; ++i) first[i].colour = colour;
    return corner;
}
void WaterDrops::draw() {
    constexpr int kOpen = 4, kClose = 5;
    void* geometry = call<void*>(exe::fn::effects::geometry, this, {0});
    void* buffer = call<void*>(exe::fn::effects::vertexStream, geometry, {0});
    auto* corner = callVirtual<DropCorner*>(buffer, kOpen, {alive * 4, 0, 0});
    geometry = call<void*>(exe::fn::effects::geometry, this, {0});
    auto& part = *call<MeshPart*>(exe::fn::effects::part, geometry, {0});
    part.corners = alive * 4;
    part.triangles = alive * 2;
    if (corner) {
        for (u32 i = 0; i != static_cast<u32>(drops.count); ++i) {
            const Drop& drop = *drops.place(static_cast<s32>(i));
            if (drop.left != 0.0f) corner = writeDrop(corner, drop, pictureWidth);
        }
    }
    callVirtual(buffer, kClose);
}

// ---- the game's functions
WaterDrops* construct(WaterDrops* drops) {
    const OwnedString name("waterdrops");
    call(exe::fn::effects::generatedModel, drops, {&name});
    drops->table = exe::vtable::WaterDropsDrops;
    drops->drops = {};
    drops->smallest = 0.01f; drops->largest = 0.025f;
    drops->shortestLife = 0.5f; drops->longestLife = 4.0f;
    drops->gravity = 0.95f;
    drops->texture.address = 0;
    drops->coversEdges = 1;
    drops->startsAboveScreen = drops->onlyAtTop = drops->ignoresCamera = 0;
    return drops;
}
void destroy(WaterDrops* drops) {
    drops->table = exe::vtable::WaterDropsDrops;
    dropsInAll() = std::max(dropsInAll() - drops->wanted, 0);
    drops->texture.set(nullptr);
    drops->drops.count = 0;
    release(drops->drops.items.get());
    call(exe::fn::effects::endModel, drops);
}
void setTexture(WaterDrops* drops, CountedObject* texture) {
    constexpr int kWidth = 15, kHeight = 16;
    drops->texture.set(texture);
    const u32 height = callVirtual<u32>(texture, kHeight);
    drops->pictures = static_cast<s32>(callVirtual<u32>(texture, kWidth) / std::max(height, 1u));
    drops->pictureWidth = 1.0f / static_cast<float>(drops->pictures);
}
bool wantsToDraw(WaterDrops* drops, u32, u32) {
    constexpr int kDraw = 24;
    if (drops->alive == 0) return false;
    callVirtual(drops, kDraw);
    return true;
}
bool isFinished(const WaterDrops* drops) { return drops->alive == 0; }
void setSizes(WaterDrops* drops, float from, float to) { drops->smallest = from; drops->largest = to; }
void setLives(WaterDrops* drops, float from, float to) { drops->shortestLife = from; drops->longestLife = to; }
void setGravity(WaterDrops* drops, float gravity) { drops->gravity = gravity; }
void setStickyPercent(WaterDrops* drops, float percent) { drops->stickyPercent = percent; }
void setCoversEdges(WaterDrops* drops, u8 on) { drops->coversEdges = on; }
void setStartsAboveScreen(WaterDrops* drops, u8 on) { drops->startsAboveScreen = on; }
void setOnlyAtTop(WaterDrops* drops, u8 on) { drops->onlyAtTop = on; }
void setIgnoresCamera(WaterDrops* drops, u8 on) { drops->ignoresCamera = on; }
void start(WaterDrops* drops, u32, const DropView* camera) { drops->start(*camera); }
void step(WaterDrops* drops, SceneNode* camera, float x, float y, float z, float seconds) { drops->step(camera, {x, y, z}, seconds); }
void draw(WaterDrops* drops) { drops->draw(); }

x32::Rep rows[] = {
    {0xBC1150, "weather_drops", "isFinished", GAME_MEMBER(isFinished)},
    {0xBC1160, "weather_drops", "setSizes", GAME_MEMBER(setSizes)},
    {0xBC1180, "weather_drops", "setLives", GAME_MEMBER(setLives)},
    {0xBC11B0, "weather_drops", "setGravity", GAME_MEMBER(setGravity)},
    {0xBC11D0, "weather_drops", "setStickyPercent", GAME_MEMBER(setStickyPercent)},
    {0xBC11F0, "weather_drops", "setCoversEdges", GAME_MEMBER(setCoversEdges)},
    {0xBC1200, "weather_drops", "setStartsAboveScreen", GAME_MEMBER(setStartsAboveScreen)},
    {0xBC1210, "weather_drops", "setOnlyAtTop", GAME_MEMBER(setOnlyAtTop)},
    {0xBC1220, "weather_drops", "setIgnoresCamera", GAME_MEMBER(setIgnoresCamera)},
    {0xBC1230, "weather_drops", "wantsToDraw", GAME_MEMBER(wantsToDraw)},
    {0xBC12F0, "weather_drops", "step", GAME_MEMBER(step)},
    {0xBC1990, "weather_drops", "setTexture", GAME_MEMBER(setTexture)},
    {0xBC1A20, "weather_drops", "start", GAME_MEMBER(start)},
    {0xBC1F30, "weather_drops", "destroy", GAME_MEMBER(destroy)},
    {0xBC2030, "weather_drops", "construct", GAME_MEMBER(construct)},
    {0xBC2340, "weather_drops", "draw", GAME_MEMBER(draw)},
};
extern "C" const x32::Fn k3a_00BC1F30 = GAME_MEMBER(destroy); extern "C" void k3_00BC1F30(x32::Cpu& c) { k3a_00BC1F30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC2030 = GAME_MEMBER(construct); extern "C" void k3_00BC2030(x32::Cpu& c) { k3a_00BC2030(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects
