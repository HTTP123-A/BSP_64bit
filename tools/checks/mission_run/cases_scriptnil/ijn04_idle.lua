-- IJN04: the ship that the squadrons were sent at is gone and they circle with their torpedoes: after half a minute they get the ships that are left, the player's own squadron does not
local sent, own, from = 0, 0, nil
P.last(function() P.check(sent > 0 and own == 0, "sent again " .. sent .. ", the player's own " .. own) end)
return function()
	if not Mission or Mission.MissionPhase ~= 1 then return end
	if not from then
		from = P.t(); local get, go = GetProperty, NavigatorAttackMove
		GetProperty = function(u, name) if name == "unitcommand" then return "moveto" end if name == "ammoType" then return 1 end return get(u, name) end
		NavigatorAttackMove = function(u, at) if u.ID == GetSelectedUnit().ID then own = own + 1 else sent = sent + 1 end return go(u, at) end
	end
	if P.t() > from + 45 then P.stop() end
end
