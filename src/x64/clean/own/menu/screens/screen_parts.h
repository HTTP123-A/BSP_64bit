// screen_parts.h - for the files of the single screens: loading a page of widgets, finding a widget in it by name, the numbers of the screens.
#pragma once
#include "own/shared/owners.h"
#include "../menu.h"

namespace menu {
// The names are Strings of the game: like there, one lives until the end of the statement it is used in.
struct PageFile {                                                         // PageFile("GUI_sub").widget: a page from its layout file
    OwnedString name;
    Widget* widget;
    explicit PageFile(const char* file) : name(file), widget(call<Widget*>(exe::fn::weaponGroups::loadPage, guiManager(), {&name, 1, 0})) {}
};
struct Child {                                                            // Child(in, "wave_Icon").widget: the first widget of that name below another one, null: none
    OwnedString name;
    Widget* widget;
    Child(const Widget* in, const char* called) : name(called), widget(call<Widget*>(exe::fn::widget::findChild, in, {&name, 1})) {}
    Child(const Ref<Widget>& in, const char* called) : Child(in.get(), called) {}
};
inline void setTextFrom(Widget* text, const String* source) { call(exe::fn::widget::setTextSource, text, {source, 1}); }

// functions of a screen's table that say nothing but a constant, do nothing, or name the page of the screen
template <s32 NUMBER> s32 screenNumber(const Screen*) { return NUMBER; }
inline bool opensItself(const Screen*) { return true; }                   // its owner switches it on and off, not the manager of the screens
inline void nothing(Screen*) {}
inline void nothingEachFrame(Screen*, float) {}
template <class SCREEN> void collectPage(SCREEN* s, WidgetList* pages) { addPage(pages, &s->page); }
}  // namespace menu
