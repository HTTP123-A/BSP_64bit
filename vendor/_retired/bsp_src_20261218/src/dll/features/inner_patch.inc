// inner_patch.inc (L 13/12, found by DX11): functions with one of OUR OWN patches in the middle of the body. A C++ version of the whole function was
// converted from the exe file, so it silently drops the patch. While the feature is on, hook.cpp refuses the C++ version.
// {function, patched address inside, ini section, feature on?}. Checked by tools/inner_patch_check.py --gate (build.ps1).
    {0x42C610, 0x42C61D, "scale: binoculars don't move the camera",  [] { return IniInt("scale", "enabled", 0) && !IniInt("scale", "binoc_offset", 1); }},
    {0x51E7E0, 0x51E7FD, "scale: binocular zoom",                    [] { return IniInt("scale", "enabled", 0) && IniFloat("scale", "binoc_zoom", 0.25f) != 0.25f; }},
    {0x51EF00, 0x51EFDF, "scale: binocular zoom",                    [] { return IniInt("scale", "enabled", 0) && IniFloat("scale", "binoc_zoom", 0.25f) != 0.25f; }},
    {0x5484F0, 0x5485FE, "scale: binocular zoom",                    [] { return IniInt("scale", "enabled", 0) && IniFloat("scale", "binoc_zoom", 0.25f) != 0.25f; }},
    {0x9B0300, 0x9B08B6, "jetland: landing speed cap",               [] { return IniInt("jetland", "enabled", 0) != 0; }},
    {0x9B0FE0, 0x9B1205, "jetland: landing speed cap",               [] { return IniInt("jetland", "enabled", 0) != 0; }},
    {0x9B1420, 0x9B1D40, "jetland: landing speed cap",               [] { return IniInt("jetland", "enabled", 0) != 0; }},
    {0x9B1ED0, 0x9B1FDF, "jetland: landing speed cap",               [] { return IniInt("jetland", "enabled", 0) != 0; }},
    {0x60ABD0, 0x60ABF0, "wpn: weapon group HUD / engine_fx boost",  [] { return IniInt("wpn", "enabled", 0) || IniInt("engine_fx", "enabled", 0); }},
    {0x7D1F70, 0x7D30C2, "engine_fx: jet flame effects preload",     [] { return IniInt("engine_fx", "enabled", 0) && IniInt("engine_fx", "jet_flame", 1); }},
    {0xB96C80, 0xB96C94, "ocean: 64-bit spectrum step",              [] { return IniInt("ocean", "enabled", 0) != 0; }},
    {0xB46A70, 0xB47611, "r7groups: system shader constants",        [] { return IniInt("r7", "enabled", 0) || IniInt("r4", "enabled", 0); }},
    {0xA2DFA0, 0xA2E124, "coord: party gate",                        [] { return IniInt("coord", "enabled", 0) != 0; }},
    {0xA31000, 0xA3155E, "coord: party gate",                        [] { return IniInt("coord", "enabled", 0) != 0; }},
    {0x9B22C0, 0x9B2C49, "jetland: landing speed cap",               [] { return IniInt("jetland", "enabled", 0) != 0; }},
    {0x7EB380, 0x7EB6D2, "engine_fx: propeller speed",               [] { return IniInt("engine_fx", "enabled", 0) && IniInt("engine_fx", "prop_air", 1); }},
    {0xBECEE0, 0xBED20E, "exefix: draw list limit (heap crash A9ECB8)", [] { return IniInt("exefix", "drawlist_cap", 40000) > 10000; }},
    {0xBECB20, 0xBECC40, "mouseclip: cursor",                        [] { return true; }},
    {0x875BB0, 0x875CAA, "many_loops: unit list walk",               [] { return IniInt("many_loops", "tick_walk", 0) != 0; }},
    {0x668770, 0x668866, "many_loops: HUD support walk",             [] { return IniInt("many_loops", "hud_support_walk", 0) != 0; }},
    {0xB9F0A0, 0xB9F6D0, "view_cull: reflection camera",             [] { return IniInt("view_cull", "enabled", 0) != 0; }},
    {0x4ECA30, 0x4ECA9E, "exe patch; our C++ was converted from the vanilla exe", [] { return true; }},   // DX11 13/12: remove after a re-lift from bsp_hybrid.exe
    {0x4EB9B0, 0x4EB9B0, "exe patch; our C++ was converted from the vanilla exe", [] { return true; }},   // same
