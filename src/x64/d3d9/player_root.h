// player_root.h - a file of the player's root folder, the one that holds boot.ini and logs. Windows: the folder above bin\ (home() = bin\). Linux:
// home() itself, bsp.sh's run folder (perf_overlay_option.cpp writes boot.ini there too). "..\\boot.ini" on Linux is a FILE NAME with a backslash: the
// menu's frame cap and VSync were written nowhere (lxparity 24.12, tests/lx_picture). Names below the root are given with '/'.
#pragma once
#include <string>
namespace x32 { const std::string& home(); }   // runtime/home.cpp
namespace x32 {
inline std::string player_root(std::string name) {
#ifdef _WIN32
    for (char& c : name) if (c == '/') c = '\\';
    return home() + "..\\" + name;
#else
    return home() + name;
#endif
}
inline std::string home_file(std::string name) {   // the same for the program's own files, beside the exe
#ifdef _WIN32
    for (char& c : name) if (c == '/') c = '\\';
#endif
    return home() + name;
}
}
