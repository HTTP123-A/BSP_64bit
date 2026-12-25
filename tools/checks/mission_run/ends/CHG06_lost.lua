-- CHG06: lost by the Prince of Wales leaving the map
P.last(function() P.check(P.ends() == "lost", "ended " .. P.ends()) end)
return function() if P.t() == 60 then P.leave(Mission.AlliedBBs[1]) end end
