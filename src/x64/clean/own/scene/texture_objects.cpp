// texture_objects.cpp - the objects around the Direct3D textures and surfaces: making, describing, locking, letting go.
#include "../shared/owners.h"
#include "textures.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"

namespace game {
namespace scene {
u32 usageOf(u32 flags) {
    constexpr u32 kRenderTarget = 1, kDepth = 2, kPoints = 0x40, kRtPatches = 0x80, kNPatches = 0x100, kDynamic = 0x200, kMakeLevels = 0x400, kDisplacement = 0x4000;
    u32 usage = flags & TextureFlags::kRenderTarget ? kRenderTarget : 0;
    switch (flags & 0xF00) {
        case 0x100: usage |= kDepth; break;
        case 0x200: usage |= kDisplacement; break;
        case 0x300: usage |= kPoints; break;
        case 0x400: usage |= kNPatches; break;
        case 0x500: usage |= kRtPatches; break;
    }
    if ((flags & 0xF000) == 0x1000) usage |= kDynamic;
    if ((flags & 0xFF000000) == ::game::exe::var::render::makesSteps) usage |= kMakeLevels;
    return usage;
}
}  // namespace scene

namespace {
using namespace scene;
using D = Direct3d;

// ---- base
void begin(Texture* self, u32 table, std::string_view name, Ref<void> handle, u32 flags) {
    self->users = 1;
    self->table = table;
    self->name.construct(name);
    self->device = handle;
    self->levels = 0;
    self->format = 0;
    self->flags = flags;
    self->number = global<u32>(::game::exe::var::scene::texturesMade)++;
}
template <u32 TABLE> Texture* constructNamed(Texture* self, const String* name, Ref<void> handle, u32 flags) { begin(self, TABLE, name->view(), handle, flags); return self; }
template <u32 TABLE> Texture* constructUnnamed(Texture* self, Ref<void> handle, u32 flags) { begin(self, TABLE, {}, handle, flags); return self; }
void endBase(Texture* self) {
    self->table = ::game::exe::var::scene::tableBase;
    self->name.destroy();
    call(::game::exe::fn::counted::end, self);
}
String* nameOf(Texture* self) { return &self->name; }

// ---- what the texture is, as Direct3D made it
void describe(Texture* self, s32& width, s32& height) {
    SurfaceDescription d{};
    if (!self->device) return;
    self->levels = device<s32>(self->device, D::kLevelCount);
    device(self->device, D::kLevelDescription, {0, &d});
    self->format = d.format;
    width = d.width;
    height = d.height;
}
void describe(VolumeTexture* self) {                                      // B3CFE6: the description of level 0 first, then the level count (as the exe asks the card)
    VolumeDescription d{};
    if (!self->device) return;
    device(self->device, D::kLevelDescription, {0, &d});
    self->height = d.height;
    self->width = d.width;
    self->depth = d.depth;
    self->levels = device<s32>(self->device, D::kLevelCount);
    self->format = d.format;
}

void ensureResourceSupport() { call(::game::exe::fn::files::bsp_resource_support_get_singleton, 0); }
void registerDeviceName(std::string_view name) {
    OwnedString copy(name);
    ensureResourceSupport();
}
void useTemporaryHandle(Ref<void> handle) {
    if (!handle) return;
    addDeviceUser(handle);
    device(handle, D::kRelease);
}

// ---- flat textures
void beginFlat(FlatTexture* self) {
    self->bytes = self->unused = 0;
    self->levelsWanted = 0;
    self->surfaces = {};
    self->file.address = 0;
    self->width = self->height = 0;
}
void countTarget(u32 flags) {
    if (flags & TextureFlags::kRenderTarget) ++global<s32>(::game::exe::var::scene::targetTextures);
}
FlatTexture* constructMade(FlatTexture* self, Ref<void> handle, s32 width, s32 height, u32 flags) {                           // keeps a use of the handle
    begin(self, ::game::exe::var::scene::tableFlat, {}, handle, flags);
    beginFlat(self);
    addDeviceUser(handle);
    describe(self, self->width, self->height);
    self->fileWidth = width;
    self->fileHeight = height;
    registerDeviceName(OwnedString("handmade texture").view());
    countTarget(flags);
    return self;
}
FlatTexture* constructLoaded(FlatTexture* self, const String* name, Ref<void> handle, s32 width, s32 height, u32 flags) {     // takes over the caller's use of the handle
    begin(self, ::game::exe::var::scene::tableFlat, name->view(), handle, flags);
    beginFlat(self);
    if (self->device) {
        self->levels = device<s32>(self->device, D::kLevelCount);
        useTemporaryHandle(handle);
        SurfaceDescription d{};
        device(handle, D::kLevelDescription, {0, &d});
        self->width = d.width;
        self->height = d.height;
        useTemporaryHandle(handle);
        self->format = d.format;
    }
    self->fileWidth = width;
    self->fileHeight = height;
    registerDeviceName(name->view());
    countTarget(flags);
    return self;
}
void letSurfacesGo(FlatTexture* self) { for (LevelSurface& s : self->surfaces) { letGo(s.surface.get()); s.surface.address = 0; } }
void endFlat(FlatTexture* self) {
    self->table = ::game::exe::var::scene::tableFlat;
    letGo(self->file.get());
    self->file.address = 0;
    forgetName(self);
    call(::game::exe::fn::scene::unregisterTexture, owners::renderer<Ref<Renderer>>().get(), {self});
    if (self->device) { addDeviceUser(self->device); device(self->device, Direct3d::kRelease); }   // B3F35C: the game takes a copy of the device object and drops it
    ensureResourceSupport();   // B3F36C: the resource support (made on first use), the answer dropped
    releaseDevice(self->device);
    letSurfacesGo(self);
    if (self->flags & TextureFlags::kRenderTarget) --global<s32>(::game::exe::var::scene::targetTextures);
    self->surfaces.destroy();
    endBase(self);
}
// the device is about to be reset: nothing that lies in its memory may stay
void beforeReset(FlatTexture* self) {
    constexpr int kSurfaceBeforeReset = 15;
    for (s32 i = 0; i < self->surfaces.count; ++i) callVirtual(self->surfaces.items.get()[i].surface.get(), kSurfaceBeforeReset);   // B3DD40: count and list read again each turn
    releaseDeviceAsGame(self->device);
}
// Safe where the exe was not: when the device cannot make the texture again it stays empty
void afterReset(FlatTexture* self, Ref<void> device3d) {
    constexpr int kSurfaceUse = 5;
    Ref<void> made{0};
    device(device3d, D::kCreateTexture, {self->width, self->height, self->levels, usageOf(self->flags), self->format, poolOf(self->flags), &made, 0});
    if (self->device.address != made.address) {                             // B3DE73: the game's smart pointer takes the new object (AddRef), lets the old one go,
        const Ref<void> old = self->device;                                 // then drops its local copy (Release)
        self->device = made;
        addDeviceUser(made);
        if (old) device(old, D::kRelease);
    }
    if (made) device(made, D::kRelease);
    if (!made) return;
    for (LevelSurface& s : self->surfaces) {
        Ref<void> level{0};
        device(made, D::kLevelSurface, {s.level, &level});
        if (!level) continue;
        callVirtual(s.surface.get(), kSurfaceUse, {level});
        device(level, D::kRelease);
    }
}
Surface* makeSurface(Ref<void> handle, u32 flags, bool isDepth) {
    auto* memory = call<Surface*>(::game::exe::fn::scene::takeSurface, ::game::exe::var::render::surfaces);
    return memory ? call<Surface*>(::game::exe::fn::render::construct3, memory, {handle, flags, isDepth}) : nullptr;
}
// one level to draw into, with one use for the caller. Textures that survive a lost device get a new object each time
Surface* levelSurface(FlatTexture* self, s32 level, u32) {
    for (LevelSurface& s : self->surfaces)
        if (s.level == level && s.surface) {
            _InterlockedIncrement(reinterpret_cast<WinLong*>(&s.surface->users));
            return s.surface.get();
        }
    Ref<void> handle{0};
    if (self->device) device(self->device, D::kLevelSurface, {level, &handle});
    if (!handle) return nullptr;
    Surface* surface = makeSurface(handle, self->flags, (self->flags & TextureFlags::kDepthSurface) != 0);
    device(handle, D::kRelease);
    if (surface && !(self->flags & TextureFlags::kNotKept)) {
        _InterlockedIncrement(reinterpret_cast<WinLong*>(&surface->users));
        self->surfaces.append({level, {addressOf(surface)}});
    }
    return surface;
}
bool lockLevel(Texture* self, s32 level, void* locked, const void* area, u32 flags) { device(self->device, D::kLock, {level, locked, area, flags}); return true; }
void unlockLevel(Texture* self, s32 level) { device(self->device, D::kUnlock, {level}); }
void saveTexture(Texture* self, const String* path, u32 fileFormat) { call(::game::exe::fn::scene::saveTexture, 0, {path->text(), fileFormat, self->device, 0}); }

// ---- cube textures
void measureCube(CubeTexture* self) {
    if (self->device) {                                                   // B3CF16: level 0 description first, then the level count; the exe keeps only the width (+24), never the height
        SurfaceDescription d{};
        device(self->device, D::kLevelDescription, {0, &d});
        self->width = d.width;
        self->levels = device<s32>(self->device, D::kLevelCount);
        self->format = d.format;
    }
}
CubeTexture* constructCube(CubeTexture* self, const String* name, Ref<void> handle, u32 flags) {
    begin(self, ::game::exe::var::scene::tableCube, name->view(), handle, flags);
    self->file.address = 0;
    self->width = 0;                                                      // no device: no size (the exe faults there)
    measureCube(self);
    return self;
}
CubeTexture* constructMadeCube(CubeTexture* self, Ref<void> handle, u32 flags) {                                 // B3D650: the height (+28) is left as it was
    begin(self, ::game::exe::var::scene::tableCube, {}, handle, flags);
    self->file.address = 0;
    measureCube(self);
    return self;
}
void endCube(CubeTexture* self) {
    self->table = ::game::exe::var::scene::tableCube;
    letGo(self->file.get());
    self->file.address = 0;
    forgetName(self);
    releaseDevice(self->device);
    endBase(self);
}
Surface* faceSurface(CubeTexture* self, s32 level, u32 face) {
    Ref<void> handle{0};
    if (self->device) device(self->device, D::kLevelSurface, {face, level, &handle});
    if (!handle) return nullptr;
    Surface* surface = makeSurface(handle, self->flags, false);
    device(handle, D::kRelease);
    return surface;
}

// ---- volume textures
VolumeTexture* constructVolume(VolumeTexture* self, const String* name, Ref<void> handle, u32 flags) {
    begin(self, ::game::exe::var::scene::tableVolume, name->view(), handle, flags);
    self->width = self->height = self->depth = 0;
    self->file.address = 0;
    describe(self);
    return self;
}
VolumeTexture* constructMadeVolume(VolumeTexture* self, Ref<void> handle, u32 flags) { const String none{}; return constructVolume(self, &none, handle, flags); }
void endVolume(VolumeTexture* self) {
    self->table = ::game::exe::var::scene::tableVolume;
    forgetName(self);
    letGo(self->file.get());
    self->file.address = 0;
    releaseDeviceAsGame(self->device);                                    // B3EBD6: through a copy, as dropHandle
    endBase(self);
}
u32 lockBox(VolumeTexture* self, s32 level, void* locked, const void* box, u32 flags) { return lockLevel(self, level, locked, box, flags); }
void dropHandle(Texture* self) { releaseDeviceAsGame(self->device); }                          // B3D7C0 / B3D800: AddRef + Release of a copy, then the release

// ---- surfaces
void beginSurface(Surface* self) {
    self->users = 1;
    self->scaleX = self->scaleY = 1.0f;
    self->table = ::game::exe::var::scene::tableSurface;
}
Surface* constructSurfaceEmpty(Surface* self) {
    *self = {};
    beginSurface(self);
    return self;
}
bool isTarget(const Surface* self) { return (self->flags & (TextureFlags::kRenderTarget | TextureFlags::kDepthSurface)) != 0; }
Surface* constructSurface(Surface* self, Ref<void> handle, u32 flags, bool isDepth) {
    beginSurface(self);
    self->name.construct();
    self->device.address = 0;
    self->isDepth = isDepth;
    self->flags = flags;
    useTemporaryHandle(handle);
    call(::game::exe::fn::scene::describeSurface, self, {handle});
    useTemporaryHandle(handle);
    registerDeviceName(OwnedString("Surface").view());
    if (isTarget(self)) ++global<s32>(::game::exe::var::scene::targetSurfaces);
    return self;
}
void endSurface(Surface* self) {
    self->table = ::game::exe::var::scene::tableSurface;
    call(::game::exe::fn::scene::unregisterSurface, owners::renderer<Ref<Renderer>>().get(), {self});
    ensureResourceSupport();   // B3F517: the exe asks for the resource support (made on first use) and drops the answer
    releaseDevice(self->device);
    if (isTarget(self)) --global<s32>(::game::exe::var::scene::targetSurfaces);
    self->name.destroy();
    call(::game::exe::fn::counted::end, self);
}
void dropSurface(Surface* self) { releaseDeviceAsGame(self->device); }
void remakeSurface(Surface* self, Ref<void> device3d) {
    constexpr int kCreateDepth = 29;
    device(device3d, self->isDepth ? kCreateDepth : D::kCreateRenderTarget, {self->width, self->height, self->format, self->multisample, 0, self->isDepth, &self->device, 0});
}
void saveSurface(Surface* self, const String* path, u32 fileFormat) { call(::game::exe::fn::scene::saveSurface, 0, {path->text(), fileFormat, self->device, 0, 0}); }

// ---- small answers
template <int AT> u32 numberAt(const u8* self) { return *reinterpret_cast<const u32*>(self + AT); }
template <u32 VALUE> u32 constantValue() { return VALUE; }
bool isMadeWithLevels(const Texture* self) { return (self->flags >> 25 & 1) != 0; }

#define ROW(VA, NAME, ENTRY) {VA, "scene_textures", NAME, ENTRY},
x32::Rep rows[] = {
    ROW(0xB34120, "constructNamed", GAME_MEMBER(constructNamed<::game::exe::var::scene::tableBase>))
    ROW(0xB34230, "constructNamed", GAME_MEMBER(constructNamed<::game::exe::var::scene::tableFlatBase>))
    ROW(0xB34280, "constructNamed", GAME_MEMBER(constructNamed<::game::exe::var::scene::tableCubeBase>))
    ROW(0xB342D0, "constructNamed", GAME_MEMBER(constructNamed<::game::exe::var::scene::tableVolumeBase>))
    ROW(0xB33FC0, "constructUnnamed", GAME_MEMBER(constructUnnamed<::game::exe::var::scene::tableFlatBase>))
    ROW(0xB34020, "constructUnnamed", GAME_MEMBER(constructUnnamed<::game::exe::var::scene::tableCubeBase>))
    ROW(0xB340A0, "constructUnnamed", GAME_MEMBER(constructUnnamed<::game::exe::var::scene::tableVolumeBase>))
    ROW(0xB33F50, "endBase", GAME_MEMBER(endBase))
    ROW(0xB33E40, "nameOf", GAME_MEMBER(nameOf))
    ROW(0xB33E90, "isMadeWithLevels", GAME_MEMBER(isMadeWithLevels))
    ROW(0xB3F7B0, "constructMade", GAME_MEMBER(constructMade))
    ROW(0xB3F930, "constructLoaded", GAME_MEMBER(constructLoaded))
    ROW(0xB3F2E0, "endFlat", GAME_MEMBER(endFlat))
    ROW(0xB3DD30, "beforeReset", GAME_MEMBER(beforeReset))
    ROW(0xB3DD90, "afterReset", GAME_MEMBER(afterReset))
    ROW(0xB3FD80, "levelSurface", GAME_MEMBER(levelSurface))
    ROW(0xB3D590, "lockLevel", GAME_MEMBER(lockLevel))
    ROW(0xB3D5C0, "unlockLevel", GAME_MEMBER(unlockLevel))
    ROW(0xB3DF10, "saveTexture", GAME_MEMBER(saveTexture))
    ROW(0xB3CED0, "constructCube", GAME_MEMBER(constructCube))
    ROW(0xB3D650, "constructMadeCube", GAME_MEMBER(constructMadeCube))
    ROW(0xB3EAD0, "endCube", GAME_MEMBER(endCube))
    ROW(0xB3FE90, "faceSurface", GAME_MEMBER(faceSurface))
    ROW(0xB3D7C0, "dropHandle", GAME_MEMBER(dropHandle))
    ROW(0xB3E050, "saveTexture", GAME_MEMBER(saveTexture))
    ROW(0xB3CFA0, "constructVolume", GAME_MEMBER(constructVolume))
    ROW(0xB3D720, "constructMadeVolume", GAME_MEMBER(constructMadeVolume))
    ROW(0xB3EB70, "endVolume", GAME_MEMBER(endVolume))
    ROW(0xB3D030, "lockBox", GAME_MEMBER(lockBox))
    ROW(0xB3D060, "unlockLevel", GAME_MEMBER(unlockLevel))
    ROW(0xB3D800, "dropHandle", GAME_MEMBER(dropHandle))
    ROW(0xB3F450, "constructSurfaceEmpty", GAME_MEMBER(constructSurfaceEmpty))
    ROW(0xB3F630, "constructSurface", GAME_MEMBER(constructSurface))
    ROW(0xB3F4E0, "endSurface", GAME_MEMBER(endSurface))
    ROW(0xB3D510, "dropSurface", GAME_MEMBER(dropSurface))
    ROW(0xB3D550, "remakeSurface", GAME_MEMBER(remakeSurface))
    ROW(0xB3DD00, "saveSurface", GAME_MEMBER(saveSurface))
    // size, height, handle ... of each kind
    ROW(0xB3CE30, "bytes", GAME_MEMBER(numberAt<0x24>))
    ROW(0xB3CE50, "width", GAME_MEMBER(numberAt<0x28>))
    ROW(0xB3CE60, "height", GAME_MEMBER(numberAt<0x2C>))
    ROW(0xB3CE80, "fileHeight", GAME_MEMBER(numberAt<0x38>))
    ROW(0xB3CE90, "unused", GAME_MEMBER(numberAt<0x30>))
    ROW(0xB3CEA0, "handle", GAME_MEMBER(numberAt<0x10>))
    ROW(0xB3CF70, "cubeWidth", GAME_MEMBER(numberAt<0x24>))
    ROW(0xB3CF80, "cubeHeight", GAME_MEMBER(numberAt<0x28>))
    ROW(0xB3CF90, "cubeHandle", GAME_MEMBER(numberAt<0x10>))
    ROW(0xB3D090, "volumeWidth", GAME_MEMBER(numberAt<0x24>))
    ROW(0xB3D0A0, "volumeHeight", GAME_MEMBER(numberAt<0x28>))
    ROW(0xB3D0B0, "volumeDepth", GAME_MEMBER(numberAt<0x2C>))
    ROW(0xB3D0C0, "volumeHandle", GAME_MEMBER(numberAt<0x10>))
    ROW(0xB33E50, "levels", GAME_MEMBER(numberAt<0x14>))
    ROW(0xB33E60, "format", GAME_MEMBER(numberAt<0x18>))
    ROW(0xB33E70, "flags", GAME_MEMBER(numberAt<0x1C>))
    ROW(0xB3CE40, "flatKind", GAME_STDCALL(constantValue<0>))
    ROW(0xB3CF60, "cubeKind", GAME_STDCALL(constantValue<1>))
    ROW(0xB3D080, "volumeKind", GAME_STDCALL(constantValue<2>))
};
extern "C" const x32::Fn k3a_00B3CFA0 = (GAME_MEMBER(constructVolume)); extern "C" void k3_00B3CFA0(x32::Cpu& c) { k3a_00B3CFA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B33E40 = (GAME_MEMBER(nameOf)); extern "C" void k3_00B33E40(x32::Cpu& c) { k3a_00B33E40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B33E50 = (GAME_MEMBER(numberAt<0x14>)); extern "C" void k3_00B33E50(x32::Cpu& c) { k3a_00B33E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B33F50 = (GAME_MEMBER(endBase)); extern "C" void k3_00B33F50(x32::Cpu& c) { k3a_00B33F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3CED0 = (GAME_MEMBER(constructCube)); extern "C" void k3_00B3CED0(x32::Cpu& c) { k3a_00B3CED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3F450 = (GAME_MEMBER(constructSurfaceEmpty)); extern "C" void k3_00B3F450(x32::Cpu& c) { k3a_00B3F450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3F4E0 = (GAME_MEMBER(endSurface)); extern "C" void k3_00B3F4E0(x32::Cpu& c) { k3a_00B3F4E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3F930 = (GAME_MEMBER(constructLoaded)); extern "C" void k3_00B3F930(x32::Cpu& c) { k3a_00B3F930(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
