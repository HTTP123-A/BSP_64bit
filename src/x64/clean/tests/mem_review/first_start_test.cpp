// first_start_test.cpp - review5 item 1: the start of the game (8D8190, the generated row that is on) with no options.txt, with one of 0 bytes, and with the
// ones the launchers write (boot/options_start.h; tools/linux_pkg/bsp.sh writes the same words). What each leaves in the settings, and what is written.
// menu 25.12: a Resolution that is no size of the monitor (own/mission/stored_size.h).
#include "guest_test.h"
#include <sstream>
#include "../../own/shared/strings.cpp"
#include "../../own/generated_save/xsave8d64a0y_01.cpp"
#include "../../../boot/options_start.h"
namespace fn = ::game::exe::fn; namespace t = ::game::exe::var::text; namespace mis = ::game::exe::var::mission;
struct Screen { std::vector<u32> sizes; u32 width, height; bool read; };
static const Screen kUsual{{640, 480, 1280, 720, 1920, 1080}, 1920, 1080, true}; static Screen screen_ = kUsual;   // the list of the game, the desktop, are the sizes the monitor's
static u32 settings; static std::string content, language; static bool isThere; static std::vector<std::string> words; static size_t at; static int written; static u32 deleted, desktopAsked;
static const char* word_() { return at < words.size() ? words[at].c_str() : ""; }
static void on(u32 f, u32 pops, std::function<void(Cpu&)> does) { stub(f, [=](Cpu& c) { does(c); c.esp += pops; }); }
static int number() { return *word_() ? atoi(words[at++].c_str()) : 0; }
static void start(const char* text_, u32 ceiling = 2, u32 samples = 4) {                                // text_ 0: no file
    for (const auto& x : std::initializer_list<std::pair<u32, const char*>>{{t::Antialias_D15EDC, "Antialias"}, {t::Clouds_D15ED4, "Clouds"}, {t::Firewall_D15E7C, "Firewall"}, {t::Foliage_D15ECC, "Foliage"}, {t::Fullscreen_D15F10, "Fullscreen"}, {t::HardwareReported_D15C80, "HardwareReported"}, {t::HiResShadow, "HiResShadow"}, {t::Language, "Language"}, {t::NoLOD, "NoLOD"}, {t::ObjectDetail_D15E98, "ObjectDetail"}, {t::Options_unknown_token_s, "Options_unknown_token_s"}, {t::Reflection_D15EB8, "Reflection"}, {t::Resolution, "Resolution"}, {t::ShaderModel_D15EE8, "ShaderModel"}, {t::Shadow_D15EC4, "Shadow"}, {t::SoundEnabled_D15E88, "SoundEnabled"}, {t::TextureDetail_D15EA8, "TextureDetail"}, {t::VSync, "VSync"}}) setText(x.first, x.second);
    isThere = text_; content = text_ ? text_ : ""; std::istringstream s(content); words.clear(); at = 0; written = 0; language.clear(); deleted = desktopAsked = 0; for (std::string w; s >> w;) words.push_back(w);
    settings = block(0xD0); word(settings + 0x14) = 640; word(settings + 0x18) = 480; *x32::gp<u8>(settings + 0x1E) = 1; word(settings + 0x54) = word(settings + 0x68) = 2; *x32::gp<u8>(settings + 0x60) = 1;     // the constructor, 8D7710
    for (const u32 yes : {0x6C, 0x74, 0x84, 0x86}) *x32::gp<u8>(settings + yes) = 1; word(settings + 0x88) = 1; word(settings + 0x90) = 1;
    const u32 renderer = block(4), table = block(0x200), card = block(0x40); word(mis::renderer) = renderer; word(renderer) = table; word(table + 65 * 4) = 0x300; word(card + 0x28) = 0x300; stub(0x300, [card](Cpu& c) { answer(c, card); });
    x32::video::g_monitorRead = screen_.read; const u32 sizes = block(u32(4 * screen_.sizes.size() + 4)), many = u32(screen_.sizes.size() / 2); std::memcpy(chars(sizes), screen_.sizes.data(), 4 * screen_.sizes.size()); word(mis::screenSizes) = 0; word(::game::exe::var::data::data_F88960) = 0;
    on(fn::other::BSP_NativeIntPairVector_Assign, 4, [sizes, many](Cpu&) { word(mis::screenSizes) = sizes; word(::game::exe::var::data::data_F88960) = many; });
    const u32 counts = block(4 * samples); for (u32 i = 0; i < samples; ++i) word(counts + 4 * i) = i ? 1u << i : 0;                                      // B295C0: 0 is always the first
    on(fn::other::BSP_NativeIntVector_Assign, 4, [=](Cpu&) { word(mis::antialiasList) = counts; word(::game::exe::var::data::data_F8896C) = samples; });
    on(fn::mission::highestShaderModel, 0, [ceiling](Cpu& c) { answer(c, ceiling); }); on(fn::render::BSP_D3D9Renderer_SelectShaderModelNoOp, 4, [](Cpu&) {}); on(fn::mission::listAntialias, 4, [](Cpu&) {});
    for (const u32 f : {u32(fn::render::BSP_D3D9Renderer_GetResolutionVector), u32(fn::render::BSP_D3D9Renderer_GetAntialiasVector), u32(fn::other::BSP_GameSettings_BuildLanguageTable), u32(fn::text::destroyTokenizer)}) on(f, 0, [](Cpu&) {});
    on(fn::mission::optionsPath, 4, [](Cpu& c) { word(arg(c, 0)) = 0; word(arg(c, 0) + 4) = 0; answer(c, arg(c, 0)); }); on(fn::mission::writeOptionsText, 0, [](Cpu&) { ++written; });
    word(mis::desktop) = 0x310; on(0x310, 0, [](Cpu& c) { answer(c, 0x55); }); word(mis::importGetWindowRect) = 0x311; on(0x311, 8, [](Cpu& c) { ++desktopAsked; const u32 r[] = {100, 0, 100 + screen_.width, screen_.height}; std::memcpy(chars(arg(c, 1)), r, 16); });
    word(mis::importRegOpenKeyExA) = 0x312; on(0x312, 20, [](Cpu& c) { answer(c, 2); }); stub(fn::planes::complain, [](Cpu&) {});
    on(fn::settings::selectLanguage, 4, [](Cpu& c) { language = chars(arg(c, 0)); });
    stub(fn::mission::openFile, [](Cpu& c) { answer(c, isThere ? 0x77 : 0); }); stub(fn::mission::seekFile, [](Cpu&) {}); stub(fn::mission::placeInFile, [](Cpu& c) { answer(c, u32(content.size())); }); stub(fn::mission::closeFile, [](Cpu&) {});
    on(fn::other::BSP_MemoryBacking_Construct, 4, [](Cpu& c) { const u32 v = block(8); word(v) = 0x320; word(c.ecx) = v; word(c.ecx + 4) = 1; word(c.ecx + 8) = take(arg(c, 0)); word(c.ecx + 12) = arg(c, 0); answer(c, c.ecx); });
    on(0x320, 4, [](Cpu&) { ++deleted; }); on(fn::files::BSP_MemoryStream_CreateFromBacking, 0, [](Cpu& c) { ++word(c.ecx + 4); const u32 o = block(8), v = block(8); word(v) = 0x320; word(o) = v; word(o + 4) = 1; answer(c, o); });
    stub(fn::mission::readFromFile, [](Cpu& c) { std::memcpy(chars(arg(c, 0)), content.data(), content.size()); answer(c, u32(content.size())); }); word(::game::exe::var::imports::interlockedDecrement) = 0x321; on(0x321, 4, [](Cpu& c) { answer(c, --word(arg(c, 0))); });
    on(fn::files::BSP_SceneTokenizer_ConstructFromStream, 8, [](Cpu&) {}); on(fn::text::takeWord, 0, [](Cpu&) { ++at; });
    on(fn::text::peekWord, 0, [](Cpu& c) { setText(c.ecx + 5, word_()); *x32::gp<u8>(c.ecx + 0x80A) = at >= words.size(); answer(c, c.ecx + 5); });
    stub(fn::cString::compareInsensitive, [](Cpu& c) { answer(c, u32(strcasecmp(chars(c.ecx), chars(c.edx)))); });
    on(fn::text::acceptWord, 4, [](Cpu& c) { const bool y = !strcasecmp(word_(), chars(arg(c, 0))); at += y; answer(c, y); });
    on(fn::text::readInteger, 4, [](Cpu& c) { answer(c, u32(number())); }); on(fn::text::readBool, 4, [](Cpu& c) { answer(c, number() != 0); }); on(fn::text::readText, 4, [](Cpu& c) { answer(c, guest_test::text(at < words.size() ? words[at++].c_str() : "")); });
    on(fn::other::BSP_IntPairVector_FindFirst, 4, [](Cpu& c) { const u32 p = arg(c, 0); u32 r = u32(-1); for (u32 i = 0; i < word(::game::exe::var::data::data_F88960); ++i) if (word(word(mis::screenSizes) + 8 * i) == word(p) && word(word(mis::screenSizes) + 8 * i + 4) == word(p + 4)) r = i; answer(c, r); });
    game::call(fn::other::BSP_GameSettings_Load, settings);
}
static u32 wide() { return word(settings + 0x14); } static u32 high() { return word(settings + 0x18); } static bool full() { return *x32::gp<u8>(settings + 0x1E); } static u32 samples() { return word(settings + 0x58); }

