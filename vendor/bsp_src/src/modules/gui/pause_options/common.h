// common.h - calls and strings of these screens
#pragma once
#include "../gui_common.h"

namespace gui::pause_options {

// ---- the game's objects used here -----------------------------------------------------------------------------------------------------------

struct OptionRow { NativeString label, value; };
static_assert(sizeof(OptionRow) == 16);

// ---- calls typed once ------------------------------------------------------------------------------------------------------------------------

inline void setLocalPositionAndBounds(const GuiWidget* widget, const Vec3* position) { game::guiWidgetSetLocalPositionAndBounds(widget, position); }
inline void setHelpLine(const NativeString* text) { game::mainMenuCommandBarSetHelpLine(global<Ptr32<void>>(game::kCommandBar), text); }
inline void requestState(uint32_t state) { game::gameRequestState(theGame(), state); }

// ---- strings ---------------------------------------------------------------------------------------------------------------------------------

// same text without regard to case
inline bool sameName(const NativeString& a, const NativeString& b) {
    if (a.length != b.length) return false;
    return a.length == 0 || game::stricmp(static_cast<char*>(a.text), static_cast<char*>(b.text)) == 0;
}
inline void substring(const NativeString* from, NativeString* out, int32_t start, int32_t count) { game::nativeStringSubstring<void*>(from, out, start, count); }

}  // namespace gui::pause_options
