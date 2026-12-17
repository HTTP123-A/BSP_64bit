// pools.cpp - taking and giving back the rooms of render objects. Each kind has a pool of its own; here are the many small doors to them.
#include "render_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"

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
}  // namespace pool
void* destroyLight(Node* self, u8 flags) {
    call(::game::exe::fn::render::endLight, self);
    if (flags & kFreeRoom) call(::game::exe::fn::render::nodeReturn, self);
    return self;
}
void* destroyDirectLight(Node* self, u8 flags) {
    self->table = ::game::exe::vtable::DirectLight;
    return destroy<::game::exe::fn::render::endLight, ::game::exe::fn::render::directLight, ::game::exe::var::render::directLights>(self, flags);
}

x32::Rep rows[] = {
    {0xB18780, "render_pools", "takeMaterial", GAME_STDCALL((take<0xB18200, ::game::exe::var::render::materials>))},
    {0xB18790, "render_pools", "takeParameter", GAME_STDCALL((take<0xB185A0, ::game::exe::var::render::parameters>))},
    {0xB85EE0, "render_pools", "takeSection", GAME_STDCALL((take<0xB85D30, ::game::exe::var::render::sections>))},
    {0xB7BD30, "render_pools", "takePointLight", GAME_STDCALL((take<0xB7B810, ::game::exe::var::render::pointLights>))},
    {0xB7BD40, "render_pools", "takeDirectLight", GAME_STDCALL((take<0xB7BAC0, ::game::exe::var::render::directLights>))},
    {0xB3F2A0, "render_pools", "takeSurface", GAME_STDCALL((take<0xB3ED40, ::game::exe::var::render::surfaces>))},
    {0xB3F2B0, "render_pools", "takeTexture", GAME_STDCALL((take<0xB3EF60, ::game::exe::var::render::textures>))},
    {0xB3F2C0, "render_pools", "takeCube", GAME_STDCALL((take<0xB3F170, ::game::exe::var::render::cubes>))},
    {0xB3F2D0, "render_pools", "takeVolume", GAME_STDCALL((take<0xB3ED40, ::game::exe::var::render::volumes>))},
    {0xB41820, "render_pools", "takePass", GAME_STDCALL((take<0xB41210, ::game::exe::var::render::passes>))},
    {0xB62760, "render_pools", "takeStateList", GAME_STDCALL((take<0xB62630, ::game::exe::var::render::stateLists>))},
    {0xB488C0, "render_pools", "takeDeclaration", GAME_STDCALL((take<0xB48560, ::game::exe::var::render::declarations>))},
    {0xB4B350, "render_pools", "takeIndexBuffer", GAME_STDCALL((take<0xB4AC60, ::game::exe::var::render::indexBuffers>))},
    {0xB4B360, "render_pools", "takeVertexBuffer", GAME_STDCALL((take<0xB4AC60, ::game::exe::var::render::vertexBuffers>))},
    {0xB4B370, "render_pools", "takeVertexStream", GAME_STDCALL((take<0xB4AE80, ::game::exe::var::render::vertexStreams>))},
    {0xB4B380, "render_pools", "takeIndexStream", GAME_STDCALL((take<0xB4B0A0, ::game::exe::var::render::indexStreams>))},
    {0xB606F0, "render_pools", "takeLayout", GAME_STDCALL((take<0xB605B0, ::game::exe::var::render::layouts>))},

    {0xB17D70, "render_pools", "giveMaterial", GAME_MEMBER((giveBack<::game::exe::fn::render::material, ::game::exe::var::render::materials>))},
    {0xB85B20, "render_pools", "giveSection", GAME_MEMBER((giveBack<::game::exe::fn::render::section, ::game::exe::var::render::sections>))},
    {0xB7B600, "render_pools", "givePointLight", GAME_MEMBER((giveBack<::game::exe::fn::render::pointLight, ::game::exe::var::render::pointLights>))},
    {0xB7B610, "render_pools", "giveDirectLight", GAME_MEMBER((giveBack<::game::exe::fn::render::directLight, ::game::exe::var::render::directLights>))},
    {0xB3DCC0, "render_pools", "giveSurface", GAME_MEMBER((giveBack<::game::exe::fn::render::surface, ::game::exe::var::render::surfaces>))},
    {0xB3DCD0, "render_pools", "giveTexture", GAME_MEMBER((giveBack<::game::exe::fn::render::texture, ::game::exe::var::render::textures>))},
    {0xB3DCE0, "render_pools", "giveCube", GAME_MEMBER((giveBack<::game::exe::fn::render::cube, ::game::exe::var::render::cubes>))},
    {0xB3DCF0, "render_pools", "giveVolume", GAME_MEMBER((giveBack<::game::exe::fn::render::surface, ::game::exe::var::render::volumes>))},
    {0xB41040, "render_pools", "givePass", GAME_MEMBER((giveBack<::game::exe::fn::render::pass, ::game::exe::var::render::passes>))},
    {0xB623C0, "render_pools", "giveStateList", GAME_MEMBER((giveBack<::game::exe::fn::render::stateList, ::game::exe::var::render::stateLists>))},
    {0xB47C00, "render_pools", "giveDeclaration", GAME_MEMBER((giveBack<::game::exe::fn::render::declaration, ::game::exe::var::render::declarations>))},
    {0xB49950, "render_pools", "giveVertexBuffer", GAME_MEMBER((giveBack<::game::exe::fn::render::buffer, ::game::exe::var::render::vertexBuffers>))},
    {0xB49960, "render_pools", "giveVertexStream", GAME_MEMBER((giveBack<::game::exe::fn::render::vertexStream, ::game::exe::var::render::vertexStreams>))},
    {0xB49970, "render_pools", "giveIndexStream", GAME_MEMBER((giveBack<::game::exe::fn::render::indexStream, ::game::exe::var::render::indexStreams>))},
    {0xB60260, "render_pools", "giveLayout", GAME_MEMBER((giveBack<::game::exe::fn::render::layout, ::game::exe::var::render::layouts>))},

    {0xB194B0, "render_pools", "destroyMaterial", GAME_MEMBER((destroy<0xB192F0, ::game::exe::fn::render::material, ::game::exe::var::render::materials>))},
    {0xB86690, "render_pools", "destroySection", GAME_MEMBER((destroy<0xB86420, ::game::exe::fn::render::section, ::game::exe::var::render::sections>))},
    {0xB7C850, "render_pools", "destroyPointLight", GAME_MEMBER((destroy<0xB7C770, ::game::exe::fn::render::pointLight, ::game::exe::var::render::pointLights>))},
    {0xB7C820, "render_pools", "destroyDirectLight", GAME_MEMBER(destroyDirectLight)},
    {0xB7C800, "render_pools", "destroyLight", GAME_MEMBER(destroyLight)},
    {0xB3F5B0, "render_pools", "destroySurface", GAME_MEMBER((destroy<0xB3F4E0, ::game::exe::fn::render::surface, ::game::exe::var::render::surfaces>))},
    {0xB3F590, "render_pools", "destroyTexture", GAME_MEMBER((destroy<0xB3F2E0, ::game::exe::fn::render::texture, ::game::exe::var::render::textures>))},
    {0xB3F410, "render_pools", "destroyCube", GAME_MEMBER((destroy<0xB3EAD0, ::game::exe::fn::render::cube, ::game::exe::var::render::cubes>))},
    {0xB3F430, "render_pools", "destroyVolume", GAME_MEMBER((destroy<0xB3EB70, ::game::exe::fn::render::surface, ::game::exe::var::render::volumes>))},
    {0xB46910, "render_pools", "destroyPass", GAME_MEMBER((destroy<0xB454E0, ::game::exe::fn::render::pass, ::game::exe::var::render::passes>))},
    {0xB48CA0, "render_pools", "destroyDeclaration", GAME_MEMBER((destroy<0xB48B70, ::game::exe::fn::render::declaration, ::game::exe::var::render::declarations>))},
    {0xB48C80, "render_pools", "destroyDeclaredLayout", GAME_MEMBER((destroy<0xB48960, ::game::exe::fn::render::declaredLayout, ::game::exe::var::render::declaredLayouts>))},
    {0xB4C210, "render_pools", "destroyIndexBuffer", GAME_MEMBER((destroy<0xB4B900, ::game::exe::fn::render::buffer, ::game::exe::var::render::indexBuffers>))},
    {0xB4C230, "render_pools", "destroyVertexBuffer", GAME_MEMBER((destroy<0xB4BAB0, ::game::exe::fn::render::buffer, ::game::exe::var::render::vertexBuffers>))},
    {0xB4BF10, "render_pools", "destroyVertexStream", GAME_MEMBER((destroy<0xB4B5D0, ::game::exe::fn::render::vertexStream, ::game::exe::var::render::vertexStreams>))},
    {0xB60770, "render_pools", "destroyLayout", GAME_MEMBER((destroy<0xB60700, ::game::exe::fn::render::layout, ::game::exe::var::render::layouts>))},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
extern "C" const x32::Fn k3a_00B18780 = &x32::FnT<decltype(&::game::render::take<11633152,16307116>)>::adapt<x32::CC_STDCALL, &::game::render::take<11633152,16307116>>; extern "C" void k3_00B18780(x32::Cpu& c) { k3a_00B18780(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B18790 = &x32::FnT<decltype(&::game::render::take<11634080,16307172>)>::adapt<x32::CC_STDCALL, &::game::render::take<11634080,16307172>>; extern "C" void k3_00B18790(x32::Cpu& c) { k3a_00B18790(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B3F2B0 = &x32::FnT<decltype(&::game::render::take<11792224,17357624>)>::adapt<x32::CC_STDCALL, &::game::render::take<11792224,17357624>>; extern "C" void k3_00B3F2B0(x32::Cpu& c) { k3a_00B3F2B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B3F2C0 = &x32::FnT<decltype(&::game::render::take<11792752,17357680>)>::adapt<x32::CC_STDCALL, &::game::render::take<11792752,17357680>>; extern "C" void k3_00B3F2C0(x32::Cpu& c) { k3a_00B3F2C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B3F2D0 = &x32::FnT<decltype(&::game::render::take<11791680,17357736>)>::adapt<x32::CC_STDCALL, &::game::render::take<11791680,17357736>>; extern "C" void k3_00B3F2D0(x32::Cpu& c) { k3a_00B3F2D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B41820 = &x32::FnT<decltype(&::game::render::take<11801104,17366008>)>::adapt<x32::CC_STDCALL, &::game::render::take<11801104,17366008>>; extern "C" void k3_00B41820(x32::Cpu& c) { k3a_00B41820(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B488C0 = &x32::FnT<decltype(&::game::render::take<11830624,17366328>)>::adapt<x32::CC_STDCALL, &::game::render::take<11830624,17366328>>; extern "C" void k3_00B488C0(x32::Cpu& c) { k3a_00B488C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B4B350 = &x32::FnT<decltype(&::game::render::take<11840608,17366440>)>::adapt<x32::CC_STDCALL, &::game::render::take<11840608,17366440>>; extern "C" void k3_00B4B350(x32::Cpu& c) { k3a_00B4B350(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B4B360 = &x32::FnT<decltype(&::game::render::take<11840608,17366496>)>::adapt<x32::CC_STDCALL, &::game::render::take<11840608,17366496>>; extern "C" void k3_00B4B360(x32::Cpu& c) { k3a_00B4B360(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B4B370 = &x32::FnT<decltype(&::game::render::take<11841152,17366552>)>::adapt<x32::CC_STDCALL, &::game::render::take<11841152,17366552>>; extern "C" void k3_00B4B370(x32::Cpu& c) { k3a_00B4B370(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B606F0 = &x32::FnT<decltype(&::game::render::take<11929008,17366684>)>::adapt<x32::CC_STDCALL, &::game::render::take<11929008,17366684>>; extern "C" void k3_00B606F0(x32::Cpu& c) { k3a_00B606F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B623C0 = &x32::FnT<decltype(&::game::render::giveBack<11936384,17366756>)>::adapt<x32::CC_THISCALL, &::game::render::giveBack<11936384,17366756>>; extern "C" void k3_00B623C0(x32::Cpu& c) { k3a_00B623C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B62760 = &x32::FnT<decltype(&::game::render::take<11937328,17366756>)>::adapt<x32::CC_STDCALL, &::game::render::take<11937328,17366756>>; extern "C" void k3_00B62760(x32::Cpu& c) { k3a_00B62760(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B7BD40 = &x32::FnT<decltype(&::game::render::take<12040896,17367380>)>::adapt<x32::CC_STDCALL, &::game::render::take<12040896,17367380>>; extern "C" void k3_00B7BD40(x32::Cpu& c) { k3a_00B7BD40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B85EE0 = &x32::FnT<decltype(&::game::render::take<12082480,17367508>)>::adapt<x32::CC_STDCALL, &::game::render::take<12082480,17367508>>; extern "C" void k3_00B85EE0(x32::Cpu& c) { k3a_00B85EE0(c); }   // K3 direct target (batch 6: adapter of this module)
