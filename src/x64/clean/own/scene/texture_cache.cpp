// texture_cache.cpp - the three caches of the renderer (textures, effects, vertex declarations) and how a texture is asked for by name.
#include "../shared/owners.h"
#include "textures.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"

namespace game {
namespace scene {
void normalize(String& path) { call(::game::exe::fn::effects::normalizePath, &path); }
bool findFile(String& name) { return call<bool>(::game::exe::fn::effects::resolveName, owners::fileSystem<Ref<void>>(), {&name}); }
void takeSmallLetters(String& text) {
    for (s32 i = 0; i < text.length; ++i)
        if (char& c = text.characters.get()[i]; c >= 'A' && c <= 'Z') c += 'a' - 'A';
}
void log(const char*, const char*) {}                                     // 4254B0 is one bare ret in the exe: the text is never read (a name of a broken file may point anywhere)
Texture* loadTexture(const String& name) { return callVirtual<Texture*>(owners::renderer<Ref<Renderer>>().get(), kRendererLoadTexture, {&name, 0}); }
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
// the exe walks the entries with != (B31117, B31286)
CachedResource* findByAnyName(ResourceCache* self, const String& name) {
    return self->entries.findWalking([&](const CachedResource& entry) { return hasName(entry, name) && entry.resource; });
}
CachedResource* findByFile(ResourceCache* self, const String& file) {   // the first name is the file
    return self->entries.findWalking([&](const CachedResource& entry) { return !entry.names.isEmpty() && sameName(*entry.names.begin(), file); });
}
void remember(ResourceCache* self, const String& file, const String& name, ResourceItem* resource) {
    CachedResource entry;
    Element<CachedResource>::begin(entry);
    entry.name.assign(file.view());
    entry.names.append(file);
    if (!sameName(file, name)) entry.names.append(name);
    call(::game::exe::fn::effects::fileDate, owners::fileSystem<Ref<void>>(), {&entry.date, &file});
    setRef(entry.resource, resource);
    if (self->entries.count == self->entries.capacity) self->entries.reserve(std::max(64, 2 * self->entries.capacity));
    self->entries.append(entry);
    Element<CachedResource>::end(entry);
}
// The resource for a name. addUse: the caller gets a use of his own also when the file is loaded only now; a resource that was there is always given out that way.
// mayLoad = false: only looks. kind goes through to the loader
template <BytesOf BYTES> ResourceItem* take(ResourceCache* self, const String* asked, u32 kind, bool addUse, bool mayLoad) {
    call(::game::exe::fn::effects::pumpMessages, owners::application<Ref<void>>());                         // Windows must not think the game hangs while it loads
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
void resizeEntries(Array<CachedResource>* self, s32 count);
template <BytesOf BYTES> void clear(ResourceCache* self) {
    while (self->entries.count > 0) {
        const auto last = [self] { return self->entries[self->entries.count - 1].resource; };                  // B31777: read again after the question for its bytes
        if (last()) {                                                     // the exe ended here for a file that could not be loaded
            self->bytes -= BYTES(last().get());
            callVirtual(self, kTakeBack, {last()});
        }
        if (self->entries.count > 0) {
            Element<CachedResource>::end(self->entries[self->entries.count - 1]);
            --self->entries.count;
        }
    }
    resizeEntries(&self->entries, 0);
}
template <BytesOf BYTES, u32 TABLE> void endCache(ResourceCache* self) {
    self->table = TABLE;
    clear<BYTES>(self);
    release(self->entries.items.get());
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
ResourceItem* giveOut(void*, ResourceItem* r) { _InterlockedIncrement(reinterpret_cast<WinLong*>(&r->users)); return r; }
void takeBack(void*, ResourceItem* r) { letGo(r); }
String* copyName(void*, String* to, const String* name, u32) {         // B2C280: emptied FIRST, then the copy of 41DD40 + memcpy: a name that is
    to->construct();                                                     // the same String ends empty (no block); assign(String) reads the length again
    to->assign(*name);
    return to;
}

// ---- textures: a file that is not there shows error.tga
void prepareMissing(TextureCache* self) {
    self->missingName.assign("error.tga");
    self->isReady = true;
    findFile(self->missingName);
    self->missing.address = call(::game::exe::fn::scene::takeTexture, self, {&self->missingName, 0, 1, 1});
}
String* findTextureFile(TextureCache* self, String* to, const String* name, u32) {
    if (!self->isReady) call(::game::exe::fn::scene::prepareMissing, self);
    to->construct(*name);
    if (!findFile(*to)) {
        log("ERROR: TEXTURE NOT FOUND:%s", name->text());
        to->assign(self->missingName.view());
    }
    return to;
}
void endTextureCache(TextureCache* self) {
    self->table = ::game::exe::vtable::D3D9Renderer;
    letGo(self->missing.get());
    self->missing.address = 0;
    self->missingName.destroy();
    endCache<bytesOfOther, ::game::exe::vtable::TextureCacheBase>(self);
}

// ---- functions of the renderer
template <u32 CACHE_AT, u32 TAKE> ResourceItem* ask(Renderer* self, const String* name, u32 kind, bool addUse, bool mayLoad) {
    OwnedString small{name->view()};
    takeSmallLetters(small);
    return call<ResourceItem*>(TAKE, reinterpret_cast<u8*>(self) + CACHE_AT, {&small, kind, addUse, mayLoad});
}
ResourceItem* askTexture(Renderer* self, const String* name, u32 kind) { const RendererGuard guard; return ask<kTextureCacheAt, ::game::exe::fn::scene::takeTexture>(self, name, kind, false, true); }
ResourceItem* knownTexture(Renderer* self, const String* name, u32 kind) { const RendererGuard guard; return ask<kTextureCacheAt, ::game::exe::fn::scene::takeTexture>(self, name, kind, false, false); }
ResourceItem* askEffect(Renderer* self, const String* name) { const RendererGuard guard; return ask<kEffectCacheAt, ::game::exe::fn::scene::takeEffect>(self, name, 0, true, true); }
ResourceItem* askDeclaration(Renderer* self, const String* name) { return ask<kDeclarationCacheAt, ::game::exe::fn::scene::takeDeclaration>(self, name, 0, true, true); }
void forgetTextureName(Renderer* self, const String* name) {
    const RendererGuard guard;
    call(::game::exe::fn::scene::forget, reinterpret_cast<u8*>(self) + kTextureCacheAt, {name});
}

// ---- pieces of the caches that other code of the exe still calls
void appendEntry(Array<CachedResource>* self, const CachedResource* entry) {
    if (self->count == self->capacity) self->reserve(std::max(64, 2 * self->capacity));
    self->append(*entry);
}
// B30270 / B30340 / B30410: the reserve (B2FE20 / B2FF00 / B2FFE0) makes room for 64 at least. Not Array::resize: the count is not
// raised to 0 first (a count below 0 is stored as it is, no place below it is made), and a new entry's resource (+28) is left as it was
void resizeEntries(Array<CachedResource>* self, s32 count) {
    if (count > self->capacity) self->reserve(std::max(count, 64));
    for (s32 i = self->count; i < count; ++i)
        if (CachedResource* to = self->place(i)) { to->name.construct(); to->names.construct(); to->date = {}; }
    while (count < self->count) {
        Ref<CachedResource> last;
        last.address = self->items.address + static_cast<u32>(--self->count) * static_cast<u32>(sizeof(CachedResource));
        Element<CachedResource>::end(*last.get());
    }
    self->count = count;
}
void clearEntries(Array<CachedResource>* self) { resizeEntries(self, 0); }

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
extern "C" const x32::Fn k3a_00B30270 = (GAME_MEMBER(resizeEntries)); extern "C" void k3_00B30270(x32::Cpu& c) { k3a_00B30270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B30410 = (GAME_MEMBER(resizeEntries)); extern "C" void k3_00B30410(x32::Cpu& c) { k3a_00B30410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B31630 = (GAME_MEMBER(clear<bytesOfDeclaration>)); extern "C" void k3_00B31630(x32::Cpu& c) { k3a_00B31630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B316C0 = (GAME_MEMBER(clear<bytesOfOther>)); extern "C" void k3_00B316C0(x32::Cpu& c) { k3a_00B316C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B31750 = (GAME_MEMBER(clear<bytesOfOther>)); extern "C" void k3_00B31750(x32::Cpu& c) { k3a_00B31750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B32370 = (GAME_MEMBER(endTextureCache)); extern "C" void k3_00B32370(x32::Cpu& c) { k3a_00B32370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
