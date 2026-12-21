# native64_unit.py - check (Step 2a S3a, 20.12): the marshal rules and the life of the native objects, built and run without the game.
#   python -B tools/checks/native64_unit.py              src/x64/clean/tests/native64/native64_test.cpp + the units it tests; exit 1 = a fault
#   python -B tools/checks/native64_unit.py --selftest   the test, then each plant (one fault in a copy of one file): every plant must FAIL with its own text
#   (tools/build/player.py runs "--selftest" in its names step.) MSVC on Windows, g++ where there is no cl. Builds run side by side, at most 3.
#   Both forms also compile (syntax and types, no code) every test of tests/ai and tests/writer (21.12, U4f: tests edited by a move were built by no check).
#   tools/checks/tests_compile_open.txt lists the ones that do not compile yet, each with its reason; a listed test that compiles is a fault too (take it off).
import concurrent.futures, json, os, shutil, subprocess, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
CLEAN = R + '/src/x64/clean'; TEST = CLEAN + '/tests/native64'; WORK = R + '/out/native64_unit'
UNITS = ['own/scene/world_state.cpp', 'own/ships/unit_state.cpp', 'own/ships/role_state.cpp', 'own/weapons/gun_bridge.cpp', 'own/weapons/director/director_owner.cpp', 'own/weapons/crews/crew_base.cpp', 'own/weapons/projectile/projectile.cpp', 'own/weapons/projectile_bridge.cpp', 'own/native64/twin.cpp', 'own/ocean/field_life.cpp', 'own/ocean/field_life_bridge.cpp', 'own/effects/cloud_puffs.cpp', 'own/effects/curve_pool.cpp', 'own/crt/crt2008_shim.cpp', 'own/planes/roster.cpp', 'own/input/devices.cpp']
sys.path.insert(0, R + '/tools/native64'); sys.path.insert(0, R + '/tools/build')
import marshal_gen

