// shipphys.h - what [world_motion] ships (dll\features\ship_law.cpp) needs from shipphys.cpp
#pragma once
#include "../include/bsp_ship.h"
namespace ultra::shipphys {
bool HeelLaw(BspsHeelParams& p, bool& subFade);  // true = [heel] model=1 (needs [shipphys] enabled=1)
BspsHeelState* HeelOf(uint8_t* ctrl, uint8_t* unit, uint32_t& type);   // the filter state of this ship, made if new
}  // namespace ultra::shipphys
