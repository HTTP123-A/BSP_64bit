// briefing_page.h - which page of interface/briefings a mission shows. missiontree.lua names it (briefingGuiLayer); the map of the pages has only names that are not empty
// (5C5B40), so an empty name gave no page at all and the game called through address 0: the missions WW2SAVO, WW2TASS, WW2DMST, WW2RPLT and PW02 could not be started.
#pragma once
#include "own/shared/strings.h"

namespace menu {
using ::game::String;
struct PageNode {                                                            // an entry of the game's map: name -> page
    x32::u32 left, parent, right;
    String name;
    x32::u32 page;
    x32::u8 colour, isSentinel;
};
static_assert(sizeof(PageNode) == 0x1C);
constexpr const char* kUsualPage = "IJN05";                                  // the page the game itself takes for all when it shows one (briefing.h kAllLayersShowOnePage)
inline void lookForPage(x32::u32 at, x32::u32& usual, x32::u32& any, int depth = 0) {
    const PageNode* const node = x32::gp<PageNode>(at);
    if (!at || node->isSentinel || depth > 64) return;
    if (node->page) {
        any = node->page;
        if (sameName(node->name, kUsualPage)) usual = node->page;
    }
    lookForPage(node->left, usual, any, depth + 1);
    lookForPage(node->right, usual, any, depth + 1);
}
// a page for a mission that names none, or one that is not there. map = {?, head, size}
inline x32::u32 standInPage(x32::u32 map) {
    x32::u32 usual = 0, any = 0;
    lookForPage(x32::gp<PageNode>(x32::m32(map + 4))->parent, usual, any);
    return usual ? usual : any;
}
}  // namespace menu
