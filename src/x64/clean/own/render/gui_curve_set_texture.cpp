// gui_curve_set_texture.cpp - a curve of the user interface gets the picture with the given name: the whole picture
// (area 0..1), looked up in the atlases, set as the material's first texture.
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/auto/auto_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace render_gui_curve_set_texture {
namespace {
using namespace ::game;

struct Area { float left, top, right, bottom; };
struct GuiCurve { u8 unknown000[0x104]; String picture; u8 unknown10C[0x10]; Area area; Ref<void> material; };
static_assert(offsetof(GuiCurve, picture) == 0x104 && offsetof(GuiCurve, area) == 0x11C && offsetof(GuiCurve, material) == 0x12C);
struct Counted { u32 table; s32 references; };

// ABDD80
void setTexture(GuiCurve* self, const String* name) {
    if (call<bool>(::game::exe::fn::menu::equalNames, &self->picture, {name})) return;
    if (&self->picture != name) {
        call(::game::exe::fn::other::BSP_NativeString_Resize, &self->picture, {name->length, 1});
        if (name->length != 0) call(::game::exe::fn::other::memcpy, 0, {self->picture.characters, name->characters, self->picture.length});
    }
    self->area.left = 0.0f;                                     // the exe's order of the writes
    self->area.right = 1.0f;
    self->area.top = 0.0f;
    self->area.bottom = 1.0f;
    const u32 manager = call(::game::exe::fn::gui::managerOf, 0);
    float size[2];
    Counted* texture = call<Counted*>(::game::exe::fn::gui::textureOf, manager, {&self->picture, &self->area, size, 1.0f});
    call(::game::exe::fn::material::setTextureSlot, self->material, {0, texture});
    if (texture && call<s32>(imported(::game::exe::var::imports::interlockedDecrement), 0, {&texture->references}) == 0) callVirtual(texture, 0);
}

x32::Rep rows[] = {
    {0xABDD80, "render_gui_curve_set_texture", "setTexture", GAME_MEMBER(setTexture)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00ABDD80 = GAME_MEMBER(setTexture); extern "C" void k3_00ABDD80(x32::Cpu& c) { k3a_00ABDD80(c); }   // K3 direct target
}  // namespace
}  // namespace render_gui_curve_set_texture
