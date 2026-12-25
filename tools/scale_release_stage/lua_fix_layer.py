"""Build a separate Lua overlay with: python -B lua_fix_layer.py OVERLAY OUT.

OUT is a fresh layer directory. Preserve the original bytes and newline style.
The offline checker uses the same transformation without writing game files.
Order: after sweep_layer.py and loctext, with their output in OVERLAY (tools/checks/layer_order.py). Six files have the
same fault in both layers; sweep_layer.py counts the old text and stops if this
layer cured it first. This layer accepts a text that is cured already.
A fault that is neither cured nor known (the script changed) fails: missed().
--selftest needs no game files.
"""
import argparse
from pathlib import Path
import re
import sys


# Match complete fragments, including the consumer where spelling is ambiguous.
EDITS = {
    "commandhelpers": [
        ("PilotSetTarget(entity, target, attacktype)", "PilotSetTarget(entity, target, attackType)"),
        # luaMissionCompleted ran a program of that name from the game folder on every mission won (stood in the mod's base data)
        ('os.execute("sus_prog.exe")', "-- no program is started here"),
        # random() and luaRnd() without arguments give a whole number 0..32767, not 0..1 (tools/checks/random_use.py): a ship behind smoke was never
        # seen, not by the best radar either; and the six waits "0.1 + luaRnd()" of the delayed helpers were up to nine hours, not a second (CHG07: seaplanes came minutes late)
        ('["see"] = (random() < p)', '["see"] = (random(0, 1000) / 1000 < p)'),
        ("local delay = 0.1 + luaRnd()", "local delay = 0.1 + luaRnd(0, 1000) / 1000"),
    ],
    # random() with three arguments gives nothing: always the last of the three directions
    "02_mi": [("local dir = random(1,2,3)", "local dir = random(1,3)")],
    "pc_cargo": [("Mission.Music = MUSIC_ACTIOM", "Mission.Music = MUSIC_ACTION"),
                 ("Mission.Music = MUSIC_TENSIO", "Mission.Music = MUSIC_TENSION")],
    "jm03": [("GetGuiname(unit)", "GetGuiName(unit)")],
    "jm04": [("elseif not nmi or nm2 then", "elseif not nmi or nmi2 then")],
    "jm05": [("Mission.AirGroupDelay = truen", "Mission.AirGroupDelay = true"),
             ("elseif navPoint == 3 then", "elseif Navpoint == 3 then"),
             ("SetForcedReconLevel(unit, 0, PARTY_JAPANESE)",
              "SetForcedReconLevel(enemysub, 0, PARTY_JAPANESE)")],
    "jm06": [("not luaGetScriptTarget(Mission.AttackingDD).Dead and luaJM6IsInRecon(unit)",
              "not luaGetScriptTarget(Mission.AttackingDD).Dead and luaJM6IsInRecon(luaGetScriptTarget(Mission.AttackingDD))")],
    "jm09": [("local spawncoord = Mission.KikkaPos\nspawncoord.z = spawncoord3.z + 500",
              "local origin = Mission.KikkaPos\nlocal spawncoord = {x = origin.x, y = origin.y, z = origin.z + 500}")],
    "jm11": [("function luaJM11AddStock(airfield)", "function luaJM11AddStock(airbase)")],
    "ijn_28_prelude": [("Mission.PlayerNear = tr", "Mission.PlayerNear = true")],
    "strike": [("trgs = MissionIJNShips", "trgs = Mission.IJNShips")],
    "mt_rng": [("luaSumTablesIndex(JapFleetA, JapFleetB, JapFleetC, JapFleetD, JapFleetE)",
                "luaSumTablesIndex(Mission.JapFleetA, Mission.JapFleetB, Mission.JapFleetC, Mission.JapFleetD, Mission.JapFleetE)")],
    "02_holding_ceylon": [("pship.Class.ID", "pShip.Class.ID")],
    "05_santa_cruz": [("pship.Class.ID", "pShip.Class.ID")],
    "smartweapons": [
        # luaSmartRand: the game's Lua counts in 24 bits, this product needs 46: the numbers went round in a circle of 1 to 64 (tools/checks/random_use.py).
        # 75 and 65537 stay within 24 bits and give all 65536 numbers. It stays one seed in SmartRandSeed: the C++ of the missiles puts it back (src/shared/msl_dryhost.h)
        ("SmartRandSeed = 12345 + math.floor((GameTime() or 0) * 1000) % 100000", "SmartRandSeed = 1 + math.floor((GameTime() or 0) * 1000) % 65536"),
        ("SmartRandSeed = (SmartRandSeed * 16807) % 2147483647\nlocal r = SmartRandSeed / 2147483647",
         "SmartRandSeed = (SmartRandSeed * 75) % 65537\nlocal r = SmartRandSeed / 65537"),
        ('"MSL Tomahawk kept "..tostring(t.Name)', '"MSL Tomahawk kept "..tostring(t and t.Name)'),
        ("if not plane or plane.Dead or target.Dead then",
         "if not plane or plane.Dead or not target or target.Dead then"),
    ],
    "chg_1_monster": [("not this.FinalMonsta.Dead or enemy)", "not this.FinalMonsta.Dead or Mission.Enemies)")],
    "competitive14": [("PilotMoveToRange(corsair, pos, 100)", "PilotMoveToRange(unit, pos, 100)")],
    "escort501": [("PilotRetreat(unit)", "PilotRetreat(plane)")],
    "bsm_03_running_the_palawan_passage": [
        ("if table.getn(Mission.GyioGang) ~= 0 then\nfor idx,unit in pairs(Mission.GyioGang) do",
         "if table.getn(Mission.GyioGang) ~= 0 then\nlocal zone = luaGetZone()\nfor idx,unit in pairs(Mission.GyioGang) do")],
}
for stem in ("jm07", "prcpjm07"):
    EDITS[stem] = [("Mission.FirstChangeDone = ture", "Mission.FirstChangeDone = true")]
