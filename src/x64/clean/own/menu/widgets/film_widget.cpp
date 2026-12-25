// film_widget.cpp - a film on a page of the menu, with its subtitles. The decoder: own/generated_menu (MovieDecoder). Drawing, the texts of one moment and the file of the subtitles are still machine text (GuiMovie_...).
#include "own/shared/containers.h"
#include "widget_parts.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
struct Subtitle { String text; float from, to; u8 unknown10, unknown11, gap12[2]; };                                        // ? two yes or no from the file
static_assert(sizeof(Subtitle) == 0x14);
struct ExtraTitle { String text; float unknown08[4]; Ref<Widget> widget; u8 unknown1C, gap1D[3]; float unknown20; };        // a text at a place of its own
AT_OFFSET(ExtraTitle, widget, 0x18); static_assert(sizeof(ExtraTitle) == 0x24);
}  // namespace menu
template <> struct game::Element<menu::Subtitle> { static void end(menu::Subtitle& item) { item.text.destroy(); } };
template <> struct game::Element<menu::ExtraTitle> { static void end(menu::ExtraTitle& item) { item.text.destroy(); } };

namespace menu {
namespace {
constexpr char kModule[] = "menu_film_widget";
struct Decoder { u32 table; Ref<void> window; };                          // the picture is drawn for this window
enum DecoderFunction { kOpen = 3, kStop = 4, kSetRunning = 7, kHasEnded = 8, kSetRepeats = 10, kNextFrame = 11, kFirstFrame = 13 };
struct FilmWidget : Widget {
    u32 unknownEC;
    Ref<Decoder> decoder;
    u8 fillsPicture, gapF5[3];
    Ref<void> onEnd;                                                      // called with the widget when the film is over or cannot be shown
    String file;
    u8 hasSubtitles, repeats, gap106[2];
    Ref<Widget> subtitleText;
    Vector<Subtitle> subtitles;
    u32 unknown11C;                                                       // ? number of the subtitle that is shown
    Vector<ExtraTitle> extraTitles;
};
AT_OFFSET(FilmWidget, decoder, 0xF0); AT_OFFSET(FilmWidget, onEnd, 0xF8); AT_OFFSET(FilmWidget, file, 0xFC); AT_OFFSET(FilmWidget, hasSubtitles, 0x104); AT_OFFSET(FilmWidget, subtitles, 0x10C); AT_OFFSET(FilmWidget, extraTitles, 0x120); static_assert(sizeof(FilmWidget) == 0x130);
void tellEnd(FilmWidget* w) { call(w->onEnd.address, w); }

FilmWidget* construct(FilmWidget* w) {
    call(exe::fn::menu::constructWidget, w, {kFilm});
    w->table = exe::var::rdata::guiMovieVtable;
    w->unknownEC = w->decoder.address = w->onEnd.address = 0;
    w->file.construct();
    w->hasSubtitles = w->repeats = 0;
    w->subtitleText.address = 0;
    w->subtitles.construct();
    w->extraTitles.construct();
    return w;
}

// ---- the layout file
bool readFilm(FilmWidget* w, void* reader) {                              // -> the film fills the picture
    call(exe::fn::menu::readWidget, w, {reader});
    readProperty(reader, "MovieName", Property::at(kTextProperty, &w->file), {kTextProperty, exe::var::strings::empty});
    return w->fillsPicture = w->size.x == 1 && w->size.y == 1;
}
void writeFilm(const FilmWidget* w, void* writer) {
    call(exe::fn::menu::writeWidget, w, {writer});
    writeProperty(writer, "MovieName", {kTextProperty, w->file.characters ? w->file.characters.address : exe::var::strings::empty}, {kTextProperty, exe::var::strings::empty});
}

// ---- it runs
bool openFile(FilmWidget* w) { return callVirtual<bool>(w->decoder.get(), kOpen, {&w->file, 1, 0}); }
bool askForDisc() {                                                       // false: the player gives up
    constexpr s32 kRetryAndCancelWithError = 21, kCancel = 2;             // of Windows
    return call<s32>(global<u32>(exe::var::import::user32_MessageBoxA), 0, {0, exe::var::text::filmFileNotFound, exe::var::text::Error, kRetryAndCancelWithError}) != kCancel;
}
void start(FilmWidget* w) {
    constexpr s32 kMakeDecoder = 30;
    if (w->file.isEmpty()) return;
    if (!w->decoder) callVirtual(w, kMakeDecoder);
    call(exe::fn::hud::BSP_GuiMovie_LoadSubtitles, w, {&w->file});
    while (!openFile(w))
        if (!askForDisc()) {
            if (w->onEnd) tellEnd(w);
            return;
        }
    call(exe::fn::other::BSP_MovieDecoder_SetVolumeImmediate, w->decoder, {1.0f});
    callVirtual(w->decoder.get(), kSetRepeats, {w->repeats});
    callVirtual(w->decoder.get(), kFirstFrame);
    call(exe::fn::render::BSP_GuiMovie_BindVideoTextures, w);
    callVirtual(w->decoder.get(), kSetRunning, {1});
}
void update(FilmWidget* w, float seconds) {
    call(exe::fn::menu::updateWidget, w, {seconds});
    call(exe::fn::render::BSP_GuiMovie_BindVideoTextures, w);
    callVirtual(w->decoder.get(), kNextFrame);
    if (!w->decoder->window) return;
    if (!callVirtual<bool>(w->decoder.get(), kHasEnded)) {
        call(exe::fn::hud::BSP_GuiMovie_UpdateSubtitles, w);
        return;
    }
    if (!w->onEnd) return;
    callVirtual(w->decoder.get(), kStop);
    tellEnd(w);
}

// ---- the subtitles
void clearSubtitles(FilmWidget* w) {
    w->hasSubtitles = 0;
    if (w->subtitleText) call(exe::fn::widget::setText, w->subtitleText, {Text(""), 0});
    w->subtitleText.address = 0;
    w->subtitles.clear();
    for (s32 i = 0; i < w->extraTitles.size(); ++i) deleteWidget(w->extraTitles[i].widget);
    w->extraTitles.clear();
}
template <class T> void resize(Vector<T>* titles, s32 count, T sample, u32 insertCopies) {                                  // new ones are copies of the sample, which is given away
    const s32 before = titles->size();
    if (static_cast<u32>(before) < static_cast<u32>(count)) call(insertCopies, titles, {titles, titles->last, count - before, &sample});
    else {
        for (s32 i = count; i < before; ++i) game::Element<T>::end((*titles)[i]);
        if (titles->first) setRef(titles->last, titles->first.get() + count);
    }
    sample.text.destroy();
}
void resizeSubtitles(Vector<Subtitle>* titles, s32 count, String text, float from, float to, u32 yesOrNo) {
    resize(titles, count, Subtitle{text, from, to, static_cast<u8>(yesOrNo), static_cast<u8>(yesOrNo >> 8), {}}, exe::fn::menu::fn_AAF820);
}
void resizeExtraTitles(Vector<ExtraTitle>* titles, s32 count, String text, float a, float b, float c, float d, Widget* widget, u8 yesOrNo, float e) {
    ExtraTitle sample{text, {a, b, c, d}, {}, yesOrNo, {}, e};
    setRef(sample.widget, widget);
    resize(titles, count, sample, exe::fn::menu::fn_AAFB20);
}

x32::Rep rows[] = {
    MENU_ROW(::game::exe::fn::menu::GuiMovie_Construct, construct),
    MENU_ROW(::game::exe::fn::menu::GuiMovie_ReadProperties, readFilm),
    MENU_ROW(::game::exe::fn::menu::GuiMovie_DescribeProperties, writeFilm),
    MENU_ROW(::game::exe::fn::menu::GuiMovie_Update, update),
    MENU_ROW(::game::exe::fn::guiMovie::start, start),
    MENU_ROW(::game::exe::fn::guiMovie::clearSubtitles, clearSubtitles),
    MENU_ROW(::game::exe::fn::hud::BSP_GuiMovie_ResizeSubtitles, resizeSubtitles),
    MENU_ROW(::game::exe::fn::hud::BSP_GuiMovie_ResizeExtratitles, resizeExtraTitles),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00AB0EB0 = game::entryOf<x32::CC_THISCALL, &::menu::start>(); extern "C" void k3_00AB0EB0(x32::Cpu& c) { k3a_00AB0EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB00C0 = game::entryOf<x32::CC_THISCALL, &::menu::clearSubtitles>(); extern "C" void k3_00AB00C0(x32::Cpu& c) { k3a_00AB00C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB0220 = game::entryOf<x32::CC_THISCALL, &::menu::resizeSubtitles>(); extern "C" void k3_00AB0220(x32::Cpu& c) { k3a_00AB0220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB0350 = game::entryOf<x32::CC_THISCALL, &::menu::resizeExtraTitles>(); extern "C" void k3_00AB0350(x32::Cpu& c) { k3a_00AB0350(c); }   // K3 direct target
