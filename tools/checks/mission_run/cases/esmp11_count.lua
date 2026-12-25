-- ESMP11: "Land installations remaining": one gun destroyed takes one off
local s = 0
return function()
	if s > 0 or P.t() < 20 then return end
	s = 1; luaMonitorLandInstallations(); local n = Mission.Installations
	P.kill("Coastal Gun, Japanese 12"); luaMonitorLandInstallations()
	P.check(Mission.Installations == n - 1, "one gun destroyed, the display goes from " .. n .. " to " .. Mission.Installations); P.stop()
end
