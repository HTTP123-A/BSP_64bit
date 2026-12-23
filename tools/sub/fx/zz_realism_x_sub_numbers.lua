-- zz_realism_x_sub_numbers.lua (B20.6, 22.12.2026): the numbers of the C++ submarine rules ([realism] sub_sensors, sub_flinch, sub_oil, sub_ai,
-- sub_shells of bsp_ultra.ini; own/ships/sub_realism.h kNumbers, read once by weapons/racks/launch.cpp readRealismTables). Every key the C++ reads
-- is written here, so nothing rests on a built-in default; a number outside the C++ bounds is ignored there (the default stays).
-- Source: tools/sub/fx of the game repo, staged by tools/sub/install_sub_fx.py (scale_release_stage layer 15). Loaded after zz_realism_x_sub.lua
-- (realism.py, which writes a part of the same table): this file adds to that table, it does not replace it.
-- Scale of the mod: distances = history x 0.31 (engine metres), speeds = history, tactical times = history x 0.31; hulls 1:1.
-- Sources: OEG Report 51 "Antisubmarine Warfare in World War II" (Sternhell & Thorndike, 1946); US Fleet Sonar School / ASW manuals 1943-44
-- (QC/QJ search at 15 kn, sonar useless above ~18-20 kn; contact lost under the bow at 150-300 yd); USF-25 / US submarine approach doctrine
-- (silent running 2-3 kn inside the screen, short periscope looks in the final minutes); Rossler, "The U-Boat" (Type VII/XXI speeds);
-- Carpenter & Polmar, "Submarines of the Imperial Japanese Navy" (Type B1: 8 kn submerged).
if ShipGlobals then
	local t = ShipGlobals["RealismSub"] or {}
	ShipGlobals["RealismSub"] = t
	-- 2. shells into the water (sub_shells)
	t["ShellDepth"] = 6   -- m (hull 1:1): an ordinary AP/HE shell reaches a hull top this deep; dive trajectory of a shell after water entry ~5-10 m
	t["ShellDepthFalloff"] = 0.5   -- damage share at ShellDepth (1 at the surface, linear): the water takes the shell's speed and fuze
	-- 4. oil and bubbles (sub_oil)
	t["OilSlickHp"] = 0.6   -- a submerged boat below this share of its health leaks fuel oil (damaged external tanks, the usual first leak)
	t["OilSlickEvery"] = 20   -- s between two slick puffs on the water above it
	t["OilSlickLife"] = 120   -- s a slick puff stays (history: hours; shortened so a slick marks where the boat is, not where it was)
	t["OilSlickSpot"] = 1.5   -- x the sighting range of the raised periscope of a boat with a fresh slick (lookouts and planes follow the slick)
	t["OilSlickFresh"] = 30   -- s a slick counts as fresh for OilSlickSpot
	t["BubblesHp"] = 0.3   -- below this share of its health air comes up too (a holed ballast or pressure hull)
	-- 3. a spoiled periscope attack (sub_flinch)
	t["PeriscopeFlinch"] = 15   -- s: 48 s real: crew shaken, the attack solution lost after a near miss
	t["PeriscopeSpread"] = 4   -- degrees of torpedo course error while shaken (x 1.5 above 5 kn at periscope depth: vibration, a wet periscope)
	t["PeriscopeNear"] = 150   -- engine m (480 m real): a depth charge, bomb or shell this near shakes the boat
	-- 1. finding a boat (sub_sensors)
	t["SonarBlind"] = 60   -- engine m (195 m real): active sonar loses a boat this close, the beam passes over it (OEG 51: contact lost at 150-300 yd)
	t["SonarMaxShipKn"] = 18   -- kn: above this own speed a ship's sonar hears nothing (flow noise; doctrine searched at 15 kn)
	t["PeriscopeSeen"] = 620   -- engine m (2 km real): the farthest a raised periscope is seen from a ship (zz_realism_x_recon: 952 x 0.65)
	t["SonarNoiseLeast"] = 0.7   -- x the sonar range against a stopped boat (a quiet hull gives a weak echo / no hydrophone noise)
	t["SonarNoiseBySpeed"] = 0.5   -- + this x the share of its submerged top speed: a boat at full speed is heard at 1.2 x
	-- 5. the computer (sub_ai)
	t["CreepRange"] = 1200   -- engine m (3.9 km real): a computer boat slows to CreepShare within this of an enemy escort. History: the boat came in at
	                         -- 4-6 kn and went to silent running inside the screen, 2-4 km real (escort sonar 1.5-2.5 km). Was 3000 (9.7 km real, the range
	                         -- of hearing escort screws): in COTP-USN us_asw the boats then crept from their spawn (2-3.6 km off the convoy); a toy run of
	                         -- that mission gives the same shots either way (52 % of the boats fire, the game 75 %) but 18 % less time to the shot
	t["CreepShare"] = 1 / 3   -- of its submerged top speed: Gato 8.75 kn -> 2.9 kn, Type B1 8 kn -> 2.7 kn (silent running 2-3 kn)
	t["ScopeSeconds"] = 60   -- s (3.2 min real): periscope depth only for the last minutes before the shot (short looks of the final approach)
	t["HuntKn"] = 17   -- kn: an escort closes on a deep boat at most this fast, one knot below SonarMaxShipKn (else it would be deaf)
	t["LostSeconds"] = 60   -- s an escort hunts a lost boat at least; ShipGlobals.SubAttack.SubmarineLostTime 180 (ai2 layer B6) is longer and wins
	t["RunInMetres"] = 450   -- engine m: the escort's attack run at full speed from here (all-round sonar ring), charges on the last known place
end
