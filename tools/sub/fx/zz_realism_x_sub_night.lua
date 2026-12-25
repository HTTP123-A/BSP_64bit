-- zz_realism_x_sub_night.lua (Ultra F3, 24.12.2026): how much of an eye's NIGHT range holds against a submarine on the surface, by Class.ID ([realism]
-- night_size; own/weapons/realism.h nightSizeFactor, read once by weapons/racks/launch.cpp). By day the whole range holds, at dusk and dawn a part of it.
-- Why: ReconModifier (0.65) is fitted to daylight, where wake and tower stand against the sky; times 0.3 it left 5.6 km (US) and 7.1 km (Japan)
-- from a destroyer at night. Source: general knowledge, no document looked up: surfaced night attacks inside a convoy's screen were made at 0.5 to 2 km
-- from escorts, a lookout without moon was reckoned to find a trimmed-down boat at 1 to 2 miles, with a moon behind it at 3 to 4. The game
-- has no moon; the values stand for a clear night without one. The sizes: a Type VII sits lowest, an I-400 has the tower of a small freighter.
-- The modern boats (974, 986, 987) have no row: nobody fights them with 1943 lookouts.
if ShipGlobals then
	ShipGlobals["RealismNightSize"] = {
		[4] = 0.3,    -- Kaiten
		[8] = 0.6,    -- I-400
		[30] = 0.5,   -- Gato
		[31] = 0.5,   -- Cachalot
		[81] = 0.5,   -- Type B, Kaiten carrier
		[83] = 0.3,   -- Ko-hyoteki, Type A
		[93] = 0.5,   -- Type B1, seaplane
		[193] = 0.45, -- Type VIIC
		[814] = 0.5,  -- Type B, no seaplane
		[841] = 0.6,  -- I-400
		[885] = 0.45, -- Type XXI
	}
end