# name: (file, old text, new text, text the failing test must print)
PLANTS = {
    'world value at birth': ('own/scene/world_state.cpp', 'return stateOf(self);', 'stateOf(self).chainMode = 0; return stateOf(self);', 'world at birth'),
    'world left out of the table': ('own/native64/marshal_world.h', 'to.retained = static_cast<std::remove_cvref_t<decltype(to.retained)>>(from.retained);\n        to.active', 'to.active', 'world table export'),
    'empty text': ('own/shared/string_bytes.h', '!storage.data() || at', 'at', 'empty text'),
    'shared text changed': ('own/shared/string_bytes.h', 'bytes.find_last_of(set, size_t(from))', 'bytes.find_last_of(set, 0)', 'shared text changed'),
    'text over 15': ('own/shared/string_bytes.h', 'storage.size()) {}', 'storage.size() & 15) {}', 'text over 15'),
    'text over 255': ('own/shared/string_bytes.h', 'storage.size()) {}', 'storage.size() & 255) {}', 'text over 255'),
    'text non ASCII': ('own/shared/string_bytes.h', "if (c >= 'A' && c <= 'Z')", 'if (c != 0)', 'text non ASCII'),
    'crew adds old water': ('own/ships/repair_orders.h', 'waterSum = water;', 'waterSum += seconds;', 'crew damage export'),
    'crew mixes spot kinds': ('own/ships/repair_orders.h', 'case 5: return &rudder;', 'case 5: return &engine;', 'repair spot kinds'),
    'estimate loses reset': ('own/ships/estimate.h', 'if (time > 0 && now < time) time = -1;', '', 'estimate clock reset'),
    'estimate drops acceleration': ('own/ships/estimate.h', 'double(acceleration) * seconds', 'double(acceleration)', 'estimate acceleration'),
    'helm misses wrap': ('own/ships/lever_rates.h', 'successor < game::limits::kHelmOrders', 'successor <= game::limits::kHelmOrders', 'helm speeds and wrap'),
    'unit forgets the trigger': ('own/ships/unit_state.cpp', 'state.fire.triggerAt = shell->triggerAt;', ';', 'unit times at birth'),
    'unit forgets the health seen': ('own/ships/unit_state.cpp', 'state.clocks.healthSeen = shell->healthSeen;', ';', 'unit clocks at birth'),
    'pauses swapped in the table': ('own/native64/marshal_unit_state.h', '>(from.fire.artilleryPause);', '>(from.fire.torpedoPause);', 'unit clocks go back'),
    'launch words swapped in the table': ('own/native64/marshal_unit_state.h', '>(from.launch.lastSlot);', '>(from.launch.catapultStock);', 'unit launches go back'),
    'locked guns lost in the table': ('own/native64/marshal_unit_state.h', '>(from.launch.lastSlot);\n        to.lockedWeapons = static_cast<std::remove_cvref_t<decltype(to.lockedWeapons)>>(from.lockedWeapons);', '>(from.launch.lastSlot);\n        to.lockedWeapons = 0u;', 'unit launches go back'),
    'launching forgotten at birth': ('own/ships/unit_state.cpp', 'state.launch.launching = shell->launching;', ';', 'unit launches at birth'),
    'clocks swapped in the table': ('own/native64/marshal_unit_state.h', '>(from.clocks.age);', '>(from.clocks.failureSeconds);', 'unit clocks go back'),
    'unit saves the wrong time': ('own/ships/unit_state.h', 'i == 1 ? times.fire.firedAt', 'i == 1 ? times.fire.artilleryAt', 'unit times of a save'),
    'unit times swapped in the table': ('own/native64/marshal_unit_state.h', '>(from.fire.smokeAt);', '>(from.fire.firedAt);', 'unit times go back'),
    'role owner takes the old memory at birth': ('own/ships/role_state.cpp', 'RoleState& role = *Record::owners().make(object);', 'RoleState& role = Record::read(object);', 'role state at birth'),
    'role cost forgotten at birth': ('own/ships/role_state.cpp', 'role.cost = shell->cost;', 'role.cost = 0.0f;', 'role cost as the memory was at birth'),
    'role cost left out of the table': ('own/native64/marshal_role_state.h', 'to.cost = static_cast<std::remove_cvref_t<decltype(to.cost)>>(from.cost);\n        to.sellTime', '(void)from.cost;\n        to.sellTime', 'role cost goes back'),
    'role last hit forgotten at birth': ('own/ships/role_state.cpp', 'role.lastHit.weapon = shell->weapon;', 'role.lastHit.weapon = 0;', 'role last hit as the memory was at birth'),
    'role last hit of the constructor lost': ('own/ships/role_state.h', 'std::int32_t attackerCategory = 19;', 'std::int32_t attackerCategory = 0;', 'role last hit at birth'),
    'role last hit left out of the table': ('own/native64/marshal_role_state.h', 'to.player = static_cast<std::remove_cvref_t<decltype(to.player)>>(from.lastHit.player);\n        to.owner', '(void)from.lastHit.player;\n        to.owner', 'role last hit goes back'),
    'role step of coming taken from the memory at birth': ('own/ships/role_state.h', 'std::int32_t activeStep = 0;', 'std::int32_t activeStep = 77;', 'role step of coming at birth'),
    'role step of coming left out of the table': ('own/native64/marshal_role_state.h', 'to.activeStep = static_cast<std::remove_cvref_t<decltype(to.activeStep)>>(from.activeStep);\n        to.attacker = ', '(void)from.activeStep;\n        to.attacker = ', 'role step of coming goes back'),
    'role spawn request taken from the memory at birth': ('own/ships/role_state.h', 'std::int32_t spawnRequest = 0;', 'std::int32_t spawnRequest = 66;', 'role spawn request at birth'),
    'role spawn request left out of the table': ('own/native64/marshal_role_state.h', 'to.spawnRequest = static_cast<std::remove_cvref_t<decltype(to.spawnRequest)>>(from.spawnRequest);\n        to.playerCommand', '(void)from.spawnRequest;\n        to.playerCommand', 'role spawn request goes back'),
    'role replication priority taken from the memory at birth': ('own/ships/role_state.h', 'std::uint8_t syncPriority = 0;', 'std::uint8_t syncPriority = 0x21;', 'role replication priority at birth'),
    'role replication priority left out of the table': ('own/native64/marshal_role_state.h', 'to.syncPriority = static_cast<std::remove_cvref_t<decltype(to.syncPriority)>>(from.syncPriority);\n        to.spawnRequest', '(void)from.syncPriority;\n        to.spawnRequest', 'role replication priority goes back'),
    'role unit group taken from the memory at birth': ('own/ships/role_state.h', 'std::uint32_t group = 0;', 'std::uint32_t group = 0x0D123450;', 'role unit group at birth'),
    'role unit group left out of the table': ('own/native64/marshal_role_state.h', 'to.group = static_cast<std::remove_cvref_t<decltype(to.group)>>(from.group);\n        to.syncPriority', '(void)from.group;\n        to.syncPriority', 'role unit group goes back'),
    'role player command not taken from the memory at birth': ('own/ships/role_state.cpp', '    role.playerCommand = shell->playerCommand;\n', '', 'role player command as the memory was at birth'),
    'role player command left out of the table': ('own/native64/marshal_role_state.h', 'to.playerCommand = static_cast<std::remove_cvref_t<decltype(to.playerCommand)>>(from.playerCommand);\n        to.activeStep', '(void)from.playerCommand;\n        to.activeStep', 'role player command goes back'),
    'role power-up player taken from the memory at birth': ('own/ships/role_state.h', 'std::int32_t powerUpPlayer = -1;', 'std::int32_t powerUpPlayer = 55;', 'role power-up player at birth'),
    'role power-up player left out of the table': ('own/native64/marshal_role_state.h', '        to.powerUpPlayer = static_cast<std::remove_cvref_t<decltype(to.powerUpPlayer)>>(from.powerUpPlayer);\n    }', '        (void)from.powerUpPlayer;\n    }', 'role power-up player goes back'),
    'role visibility taken from the memory at birth': ('own/ships/role_state.cpp', '    role.playerCommand = shell->playerCommand;\n', '    role.playerCommand = shell->playerCommand;\n    role.visibility = shell->visibility;\n', 'role visibility at birth'),
    'role visibility left out of the table': ('own/native64/marshal_role_state.h', '        to.visibility = static_cast<std::remove_cvref_t<decltype(to.visibility)>>(from.visibility);\n        to.visibilityTarget = static_cast<std::remove_cvref_t<decltype(to.visibilityTarget)>>(from.visibilityTarget);\n        to.bestLevel', '        (void)from.visibility;\n        to.visibilityTarget = static_cast<std::remove_cvref_t<decltype(to.visibilityTarget)>>(from.visibilityTarget);\n        to.bestLevel', 'role visibility goes back'),
    'role quick sync step taken from the memory at birth': ('own/ships/role_state.h', 'std::int32_t quickSyncUntil = -1;', 'std::int32_t quickSyncUntil = 88;', 'role quick sync step at birth'),
    'role best sight time left out of the table': ('own/native64/marshal_role_state.h', '        to.bestTime = static_cast<std::remove_cvref_t<decltype(to.bestTime)>>(from.bestTime);\n        to.cost', '        (void)from.bestTime;\n        to.cost', 'role best sight level goes back'),
    'role owner left behind': ('own/ships/role_state.cpp', 'void endRole(const void* object) { Record::owners().drop(Record::key(object)); }', 'void endRole(const void* object) { (void)object; }', 'role state ends with the object'),
    'unit leaves its owner behind': ('own/ships/unit_state.cpp', 'Record::owners().drop(Record::key(unit));', '(void)unit;', 'unit times end with the unit'),
    'wake fails to wrap': ('own/ships/wake.h', 'i - 1 : 39', 'i - 1 : 38', 'wake wrap'),
    'wake still shortening': ('own/ships/wake.h', 'shortening = 0;\n        current = 39;', 'shortening = 1;\n        current = 39;', 'wake fill'),
    'crew cannot mend failures': ('own/ships/repair_orders.h', 'failures = value;', 'failures = 0;', 'crew orders export'),
    'crew reports again': ('own/ships/repair_orders.h', '&& !reported;', ';', 'crew reports once'),
    'leak wrong side': ('own/ships/leak_curve.h', 'index += half;', 'index += 0;', 'leak side and clamp'),
    'leak replaces delta': ('own/ships/leak_curve.h', 'return delta;', 'return rate;', 'leak rate delta'),
    'director order of the slot beside': ('own/native64/marshal_director_orders.h', '>(from.oldSlots[4]);', '>(from.oldSlots[5]);', 'director queue import'),
    'director direct order lost': ('own/native64/marshal_director_orders.h', '>(from.oldOverride);', '>(from.oldSlots[0]);', 'director direct order import'),
    'director path of the slot beside': ('own/native64/marshal_director_orders.h', '>(from.oldPaths[7]);', '>(from.oldPaths[6]);', 'director paths import'),
    'director orders retained': ('own/weapons/director/director_owner.cpp', '    owners<Orders>().drop(at);\n', '', 'director end drops the orders'),
    'director queue counts the sentinel': ('own/weapons/director/state/orders.h', 'while (n < kSlots && slots[n].order) ++n;', 'while (n <= kSlots && slots[n].order) ++n;', 'director full queue'),
    'director starts with a target': ('own/weapons/director/state/orders.h', 'return {0, 0, 0, {0}, global<Vec3>', 'return {1, 0, 0, {0}, global<Vec3>', 'director orders start anew'),
    'director squadron read beside': ('own/native64/marshal_director_squadron.h', '>(from.oldSentHome);', '>(from.unknown229[0]);', 'director squadron import'),
    'director squadron not given back': ('own/native64/marshal_director_squadron.h', '>(from.sentHome);', '>(to.oldSentHome);', 'director squadron export'),
    'director squadron retained': ('own/weapons/director/director_owner.cpp', '    owners<SquadronState>().drop(at);\n', '', 'director end drops the squadron'),
    'director squadron starts sent home': ('own/weapons/director/state/squadron.h', 'sentHome = 0;', 'sentHome = 1;', 'director squadron starts anew'),
    'target search interval and time swapped': ('own/native64/marshal_director_target_search.h', '>(from.oldTimeLeft);', '>(from.oldInterval);', 'target search import'),
    'target search score not given back': ('own/native64/marshal_director_target_search.h', '>(from.scoreNow);', '>(to.oldScoreNow);', 'target search export'),
    'target search retained': ('own/weapons/director/director_owner.cpp', '{ owners<TargetSearch>().drop(shellAddress(autoTarget)); }', '{ (void)autoTarget; }', 'the end of an automatic target drops its search'),
    'target search starts with an old one': ('own/weapons/director/director_owner.cpp', 'return *owners<TargetSearch>().make(shellAddress(autoTarget));', 'return targetSearchOf(autoTarget);', 'target search starts anew'),
    'crew target entity flag read beside': ('own/native64/marshal_crew_target.h', '>(from.oldOrdered.isEntity);', '>(from.oldOrdered.isPlace);', 'crew target import'),
    'crew target id read beside': ('own/native64/marshal_crew_target.h', '>(from.oldOrdered.id);', '>(from.oldOrdered.isEntity);', 'crew target import'),
    'crew target place not given back': ('own/native64/marshal_crew_target.h', '>(from.place);', '>(to.oldOrdered.place);', 'crew target place export'),
    'crew target entity not given back': ('own/native64/marshal_crew_target.h', '>(from.entity);', '>(to.oldOrdered.entity);', 'crew target export'),
    'crew target retained': ('own/weapons/crews/crew_base.cpp', '{ owners<OrderTarget>().drop(shellAddress(crew)); }', '{ (void)crew; }', 'the end of a crew drops its target'),
    'crew target starts with an old one': ('own/weapons/crews/crew_base.cpp', '    owners<OrderTarget>().drop(at);\n', '', 'crew target starts anew'),
    'director stages swapped': ('own/native64/marshal_director_progress.h', '>(from.oldQueueStage);', '>(from.oldDirectStage);', 'director runs and stages import'),
    'director runs swapped': ('own/native64/marshal_director_progress.h', '>(from.oldDirectRuns);', '>(from.oldQueueRuns);', 'director runs and stages import'),
    'director lock lost': ('own/weapons/director/state/progress.h', 'overrideLock = -1.0f', 'overrideLock = 0.0f', 'director progress starts anew'),
    'director progress retained': ('own/weapons/director/director_owner.cpp', '    owners<Progress>().drop(at);\n', '', 'director end drops the progress'),
    'director switches swapped': ('own/native64/marshal_director_settings.h', '>(from.oldArtillery);', '>(from.oldAntiAir);', 'director weapon switches import'),
    'director shot time of the group beside': ('own/native64/marshal_director_settings.h', '>(from.oldLastShot[7]);', '>(from.oldLastShot[8]);', 'director flags and shot times import'),
    'director rule swapped': ('own/native64/marshal_director_target_rule.h', '>(from.oldIsPrimary);', '>(from.oldShowsTarget);', 'director target rule import'),
    'director thrust lost': ('own/native64/marshal_director_ship_settings.h', '>(from.oldCruiseThrust);', '>(from.oldCruiseSteerOrHeading);', 'director cruise import'),
    'director link looks elsewhere': ('own/weapons/director/director_owner.cpp', 'ofLink = 4,', 'ofLink = 8,', 'director through its link'),
    'director hunter looks elsewhere': ('own/weapons/director/director_owner.cpp', 'ofAutoTarget = 12;', 'ofAutoTarget = 8;', 'director through the automatic target'),
    'director rule retained': ('own/weapons/director/director_owner.cpp', '    owners<TargetRule>().drop(at);\n', '', 'director end drops every owner'),
    'director starts without orders': ('own/weapons/director/state/settings.h', 'orderFlags = 511;', 'orderFlags = 0;', 'director address reuse starts anew'),
    'director shot long ago': ('own/weapons/director/state/settings.h', 'neverFired = -10000000000.0f', 'neverFired = 0.0f', 'director address reuse starts anew'),
    'gun decision points elsewhere': ('own/weapons/gun_bridge.cpp', ' || gun.decisionOwner != self', '', 'gun refuses a foreign decision'),
    'gun paused forever': ('own/weapons/gun_owner/gun.h', 'triggerPause -= seconds;', 'triggerPause += seconds;', 'gun pause countdown'),
    'gun order never expires': ('own/weapons/gun_owner/gun.h', '--orderSteps == 0', 'orderSteps-- == 0', 'gun order expires once'),
    'gun tick offset lost': ('own/weapons/gun_bridge.cpp', 'self - Offset;', 'self;', 'gun tick import'),
    'gun owner retained': ('own/weapons/gun_bridge.cpp', 'gunOwners().drop(shellAddress(shell));', '', 'gun teardown drops owner'),
    'shot speed precision lost': ('own/weapons/projectile/projectile.cpp', 'wide ? squared<double>(v)', 'wide ? squared<float>(v)', 'projectile speed precision'),
    'shot speed threshold rounded': ('own/weapons/projectile/projectile.cpp', 'square > 1e-10 ?', 'square > 1e-10f ?', 'projectile speed threshold'),
    'shot membership ignored': ('own/weapons/projectile_bridge.cpp', 'return projectile::live(self, check);', 'return true;', 'refuse a fabricated projectile'),
    'wrong aim word': ('own/native64/marshal_projectile.h', '>(from.oldAim[3]);', '>(from.oldAim[4]);', 'projectile aim import'),
    'shot aim lost': ('own/weapons/projectile/projectile.cpp', 'aimSet = 1;', 'aimSet = 0;', 'projectile aim export'),
    'shot retained': ('own/weapons/projectile_bridge.cpp', 'projectiles().drop(shellAddress(shot));', '', 'projectile ends once'),
    'swapped floats in the table': ('tests/native64/types/RuleProbe.tsv', 'left\tleft\tcopy', 'left\tright\tcopy', 'copy: each float in its own member'),
    'handle only looked up, not adopted': ('own/native64/marshal.h', '    N* made = owners.make(address); ', '    return check.fail(field, address, "is no live object"); N* made = owners.make(address); ', 'is no live object'),
    'only this exported': ('own/native64/twin.cpp', 'i < exporterCount', 'i < 1', 'a change of the OTHER owner goes back'),
    'settings written back unasked': ('own/native64/marshal.h', 'if (taken) M::exportFixed(', 'M::exportFixed(', 'settings that were not taken in leave'),
    'destruct keeps the owner': ('own/ocean/field_life_bridge.cpp', '    seas().drop(shellAddress(self));\n', '', 'destruct: the owner is gone'),
    'destruct forgets the picture': ('own/ocean/field_life.cpp', '    endUse(shadow);\n', '', 'destruct lets go of grid, picture and targets'),
    'taken over but left in the shell': ('own/ocean/field_life_bridge.cpp', '        OceanLifeMarshal::emptyPointers(*shell);\n', '', 'one holder only'),
    'room grows by one, not twice': ('own/effects/cloud_puffs.cpp', 'room = std::max(static_cast<s32>(2u * static_cast<u32>(room)), 1);', 'room = room + 1;', 'the room of the list grows as the game'),
    'larger of two as std::max': ('own/effects/cloud_puffs.cpp', 'shell->radius = higherOf(shell->radius, length(place) + size);', 'shell->radius = std::max(shell->radius, length(place) + size);', 'the exe\'s order of larger of two'),
    'std::sort in place of the game qsort': ('own/effects/cloud_puffs.cpp', 'crt2008::qsort_ctx(puffs.data(), puffs.size(), sizeof(Puff*), &fartherFirst, nullptr);', 'std::sort(puffs.begin(), puffs.end(), [](const Puff* a, const Puff* b) { return a->distance > b->distance; });', 'equal ones in the order of the game'),
    'kind taken over but its list left in the shell': ('own/effects/cloud_puffs.cpp', '        native64::CloudPuffsMarshal::emptyPointers(*shell);\n', '', 'a kind made before its owner: one holder only'),
    'end forgets a puff': ('own/effects/cloud_puffs.cpp', 'if (puff) bridge::letGoPuff(puff);', 'if (puff && puff != puffs[0]) bridge::letGoPuff(puff);', 'ending lets go of every puff, once'),
    'array exported without its room': ('own/native64/marshal_cloud_puffs.h', 'list.capacity == from.room;', 'true;', 'the room alone is given back'),
    'a puff that lies nowhere is taken': ('own/native64/marshal_cloud_puffs.h', '                if (!check.pointer(at, sizeof(effects::Puff), "puffs +1C item")) return false;\n', '', 'a puff that lies in no block is refused'),
    'size of a list in 32 bits': ('own/native64/marshal.h', 'static_cast<std::uint64_t>(count) * each', 'static_cast<std::uint32_t>(count) * each', 'a count of 2^30 pointers is a block of 4 GB'),
    'drawing gets the empty words': ('own/ocean/field_life_bridge.cpp', 'return {shellAddress(life.shadow), shellAddress(life.shadowCamera), shellAddress(life.shadowTargets)};', 'return {life.shell->shadow.address, life.shell->shadowCamera.address, life.shell->shadowTargets.address};', 'the drawing of the sea gets the shadow parts'),
    'an empty place is taken': ('own/native64/marshal_cloud_puffs.h', '                if (at == 0 && check.known) return check.fail("puffs +1C item", 0, "is an empty place in the list: nothing to read (the judge refuses it, the game takes what it has)");\n', '', 'an empty place in the list is refused'),
    'stale handle finds nothing': ('own/effects/curve_pool.cpp', '    slab.life[index] = nextFree(slab.life[index]);\n', '', 'stale handle finds nothing'),
    'stale weak handle finds nothing': ('own/effects/curve_pool.cpp', '    slab.life[index] = nextFree(slab.life[index]);\n', '    if (std::strcmp(source_.name, "weak handle pool")) slab.life[index] = nextFree(slab.life[index]);\n', 'stale weak handle finds nothing'),
    'a place given back twice': ('own/effects/curve_pool.cpp', '    if (!(slab.life[index] & 1u)) return refuse("this place is free already");', '', 'a place given back twice is refused'),
    'places out of the stack bottom': ('own/effects/curve_pool.cpp', 'slab.freeStack[--slab.freeCount];', 'slab.freeStack[(slab.freeCount = static_cast<std::uint16_t>(slab.freeCount - 1), 0)];', 'places come out in the exe\'s order'),
    'the room of blocks grows by one': ('own/effects/curve_pool.cpp', '2u * static_cast<std::uint32_t>(room) + 2u', 'static_cast<std::uint32_t>(room) + 1u', 'the 33rd block grows the room to twice plus two'),
    'roster write lost': ('own/planes/roster.cpp', '    else inactive[i] = bits;', '    else (void)bits;', 'roster write survives the export'),
    'pad keeps the exe tree': ('own/input/devices.cpp', '    static_cast<PadMotorShell*>(shell)->shakes.destroy();\n', '', 'a pad made by the exe gives its request tree back'),
    'settings not taken': ('own/ocean/field_life.cpp', '    bridge::takeSettings();\n', '', 'a sea takes the word of the exe'),
}

