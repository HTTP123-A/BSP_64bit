// aa_layers_ini.h - [aa] layers, ceiling_* and date of bsp_ultra.ini for aa_layers_shots.h (game side only: aa_layers.cpp, racks/launch.cpp).
#pragma once
#include "aa_layers_shots.h"

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); }

namespace aa_layers {
inline const Ceilings& ceilings() {
    static const Ceilings s = [] {
        Ceilings c;
        c.enabled = ultra::IniInt("aa", "layers", 1) != 0;
        c.usn5in = ultra::IniFloat("aa", "ceiling_5in38", c.usn5in);
        c.type98 = ultra::IniFloat("aa", "ceiling_type98", c.type98);
        c.type89 = ultra::IniFloat("aa", "ceiling_type89", c.type89);
        c.date = ultra::IniInt("aa", "date", 0);
        ultra::Log("aa layers: %d, ceilings 5in/38 %.0f m, Type 98 %.0f m, Type 89 %.0f m (against planes from %.0f m up, whole from %.0f m)", c.enabled, c.usn5in, c.type98,
                   c.type89, kLowHeight, kHighHeight);
        return c;
    }();
    return s;
}
}  // namespace aa_layers
