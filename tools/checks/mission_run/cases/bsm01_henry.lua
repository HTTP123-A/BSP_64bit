-- BSM01: the player's boat is sunk before the Phoenix: lost, not a mission that stands still
P.last(function() P.check(P.ends() == "lost" and P.errors() == 0, "ended " .. P.ends() .. ", errors " .. P.errors()) end)
return function() if P.t() == 40 then P.kill(Mission.Henry) end end
