// texture_atlas.cpp - atlases: one large picture with many small ones. An .ats file says which picture lies where:
//
//   TextureAtlas sheet.dds            the large picture, in the folder of the .ats file
//   {
//   TextureItem folder/name.dds       one small picture
//     {
//     Param U1 0.25                   its left, V1 = top, U2 = right, V2 = bottom edge, 0..1
//     }
//   }
#include "../shared/owners.h"
#include "textures.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include <algorithm>
#include <cstdlib>

namespace game {
namespace {
using namespace scene;
using Text = std::string_view;
constexpr s32 kFileTypeLength = 4;                                        // ".ats"

char small(char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c; }
bool same(Text a, Text b) { return std::equal(a.begin(), a.end(), b.begin(), b.end(), [](char x, char y) { return small(x) == small(y); }); }
bool isSlash(char c) { return c == '/' || c == '\\'; }
Text folderOf(Text path) {                                                // with the last slash
    size_t end = path.size();
    while (end > 0 && !isSlash(path[end - 1])) --end;
    return path.substr(0, end);
}
bool isAtlasFile(Text path) { return path.size() >= kFileTypeLength && same(path.substr(path.size() - kFileTypeLength), ".ats"); }
// 469840 builds the substring in a temporary, then copies it into the result.
struct PathPart : OwnedString {
    explicit PathPart(Text part) {
        const OwnedString copy(part);
        assign(copy);
    }
};
void replaceSlashes(OwnedString& path) {
    const OwnedString slash("/"), backslash("\\");
    for (size_t at = 0; (at = path.view().find(backslash.view(), at)) != Text::npos; ++at) {
        const PathPart tail(path.view().substr(at + 1)), head(path.view().substr(0, at));
        OwnedString prefix(head.view());
        prefix.append(slash.view());
        OwnedString whole(prefix.view());
        whole.append(tail.view());
        path.assign(whole);
    }
}
void lowerPath(OwnedString& path) {
    for (s32 i = 0; i < path.length; ++i) path.characters[i] = small(path.characters[i]);
}
size_t lastSlash(Text path) {
    const OwnedString slash("/");
    const size_t at = path.rfind(slash.view());
    return at == 0 ? Text::npos : at;                                    // 467D14 skips position zero
}
bool hasAtlasType(Text path) {
    const OwnedString extension(".ats");
    const PathPart suffix(path.substr(path.size() < kFileTypeLength ? 0 : path.size() - kFileTypeLength));
    return !differentNames(suffix, extension);
}
// menu.ats has the parts menu.ats, menu_1.ats, menu_2.ats ...
bool isPartOf(const String* asked, const String* file) {
    OwnedString atlas;
    atlas.assign(*asked);
    lowerPath(atlas);
    replaceSlashes(atlas);
    OwnedString part;
    part.assign(*file);
    lowerPath(part);
    replaceSlashes(part);
    if (sameName(part, atlas)) return true;
    if (part.length < atlas.length) return false;
    const size_t folder = lastSlash(atlas.view());
    if (lastSlash(part.view()) != folder) return false;
    if (folder != Text::npos) {
        {
            const PathPart actual(part.view().substr(0, folder)), wanted(atlas.view().substr(0, folder));
            if (differentNames(wanted, actual)) return false;
        }
        atlas.assign(PathPart(atlas.view().substr(folder + 1)));
        part.assign(PathPart(part.view().substr(folder + 1)));
    }
    if (!hasAtlasType(atlas.view()) || !hasAtlasType(part.view())) return false;
    const OwnedString separator("_");
    const size_t stem = atlas.view().size() - kFileTypeLength;
    const PathPart base(atlas.view().substr(0, stem));
    OwnedString prefix(base.view());
    prefix.append(separator.view());
    const PathPart candidate(part.view().substr(0, stem + 1));
    return sameName(candidate, prefix);
}

// ---- reading
class Lines {                                                             // of a file, without blanks at the start
public:
    explicit Lines(void* file) : file_(file) {}
    ~Lines() { call(::game::exe::fn::scene::endText, &line_); }
    bool next() { return call<bool>(::game::exe::fn::scene::nextLine, file_, {&line_}); }
    Text line() const { return line_ ? Text(line_.get()) : Text(); }
    bool nextPiece() { return next() && line() != "}"; }                  // inside { }
    void enter() { while (next() && line() != "{") {} }
    Text word(size_t number) const {                                      // words are separated by blanks and end at the first strange character
        Text rest = line();
        for (size_t end; ; --number) {
            end = 0;
            while (end < rest.size() && rest[end] > ' ' && rest[end] < 0x7F) ++end;
            if (number == 0) return rest.substr(0, end);
            if (end == rest.size() || rest[end] != ' ') return {};
            while (end < rest.size() && rest[end] == ' ') ++end;
            rest.remove_prefix(end);
        }
    }
private:
    void* file_;
    Ref<char> line_{0};
};
float numberOf(Text word) {
    char copy[64] = {};
    std::memcpy(copy, word.data(), std::min(word.size(), sizeof copy - 1));
    return static_cast<float>(std::atof(copy));
}
s16 packed(double share) { return static_cast<s16>(static_cast<s32>(share * 65535.0)); }

AtlasItem* constructItem(AtlasItem* self, const String* name, Texture* texture, const String* atlas) {
    self->atlas.construct();
    self->name.construct();
    self->atlas.assign(*atlas);
    self->name.assign(*name);
    size_t point;
    {
        const OwnedString dot{"."};
        point = self->name.view().rfind(dot.view());
    }
    if (point != Text::npos && point != 0) self->name.resize(static_cast<s32>(point), true);
    setRef(self->texture, texture);
    return self;
}
bool readItem(AtlasItem* self, void* file) {
    Lines lines(file);
    lines.enter();
    while (lines.nextPiece()) {
        if (!same(lines.word(0), "Param")) continue;
        const Text name = lines.word(1);
        float* number = same(name, "U1") ? &self->left : same(name, "V1") ? &self->top : same(name, "U2") ? &self->right : same(name, "V2") ? &self->bottom : nullptr;
        if (number) *number = numberOf(lines.word(2));
    }
    self->packedLeft = packed(self->left);
    self->packedTop = packed(self->top);
    self->packedRight = packed(self->right);
    self->packedBottom = packed(self->bottom);
    self->packedWidth = packed(static_cast<double>(self->right) - self->left);
    self->packedHeight = packed(static_cast<double>(self->bottom) - self->top);
    return true;
}
bool readAtlas(Atlases* self, void* file) {
    const String& path = *reinterpret_cast<const String*>(static_cast<const u8*>(file) + 0xC);
    call(::game::exe::fn::scene::toStart, file);
    Lines lines(file);
    if (!lines.next() || !same(lines.word(0), "TextureAtlas")) return false;
    const std::string sheet(lines.word(1));
    OwnedString clean{path.view()}, unused;
    callRegisters(::game::exe::fn::scene::cleanPath, &unused, &clean);                           // writes the result into both
    const Text folder = folderOf(clean.view());
    const OwnedString sheetPath{std::string(folder.empty() ? Text("/") : folder) + sheet};
    Texture* texture = loadTexture(sheetPath);
    self->textures.append({addressOf(texture)});
    lines.enter();
    while (lines.nextPiece()) {
        if (!same(lines.word(0), "TextureItem")) continue;
        const OwnedString name{lines.word(1)};
        auto* item = static_cast<AtlasItem*>(allocate(sizeof(AtlasItem)));
        std::memset(static_cast<void*>(item), 0, sizeof *item);           // the exe left the edges as they were when the file does not say them
        constructItem(item, &name, texture, &path);
        readItem(item, file);
        self->items.append({addressOf(item)});
    }
    return true;
}
void addFile(void*, const String* name) {                                 // always into the one list of atlases
    constexpr u32 kFileSize = 0x1C;
    OwnedString found{name->view()};
    if (!findFile(found)) {
        log("Atlas file not found: %s", name->text());
        return;
    }
    void* file = call<void*>(::game::exe::fn::scene::beginFile, allocate(kFileSize));
    call(::game::exe::fn::scene::readFile, file, {name->text()});
    call(::game::exe::fn::scene::readAtlas, owners::atlas<Ref<Atlases>>(), {file});
    call(::game::exe::fn::scene::endFile, file);
    release(file);
}
List<String> atlasFilesIn(const String& folder, bool withFoldersBelow) {  // the caller destroys the list
    List<String> files;
    const OwnedString type{"ats"};
    call(::game::exe::fn::mission::listFiles, owners::fileSystem<Ref<void>>(), {&files, &folder, &type, withFoldersBelow});
    return files;
}
void loadFolder(Atlases* self, const String* folder) {
    List<String> files = atlasFilesIn(*folder, true);
    for (const String& file : files) call(::game::exe::fn::scene::addFile, self, {&file});
    files.destroy();
}
void load(Atlases* self, const String* name) {                            // the atlas and all its parts
    log("Loading atlas: %s", name->text());
    OwnedString path{name->view()};
    takeSmallLetters(path);
    if (!isAtlasFile(path.view())) return;
    const Text folder = folderOf(path.view());
    const OwnedString place{folder.empty() ? Text("./") : folder};
    List<String> files = atlasFilesIn(place, false);
    for (const String& file : files) {
        if (!isPartOf(name, &file)) continue;
        bool isThere = false;
        for (const Ref<Texture>& t : self->textures) isThere |= t && sameName(t->name, *name);
        if (!isThere) call(::game::exe::fn::scene::addFile, self, {&file});
    }
    files.destroy();
}

// ---- forgetting
void endItem(AtlasItem* self) { self->name.destroy(); self->atlas.destroy(); }
void deleteItem(AtlasItem* item) { if (item) { call(::game::exe::fn::scene::endItem, item); release(item); } }
void unload(Atlases* self, const String* name) {                         // AEFA30: a pointer walk over the items, 32-bit places, while not at items + count
    const auto endOf = [self] { return self->items.items.address + static_cast<u32>(self->items.count) * 4u; };
    for (Ref<Ref<AtlasItem>> at = self->items.items; at.address != endOf();) {
        if (!isPartOf(name, &at.get()->get()->atlas)) { at.address += 4u; continue; }
        for (s32 k = 0; k < self->textures.count;) {
            if (self->textures[k].address != at.get()->get()->texture.address) { ++k; continue; }
            letGo(self->textures[k].get());
            for (s32 m = k; m < self->textures.count - 1; ++m) self->textures[m] = self->textures[m + 1];
            --self->textures.count;
        }
        deleteItem(at.get()->get());
        if (const u32 last = endOf() - 4u; at.address != last) { Ref<Ref<AtlasItem>> from; from.address = last; *at.get() = *from.get(); }   // AEFAE8: the last item takes the place
        --self->items.count;
    }
}
void endAtlases(Atlases* self) {
    self->table = ::game::exe::vtable::Application;
    for (const Ref<AtlasItem>& item : self->items) deleteItem(item.get());
    for (const Ref<Texture>& texture : self->textures) letGo(texture.get());
    self->textures.destroy();
    self->items.destroy();
    call(::game::exe::fn::scene::endBase, self);
}

// ---- looking for a picture. The name in the list may have folders in front that the caller does not write
bool hasName(const AtlasItem& item, Text name) {
    const Text own = item.name.view();
    if (name.size() == own.size())
        return same(own.substr(0, own.find('\0')), name.substr(0, name.find('\0')));
    if (name.size() > own.size()) return false;
    const size_t start = own.size() - name.size();
    return own[start - 1] == '/' && own.substr(start).starts_with(name.substr(0, name.find('\0')));
}
bool itemHasName(const AtlasItem* self, const String* name) { return hasName(*self, name->view()); }
AtlasItem* findItem(Atlases* self, const char* asked) {                   // called for every picture of the menus
    if (!asked || !*asked) return nullptr;
    OwnedString name(Text(asked).substr(0, 512));
    {
        const OwnedString point(".");
        const size_t dot = name.view().rfind(point.view());
        if (dot != Text::npos && dot != 0) name.resize(static_cast<s32>(dot), true);
    }
    replaceSlashes(name);
    while (!name.isEmpty() && name.text()[0] == '/') name.assign(PathPart(name.view().substr(1)));
    lowerPath(name);
    const auto lookup = [&]() -> AtlasItem* {
        for (s32 i = 0; i < self->items.count; ++i)
            if (itemHasName(self->items[i].get(), &name)) return self->items[i].get();
        return nullptr;
    };
    if (AtlasItem* found = lookup()) return found;
    const size_t folder = lastSlash(name.view());
    if (folder == Text::npos) return nullptr;
    name.assign(PathPart(name.view().substr(folder + 1)));
    return lookup();
}
Texture* findTexture(Atlases* self, const String* part) {                 // a picture with this text in its name. The exe answered nonsense when there is none
    for (const Ref<Texture>& t : self->textures)                          // AEE177: strstr on the texts, the lengths are not asked
        if (t && t->name.characters && part->characters && std::strstr(t->name.text(), part->text())) return t.get();
    return nullptr;
}

#define ROW(VA, NAME, ENTRY) {VA, "scene_atlas", NAME, ENTRY},
x32::Rep rows[] = {
    ROW(0xAEE0F0, "itemHasName", GAME_MEMBER(itemHasName))
    ROW(0xAEE150, "findTexture", GAME_MEMBER(findTexture))
    ROW(0xAEE220, "endItem", GAME_MEMBER(endItem))
    ROW(0xAEE4D0, "constructItem", GAME_MEMBER(constructItem))
    ROW(0xAEE620, "readItem", GAME_MEMBER(readItem))
    ROW(0xAEEAF0, "readAtlas", GAME_MEMBER(readAtlas))
    ROW(0xAEF090, "endAtlases", GAME_MEMBER(endAtlases))
    ROW(0xAEF280, "addFile", GAME_MEMBER(addFile))
    ROW(0xAEF3C0, "isPartOf", GAME_REGISTERS(isPartOf))
    ROW(0xAEFA30, "unload", GAME_MEMBER(unload))
    ROW(0xAEFB20, "findItem", GAME_MEMBER(findItem))
    ROW(0xAEFF40, "loadFolder", GAME_MEMBER(loadFolder))
    ROW(0xAF0060, "load", GAME_MEMBER(load))
};
extern "C" const x32::Fn k3a_00AEFB20 = (GAME_MEMBER(findItem)); extern "C" void k3_00AEFB20(x32::Cpu& c) { k3a_00AEFB20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEFF40 = (GAME_MEMBER(loadFolder)); extern "C" void k3_00AEFF40(x32::Cpu& c) { k3a_00AEFF40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF0060 = (GAME_MEMBER(load)); extern "C" void k3_00AF0060(x32::Cpu& c) { k3a_00AF0060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEFA30 = (GAME_MEMBER(unload)); extern "C" void k3_00AEFA30(x32::Cpu& c) { k3a_00AEFA30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
