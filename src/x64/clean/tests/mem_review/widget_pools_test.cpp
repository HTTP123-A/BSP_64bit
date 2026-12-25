// widget_pools_test.cpp - a second mission whose screens lie at the addresses of the first one's: the icons cloned for the first are gone.
// weapons/missiles/missile_map.cpp, aam_lock.cpp, xmenu68ab30e (68B630). (gen_src)
#define GUEST_TEST_WITHOUT_TEXT
#include "guest_test.h"
#include "../../own/shared/memory.h"
#include "../../own/shared/strings.cpp"
#include "../../own/weapons/missiles/missile_map.cpp"
#include "../../own/weapons/missiles/aam_lock.cpp"
#include "../../own/generated_menu/xmenu68ab30e_01.cpp"
namespace wm = weapons::missile;
TEST("the end of a mission's screens forgets the widgets cloned on them") {
    guest_test::lenient = true; for (wm::map::WidgetPool* p : {&wm::g_tacticalPool, &wm::g_minimapPool}) { p->bind(0x1000, 0x2000); p->widgets[0] = take(16); p->allocated = 1; } wm::aam::g_box = {0x1000, 0x2000, take(16), true};
    const u32 all = block(0x400); game::xmenu68ab30e::InGameInterface_Destruct(::game::pointer<game::xmenu68ab30e::InGameInterface>(all));
    for (wm::map::WidgetPool* p : {&wm::g_tacticalPool, &wm::g_minimapPool}) { p->bind(0x1000, 0x2000); CHECK(p->allocated == 0); } CHECK(wm::aam::g_box.widget == 0); CHECK(wm::aam::g_box.screen == 0);
}
