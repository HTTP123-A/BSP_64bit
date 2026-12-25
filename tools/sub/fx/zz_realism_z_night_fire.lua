-- zz_realism_z_night_fire.lua (Ultra I2, 25.12.2026): from how far a computer ship opens fire on a ship at night ([realism] night_fire=1; own/weapons/night_fire.h,
-- read once by weapons/racks/launch.cpp). One rule for both sides; the player's own guns are the player's. Metres of the game: 310 = 1 km of history.
-- Sight: a gun layer needs more than the first shadow that a lookout reports. The share of the distance at which this ship sees this target NOW (night, weather, lookouts
-- by class, star shells, searchlights, gun flash, a fire on board) where the first shell may fall. With 0.6 a cruiser fires at a dark cruiser from 5.9 km (US) or
-- 7.3 km (Japan, better lookouts), at one that fires or burns from 12 km. History: Savo 4 to 7 km, Cape Esperance 4 to 5, Guadalcanal 13.11.1942 1 to 4, Tassafaronga 6 to 9
-- on ships that fired.
-- Most: no gun is laid by eye from farther at night, however many star shells, searchlights and flashes there are. Star shells burned well to 9 to 11 km: Duke of York
-- opened on Scharnhorst at 10.9 km with one behind her. Without this limit battleships at Surigao opened by eye at 24 km.
-- The rows: the farthest fire laid by radar on a target that nobody sees, by navy (names of own/ships/radar_date.h kFamilies), type (none = every type) and the day from
-- which it holds (YYMMDD of 19..: a number of the script holds no eight digits exactly); of the rows that hold the farthest counts. The first day of a navy is that of radar_date.h kFireControls (tests/night_fire compares them). A navy
-- without a row (PT boats, Germany, Italy) had radars that gave a warning and a range: it fires by sight.
-- Sources: general knowledge of the battles (Morison and the usual ship histories), rounded; not looked up anew.
if ShipGlobals then
	ShipGlobals["RealismNightFire"] = {
		Sight = 0.6,
		Most = 3720,                                                                 -- 12 km
		{ Navy = "UsShip", From = 421001, Metres = 2480 },                         -- 8 km: Kula Gulf 6.2, Kolombangara 9; Helena at Cape Esperance only 4 to 5
		{ Navy = "UsShip", From = 431101, Metres = 4650 },                         -- 15 km: Empress Augusta Bay 15 to 17, the cruisers at Surigao 14 to 15
		{ Navy = "UsShip", Type = "BattleShip", From = 421001, Metres = 5270 },    -- 17 km: Washington opened on Sendai at 16.9, on Kirishima at 7.7 (14.11.1942)
		{ Navy = "UsShip", Type = "BattleShip", From = 440601, Metres = 6200 },    -- 20 km: West Virginia at Surigao 20.8 (Mk 8)
		{ Navy = "UsDestroyer", From = 430601, Metres = 2480 },                    -- 8 km: Vella Gulf 4 to 5, Cape St. George 7 to 8
		{ Navy = "UsDestroyer", From = 441001, Metres = 3100 },                    -- 10 km
		{ Navy = "UsSubmarine", From = 430101, Metres = 930 },                     -- 3 km: the deck gun
		{ Navy = "RoyalNavy", From = 430101, Metres = 3410 },                      -- 11 km: Duke of York on Scharnhorst 10.9 (26.12.1943)
		{ Navy = "Japanese", From = 440901, Metres = 1860 },                       -- 6 km: the last Type 22 as a gunnery set, not well (Surigao)
	}
end
