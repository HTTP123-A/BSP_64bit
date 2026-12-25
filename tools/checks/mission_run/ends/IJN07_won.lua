-- IJN07: won by the Germans are found, then convoy and reinforcements sunk
-- STUB GAP: the recon listener is not called for the Germans, so the plan calls what it would call when the Azuma is beside them
local a
return function()
	local M = Mission
	if P.t() == 60 then P.put("Azuma", 6500, 3000); P.put("Zao", 6300, 3000) end
	if P.t() == 90 and P.is("primary", 1) == "open" then luaKrautSpotted() end
	if P.is("primary", 2) == "open" and M.ConvoyGang then P.sink(M.ConvoyGang) end
	if P.is("primary", 3) == "open" and M.ReinGroup then P.sink(M.ReinGroup) end
end