def tool():
    if os.name == 'nt':
        import toolchain
        env = dict(os.environ); env.update(toolchain.env()); return 'cl', env, toolchain.tool('cl.exe'), toolchain.tool('link.exe')
    return 'g++', dict(os.environ), shutil.which('g++'), None

def build_run(tag, clean, plant=None):
    """-> (exit code, output)"""
    kind, env, cc, link = tool()
    if not cc: return 2, 'no compiler (cl or g++) here'
    d = '%s/%s' % (WORK, ''.join(c if c.isalnum() else '_' for c in tag)); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    sources = {u: CLEAN + '/' + u for u in UNITS}; types = TEST + '/types'; inc = [d]
    if plant:
        f, old, new, _ = plant; s = open(CLEAN + '/' + f, encoding='utf-8').read()
        if s.count(old) != 1: return 3, 'the plant fits %d places of %s: update the plant' % (s.count(old), f)
        p = d + '/' + (f if f.startswith('own/') else 'types/' + os.path.basename(f)); os.makedirs(os.path.dirname(p), exist_ok=True)
        if not f.startswith('own/'): shutil.copytree(types, d + '/types', dirs_exist_ok=True); types = d + '/types'
        open(p, 'w', encoding='utf-8', newline='\n').write(s.replace(old, new))
        if f in sources: sources[f] = p
    try: marshal_gen.gen_to(types, d)
    except marshal_gen.TableError as e: return 2, 'marshal_gen: %s' % e
    inc += [CLEAN + '/own/weapons', CLEAN + '/own/weapons/projectile', CLEAN + '/own/weapons/director', CLEAN + '/own/ocean', CLEAN + '/own/effects', CLEAN + '/own/native64', CLEAN + '/own/input', CLEAN]                # a planted .cpp lies elsewhere: its "ocean_life.h" is found here
    objects = []
    base = WORK + '/clean'
    pre = CLEAN + '/pre_x64.h'
    if plant:
        changed = {os.path.normcase(CLEAN + '/' + f)}
        if f.endswith('.tsv'):
            changed.update(os.path.normcase(base + '/' + h) for h in os.listdir(base) if h.endswith('.h'))
    for s in [TEST + '/native64_test.cpp'] + list(sources.values()):
        i = len(objects)
        # Only reuse objects from this run. Without include data, rebuild all for header changes.
        if plant and (clean[i].isdisjoint(changed) if clean[i] is not None else f in sources and s != p):
            objects.append('%s/%d.o' % (base, i))
            continue
        o = '%s/%d.o' % (d, i); objects.append(o)
        if kind == 'cl':
            cmd = [cc, '/nologo', '/c', '/O1', '/EHs', '/std:c++20', '/bigobj', '/fp:precise', '/w', '/FI' + pre, '/DBSP_LIFT_PLAIN_COUNTER=1', '/DDCALL_ENABLE=0', '/DX64_PORT=1', '/D_CRT_SECURE_NO_WARNINGS'] + ['/I' + path for path in inc] + ['/Fo' + o, s]
            # Every link needs the PCH creator, even when a plant replaces the test itself.
            cmd += ['/Fp' + base + '/pre.pch']
            if not plant and i == 0:
                with open(base + '/pre.cpp', 'w') as stream: stream.write('// pre_x64.h is forced in.\n')
                create = [arg for arg in cmd if arg != s and not arg.startswith('/Fo')]
                create += ['/Yc' + pre, '/Fo' + base + '/pre.o', base + '/pre.cpp']
                r = subprocess.run(create, env=env, cwd=d, capture_output=True, text=True, errors='replace')
                if r.returncode: return 2, 'cannot build pre_x64.h\n' + (r.stdout + r.stderr)[-2500:]
            cmd += ['/Yu' + pre]
            if not plant: cmd += ['/sourceDependencies', o + '.json']
        else: cmd = [cc, '-std=c++20', '-O1', '-w', '-fpermissive', '-fno-pie', '-include', CLEAN + '/linux/native/compat_gcc.h', '-include', CLEAN + '/pre_x64.h', '-I' + CLEAN + '/linux/native/inc'] + ['-I' + i for i in inc] + ['-c', '-o', o, s]
        r = subprocess.run(cmd, env=env, cwd=d, capture_output=True, text=True, errors='replace')
        if r.returncode: return 2, 'does not compile: ' + s + '\n' + (r.stdout + r.stderr)[-2500:]
        if not plant:
            deps = None
            if kind == 'cl':
                with open(o + '.json', encoding='utf-8-sig') as stream:
                    data = json.load(stream)['Data']
                    deps = {os.path.normcase(path) for path in [data['Source']] + data['Includes']}
            clean.append(deps)
    if kind == 'cl': objects.append(base + '/pre.o')
    exe = d + '/t.exe'
    cmd = [link, '/nologo', '/OUT:' + exe, '/INCREMENTAL:NO', '/MAP:' + d + '/t.map'] + objects if kind == 'cl' else [cc, '-no-pie', '-o', exe] + objects + ['-lpthread']
    r = subprocess.run(cmd, env=env, cwd=d, capture_output=True, text=True, errors='replace')
    if r.returncode: return 2, 'does not link\n' + (r.stdout + r.stderr)[-2500:]
    try: r = subprocess.run([exe], cwd=d, capture_output=True, text=True, errors='replace', timeout=120)
    except subprocess.TimeoutExpired: return 2, 'the test hangs'
    return r.returncode, r.stdout + r.stderr

