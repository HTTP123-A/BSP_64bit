-- MP36_Siege: a Japanese headquarters loses 40 % of its health: its side pays for it
local before
return function()
	if P.t() == 60 then before = Mission.ResourceJapPool; P.damage(Mission.HQs[1], 0.6) end
	if P.t() == 75 then P.check(Mission.ResourceJapPool < before, "resources before " .. before .. ", after " .. Mission.ResourceJapPool); P.stop() end
end
