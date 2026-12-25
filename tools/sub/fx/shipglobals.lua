-- autoload/shipglobals.lua (24.12.2026, train 3 flight G4_SBS_IJN08): ShipGlobals for the MISSION's Lua state.
-- The game runs datatables\ShipGlobals.lua only in the Lua state in which it reads its settings (83B5E0); the state of a mission runs scripts\global
-- and this folder (886900) and had no ShipGlobals at all. So every zz_realism_* file behind "if ShipGlobals then" did nothing, zz_realism_y_detection.lua
-- stopped at its first line, and the C++ (weapons/racks/launch.cpp readRealismTables) found no table: open-fire shares, radar sizes, night lookouts, night
-- sizes, submerged knots and the RealismSub numbers were never in the game. The name must sort before zz_*. Staged by tools/sub/install_sub_fx.py.
DoFile("Scripts/datatables/ShipGlobals.lua")
