# B20.11 menu objective audit

## Scope and files

Read the B20.11 overlay over C:\BSP\BSP_Source\out\game_clean_b207. The stock directory in the request was absent. No release or stock files changed. All paths below are relative to tools/scale_release_stage unless specified.

- objectives_menu.tsv lists 155 single-player mission IDs across seven groups, including the 14 Training ranges and WW2DMST, WW2RPLT, WW2SAVO, WW2TASS and PW02. PW04 exists on disk but is absent from this menu. Sixteen missions have no parsed secondary or hidden slots.
- objectives_audit.tsv records the release before edits. There are 182 secondary and 139 hidden HUD slots, 311 briefing lines and 137 hints. English, Vietnamese, Japanese, Traditional Chinese and Thai come from the release tables. Thai glyph clusters are decoded and soft breaks removed. Slots use script numbering, including the USN19 random event indices. Identical alternative tables in IJN06 and IJN10 count once.
- The what and where_when columns are English keyword screening, not independent semantic judgments in each language. The hint column checks presence. Logic combines release ledger notes, objective_conditions.tsv and targeted Lua review. The completed and failed columns are script line numbers. Evidence excerpts show completion sites followed by failure sites. A nearby guard alone does not prove every callback or branch is reachable.
- objectives_revisions.tsv shows the proposed five-language output for 29 keys used in 31 places. The tracked build inputs are data/loc/en_polish.tsv and the four translation TSVs, plus tools/newmis/texts.py, lua/ww2_denmark_strait.lua and loc.tsv under tools/newmis. English polish keeps the original literal lookup keys. The requested layer 20 source and README were absent from this branch. The release objectives_text_changes.tsv is an output ledger. Direct layer 20 integration remains unverified.

## Notable corrections

JM03 needs a player torpedo hit, not a sinking. LOMP03 spawns I-168 despite the I186Objective table name. USN10 needs Kirishima below 75%, ESMP01 accepts Yorktown at 45%, and WW2DMST accepts Bismarck at 80%. PRCP05 now gives the fortress order before Musashi sinks. PRCP07 needs Tama sunk before the last freighter. IJN21 and USNRM01 use personal scores. Other edits clarify air targets and shorten clues.

## Checks from the repository root

- python -B tools/scale_release_stage/audit_objectives.py --write --plant returned 1 on the release. It caught all seven in-memory plants (one blank per language, deleted HUD, deleted hint). All extracted lines have five texts. 317 of 321 slots have completion calls. All 137 hidden slots with completion calls have hints.
- JM14 activates hidden 1 but CheckHiddenObjective adds primary 4 when the convoy escorts are gone. USNRM01 hidden 1 has failure paths only. Both lack hint lines. pending_hidden_hints.tsv holds five-language proposals pending gameplay fixes. They are not staged, to avoid promising impossible awards.
- TRN1 and TRN3 define an air-defense secondary without an award call. JM06 has a secondary 3 add in luaJM6AddSec with its definition commented out. No gameplay changes made.
- python -B tools/scale_release_stage/check_objective_revisions.py --write passed all five languages, placeholder comparisons and 130% character limits. All 27 polish keys matched release English translation hashes and none was shadowed by .lan1.
- CHƯA THỬ for the full data stage, rendered HUD widths and in-game checks. No game run. Further native-language review and coverage of indirect Lua calls remain open. The audit is specific to B20.11 and does not interpret arbitrary Lua.
- Commit blocked. Git denied creation of the linked worktree index.lock and both approval requests failed. Changes remain in objaudit. No push.
