// hull_lines.h - the two outlines of a ship's hull in its model (.mmod): the Aux point groups "deckline" and "bottomline" that ShipClass_BindModelData
// 0x82FE30 hands to ShipClass_BuildBuoyancyElements 0x82D040. Read with the mmod library of the tree (vendor/bsp_src/src/modules/mmod), host side only.
#pragma once
#include <array>
#include <string>
#include <vector>

namespace linuxhost {
using Point3 = std::array<float, 3>;
struct HullLines { std::vector<Point3> deck, bottom; int deckGroups = 0, bottomGroups = 0; bool moved = false; };   // moved: an item matrix was applied
// gameRoot: the game folder; mesh: the class's Mesh path ("models/ships/us/fletcher.mmod"), any case
bool readHullLines(const std::string& gameRoot, const std::string& mesh, HullLines& out, std::string& error);
}  // namespace linuxhost
