// effect_library.cpp - the kinds of effects, read from the Lua table "Effects" when they are first wanted, and the particle files that stay loaded.
//   Effects = { [12] = { Name = "Explosion", { Type = "Particle", ... }, smoke = { Type = "Particle", ... } }, ... }
#include "../shared/owners.h"
#include "../mission/script_value.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "effect_parts.h"
#include <atomic>
#include <mutex>
#include <set>
#include <string>

namespace game { bool inFrameJob(); }                                     // shared/frame_jobs.cpp
namespace effects {
using mission::ScriptGlobals;
using mission::ScriptValue;
namespace {

// ---- reading one kind
struct SoundKind : PartKind { u32 unknown20, unknown24, unknown28; u8 unknown2C[0x10]; };
static_assert(sizeof(SoundKind) == 0x3C);
PartKind* constructSound(void* memory) {
    auto* kind = static_cast<SoundKind*>(memory);
    kind->construct(exe::vtable::SoundKind);
    kind->unknown20 = kind->unknown24 = kind->unknown28 = 0;
    return kind;
}
PartKind* newPartKind(const char* type) {                                 // null: there is no such type
    struct Made { const char* type; u32 bytes, constructor, partAt; };    // partAt: where the PartKind stands in the object
    static constexpr Made all[] = {
        {"Particle", 0x34, ::game::exe::fn::effectParticle::construct, 0}, {"Tracer", 0xA0, ::game::exe::fn::effectTracer::construct, 0x80}, {"WaterTracer", 0xC4, ::game::exe::fn::effectWaterTracer::construct, 0}, {"Shake", 0x2C, ::game::exe::fn::effectShake::construct, 0}, {"Flare", 0x34, ::game::exe::fn::effectFlare::construct, 0},
        {"ThunderStorm", 0x58, ::game::exe::fn::effectThunderStorm::construct, 0}, {"Waterdrops", 0x4C, ::game::exe::fn::effectWaterdrops::construct, 0}, {"ConstRumble", 0x30, ::game::exe::fn::effectConstRumble::construct, 0}, {"SlopeRumble", 0x30, ::game::exe::fn::effectSlopeRumble::construct, 0},
        {"SquareRumble", 0x40, ::game::exe::fn::effectSquareRumble::construct, 0}, {"Light", 0x48, ::game::exe::fn::effectLight::construct, 0}, {"Splash", 0x2C, ::game::exe::fn::effectSplash::construct, 0}};
    if (compareNames(type, "Sound") == 0) return constructSound(allocate(sizeof(SoundKind)));
    for (const Made& made : all)
        if (compareNames(type, made.type) == 0) return reinterpret_cast<PartKind*>(call<u8*>(made.constructor, allocate(made.bytes)) + made.partAt);
    return nullptr;
}
bool isPart(const ScriptValue& key) {                                     // the other fields describe the whole effect
    if (!key.is(ScriptValue::kText)) return true;
    for (const char* name : {"Name", "Type", "Comment"})
        if (compareNames(key.text(), name) == 0) return false;
    return true;
}
void readEffectKind(EffectKind* kind, const ScriptValue* table) {
    constexpr int kRead = 5;
    table->forEach([kind](const ScriptValue& key, const ScriptValue& value) {
        if (!isPart(key)) return;
        const ScriptValue type(value, "Type"), platform(value, "Platform");
        const bool isForThisMachine = !platform.is(ScriptValue::kYesNo) || platform.yesNo();
        if (!isForThisMachine) return;
        PartKind* part = newPartKind(type.text());
        if (!part) return;
        callVirtual(part, kRead, {&value});
        if (key.is(ScriptValue::kText)) part->name.assign(key.text());
        Counted<PartKind> one;
        setRef(one, part);
        if (kind->parts.count == kind->parts.capacity) kind->parts.reserve(2 * kind->parts.capacity);
        kind->parts.append(one);
        _InterlockedDecrement(reinterpret_cast<WinLong*>(&part->users));     // now only the list uses it
    });
}

// ---- all kinds, by number
struct NumberedKind { s32 number; Ref<EffectKind> kind; };
struct ByNumber {
    bool operator()(const NumberedKind& a, const NumberedKind& b) const { return a.number < b.number; }
    bool operator()(const NumberedKind& a, s32 b) const { return a.number < b; }
    bool operator()(s32 a, const NumberedKind& b) const { return a < b.number; }
};
struct EffectKinds { u32 table; Tree<NumberedKind> kinds; };              // knows them as long as somebody uses them
EffectKind* newEffectKind(const ScriptValue& table, s32 number) {
    constexpr int kRead = 2;
    const ScriptValue name(table, "Name");
    const OwnedString nameText(name.text());
    auto* kind = static_cast<EffectKind*>(allocate(sizeof(EffectKind)));
    std::memset(static_cast<void*>(kind), 0, sizeof(*kind));
    kind->table = exe::vtable::EffectKind;
    kind->users = 1;
    callVirtual(kind, kRead, {&table});
    callVia<u32>(k3_0086B870, ::game::exe::fn::gameplayEffectDefinition::setIdentity, kind, {number, &nameText});
    return kind;
}
const char* nameOfNumber(s32 number);
void tellMissing(s32 number) {                                            // in the log of the game, once for each number
    static std::mutex lock;
    static std::set<s32> told;
    const std::lock_guard<std::mutex> guard(lock);
    if (told.insert(number).second) x32::glog("effects: number %d \"%s\" is wanted, but nobody kept it and the table Effects is gone: no effect (add it to own/effects/kept_effects.h)", number, nameOfNumber(number));
}
// fix2010 (23.12): the kinds are wanted from FrameJobPool jobs too (air_fx ribbons in the plane step, B20.8b): two jobs found the same number missing
// and both read the Lua table Effects at once (one Lua state, no lock in it) -> L20.10 JM05 STOP 0.1 s after "MISSION loaded" ("attempt to concatenate
// a nil value", 3/3) and IJN01 ("attempt to index a string value", plane job in forgetLead's setBool). Now: the tree is guarded (insert / erase / find
// from more threads), and a job never reads Lua: a number that is not loaded gives no effect there (kept_effects.h loads every number C++ wants).
std::recursive_mutex& kindsLock() { static std::recursive_mutex lock; return lock; }
void tellMissingInJob(s32 number) {
    static std::mutex lock;
    static std::set<s32> told;
    const std::lock_guard<std::mutex> guard(lock);
    if (told.insert(number).second) x32::glog("effects: number %d \"%s\" is wanted by a frame job but is not loaded: no effect (jobs never read Lua; add it to own/effects/kept_effects.h)", number, nameOfNumber(number));
}
Ref<EffectKind>* effectKind(EffectKinds* all, Ref<EffectKind>* out, s32 number, bool isSure) {                               // the caller becomes one of its users
    out->address = 0;
    if (number < 1) return out;
    const std::lock_guard<std::recursive_mutex> hold(kindsLock());
    if (auto* found = all->kinds.find(number, ByNumber()); found != all->kinds.endNode()) {
        *out = found->value.kind;
        _InterlockedIncrement(reinterpret_cast<WinLong*>(&(*out)->users));
        return out;
    }
    if (::game::inFrameJob()) {
        tellMissingInJob(number);
        return out;
    }
    const ScriptGlobals globals;
    const ScriptValue effects(globals, "Effects");
    if (!effects.is(ScriptValue::kTable)) {                               // the game removes the table after loading. It asks the missing table and stops
        tellMissing(number);
        return out;
    }
    const ScriptValue entry(effects, mission::ScriptKey(number));
    if (!isSure && !entry.is(ScriptValue::kTable)) return out;
    NumberedKind made{number, {}};
    setRef(made.kind, newEffectKind(entry, number));
    all->kinds.insert(made, ByNumber());
    *out = made.kind;
    return out;
}
void tellUnused(s32 number) {                                             // IJN01 on 15 Dec 2026: the splashes of falling pieces were wanted again after their last user had gone
    static std::atomic<unsigned> told{0};
    if ((number == 9 || number == 52) && told.fetch_add(1, std::memory_order_relaxed) < 20) x32::glog("effects: number %d has no user left", number);
}
void destroyEffectKind(EffectKind* kind) {
    tellUnused(kind->number);
    kind->table = exe::vtable::EffectKind;
    auto& all = call<EffectKinds*>(exe::fn::effects::effectKinds, 0)->kinds;
    const std::lock_guard<std::recursive_mutex> hold(kindsLock());
    // 870D00: equal_range, then erase(first). Guard: a number that is not there erases nothing (the exe erases the next kind, or throws at the end)
    if (auto* found = all.find(kind->number, ByNumber()); found != all.endNode()) all.erase(found);
    kind->name.destroy();
    kind->parts.resize(0);
    release(kind->parts.items.get());
    call(exe::fn::counted::end, kind);
}
EffectKinds* constructKinds(EffectKinds* all) {
    all->table = exe::vtable::EffectKinds;
    all->kinds.construct();
    return all;
}
void destroyKinds(EffectKinds* all) {
    all->kinds.destroy();
    all->kinds.count = 0;
    owners::effectKindsPlace<u32>() = 0;
    all->table = exe::vtable::NoTable;
}

// ---- numbers by name
struct NamedNumber { String name; s32 number; };
struct ByName {
    bool operator()(const NamedNumber& a, const NamedNumber& b) const { return compareNames(a.name, b.name) < 0; }
    bool operator()(const NamedNumber& a, const String& b) const { return compareNames(a.name, b) < 0; }
    bool operator()(const String& a, const NamedNumber& b) const { return compareNames(a, b.name) < 0; }
};
Tree<NamedNumber>& namedNumbers() {                                       // filled once, at the first question
    auto& tree = global<Tree<NamedNumber>>(exe::var::effects::tree);
    if (!(global<u32>(exe::var::effects::isMade) & 1)) {
        global<u32>(exe::var::effects::isMade) |= 1;
        tree.construct();
    }
    if (!tree.isEmpty()) return tree;
    const ScriptGlobals globals;
    const ScriptValue effects(globals, "Effects");
    effects.forEach([&tree](const ScriptValue& key, const ScriptValue& value) {
        if (!key.is(ScriptValue::kNumber)) return;
        const ScriptValue name(value, "Name");
        if (!name.is(ScriptValue::kText)) return;
        NamedNumber one;
        one.name.construct(name.text());
        one.number = static_cast<s32>(key.number());
        bool isNew;
        auto* node = tree.insert(one, ByName(), &isNew);
        if (isNew) node->value = one;                                     // the tree keeps the text
        else one.name.destroy();
    });
    return tree;
}
const char* nameOfNumber(s32 number) {                                    // only looks at the names that are known already
    if (!(global<u32>(exe::var::effects::isMade) & 1)) return "?";
    auto& tree = global<Tree<NamedNumber>>(exe::var::effects::tree);
    for (const NamedNumber& one : tree) if (one.number == number) return one.name.text();
    return "?";
}
s32 numberOfEffect(void*, const String* name) {                           // 0: no such effect
    auto& tree = namedNumbers();
    auto* found = tree.find(*name, ByName());
    return found == tree.endNode() ? 0 : found->value.number;
}

// ---- loaded files: each may be known by several names
struct FileDate { u32 words[5]; };
struct LoadedFile {
    String path;
    List<String> names;
    FileDate date;
    Ref<void> object;
    void construct(std::string_view itsPath) {
        path.construct(itsPath);
        names.construct();
        date = {};
        object.address = 0;
    }
    void copyTo(LoadedFile& raw) const {
        raw.construct(path.view());
        for (const String& name : names) raw.names.append(name);
        raw.date = date;
        raw.object = object;
    }
    void construct() {                                                    // as 870B30 builds the new ones: all empty
        path.construct();
        names.construct();
        date = {};
        object.address = 0;
    }
    void assign(const LoadedFile& from) {                                 // 870C10
        path.assign(from.path);
        if (&names != &from.names) {
            names.clear();
            for (const String& name : from.names) names.append(name);
        }
        date = from.date;
        object = from.object;
    }
    void destroy() {                                                      // 86FCF0: the names first, then the path
        names.destroy();
        path.destroy();
    }
    bool isKnownAs(const String& name) const {
        for (const String& own : names) if (sameName(own, name)) return true;
        return false;
    }
    bool isFirstName(const String& name) const { return !names.isEmpty() && sameName(*names.begin(), name); }
};
static_assert(sizeof(LoadedFile) == 0x2C);
FIELD_AT(LoadedFile, names, 8); FIELD_AT(LoadedFile, date, 0x14); FIELD_AT(LoadedFile, object, 0x28);
using LoadedFileArray = Array<LoadedFile>;
// 870000: room for at least 64; the files are copied (86FF50) into the new block, then the old ones end
void reserveFiles(LoadedFileArray* files, s32 wanted) {
    constexpr s32 kFewest = 64;
    wanted = std::max(wanted, kFewest);
    if (files->capacity >= wanted) return;
    auto* larger = static_cast<LoadedFile*>(allocate(static_cast<u32>(wanted) * sizeof(LoadedFile)));
    for (s32 i = 0; i < files->count; ++i) call(::game::exe::fn::files::BSP_ParticleResourceRecord_CopyConstruct, larger + i, {&(*files)[i]});
    for (s32 i = 0; i < files->count; ++i) (*files)[i].destroy();
    release(files->items.get());
    setRef(files->items, larger);
    files->capacity = wanted;
}
void appendFile(LoadedFileArray* files, const LoadedFile* file) {        // 870AC0
    if (files->count == files->capacity) reserveFiles(files, 2 * files->capacity);
    if (LoadedFile* to = files->place(files->count)) call(::game::exe::fn::files::BSP_ParticleResourceRecord_CopyConstruct, to, {file});   // as 870AC0: the game's copy-construct (86FF50)
    ++files->count;
}
void resizeFiles(LoadedFileArray* files, s32 wanted) {                    // 870B30
    if (wanted > files->capacity) reserveFiles(files, wanted);
    for (s32 i = files->count; i < wanted; ++i)
        if (LoadedFile* place = files->place(i)) place->construct();
    while (wanted < files->count) (*files)[--files->count].destroy();
    files->count = wanted;
}
LoadedFile* copyFile(LoadedFile* to, const LoadedFile* from) { from->copyTo(*to); return to; }

struct SimplePath : OwnedString {                                         // the same file has the same path
    explicit SimplePath(const String& name) : OwnedString(name.view()) { call(exe::fn::effects::normalizePath, this); }
};
struct FileLibrary {                                                      // what the files become is the business of the virtual functions
    enum { kFullPath = 1, kLoad, kUse, kForget };                         // (out path, name, how) (path, how) -> object; (object) -> object; (object)
    u32 table;
    LoadedFileArray files;
    u32 use(u32 object) { return callVirtual(this, kUse, {object}); }
    u32 find(const String& name) const {
        for (const LoadedFile& file : files) if (file.object && file.isKnownAs(name)) return file.object.address;
        return 0;
    }
    LoadedFile* fileOf(const String& path) const {
        for (LoadedFile& file : files) if (file.isFirstName(path)) return &file;
        return nullptr;
    }
    u32 load(const String& path, const String& name, u32 how) {
        LoadedFile file;
        const u32 object = callVirtual(this, kLoad, {&path, how});
        file.construct(path.view());
        file.names.append(path);
        FileDate date;
        file.date = *call<FileDate*>(exe::fn::effects::fileDate, owners::fileSystem<Ref<void>>().get(), {&date, &path});
        if (!sameName(path, name)) file.names.append(name);
        file.object.address = object;
        appendFile(&files, &file);
        file.destroy();
        return object;
    }
    void clear() {                                                        // 871310: the last one first; the owner may forget more than one
        while (files.count != 0) {
            callVirtual(this, kForget, {files[files.count - 1].object});
            if (files.count != 0) {
                files[files.count - 1].destroy();
                --files.count;
            }
        }
        resizeFiles(&files, 0);
    }
};
u32 acquireFile(FileLibrary* library, const String* wanted, u32 how, bool isUsed, bool mayLoad) {
    call(exe::fn::effects::pumpMessages, owners::application<Ref<void>>());                                        // loading may take long: Windows must not think the program hangs
    const SimplePath name(*wanted);
    if (const u32 object = library->find(name)) return library->use(object);
    String fullPath;
    callVirtual(library, FileLibrary::kFullPath, {&fullPath, &name, how});
    const SimplePath path(fullPath);
    fullPath.destroy();
    if (LoadedFile* file = sameName(path, name) ? nullptr : library->fileOf(path)) {
        file->names.append(name);
        if (file->object) return library->use(file->object.address);
    }
    if (!mayLoad) return 0;
    const u32 object = library->load(path, name, how);
    return isUsed && object ? library->use(object) : object;
}
void forgetFile(FileLibrary* library, const String* wanted) {
    const SimplePath name(*wanted);
    LoadedFileArray& files = library->files;
    for (s32 i = 0; i < files.count; ++i) {                               // 8714E0: the last one is copied into its place, then ended
        if (!files[i].isKnownAs(name)) continue;
        LoadedFile& last = files[files.count - 1];
        if (&files[i] != &last) files[i].assign(last);
        last.destroy();
        --files.count;
        return;
    }
}
void clearFiles(FileLibrary* library) { library->clear(); }
void destroyFiles(FileLibrary* library) {
    library->table = exe::vtable::LoadedFiles;                                   // 871480: from here on the base class forgets the objects (its kForget is a plain release, 871420)
    library->clear();
    resizeFiles(&library->files, 0);
    release(library->files.items.get());
}

x32::Rep rows[] = {
    {0x86FE20, "effect_library", "destroyKinds", GAME_MEMBER(destroyKinds)},
    {0x86FF50, "effect_library", "copyFile", GAME_MEMBER(copyFile)},
    {0x8700E0, "effect_library", "effectKind", GAME_MEMBER(effectKind)},
    {0x870370, "effect_library", "constructKinds", GAME_MEMBER(constructKinds)},
    {0x870400, "effect_library", "readEffectKind", GAME_MEMBER(readEffectKind)},
    {0x870AC0, "effect_library", "appendFile", GAME_MEMBER(appendFile)},
    {0x870B30, "effect_library", "resizeFiles", GAME_MEMBER(resizeFiles)},
    {0x870D00, "effect_library", "destroyEffectKind", GAME_MEMBER(destroyEffectKind)},
    {0x870DD0, "effect_library", "acquireFile", GAME_MEMBER(acquireFile)},
    {0x871310, "effect_library", "clearFiles", GAME_MEMBER(clearFiles)},
    {0x871480, "effect_library", "destroyFiles", GAME_MEMBER(destroyFiles)},
    {0x8714E0, "effect_library", "forgetFile", GAME_MEMBER(forgetFile)},
    {0x871750, "effect_library", "numberOfEffect", GAME_MEMBER(numberOfEffect)},
};
extern "C" const x32::Fn k3a_00870DD0 = GAME_MEMBER(acquireFile); extern "C" void k3_00870DD0(x32::Cpu& c) { k3a_00870DD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects

// A script asked for an effect and gets none: its name and the line of the script, once for each name (script_bindings.h, 8A9730)
extern "C" void x64_lua_where(void* state, char* out, unsigned size);
extern "C" void x64_effect_missing(const char* name, void* state) {
    static std::mutex lock;
    static std::set<std::string> told;
    const std::lock_guard<std::mutex> guard(lock);
    if (!told.insert(name).second) return;
    char where[120] = "?";
    x64_lua_where(state, where, sizeof where);
    x32::glog("effects: script %s asks for \"%s\": not loaded in this mission or no such name, no effect", where, name);
}