for stem in ("jm04", "11_tengo"):
    EDITS.setdefault(stem, []).append(("STANCE_HOLDFIRE", "STANCE_HOLD_FIRE"))
for stem in ("prcp_13_iwojima", "usn_13_battle_of_iwo_jima"):
    EDITS[stem] = [("FailurePrim253()", "FailurePrim53()")]


def fix(rel, text):
    stem = Path(rel).stem.lower()
    if not rel.lower().startswith(("scripts/global/", "scripts/missions/")):
        return text
    nl = "\r\n" if "\r\n" in text else "\n"
    for old, new in EDITS.get(stem, ()):
        pattern = r"(?m)^(?![ \t]*--)([ \t]*)((?:(?!--)[^\r\n])*?)" + r"\r?\n[ \t]*".join(
            re.escape(line) for line in old.splitlines()) + r"(?!\w)"
        text = re.sub(pattern, lambda m: m[1] + m[2] + new.replace("\n", nl + m[1]), text)

    if stem == "commandhelpers":
        # Only the completion camera lacks the local. The failure camera has its own.
        before, found, rest = text.partition("function luaMissionCompleted_CamRound()")
        body, end, tail = rest.partition("\nfunction ")
        if found and "local uType =" not in body:
            body = re.sub(r'(?m)^([ \t]*)(local size = Mission\.MissionComplParams\.Size)',
                          lambda m: m[1] + "local uType = luaGetType(Mission.MissionComplParams.Ent)"
                          + nl + m[0], body, count=1)
            text = before + found + body + end + tail
    if stem.startswith("islandcapture"):
        text = text.replace("MissionAISetDefendResourcePercent(0.3)", "AISetDefendResourcePercent(0.3)")
    # luaGetCheckpointData(category, tablename) ignores the third argument.
    text = text.replace('luaGetCheckpointData("CheckPoint", "Num", chckNum)',
                        'luaGetCheckpointData("CheckPoint", "Num")')
    # The checkpoint number is unused by all three restore functions. Keep
    # the argument position for the party in JM10.
    if stem in ("jm03", "jm06", "jm10") and text.count("chkPointNum") == 1:
        text = re.sub(r'(luaJM(?:3|6|10)RestoreUnits\()num([,)])', r'\1nil\2', text)
    if stem == "competitive05":
        # The first wave has no loop index. The factory only uses tableindex.
        text = re.sub(r'luaQAC5SpawnOhkaCarrier\(([123]), i\)', r'luaQAC5SpawnOhkaCarrier(\1, nil)', text)
    # Some builds omit these callbacks. Never enqueue a nil timer or call
    # a missing UI helper, but preserve the callback when present.
    if stem in ("jm01", "08_engano", "05_philippine_sea", "jm05", "jm07", "prcpjm07",
                "prcp_06_2ndbattle", "usn_06_guadalcanal_2nd_battle"):
        text = re.sub(r'(?m)^([ \t]*)((?:luaDelay\((luaJM1ReminderDlg3|luaUSFleet),\d+\))|'
                      r'(?:(luaESMP05SetChangeableGUIName|luaJumpinMovieSetCurrentMovie)\([^\r\n]*?\)))(?=[ \t]*(?:--|\r?$))',
                      lambda m: m[1] + "if " + (m[3] or m[4]) + " then " + m[2] + " end", text)
    # In these waves SpawnNew reads spawncoord directly. The other two
    # coordinates are undeclared and the temporary list is never consumed.
    if stem in ("jm16", "prcp_13_iwojima", "usn_13_battle_of_iwo_jima",
                "prcp_11_patrol", "usn_11_protecting_iowa", "usn_16_endgame_at_kure"):
        text = re.sub(r'(?m)^[ \t]*table\.insert\(coordtbl, spawncoord[23]\)[ \t]*\r?\n', '', text)
    if stem in ("kan_kes", "mt_rng", "sf_dash", "strike"):
        # Easy difficulty uses the same carrier as the adjacent normal branch.
        text = re.sub(r'SetAirBaseSlotCount\(unit, 1\)(\s+elseif Mission\.Difficulty == 1 then\s+'
                      r'SetAirBaseSlotCount\((FindEntity\("[^"]+"\)),)',
                      r'SetAirBaseSlotCount(\2, 1)\1', text)
    if stem == "def_aleutians":
        text = re.sub(r'(if Mission\.JapAF and not Mission\.JapAF\.Dead [^\n]+\n[^()]*luaAirfieldManager\()unit,',
                      r'\1Mission.JapAF,', text)
    if stem == "usn_final_battle":
        text = re.sub(r'if unit and not unit.Dead then(\s+)for idx,unit in pairs\(Mission.Airfields\) do',
                      r'for idx,unit in pairs(Mission.Airfields) do\1if unit and not unit.Dead then', text)
    if stem == "escort501":
        # The disabled line above each order names the carriers of that loop's own side.
        # Both orders named the American ones: the Japanese planes landed on them.
        text = re.sub(r'(?m)^([ \t]*)--(local cv = luaPickRnd\(luaRemoveDeadsFromTable\(Mission\.(?:US|IJN)CVs\)\))(\r?\n)'
                      r'[ \t]*PilotLand\(unit, luaPickRnd\(luaRemoveDeadsFromTable\(Mission\.USCVs\)\)\)',
                      r'\1\2\3\1if cv then PilotLand(plane, cv) else PilotRetreat(plane) end', text)
    if stem == "usn_1_pearl":
        text = re.sub(r'(if luaGetDistance\(Mission.OklahomaKillers, Mission.WestVirginia\) > 2000 then\s+)Kill\(unit,true\)',
                      r'\1Kill(Mission.OklahomaKillers,true)', text)
    if stem == "competitive09":
        text = re.sub(r'(?m)^([ \t]*)(if \(tPlayerPlanes ~= nil\)[^\n]+\n)'
                      r'[ \t]*local i = 0\s+local nBool = false\r?\n',
                      lambda m: m[1] + "local i, nBool = 0, false" + nl + m[1] + m[2], text)
    if stem == "bsm_09_battle_of_the_coral_sea":
        # luaEscortsAttack assigns the same target to all live escorts.
        text = re.sub(r'(?m)^([ \t]*)if luaGetDistance\(cv, closest\) >= 9000 or '
                      r'\(luaGetScriptTarget\(unit\) == nil or luaGetScriptTarget\(unit\).Dead\) then',
                      lambda m: m[1] + "local escortTarget = luaGetScriptTarget(luaRemoveDeadsFromTable(Mission.JapEscorts)[1])"
                      + nl + m[1] + "if luaGetDistance(cv, closest) >= 9000 or not escortTarget or escortTarget.Dead then", text)
    # Hoist only locals used after the if block that assigns them.
    scopes = {
        "siege10": ("if (Mission.HQs[1].Party ~= PARTY_JAPANESE) then", "pTarget"),
        "competitive902": ('if Mission.Type == "ships" or Mission.Type == "submarines" then', "movietarget"),
    }
    if stem in ("prcp_01_eastern", "usn_01_battle_of_eastern_solomons",
                "prcp_07_tarawa", "usn_07_invasion_of_tarawa"):
        scopes[stem] = ("function luaCheckStocks()", "AFStock, AFStock2" if "local AFStock2 =" in text else "AFStock")
    if stem in scopes:
        anchor, names = scopes[stem]
        if anchor in text and all("local " + n + " =" in text for n in names.split(", ")):
            before, rest = text.split(anchor, 1)
            body, end, tail = rest.partition("\nfunction ")
            for name in names.split(", "):
                body = body.replace("local " + name + " =", name + " =")
            declaration = "local " + names
            if anchor.startswith("function"):
                head = anchor + nl + "\t" + declaration
            else:
                head = declaration + nl + before.split("\n")[-1] + anchor
            text = before + head + body + end + tail
    return text


