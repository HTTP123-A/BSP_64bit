-- zz_realism_x_sub_speed.lua (Ultra 10b, 24.12.2026): the top speed under water, in knots, by Class.ID ([realism] sub_speed; own/weapons/realism.h
-- submergedFactor, read once by weapons/racks/launch.cpp). Knots and not a share of the surfaced speed: five classes (83, 885, 974, 986, 987) keep the
-- game's MaxSpeed, and history's 35 kn below / 10 kn above would make an Akula 116 kn fast. It takes the place of ShipGlobals.RealismSubmergedSpeed.
-- A submarine class without a row keeps SubmarineDepthSpeedMul x MaxSpeed. History: ship_hist.tsv sub_kn.
if ShipGlobals then
	ShipGlobals["RealismSubmergedKnots"] = {
		[4] = 30,     -- Kaiten
		[8] = 6.5,    -- I-400
		[30] = 8.75,  -- Gato
		[31] = 8,     -- Cachalot
		[81] = 8,     -- Type B, Kaiten carrier
		[83] = 19,    -- Ko-hyoteki, Type A
		[93] = 8,     -- Type B1, seaplane
		[193] = 7.6,  -- Type VIIC
		[814] = 8,    -- Type B, no seaplane
		[841] = 6.5,  -- I-400
		[885] = 17.2, -- Type XXI
		[974] = 27,   -- Typhoon, Project 941
		[986] = 35,   -- Akula, Project 971
		[987] = 17,   -- Kilo, Project 877
	}
end
