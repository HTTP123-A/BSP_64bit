-- JM08: the film before the mission has both its dialogues
P.last(function()
	local told = {}; local start = StartDialog; StartDialog = function(name) told[name] = true end
	local wait = luaDelay; luaDelay = function(f) if f then f() end end
	luaEngineMovieInit(); StartDialog, luaDelay = start, wait
	P.check(told.Intro_dlg1 and told.Intro_dlg2, "Intro_dlg1 " .. tostring(told.Intro_dlg1) .. ", Intro_dlg2 " .. tostring(told.Intro_dlg2))
end)
return function() if P.t() > 5 then P.stop() end end