TESTS = ('tests/ai', 'tests/writer'); OPEN = R + '/tools/checks/tests_compile_open.txt'
def compile_test(f, plant=None):
    """-> '' or the first errors. Syntax and types only (cl /Zs, g++ -fsyntax-only). plant = (old, new): a copy of f with one change, next to WORK."""
    kind, env, cc, _ = tool()
    if not cc: return 'no compiler (cl or g++) here'
    src = CLEAN + '/' + f; inc = [os.path.dirname(src), CLEAN]                # the folder of the test first: a planted copy finds "stage.h" and "../../own/..." there
    if plant:
        s = open(src, encoding='utf-8').read()
        if s.count(plant[0]) != 1: return 'the plant fits %d places of %s: update the plant' % (s.count(plant[0]), f)
        os.makedirs(WORK + '/tests_plant', exist_ok=True); src = WORK + '/tests_plant/' + os.path.basename(f); open(src, 'w', encoding='utf-8', newline='\n').write(s.replace(plant[0], plant[1]))
    if kind == 'cl': cmd = [cc, '/nologo', '/Zs', '/EHs', '/std:c++20', '/bigobj', '/w', '/FI' + CLEAN + '/pre_x64.h', '/DX64_PORT=1', '/D_CRT_SECURE_NO_WARNINGS'] + ['/I' + i for i in inc] + [src]
    else: cmd = [cc, '-std=c++20', '-fsyntax-only', '-w', '-fpermissive', '-include', CLEAN + '/linux/native/compat_gcc.h', '-include', CLEAN + '/pre_x64.h', '-I' + CLEAN + '/linux/native/inc'] + ['-I' + i for i in inc] + [src]
    r = subprocess.run(cmd, env=env, cwd=CLEAN, capture_output=True, text=True, errors='replace')
    return '' if r.returncode == 0 else '\n'.join([l for l in (r.stdout + r.stderr).splitlines() if 'error' in l][:3]) or (r.stdout + r.stderr)[-600:]