# The faults that fix() cures outside EDITS: none may be left in its result.
LEFT = {
    "jm03|jm06|jm10": r"luaJM(?:3|6|10)RestoreUnits\(num\b",
    "competitive05": r"luaQAC5SpawnOhkaCarrier\([^,]*,\s*i\s*\)",
    "kan_kes|mt_rng|sf_dash|strike": r"SetAirBaseSlotCount\(\s*unit\s*,\s*1\s*\)",
    "def_aleutians": r"if Mission\.JapAF and[^()]*luaAirfieldManager\(\s*unit\b",
    "usn_final_battle": r"if unit and not unit\.Dead then\s+for idx,\s*unit in",
    "escort501": r"Pilot(?:Land|Retreat)\(\s*unit\b",
    "usn_1_pearl": r"OklahomaKillers, Mission\.WestVirginia\) > 2000 then\s+Kill\(\s*unit\b",
    "bsm_09_battle_of_the_coral_sea": r">= 9000 or \(?\s*luaGetScriptTarget\(\s*unit\b",
}
LEFT_ALL = r'\bMissionAISetDefendResourcePercent\b|luaGetCheckpointData\("CheckPoint", "Num", chckNum\)'


def tokens(old):
    """a pattern of this text with any spacing"""
    return r"\s*".join(re.escape(t) for t in re.findall(r"\w+|[^\w\s]", old)) + r"(?!\w)"


