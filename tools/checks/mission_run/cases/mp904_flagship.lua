-- MP904_Escort: De Ruyter is sunk: another ship leads, and the step runs to its end
P.last(function() P.check(Mission.ABDAActive and not Mission.ABDAActive.Dead, "a living ship leads"); P.check(P.errors() == 0, "errors: " .. P.errors()) end)
return function()
	if P.t() == 40 then P.kill(P.unit("De Ruyter")) end
	if P.t() == 60 then P.stop() end
end
