#include "own/menu/binding_guard.h"

namespace ultra { int IniInt(const char*, const char*, int); }

namespace game::binding {
// The menu initializes missing settings to 1. Only an explicit choice overrides the ini.
bool enabled(float value) {
    static const bool fallback = ultra::IniInt("input", "no_duplicate_keys", 1) != 0;
    return value == 2.0f || (value != -2.0f && fallback);
}
}
