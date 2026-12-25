// fonts.cpp - the list of the loaded fonts.
#include "own/text/string_lists.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace text {
struct Font { u32 unknown0[3]; String name; };
struct Fonts { u32 table; List<Ref<Font>> list; };

namespace {
constexpr char kModule[] = "text_fonts";

Fonts* construct(Fonts* f) {
    f->table = exe::var::rdata::fontRegistryVtable;
    f->list.construct();
    return f;
}
void destroy(Fonts* f) {
    f->table = exe::var::rdata::fontRegistryVtable;
    for (const Ref<Font>& font : f->list) {
        if (!font) continue;
        call(exe::fn::fonts::destroyFont, font.get());
        release(font.get());
    }
    f->list.destroy();
    global<u32>(owners::fontsPlace()) = 0;
    f->table = exe::vtable::NoTable;
}
Font* find(const Fonts* f, const String* name) {
    for (const Ref<Font>& font : f->list) if (sameName(*name, font->name)) return font.get();
    return nullptr;
}
void replacePaths(Fonts* f, u32 from, u32 to) { for (const Ref<Font>& font : f->list) call(exe::fn::fonts::replacePath, font.get(), {from, to}); }   // the letters of another language

x32::Rep rows[] = {
    MENU_ROW(exe::fn::fonts::construct, construct),
    MENU_ROW(exe::fn::fonts::destroy, destroy),
    MENU_ROW(exe::fn::menu::findFont, find),
    MENU_ROW(exe::fn::fonts::replacePaths, replacePaths),
};
const bool installed = install(rows);
}  // namespace
}  // namespace text
extern "C" const x32::Fn k3a_00AC3610 = game::entryOf<x32::CC_THISCALL, &::text::replacePaths>(); extern "C" void k3_00AC3610(x32::Cpu& c) { k3a_00AC3610(c); }   // K3 direct target
