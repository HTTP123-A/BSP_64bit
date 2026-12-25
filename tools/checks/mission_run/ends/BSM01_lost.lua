-- BSM01: lost by the player's own man killed before he is at the Phoenix
P.last(function() P.check(P.ends() == "lost", "ended " .. P.ends()) end)
return function() if P.t() == 40 then P.kill(Mission.Henry) end end
