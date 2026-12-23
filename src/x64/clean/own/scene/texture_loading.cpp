// texture_loading.cpp - textures from files, and textures the game makes itself.
// The exe keeps the whole file of every flat texture (300 to 800 MB in a mission) only to make the texture again after a lost device. Here the file goes after loading and is read once more if that happens.
#include "../shared/owners.h"
#include "textures.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include <cstdlib>

namespace game {
namespace scene {
// The game copies a texture name into a String of its own for a moment (open in 0xB2C2D0, the note after a reload in 0xB3FA90).
// The copy takes a pool block and gives it back; the pool's order afterwards depends on it, so the port makes the same copy.
struct NameCopy {
    String text;
    explicit NameCopy(const String& from) { text.construct(); text.assign(from); }
    ~NameCopy() { text.destroy(); }
    NameCopy(const NameCopy&) = delete;
    NameCopy& operator=(const NameCopy&) = delete;
};
File* openFile(const String& name) {
    constexpr int kOpen = 1, kIsThere = 6, kDelete = 1;
    auto* file = callVirtual<ResourceItem*>(owners::fileSystem<Ref<void>>().get(), kOpen, {&name, 2});
    if (!file) return nullptr;
    if (!callVirtual<bool>(file, kIsThere)) {
        callVirtual(file, kDelete, {1});
        return nullptr;
    }
    auto* whole = call<File*>(::game::exe::fn::scene::toMemory, file);
    game::letGo(file);
    return whole;
}
u32 sizeOf(File* file) { constexpr int kSize = 12; return callVirtual(file, kSize); }
void* contentOf(File* file) { return call<void*>(::game::exe::fn::scene::content, file); }
}  // namespace scene

namespace {
using namespace scene;
using D = Direct3d;

constexpr u32 kRgb24 = 20, kRgb32 = 21;                                   // Direct3D 9 cards have no textures of 24 bits

// ---- size of a picture, after the detail setting of the player
struct Size {
    s32 width, height, levels;
    bool isReduced;
};
bool contains(const String& text, const char* part) { return std::strstr(text.text(), part) != nullptr; }
Size reducedSize(const PictureInfo& info, const String& name, bool isDetailMap) {
    Size size{info.width, info.height, info.levels, false};
    const s32 steps = detailReduction(owners::renderer<Ref<Renderer>>().get());
    if (static_cast<u32>(info.levels) <= 1 || steps == 0 || isDetailMap || contains(name, "noseart") || contains(name, "interface/textures/gui/units")) return size;
    size.width = std::max(static_cast<s32>(static_cast<u32>(info.width) >> (steps & 31)), 1);
    size.height = std::max(static_cast<s32>(static_cast<u32>(info.height) >> (steps & 31)), 1);
    size.levels = std::max(info.levels - steps, 1);
    size.isReduced = true;
    return size;
}

// ---- Direct3D objects from the bytes of a file
Ref<void> makeFlat(File* file, const Size& size, u32 format) {
    constexpr u32 kManaged = 1, kTriangleDither = 0x70004, kDefault = 0xFFFFFFFF;
    Ref<void> made{0};
    const s32 width = size.isReduced ? size.width : -1, height = size.isReduced ? size.height : -1;                           // -1 = as in the file
    const u32 bytes = sizeOf(file);
    const u32 result = call(::game::exe::fn::scene::makeFlat, 0, {deviceOf(owners::renderer<Ref<Renderer>>().get()), contentOf(file), bytes, width, height, size.levels, 0, format, kManaged, kTriangleDither, kDefault, 0, 0, 0, &made});
    cpu().eax = result;
    return made;
}
Ref<void> makeSimple(u32 function, File* file) {
    Ref<void> made{0};
    const u32 bytes = sizeOf(file);
    const u32 result = call(function, 0, {deviceOf(owners::renderer<Ref<Renderer>>().get()), contentOf(file), bytes, &made});
    cpu().eax = result;
    return made;
}
// a failure that a new device may cure. make() leaves the Direct3D result in eax
template <class MAKE> Ref<void> makeOrRenewDevice(MAKE make) {
    Ref<void> made = make();
    const u32 result = cpu().eax;
    if (made || result == 0 || result == D::kInvalidCall || result == D::kOutOfMemory) return made;
    call(::game::exe::fn::render::recreate, owners::renderer<Ref<Renderer>>().get());
    return make();
}

// ---- loading. whenReady is called with the new texture in ecx, null = nothing to call
Texture* loadFlat(const String& name, File* file, const PictureInfo& info, u32 whenReady) {
    const Size size = reducedSize(info, name, sameName(name, "detail.dds"));
    const u32 format = info.format == kRgb24 ? kRgb32 : 0;
    const Ref<void> made = makeOrRenewDevice([&] { return makeFlat(file, size, format); });
    if (!made) return nullptr;
    auto* texture = call<FlatTexture*>(::game::exe::fn::scene::flatLoaded, call(::game::exe::fn::scene::flatMemory, sizeof(FlatTexture)), {&name, made, size.width, size.height, 0});
    texture->levelsWanted = size.levels;
    if (whenReady) call(whenReady, texture);
    texture->bytes = sizeOf(file);
    return texture;
}
template <class KIND> Texture* loadOther(const String& name, File* file, u32 make, u32 memory, u32 construct) {
    const Ref<void> made = makeOrRenewDevice([&] { return makeSimple(make, file); });
    if (!made) return nullptr;
    auto* texture = call<KIND*>(construct, call(memory, sizeof(KIND)), {&name, made, 0});
    _InterlockedIncrement(reinterpret_cast<WinLong*>(reinterpret_cast<u8*>(file) + 4));                                          // these few keep their file
    setRef(texture->file, reinterpret_cast<ResourceItem*>(file));
    return texture;
}
Texture* loadTextureFile(void*, const String* name, u32 whenReady) {
    const NameCopy opened(*name);                                          // the file is opened by the copy; everything after uses the caller's name
    File* file = openFile(opened.text);
    if (!file) return nullptr;
    PictureInfo info{};
    const u32 bytes = sizeOf(file);
    call(::game::exe::fn::scene::pictureInfo, 0, {contentOf(file), bytes, &info});
    Texture* texture = nullptr;
    if (info.kind == kFlatPicture || info.kind == kCubePicture || info.kind == kVolumePicture) {
        const RendererGuard guard;
        if (info.kind == kFlatPicture) texture = loadFlat(*name, file, info, whenReady);
        else if (info.kind == kCubePicture) texture = loadOther<CubeTexture>(*name, file, ::game::exe::fn::scene::makeCube, ::game::exe::fn::scene::cubeMemory, ::game::exe::fn::scene::cubeLoaded);
        else texture = loadOther<VolumeTexture>(*name, file, ::game::exe::fn::scene::makeVolume, ::game::exe::fn::scene::volumeMemory, ::game::exe::fn::scene::volumeLoaded);
    }
    letGo(file);
    return texture;
}

// ---- the same object with the file as it is now
void describeFlat(FlatTexture* self) {
    SurfaceDescription d{};
    self->levels = device<s32>(self->device, D::kLevelCount);
    device(self->device, D::kLevelDescription, {0, &d});
    self->format = d.format;
    self->width = d.width;
    self->height = d.height;
}
void reloadFlat(FlatTexture* self) {
    File* file = openFile(self->name);
    if (!file) return;
    forgetName(self);
    call(::game::exe::fn::scene::unregisterTexture, owners::renderer<Ref<Renderer>>().get(), {self});
    call(::game::exe::fn::files::bsp_resource_support_get_singleton, 0);  // made on first use
    PictureInfo info{};
    const u32 bytes = sizeOf(file);
    call(::game::exe::fn::scene::pictureInfo, 0, {contentOf(file), bytes, &info});
    const Size size = reducedSize(info, self->name, contains(self->name, "detail.dds"));
    releaseDevice(self->device);
    self->device = makeFlat(file, size, 0);
    if (self->device) {
        self->bytes = sizeOf(file);                                       // asked again, as the exe does
        describeFlat(self);
        self->fileWidth = size.width;
        self->fileHeight = size.height;
        self->unused = 0;
    }
    letGo(file);
    const NameCopy note(self->name);                                      // 0xB3F5D0: device and name for a reload note; nothing reads it in this build
    call(::game::exe::fn::files::bsp_resource_support_get_singleton, 0);
}
void describeOther(CubeTexture* self) {
    SurfaceDescription d{};
    device(self->device, D::kLevelDescription, {0, &d});
    self->width = d.width;
    self->height = d.height;
    self->format = d.format;
}
void describeOther(VolumeTexture* self) {
    VolumeDescription d{};
    device(self->device, D::kLevelDescription, {0, &d});
    self->width = d.width;
    self->height = d.height;
    self->depth = d.depth;
    self->format = d.format;
}
template <class KIND, u32 MAKE> void reloadOther(KIND* self) {
    File* file = openFile(self->name);
    if (!file) return;
    forgetName(self);
    releaseDevice(self->device);
    self->device = makeSimple(MAKE, file);
    if (self->device) {
        describeOther(self);
        self->levels = device<s32>(self->device, D::kLevelCount);
    }
    letGo(file);
}

// ---- after a lost device
void remakeFlat(FlatTexture* self) {
    File* kept = reinterpret_cast<File*>(self->file.get());
    File* file = kept ? kept : openFile(self->name);
    if (!file) return;                                                    // a file that has gone
    self->device = makeFlat(file, {self->width, self->height, self->levelsWanted, true}, self->format == kRgb24 ? kRgb32 : 0);
    if (!kept) letGo(file);
}
template <class KIND, u32 MAKE> void remakeOther(KIND* self) {
    auto* file = reinterpret_cast<File*>(self->file.get());
    if (!file) return;
    const u32 bytes = sizeOf(file);
    call(MAKE, 0, {deviceOf(owners::renderer<Ref<Renderer>>().get()), contentOf(file), bytes, &self->device});
}

// ---- textures without a file: shadow maps, the picture behind the menu, ...
void countBytes(u32 counter, s32 width, s32 height, u32 format) { global<u32>(counter) += static_cast<u32>(width * height) * (call(::game::exe::fn::scene::storageBits, format) / 8); }
template <class T> T* enlist(Array<Ref<T>>& list, T* made) {
    if (made) list.append({addressOf(made)});
    return made;
}
Texture* makeTexture(Renderer* self, s32 width, s32 height, s32 levels, u32 format, u32 flags) {
    const RendererGuard guard(self);
    const Ref<void> made = makeOrRenewDevice([&] {
        Ref<void> texture{0};
        cpu().eax = device(deviceOf(self), D::kCreateTexture, {width, height, levels, usageOf(flags), format, poolOf(flags), &texture, 0});
        return texture;
    });
    if (!made) return nullptr;                                            // the exe ended here
    addDeviceUser(made);                                                  // B2A1F1: held by a second pointer for a moment
    device(made, D::kRelease);
    auto* texture = call<Texture*>(::game::exe::fn::scene::flatMade, call(::game::exe::fn::scene::flatMemory, sizeof(FlatTexture)), {made, width, height, flags});
    if (flags & TextureFlags::kRenderTarget) countBytes(::game::exe::var::scene::targetTextureBytes, width, height, format);
    enlist(madeTextures(self), texture);
    addDeviceUser(made);                                                  // B2A314
    device(made, D::kRelease);
    device(made, D::kRelease);                                            // the texture has its own use
    return texture;
}
Texture* makeCubeTexture(Renderer* self, s32 edge, s32 levels, u32 format, u32 flags) {
    const RendererGuard guard(self);
    const Ref<void> made = makeOrRenewDevice([&] {
        Ref<void> texture{0};
        cpu().eax = device(deviceOf(self), D::kCreateCubeTexture, {edge, levels, usageOf(flags), format, poolOf(flags), &texture, 0});
        return texture;
    });
    if (!made) return nullptr;
    return enlist(madeTextures(self), call<Texture*>(::game::exe::fn::scene::cubeMade, call(::game::exe::fn::scene::cubeMemory, sizeof(CubeTexture)), {made, flags}));
}
Texture* makeVolumeTexture(Renderer* self, s32 width, s32 height, s32 depth, s32 levels, u32 format, u32 flags) {
    const RendererGuard guard(self);
    const u32 usage = usageOf(flags & 0x00FFFFFF);                        // volumes cannot make their smaller levels themselves
    const Ref<void> made = makeOrRenewDevice([&] {
        Ref<void> texture{0};
        cpu().eax = device(deviceOf(self), D::kCreateVolumeTexture, {width, height, depth, levels, usage, format, poolOf(flags), &texture, 0});
        return texture;
    });
    if (!made) return nullptr;
    return enlist(madeTextures(self), call<Texture*>(::game::exe::fn::scene::volumeMade, call(::game::exe::fn::scene::volumeMemory, sizeof(VolumeTexture)), {made, flags}));
}
Surface* makeRenderTarget(Renderer* self, s32 width, s32 height, u32 format, u32 multisample) {
    const RendererGuard guard(self);
    const Ref<void> made = makeOrRenewDevice([&] {
        Ref<void> surface{0};
        cpu().eax = device(deviceOf(self), D::kCreateRenderTarget, {width, height, format, multisample, 0, 0, &surface, 0});
        return surface;
    });
    if (!made) return nullptr;
    auto* surface = call<Surface*>(::game::exe::fn::render::construct3, call(::game::exe::fn::render::take3, sizeof(Surface)), {made, TextureFlags::kRenderTarget, 0});
    enlist(madeSurfaces(self), surface);
    device(made, D::kRelease);                                            // B2A8DC: the surface has its own use
    countBytes(::game::exe::var::render::memoryUsed, width, height, format);
    return surface;
}

#define ROW(VA, NAME, F) {VA, "scene_texture_files", NAME, GAME_MEMBER(F)},
x32::Rep rows[] = {
    ROW(0xB2C2D0, "loadTextureFile", loadTextureFile)
    ROW(0xB3FA90, "reloadFlat", reloadFlat)
    ROW(0xB3DF40, "reloadCube", (reloadOther<CubeTexture, ::game::exe::fn::scene::makeCube>))
    ROW(0xB3E080, "reloadVolume", (reloadOther<VolumeTexture, ::game::exe::fn::scene::makeVolume>))
    ROW(0xB3E190, "remakeFlat", remakeFlat)
    ROW(0xB3E1F0, "remakeCube", (remakeOther<CubeTexture, ::game::exe::fn::scene::makeCube>))
    ROW(0xB3E230, "remakeVolume", (remakeOther<VolumeTexture, ::game::exe::fn::scene::makeVolume>))
    ROW(0xB2A070, "makeTexture", makeTexture)
    ROW(0xB2A380, "makeCubeTexture", makeCubeTexture)
    ROW(0xB2A5A0, "makeVolumeTexture", makeVolumeTexture)
    ROW(0xB2A7C0, "makeRenderTarget", makeRenderTarget)
};
extern "C" const x32::Fn k3a_00B2A7C0 = (GAME_MEMBER(makeRenderTarget)); extern "C" void k3_00B2A7C0(x32::Cpu& c) { k3a_00B2A7C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
