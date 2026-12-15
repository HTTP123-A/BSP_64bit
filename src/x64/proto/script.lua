-- same script for the Unicorn reference (exe bytes) and the x64 build
K = "save"
T = { name = "Yamato", hp = 1234.5, speed = 27, alive = true, pos = { x = 1/3, y = -0.1, z = 1e10 },
      guns = { { cal = 46, n = 9 }, { cal = 15.5, n = 6 } }, big = 123456789, neg = -2.5e-7 }
local s = 0
for i = 1, 20000 do s = s + math.sin(i * 0.37) * math.sqrt(i) / (i % 7 + 1) end
__cap("loop", s, string.format("%.14g %e %5.2f %d", s, s, s, 42))
local ok, e = pcall(function() local t = nil; return t.x end)
__cap("pcall", tostring(ok), e)
ok, e = pcall(function() pcall(error, "inner"); error({ code = 7 }) end)
__cap("pcall2", tostring(ok), e.code)
local co = coroutine and coroutine.create(function(a) local b = coroutine.yield(a + 1); error("in co " .. b) end)
if co then __cap("co", coroutine.resume(co, 1)); __cap("co", coroutine.resume(co, 5)) end
local t = {}
for i = 1, 500 do t[i] = (i * 7919) % 1009 end
table.sort(t); __cap("sort", t[1], t[250], t[500], #t)
__cap("str", (string.gsub("ship alpha beta", "(%w+) (%w+)", "%2 %1")), string.rep("ab", 5), ("x"):byte(), string.find("torpedo", "p.d"))
__cap("math", math.floor(-2.5), math.pow(2, 0.5), math.exp(1), math.log(10), math.atan2(1, 2), 7 % 2.5, 2^10, math.cos(100))
for i = 1, 300 do local q = {}; for j = 1, 20 do q[j] = { j, tostring(j * 0.1) } end end
collectgarbage("collect"); __cap("gc", collectgarbage("count"))
function Tick(n) local a = 0; for i = 1, n do local v = { x = i, y = i * 0.5 }; a = a + v.x * v.y - math.floor(a * 0.001) end return a end
