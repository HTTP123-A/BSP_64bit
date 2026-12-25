-- CHG09: lost by firing every torpedo while the Enterprise is still afloat
local get, spent = GetProperty
function GetProperty(u, k) if spent and k == "TorpedoStock" then return 0 end return get(u, k) end
P.last(function() P.check(P.ends() == "lost", "ended " .. P.ends()) end)
-- the check of layer mislogic sees the script before layer ijnwin, which still reads the field of the two boats
return function()
	if P.t() < 60 then return end
	spent = true
	for _, u in ipairs({ Mission.PlayerUnit1, Mission.PlayerUnit2 }) do u.TorpedoStock = 0 end
end
