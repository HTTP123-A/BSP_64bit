// settings_values.cpp - the settings of the player: defaults, the language of the game, the mode "as on the console"; and four rows of numbers that all shaders read.
#include "own/text/string_lists.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace settings {
using namespace ::game;
using ::menu::object;
namespace exe = ::game::exe;

struct Settings {                                                         // the named fields: as the options screen shows them
    u32 unknown00;
    s32 language;                                                         // place in the list of the languages
    u8 unknown08, hasSubtitles, gap0A[2];
    s32 unknown0C;
    u8 unknown10, gap11[0x2F];
    u8 hasNoRumble, swapsSticks, invertsCamera, invertsPlane, swapsMapSticks;
    u8 gap45[5], unknown4A, gap4B[0x31], unknown7C, gap7D[3];
    float unknown80;
    u8 gap84[0x2C], isXboxCompatible, gapB1, unknownB2, gapB3;
};
static_assert(offsetof(Settings, hasNoRumble) == 0x40 && offsetof(Settings, unknown80) == 0x80 && offsetof(Settings, isXboxCompatible) == 0xB0 && offsetof(Settings, unknownB2) == 0xB2);
struct Language { String name, unknown08, unknown10, fonts; };            // fonts: the folder with the letters, empty = the usual one
struct ScriptOwner { u32 unknown00; Ref<void> machine; };

namespace {
constexpr char kModule[] = "settings_settings_values";
constexpr s32 kFirstPlayer = 2;                                           // ? the kind of user whose own controls are taken over

const Array<Language>& languages() { return global<Array<Language>>(exe::var::mission::languages); }
u32 textOf(const String& s) { return s.characters ? s.characters.address : exe::var::mission::emptyLanguageText; }

void resetGame(Settings* s) {
    s->unknown08 = s->unknown10 = s->unknown4A = s->unknownB2 = s->unknown7C = 1;
    s->hasSubtitles = 0;
    s->unknown0C = 2;
    s->unknown80 = 0;
}
void resetControls(Settings* s) {
    s->invertsCamera = s->invertsPlane = s->hasNoRumble = 0;
    s->swapsSticks = s->swapsMapSticks = 1;
    void* const users = object<void>(exe::var::users);
    if (users && call<s32>(exe::fn::users::kindOf, users) == kFirstPlayer && call<bool>(exe::fn::users::hasSelectedUser, object<void>(exe::var::users)))
        call(exe::fn::settings::restoreUserControls, s);
}
void setXboxCompatible(Settings* s, u8 isOn) {                            // the scripts know it as X360COMP
    s->isXboxCompatible = global<u8>(exe::var::mission::isXboxCompatible) = isOn;
    const u32 game = owners::game<u32>();
    const auto* scripts = game ? global<Ref<ScriptOwner>>(game + 0x1A08).get() : nullptr;
    if (!scripts || !scripts->machine) return;
    call(exe::fn::script::runString, scripts->machine.get(), {isOn ? exe::var::script::xboxCompatibleTrue : exe::var::script::xboxCompatibleFalse, 0, 0, 2});
}

const Language* languageOf(const Settings* s) {                           // null: the number, which a saved file may have brought, stands for no language
    const Array<Language>& list = languages();
    return s->language >= 0 && s->language < list.count ? &list.items.get()[s->language] : nullptr;
}
u32 languageName(const Settings* s) {
    const Language* language = languageOf(s);
    return language ? textOf(language->name) : exe::var::mission::emptyLanguageText;
}
u32 languageFonts(const Settings* s) {
    const Language* language = languageOf(s);
    return !language || language->fonts.isEmpty() ? exe::var::strings::empty : textOf(language->fonts);
}
void selectLanguage(Settings* s, const char* name) {                      // an unknown one: the first
    const OwnedString wanted(name);
    const Array<Language>& list = languages();
    s->language = 0;
    for (s32 i = 0; i < list.count; ++i)
        if (sameName(wanted, list.items.get()[i].name)) {
            s->language = i;
            return;
        }
}

// ---- four numbers each; a copy of every row lies where the shaders' constants are written from
struct Row { float numbers[4]; };
struct ShaderParameters { u8 unknown000[0x3BC]; Row first, second; u8 unknown3DC[0x1F4]; Row third, fourth; float inverse; };   // ? inverse: 1 / the first number of the fourth row
static_assert(offsetof(ShaderParameters, third) == 0x5D0 && offsetof(ShaderParameters, inverse) == 0x5F0);

void publish(s32 index, const Row* row) { std::memcpy(static_cast<void*>(&global<Row>(exe::var::shaders::publishedParameters + 16 * static_cast<u32>(index))), row, sizeof *row); }
void set(s32 index, Row& row, Row to) {
    row = to;
    publish(index, &row);
}
void setFirst(ShaderParameters* p, float x, float y, float z, float w) { set(0, p->first, {{x / 1000, y, z, w}}); }
void setSecond(ShaderParameters* p, float x, float y) { set(1, p->second, {{x / 1000, y, 0, 1}}); }
void setThird(ShaderParameters* p, float x, float y, float z) { set(2, p->third, {{x, y, z, 1}}); }
void setFourth(ShaderParameters* p, float x, float y, float z) {
    p->inverse = 1 / x;
    set(3, p->fourth, {{x, y, z, 1}});
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::mission::resetGameSettings, resetGame),
    MENU_ROW(exe::fn::mission::resetControls, resetControls),
    MENU_ROW(exe::fn::mission::setXboxCompatible, setXboxCompatible),
    MENU_ROW(exe::fn::settings::languageName, languageName),
    MENU_ROW(exe::fn::settings::languageFonts, languageFonts),
    MENU_ROW(exe::fn::settings::selectLanguage, selectLanguage),
    MENU_ROW2(exe::fn::shaders::publishParameter, publish),
    MENU_ROW(exe::fn::ocean::look0, setFirst),
    MENU_ROW(exe::fn::ocean::look1, setSecond),
    MENU_ROW(exe::fn::ocean::look2, setThird),
    MENU_ROW(exe::fn::ocean::look3, setFourth),
};
const bool installed = install(rows);
}  // namespace
}  // namespace settings
extern "C" const x32::Fn k3a_008D41C0 = game::entryOf<x32::CC_THISCALL, &::settings::resetGame>(); extern "C" void k3_008D41C0(x32::Cpu& c) { k3a_008D41C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D4820 = game::entryOf<x32::CC_THISCALL, &::settings::resetControls>(); extern "C" void k3_008D4820(x32::Cpu& c) { k3a_008D4820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D44C0 = game::entryOf<x32::CC_THISCALL, &::settings::setXboxCompatible>(); extern "C" void k3_008D44C0(x32::Cpu& c) { k3a_008D44C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D4870 = game::entryOf<x32::CC_THISCALL, &::settings::languageName>(); extern "C" void k3_008D4870(x32::Cpu& c) { k3a_008D4870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D4890 = game::entryOf<x32::CC_THISCALL, &::settings::languageFonts>(); extern "C" void k3_008D4890(x32::Cpu& c) { k3a_008D4890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D56C0 = game::entryOf<x32::CC_THISCALL, &::settings::selectLanguage>(); extern "C" void k3_008D56C0(x32::Cpu& c) { k3a_008D56C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B40860 = game::entryOf<x32::CC_FASTCALL, &::settings::publish>(); extern "C" void k3_00B40860(x32::Cpu& c) { k3a_00B40860(c); }   // K3 direct target
