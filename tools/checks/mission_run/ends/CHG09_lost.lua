-- CHG09: lost by firing every torpedo while the Enterprise is still afloat
local get, spent = GetProperty
function GetProperty(u, k) if spent and k == "TorpedoStock" then return 0 end return get(u, k) end
P.last(function() P.check(P.ends() == "lost", "ended " .. P.ends()) end)
return function() if P.t() >= 60 then spent = true end end
