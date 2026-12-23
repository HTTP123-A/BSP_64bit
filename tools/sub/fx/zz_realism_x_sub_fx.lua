-- zz_realism_x_sub_fx.lua (realism pass 22.12.2026, MOD docs/proposals/SUBMARINE_MODEL_1222.md 2.6): the mod's own effects of a damaged submarine.
-- Written by hand, not by realism.py. Source: tools/sub/fx of the game repo (b20_6); staged by tools/sub/install_sub_fx.py into layer 15 of
-- scale_release_stage (sub_layer.py), so a re-run of realism.py (which deletes realism_stage\overlay) does not lose it.
-- Loaded from the autoload folder after effects.lua (which starts with Effects = {}) and zz_engine_fx.lua, hence the name.
-- Started by C++ [realism] sub_oil (own/ships/motion.cpp stepSubmarine) by number; kept for every mission by own/effects/kept_effects.h.
-- 950: a submerged boat below 60 % health, every 20 s on the water above it: a flat, dull, dark film that spreads and fades in ~120 s, no fire.
-- 951: below 30 % health, at the same beat: a short burst of bubbles that break at the surface (after SurfaceBubbles / Effects[64]).
Effects = Effects or {}

Effects[950] =
{
	[1] =
	{
		["Autostart"] = true,
		["Particle"] = "suboilslick.pes",
		["Type"] = "Particle",
	},
	["Comment"] = "realism sub_oil: oil slick of a damaged submarine (C++ own/ships/motion.cpp)",
	["Name"] = "SubOilSlick",
	["Type"] = "Particle",
}
Effects[951] =
{
	[1] =
	{
		["Autostart"] = true,
		["Particle"] = "subleakbubbles.pes",
		["Type"] = "Particle",
	},
	["Comment"] = "realism sub_oil: air bubbles of a badly damaged submarine (C++ own/ships/motion.cpp)",
	["Name"] = "SubLeakBubbles",
	["Type"] = "Particle",
}
