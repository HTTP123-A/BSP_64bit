// pointer_test.cpp - a mouse click on a row of the options that builds its page anew: the row is deleted while the click is handled (gui_manager_widget/manager.h).
// flags: -I../game/ui/gui/support_rings
#include "guest_test.h"
#include "../../../../game/ui/gui/gui_common.h"
#include "../../own/gui_call.cpp"
#include "../../../../game/ui/gui/gui_manager_widget/manager.h"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
using namespace gui; using namespace gui::gui_manager_widget;
TEST("a click that deletes the widget under the pointer") {
    guest_test::lenient = true; static u32 row, picture; const u32 manager = block(sizeof(GuiManager)), cursor = block(sizeof(GuiWidget) + 0x100), table = block(0x100), mouseTable = block(0x100), device = block(0x100); auto* self = x32::gp<GuiManager>(manager);
    for (int k = 0; k < 0x100; k += 4) word(table + k) = word(mouseTable + k) = 0x00F10000 + k; word(cursor) = table; word(device) = mouseTable; stub(0x00F10028, [](Cpu& c) { answer(c, 1); }); stub(0x00F10068, [](Cpu& c) { CHECK(c.ecx == row); give(row); }); stub(0x00F10088, [](Cpu& c) { picture = arg(c, 0); });
    self->cursor = x32::gp<GuiWidget>(cursor); self->pointerEnabled = 1; const u32 list = block(4), page = block(sizeof(GuiWidget) + 0x100); word(page) = table; word(list) = page; self->pages.first = x32::gp<PageSlot>(list); self->pages.last = x32::gp<PageSlot>(list + 4);
    const u32 input = block(0x200), pointers = block(4); word(gui::game::kInputManager) = input; word(pointers) = device; auto& all = x32::gp<InputBackend>(input)->pointers; all.first = x32::gp<Ptr32<PointerDevice>>(pointers); all.last = x32::gp<Ptr32<PointerDevice>>(pointers + 4); stub(u32(::game::exe::fn::hud::BSP_GuiManager_HitTestPointer), [=](Cpu&) { hitTestPointer(self, 0); }); word(gui::game::kDisplay) = block(0x200); stub(0x00F10038, [](Cpu& c) { answer(c, 1); }); stub(u32(::game::exe::fn::hud::BSP_GuiWidget_HitTestRecursive), [](Cpu&) { hitTest().widget = x32::gp<GuiWidget>(row); });
    row = take(sizeof(GuiWidget) + 0x100); word(row) = table; picture = 9; updatePointer(self, 0); CHECK(picture == 1);
    row = take(sizeof(GuiWidget) + 0x100); word(row) = table; x32::gp<GuiWidget>(row)->flag84 = 1; stub(0x00F10068, [](Cpu&) { CHECK(false); }); picture = 9; updatePointer(self, 0); CHECK(picture == 0);
}
