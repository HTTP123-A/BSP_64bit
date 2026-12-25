// settings_load.cpp - options.txt, the part of the options that the game needs before there is a profile; and the units of measure of the data files.
#include "../shared/owners.h"
#include "languages.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "settings.h"
#include "settings_choices.h"
#include <string>

namespace mission {
namespace {
using Sizes = game::Array<ScreenSize>;
Sizes& screenSizes() { return game::global<Sizes>(exe::var::mission::screenSizes); }

template <class T> T& inRenderer(u32 at) { return *reinterpret_cast<T*>(static_cast<u8*>(owners::renderer<Ref<void>>().get()) + at); }
template <class T> void copyArray(game::Array<T>& to, const game::Array<T>& from) {
    to.resize(0);
    to.reserve(from.count);
    for (const T& item : from) to.append(item);
}
s32 placeOf(const Sizes& sizes, ScreenSize size) {
    for (s32 i = 0; i < sizes.count; ++i) if (sizes[i].width == size.width && sizes[i].height == size.height) return i;
    return -1;
}

std::string readText(const char* path) {
    enum { kFromStart, kFromEnd = 2 };
    const OwnedString name(path), mode("rt");
    const u32 file = call(exe::fn::mission::openFile, 0, {name.text(), mode.text()});
    if (!file) return {};
    call(exe::fn::mission::seekFile, 0, {file, 0, kFromEnd});
    const u32 size = call(exe::fn::mission::placeInFile, 0, {file});
    call(exe::fn::mission::seekFile, 0, {file, 0, kFromStart});
    void* data = game::allocate(size);
    const u32 done = call(exe::fn::mission::readFromFile, 0, {data, 1, size, file});
    call(exe::fn::mission::closeFile, 0, {file});
    const std::string text(static_cast<const char*>(data), done);
    game::release(data);
    return text;
}
// words between blanks; // and /* */ are comments
class Words {
public:
    explicit Words(std::string_view text) : text_(text) { next(); }
    bool isAtEnd() const { return word_.empty(); }
    const std::string& word() const { return word_; }
    std::string take() { std::string taken = word_; next(); return taken; }
    bool takeIf(const char* name) {
        if (game::compareNames(word_.c_str(), name) != 0) return false;
        next();
        return true;
    }
    s32 number() {                                                        // 0 when there is none: the word is then the next keyword
        s32 value = 0;
        if (std::sscanf(word_.c_str(), "%d", &value) != 1) return 0;
        next();
        return value;
    }
    bool yesNo() {                                                        // only 0 and 1
        s32 value = 0;
        if (std::sscanf(word_.c_str(), "%d", &value) != 1 || value < 0 || value > 1) return false;
        next();
        return value == 1;
    }
private:
    static constexpr std::string_view kBlanks = " \t\r\n";
    void next() {
        for (;;) {
            text_.remove_prefix(std::min(text_.find_first_not_of(kBlanks), text_.size()));
            const bool isLine = text_.starts_with("//"), isBlock = text_.starts_with("/*");
            if (!isLine && !isBlock) break;
            const size_t end = text_.find(isLine ? "\n" : "*/", 2);
            text_.remove_prefix(end == text_.npos ? text_.size() : end + (isLine ? 1 : 2));
        }
        if (text_.starts_with('"')) {
            const size_t end = std::min(text_.find('"', 1), text_.size());
            word_ = text_.substr(1, end - 1);
            text_.remove_prefix(std::min(end + 1, text_.size()));
        } else {
            word_ = text_.substr(0, text_.find_first_of(kBlanks));
            text_.remove_prefix(word_.size());
        }
    }
    std::string_view text_;
    std::string word_;
};
const char* languageOfInstaller() {                                       // nothing when the installer left no entry
    enum Import : u32 { kOpenKey = ::game::exe::var::mission::importRegOpenKeyExA, kQueryValue = ::game::exe::var::mission::importRegQueryValueExA, kCloseKey = ::game::exe::var::mission::closeKey };                                    // places in the import table of the game
    const auto ask = [](Import function, std::initializer_list<game::Word> arguments) { return call(game::global<u32>(function), 0, arguments); };
    constexpr u32 kLocalMachine = 0x80000002, kForReading = 0x20019, kNumberType = 4;
    const OwnedString path("SOFTWARE\\Eidos\\Battlestations Pacific"), name("language");
    u32 key = 0, type = 0, value = 0, size = sizeof value;
    if (ask(kOpenKey, {kLocalMachine, path.text(), 0, kForReading, &key}) != 0) return nullptr;
    const bool isFound = ask(kQueryValue, {key, name.text(), 0, &type, &value, &size}) == 0 && type == kNumberType;
    ask(kCloseKey, {key});
    if (!isFound) return nullptr;
    switch (value) {                                                      // numbers of Windows
    case 0x407: return "german";
    case 0x40A: return "spanish";
    case 0x40C: return "french";
    case 0x410: return "italian";
    default: return "english";
    }
}
ScreenSize desktopSize() {
    enum Import : u32 { kDesktop = ::game::exe::var::mission::desktop, kRectangle = ::game::exe::var::mission::importGetWindowRect };
    s32 rectangle[4] = {};                                                // left, top, right, bottom
    const u32 window = call(game::global<u32>(kDesktop), 0);
    call(game::global<u32>(kRectangle), 0, {window, &rectangle});
    return {rectangle[2] - rectangle[0], rectangle[3] - rectangle[1]};
}
}  // namespace

void Settings::choose(std::string_view name) {
    const std::string wanted(name);
    const game::Array<Language>& all = languages();
    language = 0;
    for (s32 i = all.count; i-- > 0;) if (game::compareNames(std::string(all[i].textFile.view()).c_str(), wanted.c_str()) == 0) language = i;
}
void Settings::loadFile(std::string_view text) {
    Words words(text);
    while (!words.isAtEnd()) {
        if (words.takeIf("Language")) choose(words.take());
        else if (words.takeIf("Fullscreen")) isFullscreen = words.number() != 0;
        else if (words.takeIf("HiResShadow")) hasSharpShadows = words.number() != 0;
        else if (words.takeIf("NoLOD")) keepsNearModels = words.number() != 0;
        else if (words.takeIf("Resolution")) {
            screen.width = words.number();
            screen.height = words.number();
            if (placeOf(screenSizes(), screen) < 0) screen = {640, 480};
            if (const s32 place = placeOf(screenSizes(), screen); place >= 0) screenPlace = place;
        }
        else if (words.takeIf("VSync")) waitsForScreen = words.yesNo();
        else if (words.takeIf("ShaderModel")) shaderModel = words.number();
        else if (words.takeIf("Antialias")) {
            antialiasPlace = 0;
            antialias = words.number();
        }
        else if (words.takeIf("Clouds")) hasClouds = words.yesNo();
        else if (words.takeIf("Foliage")) hasFoliage = words.yesNo();
        else if (words.takeIf("Shadow")) hasShadows = hasUnitShadows = words.yesNo();
        else if (words.takeIf("Reflection")) hasReflection = words.yesNo();
        else if (words.takeIf("TextureDetail")) textureDetail = words.number();
        else if (words.takeIf("ObjectDetail")) objectDetail = words.number();
        else if (words.takeIf("Firewall")) isBehindFirewall = words.yesNo();
        else if (words.takeIf("SoundEnabled") || words.takeIf("HardwareReported")) words.number();                              // not used: sound stays on
        else words.take();
    }
}
void Settings::load() {
    findLanguages();
    copyArray(screenSizes(), inRenderer<Sizes>(0x1C));
    const auto highestModel = [] { return call<s32>(exe::fn::mission::highestShaderModel, owners::renderer<Ref<void>>().get()); };
    shaderModel = highestModel();
    OwnedString path;
    call(exe::fn::mission::optionsPath, this, {&path});
    if (const std::string text = readText(path.text()); !text.empty()) loadFile(text);
    else {                                                                // the first start
        isFullscreen = 1;
        screen = desktopSize();
        if (const s32 place = placeOf(screenSizes(), screen); place >= 0) screenPlace = place;
        if (const char* name = languageOfInstaller()) choose(name);
        call(exe::fn::mission::writeOptionsText, this);
    }
    keepChoices(x32::u32(game::addressOf(this)));
    if (shaderModel < 1) shaderModel = highestModel();
    shaderModel = std::min(shaderModel, highestModel());
    leaveOutWhatTheCardCannot();

    constexpr u32 kFloatColors = 113, kPlainColors = 21;               // formats of Direct3D
    call(exe::fn::mission::listAntialias, owners::renderer<Ref<void>>().get(), {hasFloatColors ? kFloatColors : kPlainColors});
    auto& samples = game::global<game::Array<s32>>(exe::var::mission::antialiasList);
    copyArray(samples, inRenderer<game::Array<s32>>(0x28));
    for (s32 i = 0; i < samples.count; ++i) if (samples[i] == antialias) antialiasPlace = i;
    antialiasPlace = std::min(antialiasPlace, samples.count - 1);
    antialias = samples[antialiasPlace];
}
void Settings::leaveOutWhatTheCardCannot() {
    struct Card { u8 unknown00[0x28]; u32 pixelShader; };
    constexpr int kCardSlot = 65;
    constexpr u32 kPixelShader2 = 0x200;
    if (callVirtual<Card*>(owners::renderer<Ref<void>>().get(), kCardSlot)->pixelShader >= kPixelShader2) return;
    hasShadows = hasUnitShadows = 0;
    oldFilmEffect = 0;
}

namespace {
// ---- units of measure in the data files: 1 of the first = so many of the second
struct UnitPair { Ref<const char> from, to; float factor; u32 unknown0C; };
void listUnits() {
    struct Pair { const char *from, *to; float factor; };
    static constexpr Pair kPairs[] = {
        {"ounce", "g", 28.3f}, {"ounce", "kg", 0.0283f}, {"g", "kg", 0.001f}, {"t", "kg", 1000},
        {"m/s", "kmh", 3.6f}, {"m/s", "km/h", 3.6f}, {"mph", "m/s", 0.446944f}, {"nmph", "m/s", 0.51444f}, {"kts", "m/s", 0.51444f},
        {"feet", "m", 0.3048f}, {"mile", "m", 1609}, {"nmile", "m", 1852}, {"mm", "m", 0.001f}, {"m", "km", 0.001f},
        {"rpm", "1/sec", 60},                                             // sic: the files of the game are made for it
        {"KW", "W", 1000}, {"Hp", "W", 746.043f}, {"DEG", "RAD", 0.0174532924f},
        {"min", "s", 60}, {"min", "sec", 60}, {"h", "min", 60}, {"h", "s", 3600}, {"h", "sec", 3600},
    };
    s32& count = game::global<s32>(exe::var::mission::unitTableCount);
    for (const Pair& pair : kPairs) {
        UnitPair& entry = (&game::global<UnitPair>(exe::var::mission::unitPairs))[count++];
        setRef(entry.from, pair.from);
        setRef(entry.to, pair.to);
        entry.factor = pair.factor;
    }
}
// 8D4EA0, not copyArray: the old sizes are only counted away (a count below 0 is set to 0, no place is written), where the antialias copy
// (8D4DF0) empties with resize(0) (86A430), which zeroes the places from a count below 0 up to 0. Each size's place is taken before the
// room grows and read after it, as the exe does (8D4EE8)
Sizes* copySizes(Sizes* to, const Sizes* from) {
    if (to->capacity < 0) to->reserve(0);
    to->count = 0;
    to->reserve(from->count);
    for (s32 i = 0; i < from->count; ++i) {
        Ref<ScreenSize> item;
        item.address = from->items.address + static_cast<u32>(i) * static_cast<u32>(sizeof(ScreenSize));
        if (to->count == to->capacity) to->reserve(static_cast<s32>(2u * static_cast<u32>(to->capacity)));   // reserve: 1 at least
        if (ScreenSize* place = to->place(to->count)) *place = *item.get();
        ++to->count;
    }
    return to;
}
s32 findSize(const Sizes* sizes, const ScreenSize* size) { return placeOf(*sizes, *size); }

x32::Rep rows[] = {
    {0x8D8190, "mission_settings_load", "Settings::load", GAME_METHOD(&Settings::load)},
    {0x8D4EA0, "mission_settings_load", "copySizes", GAME_MEMBER(copySizes)},
    {0x8D46C0, "mission_settings_load", "findSize", GAME_MEMBER(findSize)},
    {0x8D9150, "mission_settings_load", "listUnits", GAME_CDECL(listUnits)},
};
extern "C" const x32::Fn k3a_008D4EA0 = GAME_MEMBER(copySizes); extern "C" void k3_008D4EA0(x32::Cpu& c) { k3a_008D4EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D46C0 = GAME_MEMBER(findSize); extern "C" void k3_008D46C0(x32::Cpu& c) { k3a_008D46C0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
