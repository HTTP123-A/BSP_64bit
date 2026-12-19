// pools.cpp - taking and giving back the rooms of render objects. Each kind has a pool of its own; here are the many small doors to them.
#include "render_calls.h"

namespace game::render {
namespace {
template <u32 TAKE, u32 POOL> void* take() { return call<void*>(TAKE, Ref<void>{POOL}); }
template <u32 GIVE, u32 POOL> void giveBack(void* room) { call(GIVE, Ref<void>{POOL}, {room}); }
enum DeleteFlag : u8 { kFreeRoom = 1 };
template <u32 DESTRUCT, u32 GIVE, u32 POOL> void* destroy(void* self, u8 flags) {
    call(DESTRUCT, self);
    if (flags & kFreeRoom) giveBack<GIVE, POOL>(self);
    return self;
}
namespace pool {                                                          // address of each pool
constexpr u32 kMaterials = 0xF8D3AC, kParameters = 0xF8D3E4, kSections = 0x10901D4, kPointLights = 0x109011C, kDirectLights = 0x1090154;
constexpr u32 kSurfaces = 0x108DB00, kTextures = 0x108DB38, kCubes = 0x108DB70, kVolumes = 0x108DBA8, kPasses = 0x108FBF8, kStateLists = 0x108FEE4;
constexpr u32 kDeclarations = 0x108FD38, kDeclaredLayouts = 0x108FD70, kIndexBuffers = 0x108FDA8, kVertexBuffers = 0x108FDE0, kVertexStreams = 0x108FE18, kIndexStreams = 0x108FE50, kLayouts = 0x108FE9C;
}  // namespace pool
namespace give {
constexpr u32 kMaterial = 0xB17A80, kSection = 0xB859B0, kPointLight = 0xB7B1D0, kDirectLight = 0xB7B2F0, kSurface = 0xB3D860, kTexture = 0xB3D8D0, kCube = 0xB3D940, kPass = 0xB40A40, kStateList = 0xB62280;
constexpr u32 kDeclaration = 0xB47950, kDeclaredLayout = 0xB479C0, kBuffer = 0xB49500, kVertexStream = 0xB49570, kIndexStream = 0xB495E0, kLayout = 0xB60110;
}  // namespace give
constexpr u32 kNodeReturn = 0xB6E670, kLightEnd = 0xB7C5B0, kDirectLightTable = 0xD62FB0;
void* destroyLight(Node* self, u8 flags) {
    call(kLightEnd, self);
    if (flags & kFreeRoom) call(kNodeReturn, self);
    return self;
}
void* destroyDirectLight(Node* self, u8 flags) {
    self->table = kDirectLightTable;
    return destroy<kLightEnd, give::kDirectLight, pool::kDirectLights>(self, flags);
}

x32::Rep rows[] = {
    {0xB18780, "render_pools", "takeMaterial", GAME_STDCALL((take<0xB18200, pool::kMaterials>))},
    {0xB18790, "render_pools", "takeParameter", GAME_STDCALL((take<0xB185A0, pool::kParameters>))},
    {0xB85EE0, "render_pools", "takeSection", GAME_STDCALL((take<0xB85D30, pool::kSections>))},
    {0xB7BD30, "render_pools", "takePointLight", GAME_STDCALL((take<0xB7B810, pool::kPointLights>))},
    {0xB7BD40, "render_pools", "takeDirectLight", GAME_STDCALL((take<0xB7BAC0, pool::kDirectLights>))},
    {0xB3F2A0, "render_pools", "takeSurface", GAME_STDCALL((take<0xB3ED40, pool::kSurfaces>))},
    {0xB3F2B0, "render_pools", "takeTexture", GAME_STDCALL((take<0xB3EF60, pool::kTextures>))},
    {0xB3F2C0, "render_pools", "takeCube", GAME_STDCALL((take<0xB3F170, pool::kCubes>))},
    {0xB3F2D0, "render_pools", "takeVolume", GAME_STDCALL((take<0xB3ED40, pool::kVolumes>))},
    {0xB41820, "render_pools", "takePass", GAME_STDCALL((take<0xB41210, pool::kPasses>))},
    {0xB62760, "render_pools", "takeStateList", GAME_STDCALL((take<0xB62630, pool::kStateLists>))},
    {0xB488C0, "render_pools", "takeDeclaration", GAME_STDCALL((take<0xB48560, pool::kDeclarations>))},
    {0xB4B350, "render_pools", "takeIndexBuffer", GAME_STDCALL((take<0xB4AC60, pool::kIndexBuffers>))},
    {0xB4B360, "render_pools", "takeVertexBuffer", GAME_STDCALL((take<0xB4AC60, pool::kVertexBuffers>))},
    {0xB4B370, "render_pools", "takeVertexStream", GAME_STDCALL((take<0xB4AE80, pool::kVertexStreams>))},
    {0xB4B380, "render_pools", "takeIndexStream", GAME_STDCALL((take<0xB4B0A0, pool::kIndexStreams>))},
    {0xB606F0, "render_pools", "takeLayout", GAME_STDCALL((take<0xB605B0, pool::kLayouts>))},

    {0xB17D70, "render_pools", "giveMaterial", GAME_MEMBER((giveBack<give::kMaterial, pool::kMaterials>))},
    {0xB85B20, "render_pools", "giveSection", GAME_MEMBER((giveBack<give::kSection, pool::kSections>))},
    {0xB7B600, "render_pools", "givePointLight", GAME_MEMBER((giveBack<give::kPointLight, pool::kPointLights>))},
    {0xB7B610, "render_pools", "giveDirectLight", GAME_MEMBER((giveBack<give::kDirectLight, pool::kDirectLights>))},
    {0xB3DCC0, "render_pools", "giveSurface", GAME_MEMBER((giveBack<give::kSurface, pool::kSurfaces>))},
    {0xB3DCD0, "render_pools", "giveTexture", GAME_MEMBER((giveBack<give::kTexture, pool::kTextures>))},
    {0xB3DCE0, "render_pools", "giveCube", GAME_MEMBER((giveBack<give::kCube, pool::kCubes>))},
    {0xB3DCF0, "render_pools", "giveVolume", GAME_MEMBER((giveBack<give::kSurface, pool::kVolumes>))},
    {0xB41040, "render_pools", "givePass", GAME_MEMBER((giveBack<give::kPass, pool::kPasses>))},
    {0xB623C0, "render_pools", "giveStateList", GAME_MEMBER((giveBack<give::kStateList, pool::kStateLists>))},
    {0xB47C00, "render_pools", "giveDeclaration", GAME_MEMBER((giveBack<give::kDeclaration, pool::kDeclarations>))},
    {0xB49950, "render_pools", "giveVertexBuffer", GAME_MEMBER((giveBack<give::kBuffer, pool::kVertexBuffers>))},
    {0xB49960, "render_pools", "giveVertexStream", GAME_MEMBER((giveBack<give::kVertexStream, pool::kVertexStreams>))},
    {0xB49970, "render_pools", "giveIndexStream", GAME_MEMBER((giveBack<give::kIndexStream, pool::kIndexStreams>))},
    {0xB60260, "render_pools", "giveLayout", GAME_MEMBER((giveBack<give::kLayout, pool::kLayouts>))},

    {0xB194B0, "render_pools", "destroyMaterial", GAME_MEMBER((destroy<0xB192F0, give::kMaterial, pool::kMaterials>))},
    {0xB86690, "render_pools", "destroySection", GAME_MEMBER((destroy<0xB86420, give::kSection, pool::kSections>))},
    {0xB7C850, "render_pools", "destroyPointLight", GAME_MEMBER((destroy<0xB7C770, give::kPointLight, pool::kPointLights>))},
    {0xB7C820, "render_pools", "destroyDirectLight", GAME_MEMBER(destroyDirectLight)},
    {0xB7C800, "render_pools", "destroyLight", GAME_MEMBER(destroyLight)},
    {0xB3F5B0, "render_pools", "destroySurface", GAME_MEMBER((destroy<0xB3F4E0, give::kSurface, pool::kSurfaces>))},
    {0xB3F590, "render_pools", "destroyTexture", GAME_MEMBER((destroy<0xB3F2E0, give::kTexture, pool::kTextures>))},
    {0xB3F410, "render_pools", "destroyCube", GAME_MEMBER((destroy<0xB3EAD0, give::kCube, pool::kCubes>))},
    {0xB3F430, "render_pools", "destroyVolume", GAME_MEMBER((destroy<0xB3EB70, give::kSurface, pool::kVolumes>))},
    {0xB46910, "render_pools", "destroyPass", GAME_MEMBER((destroy<0xB454E0, give::kPass, pool::kPasses>))},
    {0xB48CA0, "render_pools", "destroyDeclaration", GAME_MEMBER((destroy<0xB48B70, give::kDeclaration, pool::kDeclarations>))},
    {0xB48C80, "render_pools", "destroyDeclaredLayout", GAME_MEMBER((destroy<0xB48960, give::kDeclaredLayout, pool::kDeclaredLayouts>))},
    {0xB4C210, "render_pools", "destroyIndexBuffer", GAME_MEMBER((destroy<0xB4B900, give::kBuffer, pool::kIndexBuffers>))},
    {0xB4C230, "render_pools", "destroyVertexBuffer", GAME_MEMBER((destroy<0xB4BAB0, give::kBuffer, pool::kVertexBuffers>))},
    {0xB4BF10, "render_pools", "destroyVertexStream", GAME_MEMBER((destroy<0xB4B5D0, give::kVertexStream, pool::kVertexStreams>))},
    {0xB60770, "render_pools", "destroyLayout", GAME_MEMBER((destroy<0xB60700, give::kLayout, pool::kLayouts>))},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
