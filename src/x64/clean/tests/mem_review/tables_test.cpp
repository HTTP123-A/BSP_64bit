// tables_test.cpp - numbers of the tables that choose a place (own/scene/table_places.h): a key of Positions of a VehicleClass (960230), a page of the naval academy that
// tutoriallib.lua has not (511F40). The two long readers that ask are not run here.
#include "guest_test.h"
#include "../../own/scene/table_places.h"
TEST("a key of Positions") { for (const auto& [key, place] : {std::pair{1, 0}, {256, 255}, {0, -1}, {-1, -1}, {257, -1}, {2147483647, -1}, {-2147483647 - 1, -1}}) CHECK(scene::cameraPlace(key) == place); CHECK(guest_test::logged == 5); }
TEST("a page of the academy") { CHECK(scene::isAcademyPage(0, 1)); CHECK(!scene::isAcademyPage(-1, 41)); CHECK(guest_test::logged == 1); }
