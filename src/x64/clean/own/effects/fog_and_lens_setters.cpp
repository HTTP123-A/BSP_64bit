// fog_and_lens_setters.cpp - short steps that hand values on: the fog of a scene, the glare of the sun in the lens, the clouds of the sky; and the end of
// the list of the decals (scorch marks, craters).
#include "own/shared/owners.h"
#include "own/shared/game.h"
#include "own/exe/addresses.h"
#include "own/camera_input/lens.h"

namespace effects_fog_and_lens_setters {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace var = ::game::exe::var;

// ---- the fog. The game reads its numbers from optics::fog, the state of our own beside the object (camera_input/lens.h); the fields of the object follow it
struct Colour { float red, green, blue, alpha; };
struct Fog {
    u32 table;
    s32 users;
    Colour colour;
    u8 unknown18[0x10];
    Colour directionColours[4];                                              // the colour of the fog seen in each direction of the sky
    float density, start, end, height;                                       // start, end, height: m
    float verticalDensity, bottom, top;                                      // bottom, top: m
};
AT(Fog, colour, 0x8); AT(Fog, directionColours, 0x28); AT(Fog, density, 0x68); AT(Fog, verticalDensity, 0x78); AT(Fog, top, 0x80);

void setColour(Fog* self, const Colour* colour) { self->colour = *colour; }                                              // B84C40
void setDirectionColour(Fog* self, const Colour* colour, s32 direction) { self->directionColours[direction] = *colour; } // B84FA0

void setDensity(Fog* self, float value) { self->density = optics::fog(self).density = value; }                           // B84D00
void setStart(Fog* self, float value) { self->start = optics::fog(self).start = value; }                                 // B84D10
void setEnd(Fog* self, float value) { self->end = optics::fog(self).end = value; }                                       // B84D20
void setHeight(Fog* self, float value) { self->height = optics::fog(self).height = value; }                              // B84D30
void setVerticalDensity(Fog* self, float value) { self->verticalDensity = optics::fog(self).verticalDensity = value; }   // B84D40
void setBottom(Fog* self, float value) { self->bottom = optics::fog(self).bottom = value; }                              // B84D50
void setTop(Fog* self, float value) { self->top = optics::fog(self).top = value; }                                       // B84D60

// ---- the glare of the sun in the lens
struct RenderService {
    u8 unknown000[0x21A];
    u8 lensIsOn, unknown21B[0x3D];
    float lens[5];                                                           // ? parameters of the full screen pass
};
AT(RenderService, lensIsOn, 0x21A); AT(RenderService, lens, 0x258);

// B0D020
void setLensEffect(RenderService* self, u8 isOn, float a, float b, float c, float d, float e) {
    self->lens[0] = a;
    self->lens[1] = b;
    self->lens[2] = c;
    self->lens[3] = d;
    self->lens[4] = e;
    self->lensIsOn = isOn;
}

struct LensFlare { u8 isOn, unknown01[3]; float strength; };                 // ? strength
AT(LensFlare, strength, 0x4);

// 452B80
void setLensFlare(LensFlare* self, u8 isOn) {
    constexpr float kFaded = 0.0001f;
    self->isOn = isOn;
    if (isOn) return;
    call(fn::render::BSP_RenderService_SetLensEffect, owners::renderService<Ref<RenderService>>(), {0, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f});
    self->strength = kFaded;
}

// ---- the clouds
struct Atmosphere { u8 unknown00[0x3C]; Ref<void> clouds; };
AT(Atmosphere, clouds, 0x3C);

// BBDDD0
void updateClouds(Atmosphere* self, void* camera, float seconds) {
    if (self->clouds) call(fn::ocean::BSP_CloudManager_UpdateFrameAndInstances, self->clouds, {camera, seconds});
}

// ---- the decals
struct Counted { u32 table; s32 users; };
struct Decal : Counted {
    u8 unknown08[8];
    Ref<Counted> unknown10;                                                  // ?
    u8 unknown14[8];
    Ref<Counted> link, chain;                                                // link: its own place in the chain of what is drawn with it
};
AT(Decal, unknown10, 0x10); AT(Decal, link, 0x1C); AT(Decal, chain, 0x20);
struct DecalArray { Ref<Ref<Decal>> first; u32 count, room; };
struct DecalList : Counted { DecalArray decals; };
AT(DecalList, decals, 0x8);

template <class T> void letGo(Ref<T>& place) {
    T* const object = place.get();
    if (!object) return;
    if (call(global<u32>(var::imports::interlockedDecrement), 0, {&object->users}) == 0) callVirtual(object, 0);
    place.address = 0;
}

// 7404D0: the destructor. The list is read again for every step, the end of an object may change it
void destructDecals(DecalList* self) {
    self->table = var::rdata::decalListVtable;
    DecalArray& decals = self->decals;
    const auto decal = [&](u32 i) -> Ref<Decal>& { return decals.first.get()[i]; };
    for (u32 i = 0; i < decals.count; ++i) {
        call(fn::other::BSP_RefChain_UnlinkAndRelease, decal(i)->chain, {decal(i)->link});
        letGo(decal(i)->chain);
        letGo(decal(i)->unknown10);
        letGo(decal(i)->link);
        letGo(decal(i));
    }
    call(fn::other::BSP_NativeDwordVector_Resize_0073fc70, &decals, {0});
    call(fn::other::BSP_NativeDwordVector_Resize_0073fc70, &decals, {0});    // once by the list, once by the end of the array
    call(fn::crt::free, 0, {decals.first});
    call(fn::counted::end, self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::fogColour), "effects_fog_and_lens_setters", "setColour", GAME_MEMBER(setColour)},
    {EXE_ROW(fn::ocean::fogDirection), "effects_fog_and_lens_setters", "setDirectionColour", GAME_MEMBER(setDirectionColour)},
    {EXE_ROW(fn::ocean::fog68), "effects_fog_and_lens_setters", "setDensity", GAME_MEMBER(setDensity)},
    {EXE_ROW(fn::ocean::fog6C), "effects_fog_and_lens_setters", "setStart", GAME_MEMBER(setStart)},
    {EXE_ROW(fn::ocean::fog70), "effects_fog_and_lens_setters", "setEnd", GAME_MEMBER(setEnd)},
    {EXE_ROW(fn::ocean::fog74), "effects_fog_and_lens_setters", "setHeight", GAME_MEMBER(setHeight)},
    {EXE_ROW(fn::ocean::fog78), "effects_fog_and_lens_setters", "setVerticalDensity", GAME_MEMBER(setVerticalDensity)},
    {EXE_ROW(fn::ocean::fog7C), "effects_fog_and_lens_setters", "setBottom", GAME_MEMBER(setBottom)},
    {EXE_ROW(fn::ocean::fog80), "effects_fog_and_lens_setters", "setTop", GAME_MEMBER(setTop)},
    {EXE_ROW(fn::render::BSP_RenderService_SetLensEffect), "effects_fog_and_lens_setters", "setLensEffect", GAME_MEMBER(setLensEffect)},
    {EXE_ROW(fn::sky::sunFlares), "effects_fog_and_lens_setters", "setLensFlare", GAME_MEMBER(setLensFlare)},
    {EXE_ROW(fn::effects::Atmosphere_UpdateClouds), "effects_fog_and_lens_setters", "updateClouds", GAME_MEMBER(updateClouds)},
    {EXE_ROW(fn::effects::DecalListCFF230_Destruct), "effects_fog_and_lens_setters", "destructDecals", GAME_MEMBER(destructDecals)},
};
extern "C" const x32::Fn k3a_00B84C40 = GAME_MEMBER(setColour); extern "C" void k3_00B84C40(x32::Cpu& c) { k3a_00B84C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84FA0 = GAME_MEMBER(setDirectionColour); extern "C" void k3_00B84FA0(x32::Cpu& c) { k3a_00B84FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D00 = GAME_MEMBER(setDensity); extern "C" void k3_00B84D00(x32::Cpu& c) { k3a_00B84D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D10 = GAME_MEMBER(setStart); extern "C" void k3_00B84D10(x32::Cpu& c) { k3a_00B84D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D20 = GAME_MEMBER(setEnd); extern "C" void k3_00B84D20(x32::Cpu& c) { k3a_00B84D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D30 = GAME_MEMBER(setHeight); extern "C" void k3_00B84D30(x32::Cpu& c) { k3a_00B84D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D40 = GAME_MEMBER(setVerticalDensity); extern "C" void k3_00B84D40(x32::Cpu& c) { k3a_00B84D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D020 = GAME_MEMBER(setLensEffect); extern "C" void k3_00B0D020(x32::Cpu& c) { k3a_00B0D020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00452B80 = GAME_MEMBER(setLensFlare); extern "C" void k3_00452B80(x32::Cpu& c) { k3a_00452B80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects_fog_and_lens_setters
