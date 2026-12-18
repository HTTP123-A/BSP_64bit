// common.h - small calls of these screens
#pragma once
#include "../gui_common.h"

namespace gui::pick_counters {

// ---------------------------------------------------------------- the game's globals and small calls used here


inline void removePage(const Ptr32<GuiWidget>* page) {                                                     // the page is read after the manager was fetched
    void* const manager = guiManager();
    game::guiManagerRemoveAndDestroyPage(manager, static_cast<GuiWidget*>(*page));
}
inline GuiWidget* loadPage(void* manager, const NativeString* path) { return game::guiManagerLoadPage<GuiWidget*>(manager, path, 1, 0); }
inline void enableLensFlare(bool on) { game::lensFlareSetEnabled(ptr<void>(game::kLensFlare), static_cast<uint32_t>(on)); }

// the inlined destructor of a std::vector with plain elements
template <class T> inline void destroyVector(Vector<T>& v) {
    if (v.first != nullptr) freeMemory(v.first);
    clearVector(v);
}

}  // namespace gui::pick_counters
