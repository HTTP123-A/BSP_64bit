-- USN09: the Enterprise is lost while the scouts are still out: the mission is lost, it does not stand still
P.last(function() P.check(P.ends() == "lost", "ended " .. (P.ends() == "" and "never" or P.ends())) end)
return function() if P.t() == 40 then P.kill("Enterprise") end end