def tests_compile(jobs):
    """-> faults: a test that does not compile and is not listed, a listed test that compiles, a listed test that is gone."""
    known = {l.split('\t')[0]: l for l in open(OPEN, encoding='utf-8').read().splitlines() if l.strip() and l[0] != '#'}
    tests = sorted(d + '/' + n for d in TESTS for n in os.listdir(CLEAN + '/' + d) if n.endswith('.cpp'))
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex: out = dict(zip(tests, ex.map(compile_test, tests)))
    bad = ['%s does not compile:\n  %s' % (f, e.replace('\n', '\n  ')) for f, e in out.items() if e and f not in known]
    bad += ['%s compiles now: take it off tests_compile_open.txt' % f for f, e in out.items() if not e and f in known]
    bad += ['tests_compile_open.txt lists %s, which is no test of %s' % (f, ' or '.join(TESTS)) for f in known if f not in out]
    print('native64_unit tests: %d of %d compile, %d listed open, %d fault(s)' % (sum(not e for e in out.values()), len(out), len(known), len(bad)))
    return bad

def main(a):
    if a not in ([], ['--selftest']): print(__doc__ or open(__file__, encoding='utf-8').read().split('import')[0]); return 2
    clean = []; jobs = max(1, min(3, int(os.getenv('BSP_CHECK_JOBS', '3'))))
    code, out = build_run('clean', clean)
    print('native64_unit: ' + (out.strip().splitlines()[-1] if code == 0 and out.strip() else 'FAILED (exit %d)\n%s' % (code, out)))
    stale = tests_compile(jobs); print('\n'.join(stale))
    if code or stale or not a: return 1 if code or stale else 0
    # plant of the test compile: the cost of a unit written through the old member (U4b moved it into units::RoleState; stage.cpp kept it, no check built it)
    caught = 'cost' in compile_test('tests/ai/stage.cpp', ('    u->poseIsFresh = 1;\n', '    u->poseIsFresh = 1;\n    u->cost = 1.0f;\n'))
    print('native64_unit plant %-38s %s' % ('a test that no longer compiles:', 'caught' if caught else 'NOT CAUGHT'))
    wrong = not caught
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for (name, plant), (code, out) in zip(PLANTS.items(), ex.map(lambda p: build_run('plant ' + p[0], clean, p[1]), PLANTS.items())):
            caught = code == 1 and plant[3] in out                            # 1 = the test ran and found it; a build error (2) proves nothing
            wrong += not caught
            print('native64_unit plant %-38s %s' % (name + ':', 'caught: ' + next((l for l in out.splitlines() if plant[3] in l), '') if caught else 'NOT CAUGHT (exit %d)\n%s' % (code, out[-1500:])))
    print('native64_unit selftest: ' + ('%d plant(s) not caught' % wrong if wrong else 'ok'))
    return 1 if wrong else 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
