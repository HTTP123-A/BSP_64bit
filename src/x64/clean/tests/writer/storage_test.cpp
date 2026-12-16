// storage_test.cpp - own/mission/storage*.cpp and files.cpp against the game, on a disk that exists only in memory.
#include "script_world.h"
#include "../../own/mission/storage.h"
#include <map>
#include <set>

namespace test {
namespace {
struct DiskFile { std::string content; u64 time; };
std::map<std::string, DiskFile> disk;
std::set<std::string> folders;
std::vector<std::string> opened;                                          // handle 0x100 + place
std::vector<std::string> search;
size_t searchAt;
u64 clockNow, room;
bool isFull;                                                              // writing fails

std::string pathAt(Cpu& c, int i) { return x32::gp<char>(argument(c, i)); }
std::string folderOf(const std::string& path) { return path.substr(0, path.rfind('\\')); }
void createFile(Cpu& c) {
    const std::string path = pathAt(c, 0);
    const bool isNew = argument(c, 4) == 2;
    if (isNew ? !folders.count(folderOf(path)) || isFull : !disk.count(path)) { leave(c, 7, ~0u); return; }
    if (isNew) disk[path] = {"", clockNow};
    opened.push_back(path);
    leave(c, 7, 0xFF + static_cast<u32>(opened.size()));
}
DiskFile& fileAt(Cpu& c) { return disk[opened[argument(c, 0) - 0x100]]; }
void fileSize(Cpu& c) { x32::m64(argument(c, 1)) = fileAt(c).content.size(); leave(c, 2, 1); }
void readFile(Cpu& c) {
    const std::string& text = fileAt(c).content;
    const bool isBad = text == "bad";
    if (!isBad) std::memcpy(x32::gp<char>(argument(c, 1)), text.data(), argument(c, 2));
    x32::m32(argument(c, 3)) = isBad ? 0 : argument(c, 2);
    leave(c, 5, !isBad);
}
void writeFile(Cpu& c) { fileAt(c).content.assign(x32::gp<char>(argument(c, 1)), argument(c, 2)); x32::m32(argument(c, 3)) = argument(c, 2); leave(c, 5, 1); }
void closeHandle(Cpu& c) { leave(c, 1, 1); }
void deleteFile(Cpu& c) { leave(c, 1, static_cast<u32>(disk.erase(pathAt(c, 0)))); }
void systemTime(Cpu& c) { x32::m64(argument(c, 0)) = ++clockNow; leave(c, 1); }
void toFileTime(Cpu& c) { x32::m64(argument(c, 1)) = x32::m64(argument(c, 0)); leave(c, 2, 1); }
void setFileTime(Cpu& c) { fileAt(c).time = x32::m64(argument(c, 3)); leave(c, 4, 1); }
void getFileTime(Cpu& c) { x32::m64(argument(c, 3)) = fileAt(c).time; leave(c, 4, 1); }
void createDirectory(Cpu& c) { folders.insert(pathAt(c, 0)); leave(c, 2, 1); }
void removeDirectory(Cpu& c) {
    const std::string path = pathAt(c, 0);
    bool isEmpty = true;
    for (const auto& [name, file] : disk) if (folderOf(name) == path) isEmpty = false;
    leave(c, 1, isEmpty && folders.erase(path));
}
void diskSpace(Cpu& c) { x32::m64(argument(c, 1)) = room; leave(c, 4, folders.count(pathAt(c, 0)) ? 1 : 0); }
void specialFolder(Cpu& c) { std::strcpy(x32::gp<char>(argument(c, 1)), "C:\\Docs"); leave(c, 4, 1); }
void nextFound(Cpu& c, u32 to, int arguments, u32 found) {
    if (searchAt == search.size()) { leave(c, arguments, found == 1 ? 0 : ~0u); return; }
    std::strcpy(x32::gp<char>(to) + 0x2C, search[searchAt++].c_str());
    leave(c, arguments, found);
}
void findFirst(Cpu& c) {
    const std::string parent = folderOf(pathAt(c, 0));
    search = {".", ".."};
    for (const std::string& folder : folders) if (folderOf(folder) == parent) search.push_back(folder.substr(parent.size() + 1));
    searchAt = 0;
    nextFound(c, argument(c, 1), 2, 0x50);
}
void findNext(Cpu& c) { nextFound(c, argument(c, 1), 2, 1); }

std::string showDisk() {
    std::string s;
    for (const std::string& folder : folders) s += folder + " ";
    for (const auto& [name, file] : disk) s += name.substr(name.find("save") + 4) + say(":%zu/%zx@%llu ", file.content.size(), std::hash<std::string>()(file.content) & 0xFFFFFF, static_cast<unsigned long long>(file.time));
    return s;
}
std::string show(const Storage& s, bool isRead = false) {
    std::string text = say("request %d result %d prompt %u%u%u%u%u answer %d failed %u can %u kinds %d %d ", s.request, s.result, s.hasPrompt, s.promptHasYes, s.promptHasNo, s.promptHasOk, s.isPromptShown, s.answer, s.hasFailed, s.canWrite, s.readKind, s.writeKind);
    for (const String* name : {&s.prompt, &s.readName, &s.writeName, &s.eraseName, &s.folder, &s.pattern}) text += describe(*name) + " ";
    text += say("state %d used %d blocks %d text %d ", s.writeState, s.blockUsed, s.blocks.size(), s.fileText.address != 0);
    if (isRead && s.fileText) text += say("%u:%zx ", s.fileTextSize, std::hash<std::string_view>()({s.fileText.get(), s.fileTextSize}) & 0xFFFFFF);
    return text + notes() + showDisk();
}
std::string plainText(Random& r) {
    std::string s = r.chance(30) ? "Settings = {" : "x = {";
    for (int i = r.below(r.chance(30) ? 9000 : 60); i-- > 0;) s += say("%d, 'value %d',\n", r.below(999), r.below(9));
    return s + "}";
}
const char* playerName(Random& r) { static const char* const kNames[] = {"Nimitz", "Yamamoto", "0", "no player"}; return kNames[r.below(4)]; }
Storage* newStorage(Random& r) {
    auto* s = fresh<Storage>();
    call(0xBEB2C0, s);
    for (String* name : {&s->readName, &s->writeName, &s->eraseName}) name->assign(playerName(r));
    s->request = r.below(6); s->result = r.below(5) - 1 < 0 ? 0 : r.below(4); s->hasFailed = r.chance(10); s->readKind = r.below(3); s->writeKind = r.below(3);
    s->answer = r.chance(60); s->hasPrompt = r.below(2); s->isPromptShown = r.below(2);
    s->prompt.assign("before");
    return s;
}
void newDisk(Random& r) {
    openImports();
    const std::pair<u32, x32::Fn> imports[] = {
        {0xCE2260, createFile}, {0xCE2174, fileSize}, {0xCE2208, readFile}, {0xCE2290, writeFile}, {0xCE225C, closeHandle}, {0xCE2234, deleteFile}, {0xCE226C, systemTime}, {0xCE2138, toFileTime}, {0xCE213C, setFileTime},
        {0xCE2134, getFileTime}, {0xCE227C, createDirectory}, {0xCE2140, removeDirectory}, {0xCE2124, diskSpace}, {0xCE22F0, specialFolder}, {0xCE2128, findFirst}, {0xCE212C, findNext}, {0xCE2130, closeHandle}};
    for (auto [place, function] : imports) game::global<u32>(place) = hostFunction(function);
    disk.clear(); opened.clear();
    const std::string root = "C:\\Docs\\Battlestations-Pacific\\save";
    folders = {"C:\\Docs", "C:\\Docs\\Battlestations-Pacific", root};
    clockNow = 100;
    room = r.chance(70) ? 5000000000ull : r.below(2) ? 0xFFFFFu : 0x100000u;
    isFull = r.chance(12);
    for (const char* player : {"Nimitz", "Yamamoto", "0"}) if (r.chance(70)) {
        const std::string folder = root + "\\" + player;
        folders.insert(folder);
        if (r.chance(80)) disk[folder + "\\valid"] = {"", static_cast<u64>(1 + r.below(90))};
        for (const char* file : {"quick", "player", "game"}) if (r.chance(70)) disk[folder + "\\" + file] = {r.chance(15) ? "bad" : r.chance(15) ? "text" : plainText(r), 5};
    }
}
void closed(Cpu& c) { notes() += "close; "; leave(c, 0); }
void openScripts(Cpu& c) { notes() += say("open %u; ", argument(c, 0)); leave(c, 1); }
void runText(Cpu& c) { const std::string text(x32::gp<char>(argument(c, 0)), argument(c, 1)); notes() += say("run %zu %zx; ", text.size(), std::hash<std::string>()(text) & 0xFFFFFF); leave(c, 2, text.size() % 10 == 3); }

std::string keptText;
void keepText(Cpu& c) { keptText.assign(x32::gp<char>(argument(c, 0)), argument(c, 1)); leave(c, 2, 0); }

template <class Make> void onStorage(const char* name, u32 function, Make make) {
    compare(name, function, 80, [=](Run& run, Random& r) {
        newDisk(r);
        Storage* s = newStorage(r);
        notes().clear();
        return make(run, r, *s);
    });
}
// packs a text with the functions of the game
void pack(Storage& s, const std::string& text) {
    s.openBlock();
    for (size_t at = 0; at < text.size(); at += 20000) s.append(std::string_view(text).substr(at, 20000));
    s.finishFile();
}
// ---- the text of an archive
std::string sentText;
void fwriteStandIn(Cpu& c) { sentText += "F" + say("%X ", argument(c, 3)); sentText.append(x32::gp<char>(argument(c, 0)), argument(c, 1) * argument(c, 2)); leave(c, 0, argument(c, 2)); }
std::string joined() {                                                    // the number of calls does not matter
    const std::string mark = "F77 ";
    for (size_t at = sentText.find(mark, 1); at != std::string::npos; at = sentText.find(mark, at)) sentText.erase(at, mark.size());
    return sentText;
}
void numberOfReference(Cpu& c) { leave(c, 0, c.ecx & 0xFFF); }
void openArchive(Cpu& c) { notes() += say("open %u %s; ", argument(c, 0), argument(c, 0) ? "" : x32::gp<char>(argument(c, 1))); leave(c, 2); }
struct KindAndValue { u32 kind, value; };
KindAndValue someKey(Random& r) { return r.chance(60) ? KindAndValue{0, newText(someName(r))->characters.address ? newText("Mission 1")->characters.address : newText("x")->characters.address} : KindAndValue{1, static_cast<u32>(r.below(9) - 2)}; }
// every third one lies in the middle between two texts of six digits, some are all nines
float aNumber(Random& r) {
    const int kind = r.below(6);
    if (kind < 2) return static_cast<float>(2 * r.below(60000) - 59999) / 128;
    return kind == 2 ? (r.chance(50) ? 9.9999995f : -0.99999994f) : r.number(-900, 900);
}
KindAndValue someValue(Random& r) {
    const u32 kind = static_cast<u32>(r.below(11));
    if (kind == 0) return {0, newText(r.chance(50) ? "C:\\path \\\"quoted\" \\\\ end" : "US01")->characters.address};
    if (kind == 2) return {2, std::bit_cast<u32>(aNumber(r))};
    if (kind == 3) return {3, static_cast<u32>(r.below(2))};
    if (kind < 5 || kind > 8) return {kind, static_cast<u32>(r.next())};
    auto* numbers = fresh<float>(16);
    for (int i = 0; i < 16; ++i) numbers[i] = aNumber(r);
    return {kind, addressOf(numbers)};
}
void archives() {
    static const auto onWriter = [](const char* name, u32 function, auto make) {
        compare(name, function, 200, [=](Run& run, Random& r) {
            Storage* s = fresh<Storage>();
            fileWritten().clear();
            sentText.clear();
            game::global<u32>(::game::exe::var::mission::storage) = addressOf(s);
            game::global<u32>(0x109CEDC) = hostFunction(numberOfReference);
            game::global<u32>(0x109CEE0) = 0;
            game::global<u8>(0x109CEE4) = 0;
            auto* writer = fresh<s32>(4);
            writer[1] = r.below(4); writer[3] = 0x77;
            make(run, r, writer);
            return say("%d ", writer[1]) + fileWritten() + joined();
        });
    };
    standIn(0xBD49B0, appendToFile); standIn(0xBFB08B, fwriteStandIn);
    for (u32 function : {0xBD8C80u, 0xBD8D10u, 0xBD8DD0u}) onWriter("open", function, [=](Run& run, Random& r, s32* w) { const auto key = someKey(r); if (key.kind == 1 && !w[1]) w[1] = 1; run(function, w, {key.kind, key.value}); });
    for (u32 function : {0xBD6CC0u, 0xBD6D00u}) onWriter("close", function, [=](Run& run, Random&, s32* w) { ++w[1]; run(function, w); });
    for (u32 function : {0xBD8CD0u, 0xBD8D70u, 0xBD8DF0u}) onWriter("write", function, [=](Run& run, Random& r, s32* w) { const auto key = someKey(r), value = someValue(r); if (key.kind == 1 && !w[1]) w[1] = 1; run(function, w, {key.kind, key.value, value.kind, value.value}); });
    onWriter("writePlain", 0xBD6DB0, [](Run& run, Random& r, s32* w) { if (r.below(2)) w[3] = 0; run(0xBD6DB0, w, {newText("-- a comment\n")}); });
    for (u32 function : {0xBD4EB0u, 0xBD4F30u, 0xBD4FE0u, 0xBD5010u}) compare("openPart", function, 20, [=](Run& run, Random& r) {
        notes().clear();
        u32* table = fresh<u32>(8);
        table[1] = hostFunction(openArchive);
        u32* archive = fresh<u32>(1);
        *archive = addressOf(table);
        u32* part = fresh<u32>(3);
        const auto key = someKey(r);
        const bool isMember = function >= 0xBD4FE0;
        run(function, isMember ? archive : part, {isMember ? part : archive, key.kind, key.value});
        return say("%X %d %d %d ", part[0], *x32::gp<s32>(part[1]), part[2] == addressOf(archive), run.result == addressOf(part)) + notes();
    });
}
void storages() {
    resetGlobals = true;
    standIn(::game::exe::fn::mission::closeScripts, closed); standIn(::game::exe::fn::mission::openScripts, openScripts); standIn(::game::exe::fn::mission::runText, runText);
    compare("construct", 0xBEB2C0, 10, [](Run& run, Random& r) { newDisk(r); folders = {"C:\\Docs"}; auto* s = fresh<Storage>(); run(0xBEB2C0, s); return say("%X %d ", s->table, run.result == addressOf(s)) + show(*s); });
    for (auto [name, function] : {std::pair{"checkAgain", 0xBD3450u}, {"endRequest", 0xBD3590u}, {"openBlock", 0xBD34C0u}, {"runFile", 0xBD3470u}, {"erasePlayer", 0xBD3530u}})
        onStorage(name, function, [=](Run& run, Random& r, Storage& s) {
            if (function == 0xBD3470) { const std::string text = plainText(r); setRef(s.fileText, static_cast<char*>(std::memcpy(allocate(static_cast<u32>(text.size())), text.data(), text.size()))); s.fileTextSize = static_cast<u32>(text.size()); }
            run(function, &s);
            return show(s, true);
        });
    for (auto [name, function] : {std::pair{"isIdle", 0x6AD120u}, {"hasNewPrompt", 0x6AD150u}, {"never", 0xBEAA60u}, {"always", 0xBEAA70u}, {"hasRoom", 0xBEB810u}})
        onStorage(name, function, [=](Run& run, Random&, Storage& s) { run(function, &s); return say("%u ", run.result & 0xFF) + show(s); });
    onStorage("setAnswer", 0xBD3550, [](Run& run, Random& r, Storage& s) { run(0xBD3550, &s, {r.below(5)}); return show(s); });
    onStorage("requestRead", 0xBD3D70, [](Run& run, Random& r, Storage& s) { run(0xBD3D70, &s, {newText(playerName(r)), r.below(3)}); return show(s); });
    onStorage("requestWrite", 0xBD3E10, [](Run& run, Random& r, Storage& s) { run(0xBD3E10, &s, {newText(playerName(r)), r.below(3)}); return show(s); });
    onStorage("requestWriteAll", 0xBD3DC0, [](Run& run, Random& r, Storage& s) { run(0xBD3DC0, &s, {newText(playerName(r))}); return show(s); });
    onStorage("ask", 0xBD4140, [](Run& run, Random& r, Storage& s) { run(0xBD4140, &s, {newText("globals.saving_pc"), r.below(2), r.below(2), r.below(2)}); return show(s); });
    onStorage("copyPrompt", 0xBD41A0, [](Run& run, Random& r, Storage& s) {
        String* text = r.chance(20) ? &s.prompt : newText("old");
        u8* flags = fresh<u8>(3);
        s.promptHasYes = r.below(2); s.promptHasNo = r.below(2); s.promptHasOk = r.below(2);
        run(0xBD41A0, &s, {text, flags, flags + 1, flags + 2});
        return describe(*text) + say("%u%u%u ", flags[0], flags[1], flags[2]) + show(s);
    });
    onStorage("a file of packed blocks, written", 0xBD4A70, [](Run& run, Random& r, Storage& s) {
        run(0xBD34C0, &s);
        for (int i = r.below(12); i-- > 0;) { std::string part; while (part.size() < static_cast<size_t>(r.below(60000))) part += say("[%d] = %d,\n", i, r.below(99)); run(0xBD49B0, &s, {newText(part.c_str())}); }
        if (r.chance(20)) run(0xBD48F0, &s);
        run(0xBD4A70, &s);
        s.writeName.assign("Nimitz");
        folders.insert(std::string(s.folder.view()) + "\\Nimitz");
        run(0xBD37B0, &s);
        if (s.hasFailed) run(0xBD3500, &s);
        return show(s);
    });
    onStorage("a file of packed blocks, written and read", 0xBD3EC0, [](Run& run, Random& r, Storage& s) {
        std::string text = plainText(r);
        pack(s, text);
        const std::string folder = std::string(s.folder.view()) + "\\Nimitz";
        s.readName.assign("Nimitz"); s.readKind = 1;
        std::string packed(reinterpret_cast<char*>(s.block.get()), static_cast<size_t>(s.blockUsed));
        if (r.chance(15)) packed[packed.size() / 2] ^= 0x55;              // damaged
        if (r.chance(5)) packed = packed.substr(0, 3);
        disk[folder + "\\player"] = {packed, 4};
        run(0xBD3EC0, &s);
        return show(s, true);
    });
    onStorage("readNow", 0xBD4380, [](Run& run, Random& r, Storage& s) { run(0xBD4380, &s, {newText(playerName(r)), r.below(3)}); return show(s, true); });
    onStorage("listPlayers", 0xBEBD90, [](Run& run, Random&, Storage& s) {
        auto* names = fresh<Vector<String>>();
        run(0xBEBD90, &s, {names});
        std::string text;
        for (const String& name : *names) text += describe(name);
        return text + show(s);
    });
    onStorage("newestPlayer", 0xBEB630, [](Run& run, Random&, Storage& s) { String* name = newText("raw"); run(0xBEB630, &s, {name}); return describe(*name) + show(s); });
    for (auto [name, function] : {std::pair{"isPlayer", 0xBEB1C0u}, {"canAdd", 0xBEB190u}}) onStorage(name, function, [=](Run& run, Random& r, Storage& s) { run(function, &s, {newText(playerName(r))}); return say("%u ", run.result & 0xFF) + show(s); });
    onStorage("hasStoredFile", 0xBEB1E0, [](Run& run, Random& r, Storage& s) { run(0xBEB1E0, &s, {newText(playerName(r)), r.below(3)}); return say("%u ", run.result & 0xFF) + show(s); });
    for (auto [name, function] : {std::pair{"makeFolder", 0xBEAB50u}, {"Storage::erasePlayer", 0xBEAD60u}, {"clearValid", 0xBEAF00u}, {"setValid", 0xBEAF70u}}) onStorage(name, function, [=](Run& run, Random& r, Storage& s) { run(function, &s, {newText(playerName(r))}); return show(s); });
    onStorage("eraseFile", 0xBEAE60, [](Run& run, Random& r, Storage& s) { run(0xBEAE60, &s, {newText(playerName(r)), r.below(3)}); return show(s); });
    onStorage("readFile", 0xBEABA0, [](Run& run, Random& r, Storage& s) {
        u32* out = fresh<u32>(2);
        run(0xBEABA0, &s, {newText(playerName(r)), r.below(3), out, out + 1});
        return (out[0] ? say("%u %s ", out[1], std::string(x32::gp<char>(out[0]), out[1]).substr(0, 60).c_str()) : "nothing ") + show(s);
    });
    onStorage("writeFile", 0xBEACB0, [](Run& run, Random& r, Storage& s) { const String* text = newText(plainText(r).c_str()); run(0xBEACB0, &s, {newText(playerName(r)), r.below(3), text->characters.address, text->length}); return show(s); });
    onStorage("exists", 0xBEB040, [](Run& run, Random& r, Storage& s) { run(0xBEB040, &s, {newText(playerName(r)), newText("player")->characters.address}); return say("%u ", run.result & 0xFF) + show(s); });
    onStorage("timeOf", 0xBEB0C0, [](Run& run, Random& r, Storage& s) { u32* out = fresh<u32>(2); run(0xBEB0C0, &s, {out, newText(playerName(r)), newText("valid")->characters.address}); return say("%u %u %d ", out[0], out[1], run.result == addressOf(out)) + show(s); });
    onStorage("destruct", 0xBEB220, [](Run& run, Random&, Storage& s) { run(0xBEB220, &s); return say("%X", s.table); });
    onStorage("destructAndDelete", 0xBEB610, [](Run& run, Random&, Storage& s) { run(0xBEB610, &s, {0}); return say("%X", s.table); });
    onStorage("one step", 0xBEB9B0, [](Run& run, Random& r, Storage& s) {
        if (s.request == Storage::kWriteAll || s.request == Storage::kWriteOne) { pack(s, plainText(r)); s.blockUsed = 0; s.openBlock(); s.append("text"); }
        run(0xBEB9B0, &s);
        return show(s, true);
    });
    // a whole request, all steps
    onStorage("all steps of a request", 0xBEB9B0, [](Run& run, Random& r, Storage& s) {
        std::string text;
        s.result = 0;
        s.hasFailed = 0;
        for (int i = 0; i < 8 && s.request != Storage::kNoRequest; ++i) {
            run(0xBEB9B0, &s);
            if (s.result == Storage::kWaitsForText && s.request) run(0xBD49B0, &s, {newText(plainText(r).substr(0, 50000).c_str())});
            text += show(s, true) + "\n";
        }
        return text;
    });
    archives();
    // copies of real files: the bytes on the disk are read, unpacked, packed and written again
    standIn(::game::exe::fn::mission::runText, keepText);
    for (const std::string& name : realSaves("", "")) {
        const std::string raw = realSave(name.c_str()), plain = realSave((name + ".lua").c_str());
        const s32 kind = name.find("quick") != name.npos ? 0 : 1;
        std::printf("%s, %zu bytes\n", name.c_str(), raw.size());
        compare("a real file, read and written", 0xBD3EC0, 6, [=](Run& run, Random& r) {
            newDisk(r);
            isFull = false;
            Storage& s = *newStorage(r);
            s.hasFailed = 0;
            notes().clear();
            const std::string folder = std::string(s.folder.view()) + "\\Nimitz", path = folder + (kind == 0 ? "\\quick" : "\\player");
            folders.insert(folder);
            disk[path] = {raw, 4};
            s.readName.assign("Nimitz"); s.readKind = kind;
            keptText.clear();
            run(0xBD3EC0, &s);
            const std::string text = keptText;
            disk[path] = {"", 4};
            run(0xBD34C0, &s);
            for (size_t at = 0; at < text.size();) { const std::string part = text.substr(at, static_cast<size_t>(1 + r.below(r.below(2) ? 60 : 30000))); run(0xBD49B0, &s, {newText(part.c_str())}); at += part.size(); }
            run(0xBD4A70, &s);
            s.writeName.assign("Nimitz"); s.writeKind = kind;
            run(0xBD37B0, &s);
            const std::string& written = disk[path].content;
            return say("text %s, %zu; bytes %s, %zu; failed %u ", text == plain ? "right" : "WRONG", text.size(), written == raw ? "the same" : "CHANGED", written.size(), s.hasFailed) + show(s);
        });
    }
    standIn(::game::exe::fn::mission::runText, runText);
    resetGlobals = false;
}
Group group("storages", storages);
}  // namespace
}  // namespace test
