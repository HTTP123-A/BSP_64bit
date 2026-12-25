-- USN20: lost by the reconnaissance plane shot down before Kure
P.last(function() P.check(P.ends() == "lost", "ended " .. P.ends()) end)
return function() if P.is("primary", 1) == "open" then P.kill(Mission.Kingfisher) end end
