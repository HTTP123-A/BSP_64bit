"""IJN11 Operation TO: two fast battleships and a light carrier join, and the supply ship changes hands only when its guard ships are gone (layer ijnwin)."""
WHAT = 'the fast battleships Kongo and Haruna sail with the squadron and the light carrier Zuiho gives air cover; the anchored supply ship and the Baltimore are taken over only when the warships of the base are sunk and its loaded planes are gone (two minutes at most); the guard ships are marked as targets'
HISTORY = '''FICTION, all of it: Japan neither planned nor made a surface attack on San Nicolas Island or California. Real: submarines off the coast from December 1941 to March 1942
(I-17 sank Emidio on 20.12.1941 and shelled Ellwood on 23.2.1942; combinedfleet.com, I-17); the naval air station on San Nicolas came only in September 1944 (militarymuseum.org).
What force would be plausible: a raid that far needs ships which are fast and shell a shore base. The fast battleships of the carrier force are that: Kongo and Haruna sailed with Nagumo to
the Indian Ocean (26.3. to April 1942) and shelled Henderson Field on 13-14.10.1942 with 435 and 433 shells of 14 inch (combinedfleet.com, Kongo). In April 1942 they really were in the
Indian Ocean, so their place here is plausible, not confirmed. Zuiho was in home waters with the First Fleet in April and May 1942 and carried 12 fighters and 12 Kate at Midway
(Wikipedia, Japanese aircraft carrier Zuiho): the same 24 planes here, all fighters Zero; her place is plausible, not confirmed. The mission sent four cruisers and seven destroyers against 2 cruisers, 23 destroyers, 9 PT boats and an airfield, then 13 ships
with two carriers, then Iowa, a carrier and six destroyers. Not changed: every US ship, plane, skill and course.'''
S = 'scripts/missions/ijn/ijn_11_operation_to.lua'
C = 'universe/scenes/missions/ijn/ijn_11_operation_to.scn'
CV = 'light carrier behind the squadron: air cover against the bombers of the island'
BB = 'fast battleships of the carrier force: the ships Japan used to shell an airfield (Henderson Field, October 1942)'
SCENE = {C: [
    ('clone', 'Zao', 'Kongo', -46000, -47400, {'Type': 'E ShipClasses : Kongo ', 'GuiName': 'S "Kongo" '}, BB),
    ('clone', 'Zao', 'Haruna', -47400, -46000, {'Type': 'E ShipClasses : Haruna ', 'GuiName': 'S "Haruna" '}, BB),
    ('clone', 'Inde1', 'Zuiho', -49000, -49200, {'Type': 'E ShipClasses : Zuiho ', 'GuiName': 'S "Zuiho" ', 'Hidden': 'B false ', 'Party': 'E Party : Japanese ', 'Race': 'E Races : Japan '}, CV),
]}
LUA = {S: [
 ('''	Mission.Cruza = {}
''', '''	-- ijnwin: two fast battleships against the base and a light carrier for air cover
	for idx,name in ipairs({"Kongo", "Haruna"}) do
		local ship = FindEntity(name)
		JoinFormation(ship, Mission.ZaoGang[1])
		SetSkillLevel(ship, Mission.SkillLevelOwn)
		NavigatorSetTorpedoEvasion(ship, true)
		NavigatorSetAvoidLandCollision(ship, true)
		RepairEnable(ship, Mission.Difficulty ~= 2)
		table.insert(Mission.ZaoGang, ship)
	end
	Mission.Zuiho = FindEntity("Zuiho")
	SetSkillLevel(Mission.Zuiho, Mission.SkillLevelOwn)
	SetAirBaseSlotCount(Mission.Zuiho, 4)
	AddAirBaseStock(Mission.Zuiho, 150, 12)
	AddAirBaseStock(Mission.Zuiho, 162, 12)
	Mission.Cruza = {}
'''),
 ('''	luaObj_Add("primary", 1, Mission.HQ)
''', '''	luaObj_Add("primary", 1, Mission.HQ)
	for idx,unit in pairs(luaBaseGuards()) do	-- ijnwin: the warships that guard the anchored cargo are part of the target
		luaObj_AddUnit("primary", 1, unit)
	end
'''),
 ('''				if Mission.HQ.Party ~= PARTY_ALLIED then
''', '''				if Mission.HQ.Party ~= PARTY_ALLIED and table.getn(luaBaseGuards()) == 0 and luaBaseSkyClear() then	-- ijnwin: was the HQ alone: the cargo went over to the Japanese side among nine enemy warships and the bombers of the base and was sunk within 10 s
'''),
 ('''	NavigatorMoveToRange(Mission.CVGang[1], FindEntity("CVGoTo"))
	Mission.Baltimore = FindEntity("Baltimore")
''', '''	NavigatorMoveToRange(Mission.CVGang[1], FindEntity("CVGoTo"))
	SetInvincible(Mission.Cargo, true)	-- ijnwin: only while the film shows her and nobody can steer her
	Mission.Baltimore = FindEntity("Baltimore")
'''),
 ('''function luaPh2MovieEnd()
''', '''function luaPh2MovieEnd()
	SetInvincible(Mission.Cargo, false)	-- ijnwin
'''),
 ('''-- nightbal: a squadron starts for one of the cruisers
''', '''-- ijnwin: the living warships of the base within 8 km of the anchored supply ship
function luaBaseGuards()
	local guards = {}
	for idx,unit in pairs(luaRemoveDeadsFromTable(Mission.BaseShips)) do
		if Mission.Cargo and not Mission.Cargo.Dead and luaGetDistance(unit, Mission.Cargo) < 8000 then
			table.insert(guards, unit)
		end
	end
	return guards
end
-- ijnwin: no loaded plane of the fallen base within 8 km of the supply ship, or two minutes gone since it fell
function luaBaseSkyClear()
	Mission.BaseFallen = Mission.BaseFallen or GameTime()
	if GameTime() - Mission.BaseFallen > 120 then
		return true
	end
	for idx,unit in pairs(luaGetOwnUnits("plane", PARTY_ALLIED)) do
		local ammo = GetProperty(unit, "ammoType")
		if ammo and ammo ~= 0 and luaGetDistance(unit, Mission.Cargo) < 8000 then
			return false
		end
	end
	return true
end
-- nightbal: a squadron starts for one of the cruisers
'''),
]}
