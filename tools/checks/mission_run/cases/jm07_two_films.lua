-- JM07: a second film begins while the first one runs: both take their next step, once
local n = {}
function FilmA() n.a = (n.a or 0) + 1 end
function FilmB() n.b = (n.b or 0) + 1 end
function FilmC() n.c = (n.c or 0) + 1 end
local function film(cb, time) luaIngameMovie({ { ["postype"] = "cameraandtarget", ["target"] = Mission.Look, ["distance"] = 300, ["theta"] = 10, ["rho"] = 10, ["moveTime"] = time } }, cb) end
return function()
	if P.t() == 100 then Mission.Look = P.alive(1)[1]; film(FilmA, 10) end
	if P.t() == 105 then film(FilmB, 20) end
	if P.t() == 140 then film(FilmC, 5) end
	if P.t() == 160 then P.check(n.a == 1 and n.b == 1 and n.c == 1, "steps: first " .. tostring(n.a) .. ", second " .. tostring(n.b) .. ", one alone " .. tostring(n.c)); P.stop() end
end