TEST("no options.txt: the size of the desktop, full screen, and the file is written") {
    start(nullptr); CHECK(wide() == 1920 && high() == 1080 && full()); CHECK(word(settings + 0x78) == 2); CHECK(written == 1 && desktopAsked == 1); CHECK(samples() == 0); CHECK(word(settings + 0x88) == 2);
}
TEST("options.txt of 0 bytes is no first start for the game: the monitor's size, nothing is written (so the launchers make the file anew)") {
    start(""); CHECK(wide() == 1920 && high() == 1080 && full()); CHECK(written == 0 && desktopAsked == 1); CHECK(samples() == 0); CHECK(deleted == 1);
}
TEST("the options.txt a new player gets from the launcher") {
    start(bsp::options_start::text("", 1920, 1080, false).c_str()); CHECK(wide() == 1920 && high() == 1080 && full()); CHECK(samples() == 8); CHECK(word(settings + 0x5C) == 3); CHECK(word(settings + 0x54) == 2 && word(settings + 0x68) == 2); CHECK(language.empty());
    start("Resolution 5120 1440 Fullscreen 1 Antialias 8", 2, 1); CHECK(wide() == 1920 && high() == 1080);    // a size the card does not list; a card without samples: the only entry of the list
    CHECK(word(settings + 0x5C) == 0 && samples() == 0);
}
static const std::vector<u32> k4k{800, 600, 1280, 720, 1920, 1080, 2560, 1440, 3840, 2160};
struct Stored { const char* what; Screen on; const char* text; u32 width, height, place; };
static bool holds(const Stored& c) {
    screen_ = c.on; start(c.text); screen_ = kUsual; const bool ok = wide() == c.width && high() == c.height && (c.place == ~0u || word(settings + 0x78) == c.place);
    if (!ok) std::printf("    %s: %u x %u, place %u; wanted %u x %u, place %d\n", c.what, wide(), high(), word(settings + 0x78), c.width, c.height, int(c.place));
    return ok;
}
TEST("a stored size that is no size of this monitor becomes the monitor's own, never 640 x 480") {
    for (const Stored& c : std::initializer_list<Stored>{
        {"4K stored, a 1080p monitor", {{800, 600, 1280, 720, 1920, 1080}, 1920, 1080, true}, "Fullscreen 1 Resolution 3840 2160", 1920, 1080, 2},
        {"1080p stored, an upright monitor", {{800, 600, 1024, 768, 1200, 1920}, 1200, 1920, true}, "Fullscreen 1 Resolution 1920 1080", 1200, 1920, 2},
        {"1080p stored, a small monitor", {{800, 600, 1024, 768}, 1024, 768, true}, "Fullscreen 1 Resolution 1920 1080", 1024, 768, 1},
        {"a size that fits and is not offered, full screen", {k4k, 3840, 2160, true}, "Fullscreen 1 Resolution 3440 1440", 3840, 2160, 4},
        {"no number", {k4k, 3840, 2160, true}, "Fullscreen 1 Resolution", 3840, 2160, 4}, {"half a size", {k4k, 3840, 2160, true}, "Fullscreen 1 Resolution 1920", 3840, 2160, 4},
        {"0 x 0", {k4k, 3840, 2160, true}, "Fullscreen 1 Resolution 0 0", 3840, 2160, 4}, {"below 0", {k4k, 3840, 2160, true}, "Fullscreen 1 Resolution -1920 -1080", 3840, 2160, 4},
        {"a desktop larger than every mode (scaled)", {k4k, 5120, 2880, true}, "Fullscreen 1 Resolution 5120 2880", 3840, 2160, 4},
        {"a desktop no mode fits in", {{1280, 720}, 1024, 600, true}, "Fullscreen 1 Resolution 1920 1080", 1024, 600, ~0u}}) CHECK(holds(c));
}
TEST("a size the monitor has stays, full screen or window") {
    for (const Stored& c : std::initializer_list<Stored>{{"own", {k4k, 3840, 2160, true}, "Fullscreen 1 Resolution 3840 2160", 3840, 2160, 4}, {"smaller", {k4k, 3840, 2160, true}, "Fullscreen 1 Resolution 1280 720", 1280, 720, 1},
        {"window", {k4k, 3840, 2160, true}, "Fullscreen 0 Resolution 800 600", 800, 600, 0}, {"640 x 480 chosen", {{640, 480, 1920, 1080}, 1920, 1080, true}, "Fullscreen 0 Resolution 640 480", 640, 480, 0}}) CHECK(holds(c));
}
TEST("a window: a size that fits but is not offered becomes the greatest offered one inside it, whichever line comes first; too large: the monitor's") {
    for (const Stored& c : std::initializer_list<Stored>{{"1600 x 1000", {k4k, 3840, 2160, true}, "Fullscreen 0 Resolution 1600 1000", 1280, 720, 1}, {"Resolution first", {k4k, 3840, 2160, true}, "Resolution 1600 1000 Fullscreen 0", 1280, 720, 1},
        {"below every size", {k4k, 3840, 2160, true}, "Fullscreen 0 Resolution 700 500", 3840, 2160, 4}, {"4K window on 1080p", {{800, 600, 1920, 1080}, 1920, 1080, true}, "Fullscreen 0 Resolution 3840 2160", 1920, 1080, 1}}) CHECK(holds(c));
}
TEST("the monitor does not say its sizes: the stored one stays; without one, the desktop's") {
    const Screen dark{k4k, 1280, 720, false};
    for (const Stored& c : std::initializer_list<Stored>{{"not offered", dark, "Fullscreen 1 Resolution 2560 1600", 2560, 1600, ~0u}, {"offered", dark, "Fullscreen 1 Resolution 3840 2160", 3840, 2160, 4}, {"broken", dark, "Fullscreen 1 Resolution x", 1280, 720, 1}}) CHECK(holds(c));
}
