-- MP930_IC2v2: co-op: the Nachi is lost: no seat has won
P.last(function() local n = 0; for i = 0, 7 do if P.seats[i] then n = n + 1 end end; P.check(P.seats[7] == false and n == 0, "Nachi lost, seats counted as winners: " .. n) end)
return function() if P.t() == 60 then P.kill(Mission.JapPlayerUnit) end end
