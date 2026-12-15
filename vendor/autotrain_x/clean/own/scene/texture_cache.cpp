// texture_cache.cpp - the three caches of the renderer (textures, effects, vertex declarations) and how a texture is asked for by name.
#include "textures.h"
#include "game_calls.h"

namespace game {
namespace scene {
void normalize(String& path) { constexpr u32 kNormalize = 0xBEE690; call(kNormalize, &path); }
bool findFile(String& name) { constexpr u32 kFiles = 0x109CEEC, kFind = 0xBDF4C0; return call<bool>(kFind, global<Ref<void>>(kFiles), {&name}); }
void takeSmallLetters(String& text) {
    for (s32 i = 0; i < text.length; ++i)
        if (char& c = text.characters.get()[i]; c >= 'A' && c <= 'Z') c += 'a' - 'A';
}
void log(const char* format, const char* text) {                          // both must lie in memory the game can reach
    constexpr u32 kLog = 0x4254B0;
    const OwnedString low{format}, what{text};
    call(kLog, 0, {low.text(), what.text()});
}
Texture* loadTexture(const String& name) { return callVirtual<Texture*>(renderer(), kRendererLoadTexture, {&name, 0}); }
}  // namespace scene

namespace {
using namespace scene;
// each kind of cache says in its table how a resource is found, loaded, given out and taken back
enum CacheFunction { kEndCache, kFindFileFor, kLoadFile, kGiveOut, kTakeBack };
s32 bytesOfDeclaration(const ResourceItem* r) { return *reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(r) + 0xCC); }
s32 bytesOfOther(const ResourceItem* r) { constexpr int kBytes = 3; return callVirtual<s32>(r, kBytes); }
using BytesOf = s32 (*)(const ResourceItem*);

bool hasName(const CachedResource& entry, const String& name) {
    for (const String& known : entry.names) if (sameName(known, name)) return true;
    return false;
}
CachedResource* findByAnyName(ResourceCache* self, const String& name) {
    for (CachedResource& entry : self->entries) if (entry.resource && hasName(entry, name)) return &entry;
    return nullptr;
}
CachedResource* findByFile(ResourceCache* self, const String& file) {
    for (CachedResource& entry : self->entries) if (!entry.names.isEmpty() && sameName(*entry.names.begin(), file)) return &entry;                       // the first name is the file
    return nullptr;
}
void remember(ResourceCache* self, const String& file, const String& name, ResourceItem* resource) {
    constexpr u32 kFiles = 0x109CEEC, kFileDate = 0xBDD340;
    CachedResource entry;
    Element<CachedResource>::begin(entry);
    entry.name.assign(file.view());
    entry.names.append(file);
    if (!sameName(file, name)) entry.names.append(name);
    call(kFileDate, global<Ref<void>>(kFiles), {&entry.date, &file});
    setRef(entry.resource, resource);
    if (self->entries.count == self->entries.capacity) self->entries.reserve(std::max(64, 2 * self->entries.capacity));
    self->entries.append(entry);
    Element<CachedResource>::end(entry);
}
// The resource for a name. addUse: the caller gets a use of his own also when the file is loaded only now; a resource that was there is always given out that way.
// mayLoad = false: only looks. kind goes through to the loader
template <BytesOf BYTES> ResourceItem* take(ResourceCache* self, const String* asked, u32 kind, bool addUse, bool mayLoad) {
    constexpr u32 kSystem = 0x109CF04, kKeepAlive = 0xBECCD0;
    call(kKeepAlive, global<Ref<void>>(kSystem));                         // Windows must not think the game hangs while it loads
    OwnedString name{asked->view()};
    normalize(name);
    if (const CachedResource* entry = findByAnyName(self, name)) return callVirtual<ResourceItem*>(self, kGiveOut, {entry->resource});
    OwnedString file;
    callVirtual(self, kFindFileFor, {&file, &name, kind});                // writes to raw memory; file was empty, so nothing is lost
    normalize(file);
    if (!sameName(file, name))
        if (CachedResource* entry = findByFile(self, file)) {
            entry->names.append(name);
            if (entry->resource) return callVirtual<ResourceItem*>(self, kGiveOut, {entry->resource});
        }
    if (!mayLoad) return nullptr;
    auto* resource = callVirtual<ResourceItem*>(self, kLoadFile, {&file, kind});
    remember(self, file, name, resource);
    if (!resource) return nullptr;
    self->bytes += BYTES(resource);
    return addUse ? callVirtual<ResourceItem*>(self, kGiveOut, {resource}) : resource;
}
template <BytesOf BYTES> void clear(ResourceCache* self) {
    while (self->entries.count > 0) {
        const CachedResource& last = self->entries[self->entries.count - 1];
        if (last.resource) {                                              // the exe ended here for a file that could not be loaded
            self->bytes -= BYTES(last.resource.get());
            callVirtual(self, kTakeBack, {last.resource});
        }
        self->entries.resize(self->entries.count - 1);
    }
}
template <BytesOf BYTES, u32 TABLE> void endCache(ResourceCache* self) {
    self->table = TABLE;
    clear<BYTES>(self);
    self->entries.destroy();
}
// The resource is being deleted: the cache does not let it go, only forgets it.
// Safe where the exe was not: it looked for the name as written, so one with '\\' or blanks was not found and the cache kept the address of a deleted texture
void forget(ResourceCache* self, const String* asked) {
    OwnedString name{asked->view()};
    normalize(name);
    for (s32 i = 0; i < self->entries.count; ++i)
        if (hasName(self->entries[i], name)) {
            if (self->entries[i].resource) self->bytes -= bytesOfOther(self->entries[i].resource.get());
            self->entries.removeUnordered(i);
            return;
        }
}
ResourceItem* giveOut(void*, ResourceItem* r) { _InterlockedIncrement(reinterpret_cast<long*>(&r->users)); return r; }
void takeBack(void*, ResourceItem* r) { letGo(r); }
String* copyName(void*, String* to, const String* name, u32) { to->construct(name->view()); return to; }

// ---- textures: a file that is not there shows error.tga
constexpr u32 kTakeTexture = 0xB30B40, kTakeEffect = 0xB31090, kTakeDeclaration = 0xB305F0, kPrepareMissing = 0xB31BD0;
void prepareMissing(TextureCache* self) {
    self->missingName.assign("error.tga");
    self->isReady = true;
    findFile(self->missingName);
    self->missing.address = call(kTakeTexture, self, {&self->missingName, 0, 1, 1});
}
String* findTextureFile(TextureCache* self, String* to, const String* name, u32) {
    if (!self->isReady) call(kPrepareMissing, self);
    to->construct(name->view());
    if (!findFile(*to)) {
        log("ERROR: TEXTURE NOT FOUND:%s", name->text());
        to->assign(self->missingName.view());
    }
    return to;
}
void endTextureCache(TextureCache* self) {
    constexpr u32 kTable = 0xD5F088, kBaseTable = 0xD5F038;
    self->table = kTable;
    letGo(self->missing.get());
    self->missing.address = 0;
    self->missingName.destroy();
    endCache<bytesOfOther, kBaseTable>(self);
}

// ---- functions of the renderer
template <u32 CACHE_AT, u32 TAKE> ResourceItem* ask(Renderer* self, const String* name, u32 kind, bool addUse, bool mayLoad) {
    OwnedString small{name->view()};
    takeSmallLetters(small);
    return call<ResourceItem*>(TAKE, reinterpret_cast<u8*>(self) + CACHE_AT, {&small, kind, addUse, mayLoad});
}
ResourceItem* askTexture(Renderer* self, const String* name, u32 kind) { const RendererGuard guard; return ask<kTextureCacheAt, kTakeTexture>(self, name, kind, false, true); }
ResourceItem* knownTexture(Renderer* self, const String* name, u32 kind) { const RendererGuard guard; return ask<kTextureCacheAt, kTakeTexture>(self, name, kind, false, false); }
ResourceItem* askEffect(Renderer* self, const String* name) { const RendererGuard guard; return ask<kEffectCacheAt, kTakeEffect>(self, name, 0, true, true); }
ResourceItem* askDeclaration(Renderer* self, const String* name) { return ask<kDeclarationCacheAt, kTakeDeclaration>(self, name, 0, true, true); }
void forgetTextureName(Renderer* self, const String* name) {
    constexpr u32 kForget = 0xB31DC0;
    const RendererGuard guard;
    call(kForget, reinterpret_cast<u8*>(self) + kTextureCacheAt, {name});
}

// ---- pieces of the caches that other code of the exe still calls
void appendEntry(Array<CachedResource>* self, const CachedResource* entry) {
    if (self->count == self->capacity) self->reserve(std::max(64, 2 * self->capacity));
    self->append(*entry);
}
void resizeEntries(Array<CachedResource>* self, s32 count) { self->resize(count); }
void clearEntries(Array<CachedResource>* self) { self->resize(0); }

#define ROW(VA, NAME, F) {VA, "scene_texture_cache", NAME, GAME_MEMBER(F)},
x32::Rep rows[] = {
    ROW(0xB30B40, "takeTexture", take<bytesOfOther>)
    ROW(0xB31090, "takeEffect", take<bytesOfOther>)
    ROW(0xB305F0, "takeDeclaration", take<bytesOfDeclaration>)
    ROW(0xB316C0, "clearTextures", clear<bytesOfOther>)
    ROW(0xB31750, "clearEffects", clear<bytesOfOther>)
    ROW(0xB31630, "clearDeclarations", clear<bytesOfDeclaration>)
    ROW(0xB32090, "endTextures", (endCache<bytesOfOther, 0xD5F038>))
    ROW(0xB320F0, "endEffects", (endCache<bytesOfOther, 0xD5F04C>))
    ROW(0xB32200, "endEffects", (endCache<bytesOfOther, 0xD5F04C>))
    ROW(0xB32030, "endDeclarations", (endCache<bytesOfDeclaration, 0xD5F024>))
    ROW(0xB321D0, "endDeclarations", (endCache<bytesOfDeclaration, 0xD5F024>))
    ROW(0xB31DC0, "forget", forget)
    ROW(0xB31D20, "giveOut", giveOut)
    ROW(0xB31D80, "giveOut", giveOut)
    ROW(0xB31D40, "takeBack", takeBack)
    ROW(0xB31DA0, "takeBack", takeBack)
    ROW(0xB32010, "takeBack", takeBack)
    ROW(0xB2C280, "copyName", copyName)
    ROW(0xB31BD0, "prepareMissing", prepareMissing)
    ROW(0xB31C20, "findTextureFile", findTextureFile)
    ROW(0xB32370, "endTextureCache", endTextureCache)
    ROW(0xB319B0, "askTexture", askTexture)
    ROW(0xB31AC0, "knownTexture", knownTexture)
    ROW(0xB318B0, "askEffect", askEffect)
    ROW(0xB317E0, "askDeclaration", askDeclaration)
    ROW(0xB32250, "forgetTextureName", forgetTextureName)
    ROW(0xB300C0, "appendEntry", appendEntry)
    ROW(0xB30130, "appendEntry", appendEntry)
    ROW(0xB301A0, "appendEntry", appendEntry)
    ROW(0xB30270, "resizeEntries", resizeEntries)
    ROW(0xB30340, "resizeEntries", resizeEntries)
    ROW(0xB30410, "resizeEntries", resizeEntries)
    ROW(0xB305C0, "clearEntries", clearEntries)
    ROW(0xB305D0, "clearEntries", clearEntries)
    ROW(0xB305E0, "clearEntries", clearEntries)
};
const bool installed = install(rows);
}  // namespace
}  // namespace game
