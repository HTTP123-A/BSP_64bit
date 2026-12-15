// reload_keeper.h - another part of the program may keep the reload time of the barrels (BSP.exe does): it is asked first and told of every new time.
#pragma once
#include <cstdint>

namespace weapon_cpp {
struct Gun;
struct ReloadKeeper {
    bool (*countDown)(Gun* gun, float seconds);                              // true = it has set all barrels
    void (*hasNewTime)(Gun* gun, int32_t barrel);
};
inline const ReloadKeeper* volatile reloadKeeper = nullptr;
void storeReloadTime(Gun* gun, int32_t barrel, float seconds);               // for the keeper: sets the time without telling it (weapon_cpp_install.cpp)
}  // namespace weapon_cpp
