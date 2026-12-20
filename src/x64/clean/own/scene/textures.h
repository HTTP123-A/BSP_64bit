// textures.h - textures as the game keeps them: the objects around the Direct3D textures, the cache of loaded files, the atlases (one picture with many small ones) and animated textures.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "resources.h"
#include "../exe/addresses.h"

namespace game {
// ---- flags of a texture that the game makes itself (a loaded file has 0)
struct TextureFlags {
    static constexpr u32 kPoolMask = 0xF, kNotKept = 1;                   // the Direct3D pool; everything outside pool 0 and 2 survives a lost device
    static constexpr u32 kRenderTarget = 0x10, kDepthSurface = 0x100;
};

// ---- one level of a texture as something to draw into
struct Surface : ResourceItem {
    float scaleX, scaleY;
    String name;
    u32 format;                                                           // D3DFORMAT
    s32 width, height;
    u32 multisample;
    u32 flags;
    Ref<void> device;                                                     // IDirect3DSurface9
    bool isDepth;
    u8 unused[3];
};
static_assert(sizeof(Surface) == 0x34);

// ---- common to flat, cube and volume textures
struct Texture : ResourceItem {
    String name;                                                          // path of the file, empty for textures made by the game
    Ref<void> device;                                                     // IDirect3DTexture9, IDirect3DCubeTexture9, IDirect3DVolumeTexture9
    s32 levels;
    u32 format;
    u32 flags;
    u32 number;                                                           // order in which they were made
};
static_assert(sizeof(Texture) == 0x24);
struct LevelSurface { s32 level; Ref<Surface> surface; };
struct FlatTexture : Texture {
    u32 bytes;                                                            // of the file
    s32 width, height;                                                    // as made
    u32 unused;
    s32 fileWidth, fileHeight;                                            // as wanted: of the file, or halved by the detail setting
    s32 levelsWanted;
    Array<LevelSurface> surfaces;                                         // levels somebody draws into
    Ref<ResourceItem> file;                                               // the bytes of the file, to make the texture again after a lost device
};
static_assert(sizeof(FlatTexture) == 0x50);
struct CubeTexture : Texture { s32 width, height; Ref<ResourceItem> file; };
static_assert(sizeof(CubeTexture) == 0x30);
struct VolumeTexture : Texture { s32 width, height, depth; Ref<ResourceItem> file; };
static_assert(sizeof(VolumeTexture) == 0x34);

// ---- what Direct3D says about a picture
struct SurfaceDescription { u32 format, type, usage, pool, multisample, quality; s32 width, height; };
struct VolumeDescription { u32 format, type, usage, pool; s32 width, height, depth; };
struct PictureInfo { s32 width, height, depth, levels; u32 format, kind, fileFormat; };
enum PictureKind : u32 { kFlatPicture = 3, kVolumePicture = 4, kCubePicture = 5 };

// ---- cache: every file is loaded once, whatever names it is asked for with
struct FileDate { u32 parts[5]; };
struct CachedResource {
    String name;                                                          // of the file that was found
    List<String> names;                                                   // all names it was asked for, that one included
    FileDate date;
    Ref<ResourceItem> resource;
};
static_assert(sizeof(CachedResource) == 0x2C);
template <> struct Element<CachedResource> {
    static void begin(CachedResource& r) { r.name.construct(); r.names.construct(); r.date = {}; r.resource.address = 0; }
    static void copy(CachedResource& to, const CachedResource& from) {
        to.name.construct(from.name);
        to.names.construct();
        for (const String& name : from.names) to.names.append(name);
        to.date = from.date;
        to.resource = from.resource;
    }
    static void end(CachedResource& r) { r.names.destroy(); r.name.destroy(); }                                              // the cache itself lets the resource go
};
struct ResourceCache { u32 table; Array<CachedResource> entries; s32 bytes; };
struct TextureCache : ResourceCache { String missingName; bool isReady; u8 unused[3]; Ref<ResourceItem> missing; };       // shown for a file that is not there
static_assert(sizeof(TextureCache) == 0x24);

// ---- atlas
struct AtlasItem {                                                        // one small picture in a large one
    String atlas;                                                         // the .ats file it comes from
    Ref<Texture> texture;
    String name;                                                          // without the file type
    float left, top, right, bottom;                                       // 0..1 in the large picture
    s16 packedLeft, packedTop, packedRight, packedBottom, packedHeight, packedWidth;                                         // the same, 1 = 65535
};
static_assert(sizeof(AtlasItem) == 0x30);
struct Atlases { u32 table; Array<Ref<AtlasItem>> items; Array<Ref<Texture>> textures; };
static_assert(sizeof(Atlases) == 0x1C);

// ---- animated texture: its pictures are named in shaderfx\animtextures.lua
struct AnimatedTexture : ResourceItem {
    s32 shown;
    float perSecond;
    Array<Ref<Texture>> pictures;
    bool isLoaded;
    u8 unused[3];
};
static_assert(sizeof(AnimatedTexture) == 0x20);

namespace scene {
// ---- the renderer, as far as textures need it
struct Renderer { u32 table; };
inline Renderer* renderer() { return global<Ref<Renderer>>(::game::exe::var::mission::renderer).get(); }
inline Ref<void>& deviceOf(Renderer* r) { return *reinterpret_cast<Ref<void>*>(reinterpret_cast<u8*>(r) + 0x1A10); }
inline s32 detailReduction(const Renderer* r) { return *reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(r) + 0x1D84); }           // 0 = full, 1 = half, ...
inline Array<Ref<Texture>>& madeTextures(Renderer* r) { return *reinterpret_cast<Array<Ref<Texture>>*>(reinterpret_cast<u8*>(r) + 0x1B00); }
inline Array<Ref<Surface>>& madeSurfaces(Renderer* r) { return *reinterpret_cast<Array<Ref<Surface>>*>(reinterpret_cast<u8*>(r) + 0x1B0C); }
inline constexpr u32 kDeclarationCacheAt = 0x1A60, kTextureCacheAt = 0x1A74, kEffectCacheAt = 0x1A98;
inline constexpr int kRendererLoadTexture = 25, kRendererForgetName = 27;                                                                     // functions in its table
class RendererGuard {                                                     // holds the renderer, when the game draws in a thread of its own
public:
    explicit RendererGuard(Renderer* of = nullptr) : isThreaded_(global<u8>(::game::exe::var::render::guardFlag) != 0) { if (isThreaded_) { renderer_ = of ? of : renderer(); isHeld_ = callVia<bool>(k3_00B33AD0, ::game::exe::fn::renderer::enterOptionalGuard, renderer_); } }
    ~RendererGuard() { if (isThreaded_) call(::game::exe::fn::renderer::leaveOptionalGuard, renderer_, {isHeld_}); }
    RendererGuard(const RendererGuard&) = delete;
    RendererGuard& operator=(const RendererGuard&) = delete;
private:
    bool isThreaded_, isHeld_ = false;
    Renderer* renderer_ = nullptr;
};

// ---- Direct3D. Its functions take the object as first argument
template <class R = u32> R device(Ref<void> object, int slot, std::initializer_list<Word> arguments = {}) {
    Word all[12] = {object, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    size_t n = 1;
    for (const Word& a : arguments) all[n++] = a;
    const u32 function = x32::m32(x32::m32(object.address) + 4 * slot);
    Cpu& c = cpu();
    const u32 stack = c.esp;
    c.esp -= 4 + 4 * static_cast<u32>(n);
    x32::m32(c.esp) = 0xC0DE;
    for (size_t i = 0; i < n; ++i) x32::m32(c.esp + 4 + 4 * static_cast<u32>(i)) = all[i];
    x32::call(c, function);
    c.esp = stack;
    return resultOf<R>(c.eax);
}
struct Direct3d {                                                         // places in the tables of Direct3D 9
    static constexpr int kAddRef = 1, kRelease = 2;
    static constexpr int kSurfaceDescription = 12;
    static constexpr int kLevelCount = 13, kLevelDescription = 17, kLevelSurface = 18, kLock = 19, kUnlock = 20;                             // textures
    static constexpr int kCreateTexture = 23, kCreateVolumeTexture = 24, kCreateCubeTexture = 25, kCreateRenderTarget = 28;                 // device
    static constexpr u32 kInvalidCall = 0x8876017C, kOutOfMemory = 0x8007000E;
};
inline void releaseDevice(Ref<void>& object) { if (object) { device(object, Direct3d::kRelease); object.address = 0; } }
inline void addDeviceUser(Ref<void> object) { if (object) device(object, Direct3d::kAddRef); }
// As the game where it lets go of its device object through a smart pointer: a copy is taken and dropped first (AddRef, Release), then the release (B3D51B, B3DD5D, B3DE6C)
inline void releaseDeviceAsGame(Ref<void>& object) { if (object) { addDeviceUser(object); device(object, Direct3d::kRelease); } releaseDevice(object); }
u32 usageOf(u32 flags);                                                   // D3DUSAGE
inline u32 poolOf(u32 flags) { const u32 pool = flags & TextureFlags::kPoolMask; return pool <= 3 ? pool : 0; }

// ---- files
struct File;
File* openFile(const String& name);                                       // null = not there; the whole file, in memory
u32 sizeOf(File* file);
void* contentOf(File* file);
inline void letGo(File* file) { game::letGo(reinterpret_cast<ResourceItem*>(file)); }
void normalize(String& path);                                             // small letters, '/', no blanks at the ends
bool findFile(String& name);                                              // sets the full path when the file is in one of the folders or packages
void takeSmallLetters(String& text);
void log(const char* format, const char* text);
inline void forgetName(const Texture* texture) { callVirtual(renderer(), kRendererForgetName, {&texture->name}); }
Texture* loadTexture(const String& name);                                 // through the cache, with one use for the caller
}  // namespace scene
}  // namespace game
