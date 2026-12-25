-- USN21: both submarines are sunk: no seaplane is sent after them any more
P.last(function() local n = P.named("JakeTmpl"); P.check(n <= 3 and P.ends() == "lost", "seaplanes " .. n .. ", end: " .. P.ends()) end)
return function() if P.t() == 60 then P.sink(Mission.Subs) end end
