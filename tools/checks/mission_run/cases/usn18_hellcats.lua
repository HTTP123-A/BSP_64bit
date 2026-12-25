-- USN18: the headquarters is bombed before the Hellcats come: they are not made again and again
P.last(function() local n = P.named("Hellcat_1"); P.check(n <= 1, "squadrons of Hellcat_1: " .. n) end)
return function()
	if P.t() == 45 then P.sink(Mission.Bombas) end
	if P.t() == 200 then P.stop() end
end
