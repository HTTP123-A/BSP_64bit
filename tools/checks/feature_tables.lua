-- feature_tables.lua - run by feature_tables.py in the Lua VM: the scripts of a mission's Lua state in the game's order (MissionLua_RunGlobalScriptFolders 0x886900:
-- the folder scripts/global, then scripts/datatables/autoload, by name), then the rows of every table of the registry. FOLDERS, FILES, PATHS, NAMES come from the .py.
local function find(path)
	path = path:gsub("\\", "/"):lower()
	return FILES[path] or FILES["scripts/" .. path]
end
function DoFile(path)
	local real = find(path)
	if not real then print("NOFILE " .. path) return end
	local run, why = loadfile(real)
	if not run then error(why, 0) end
	return run()
end
DoFileOutsideMPAK = DoFile
function log() end
function Platform(pc) return pc end                                         -- of the engine: the class tables choose the value of the PC with it
local out = print
for _, path in ipairs(ORDER) do
	local ok, why = pcall(DoFile, path)
	if not ok then out("ERROR " .. path .. ": " .. tostring(why)) end
end
local function count(t, f) local n = 0 for k, v in pairs(t) do if f(k, v) then n = n + 1 end end return n end
local function at(path)
	local first, last = path:match("%[(%d+)%.%.(%d+)%]$")
	local head, field = path:match("^([%w_]+)%[%]%.([%w_]+)$")
	if first then
		local t = rawget(_G, path:match("^[%w_]+")) first, last = tonumber(first), tonumber(last)
		return type(t) == "table" and count(t, function(k) return type(k) == "number" and k >= first and k <= last end) or 0
	elseif head then
		local t = rawget(_G, head)
		return type(t) == "table" and count(t, function(_, v) return type(v) == "table" and type(v[field]) == "table" end) or 0
	end
	local t = _G
	for name in path:gmatch("[%w_]+") do t = type(t) == "table" and rawget(t, name) or nil end
	return type(t) == "table" and count(t, function() return true end) or 0
end
for _, path in ipairs(PATHS) do out("ROWS " .. path .. " " .. at(path)) end
