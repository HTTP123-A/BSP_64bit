-- zz_green_water_fx.lua: the water a bow throws (own/ships/heel.cpp startBowSprays). Written by tools/sea/green_water_layer.py: do not edit by hand.
-- Effects[952] takes the place of the row in effects.lua (a depth charge's splash, not to be seen beside a ship).
Effects[1101] =
{
    [1] = { ["Autostart"] = true, ["Particle"] = "green_water_spray.pes", ["Type"] = "Particle", },
    ["Name"] = "GreenWaterSpray",
    ["Type"] = "Effect",
}
Effects[1100] =
{
    [1] = { ["Autostart"] = true, ["Particle"] = "green_water_bow.pes", ["Type"] = "Particle", },
    ["Name"] = "GreenWaterBow",
    ["Type"] = "Effect",
}
Effects[952] =
{
    [1] = { ["Autostart"] = true, ["Particle"] = "sea_spray_bow.pes", ["Type"] = "Particle", },
    ["Name"] = "SeaSprayBow",
    ["Type"] = "Effect",
}
-- The water that peels off the stem while a ship runs (BowParticle of the class files): the rows of effects.lua keep all but their file.
if Effects[371] and Effects[371][1] then Effects[371][1]["Particle"] = "bow_wave.pes" end
