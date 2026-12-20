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
bool samePath(Text a, Text b) {                                           // the folders may be written with either slash
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) if (!(isSlash(a[i]) && isSlash(b[i])) && !same(a.substr(i, 1), b.substr(i, 1))) return false;
    return true;
}
// is the file one of the parts of the atlas that is asked for? menu.ats has the parts menu.ats, menu_1.ats, menu_2.ats ...
bool belongsTo(Text asked, Text file) {
    if (samePath(asked, file)) return true;
    if (file.size() < asked.size() || !samePath(folderOf(asked), folderOf(file)) || !isAtlasFile(asked) || !isAtlasFile(file)) return false;
    const size_t stem = asked.size() - kFileTypeLength;
    return samePath(file.substr(0, stem), asked.substr(0, stem)) && file[stem] == '_';
}
bool isPartOf(const String* asked, const String* file) { return belongsTo(asked->view(), file->view()); }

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

Text withoutType(Text name) {                                             // a point at the very start does not begin a file type
    const size_t point = name.rfind('.');
    return point == Text::npos || point == 0 ? name : name.substr(0, point);
}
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
    char copy[512];
    Text name = withoutType(Text(asked).substr(0, sizeof copy));
    for (size_t i = 0; i < name.size(); ++i) copy[i] = name[i] == '\\' ? '/' : small(name[i]);
    name = {copy, name.size()};
    while (!name.empty() && name.front() == '/') name.remove_prefix(1);
    for (const Ref<AtlasItem>& item : self->items) if (hasName(*item.get(), name)) return item.get();
    const Text file = name.substr(folderOf(name).size());                 // then without the folders
    if (file.size() == name.size()) return nullptr;
    for (const Ref<AtlasItem>& item : self->items) if (hasName(*item.get(), file)) return item.get();
    return nullptr;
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
