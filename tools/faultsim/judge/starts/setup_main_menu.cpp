#include "setup.h"
// MainMenu_ActivateTopLevelItem (00588A80): the entry the player chose on the first page. Ours knows the entries 0 (single player), 2 (tactical library), 3 (asks the game for the states 6 and 20) and 6 (quit). The others
// (1 multiplayer, 4 and 5 online) went with the network code (98e286f93); there ours builds the first page again, the exe opens the old pages (MOD_CHANGES.tsv). A made-up list holds nearly only such
// numbers, so the cases said nothing about the four that stay: here the list has one of them chosen (A9C990: list +108 / +10C = the chosen node, node +8 = the entry, entry +D8 = its number).
namespace ori {
namespace mm {
static void choose(x32::Cpu& c, u32 self) {
    static const u32 kEntries[] = {0, 2, 3, 6};
    const u32 list = object(0x200), node = object(0x10), entry = object(0x100);
    set(entry + 0xD8, kEntries[random(4)]); set(node + 8, entry);
    set(list + 0x100, object(0x10)); set(list + 0x108, list + 0xFC); set(list + 0x10C, node);
    c.ecx = self; set(self + 0x1B8, list);
    answer(0xA9C990, *(u32*)(uintptr_t)(entry + 0xD8));                      // judge test 00588A80 --calls: the pages of 0, 2 and 6 need the whole menu, so the exe does not come back from them
}
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static Many m1({0x00588A80}, choose);
}
}
