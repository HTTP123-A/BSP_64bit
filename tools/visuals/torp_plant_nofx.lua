-- torp_plant_nofx.lua (tools/visuals; PLANT of torp_judge.py, test runs only): the torpedoes of ships leave and enter the water without a picture.
for _, T in ipairs({ Bullets or {}, ArcadeTable or {} }) do for _, i in ipairs({ 62, 67, 1162, 1167 }) do if T[i] then T[i]["WaterSplashEfx"] = nil end end end
for _, d in pairs(DeviceClass or {}) do
	if type(d) == "table" and d["Function"] == "TORPEDO" then for _, b in pairs(d["Bullet"] or {}) do if type(b) == "table" then b["FireEfx"] = nil end end end
end