def missed(rel, text):
    """The faults of this file that are still in the result of fix(), with any spacing."""
    if not rel.lower().startswith(("scripts/global/", "scripts/missions/")):
        return []
    stem, out = Path(rel).stem.lower(), []
    code = re.sub(r"(?m)^[ \t]*--[^\r\n]*", "", fix(rel, text))
    for stems, pattern in list(LEFT.items()) + [(stem, LEFT_ALL)] + [(stem, tokens(old)) for old, _ in EDITS.get(stem, ())]:
        if stem in stems.split("|"):
            out += ["%s: not cured: %s" % (rel, " ".join(m[0].split())) for m in re.finditer(pattern, code)]
    return out


def unused(texts):
    """The edits whose cure is in no result: {(stem, new text)}. A mission has up to three copies and not each has every fault."""
    todo = {(stem, new) for stem, edits in EDITS.items() for _, new in edits}
    for rel, text in texts:
        stem = Path(rel).stem.lower()
        if stem in EDITS:
            done = fix(rel, text)
            todo -= {(stem, new) for _, new in EDITS[stem] if re.search(tokens(new), done)}
    return ["%s: no copy has the fault or its cure: %s" % (stem, " ".join(new.split())) for stem, new in sorted(todo)]


def selftest():
    bad = []
    for stem, edits in EDITS.items():
        rel = ("scripts/global/%s.lua" if stem in ("commandhelpers", "smartweapons") else "scripts/missions/%s.lua") % stem
        for nl in ("\n", "\r\n"):
            old = nl.join("\t" + line for o, _ in edits for line in o.splitlines()) + nl
            cured = fix(rel, old)
            if cured == old or missed(rel, old) or fix(rel, cured) != cured or missed(rel, cured):
                bad.append(stem + ": not cured, or cured twice")
        for o, _ in edits:
            respaced = re.sub(r"([(),.=]) ?", r"\1  ", o)
            if respaced != o and not missed(rel, respaced):
                bad.append(stem + ": a respaced fault passes")
        others = [("scripts/missions/%s.lua" % n, "\n".join(o for o, _ in e)) for n, e in EDITS.items() if n != stem]
        if len(unused(others)) != len(edits) or unused(others + [(rel, old)]):
            bad.append(stem + ": a script without its fault passes")
    land = "\t--local cv = luaPickRnd(luaRemoveDeadsFromTable(Mission.%sCVs))\n\tPilotLand(unit, luaPickRnd(luaRemoveDeadsFromTable(Mission.USCVs)))\n"
    rel, retreat = "scripts/missions/multi/escort501.lua", "\tPilotRetreat(unit)\n"
    done = fix(rel, land % "US" + land % "IJN" + retreat)
    if "Mission.IJNCVs))\n\tif cv then PilotLand(plane, cv)" not in done or "--local" in done or missed(rel, done):
        bad.append("escort501: a Japanese plane lands on an American carrier")
    plants = {  # a respaced line that the edit no longer matches
        "escort501": "PilotRetreat(plane)\nPilotLand( unit, cv)", "competitive05": "luaQAC5SpawnOhkaCarrier(1,i)",
        "kan_kes": "SetAirBaseSlotCount( unit, 1 )", "islandcapture01": "MissionAISetDefendResourcePercent( 0.3 )",
        "usn_final_battle": "if unit and not unit.Dead then\nfor idx, unit in pairs(x) do",
        "bsm_09_battle_of_the_coral_sea": "if d >= 9000 or luaGetScriptTarget(unit) == nil then"}
    for stem, text in plants.items():
        if not any("not cured" in m for m in missed("scripts/missions/%s.lua" % stem, text)):
            bad.append("PLANT MISSED " + stem)
    print("\n".join(bad) or "OK lua_fix_layer selftest: %d files of edits, %d plants" % (len(EDITS), len(EDITS) + len(plants)))
    return int(bool(bad))


if __name__ == "__main__":
    if sys.argv[1:] == ["--selftest"]:
        sys.exit(selftest())
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("overlay", type=Path)
    parser.add_argument("out", type=Path)
    args = parser.parse_args()
    if not (args.overlay / "scripts/missions").is_dir() or args.overlay.resolve() in args.out.resolve().parents:
        parser.error("expected a source overlay and a separate new output directory")
    args.out.mkdir(parents=True)
    faults, texts = [], []
    for source in (args.overlay / "scripts").rglob("*.lua"):
        rel = source.relative_to(args.overlay)
        original = source.read_bytes().decode("latin1")
        patched = fix(rel.as_posix(), original)
        if patched != original:
            dest = args.out / rel
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(patched.encode("latin1"))
            print(rel)
        faults += missed(rel.as_posix(), original)
        if rel.stem.lower() in EDITS:
            texts.append((rel.as_posix(), original))
    faults += unused(texts)
    if faults:
        sys.exit("FAIL lua_fix_layer: a script changed, correct the edit\n" + "\n".join(faults))
