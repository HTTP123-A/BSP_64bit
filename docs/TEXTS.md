# Player texts: where they come from, how to change them, what checks them

Five languages: English, Vietnamese, Japanese, Chinese (Taiwan), Thai. Nothing is changed in the game data folder; every text goes through a data layer.

## Order of the data layers (build_release.py)
`newmis` -> `sweepdata` -> **`mistext`** -> **`brief`** -> `loctext` -> `lua_fix` -> `modebox` -> `mislogic` -> **`escort`** -> **`objrows`** -> `loc` (layer 22); `tools/checks/layer_order.py` checks the script layers of this row. `mistext` and `brief` are new (24.12) and work in place on the stage:

    python -B tools/mistext/layer.py --src STAGE --out STAGE --in-place
    python -B tools/brief/layer.py   --src STAGE --out STAGE --in-place

`objrows` (25.12) writes three interface files that no other layer touches; it goes with the program of the same version (`own/menu/objective_pages.h`), never without it:

    python -B tools/loc/objective_stage.py --src STAGE --out STAGE --in-place

`BSP_GAME` names the clean game under the overlay. `text_checks.py` runs after `loctext` (before it K2 finds an author's test message that `loctext` takes out). `escort` (25.12: places of the Escort maps, one trigger in escort901) runs after `mislogic`, `mapedge` and `ijnwin`: `BSP_STAGE_OUT=STAGE BSP_GAME=GAME python -B tools/scale_release_stage/escort_layer.py`; it changes no text. `loc` must come last: it reads the texts the other two leave behind. Where `mistext` / `en_polish.tsv` say what a script does, `mislogic` leaves the script's number alone (25.12: IJN06, IJN26, USNCV, ESMP07, JM12, USDA).

## Which file to edit
| What | File |
|---|---|
| A text that means the same in every mission that shows it | English `data/loc/en_polish.tsv` (id, en, reason), translations `data/loc/<lang>.tsv` (id, src, text) |
| One mission needs its own sentence (another number, other ships) | `data/loc/mission_own.tsv` (mission, slot, old, new, reason) + the translations under the new sentence's own `L.<hash>` |
| A key that a script shows and no text file has | `data/loc/added_keys.tsv` |
| A script line that glues a sentence to a number, so it cannot be looked up | `tools/loc/loctext_patch.py` (`luaLocText("Ships lost: %1", n)`, a layer after `mistext` and `brief`) |
| Another piece of a script line that makes a text wrong | `data/loc/script_fix.tsv` (not a line that `sweep_edits.py` or `loctext_patch.py` changes: `tools/checks/layer_order.py`) |
| Names over ships and buildings | `data/loc/labels.tsv`, Japanese ships in kanji `data/loc/shipnames.tsv` |
| Terms | `data/loc/glossary/<lang>.tsv` (en, use, avoid) and `data/loc/glossary.tsv` (term, lang, approved, also); `tools/checks/loc_words.py` T3 keeps the two from saying different things |
| A translation that says a term in other words, with the reason | `data/loc/glossary_allow.tsv` |
| The new missions (WW2..., PW...) | `tools/newmis/texts.py`, `tools/newmis/loc.tsv`, `tools/newmis/lua/*.lua` |
| The number in an objective and the script line it comes from | `data/loc/objective_numbers.tsv` (mission, id, number, source, expr) |
| Why a briefing lists another number of objectives than the script | `data/loc/objective_list_exceptions.tsv` |

`python -B tools/loc/strings.py --data STAGE/overlay` rebuilds `data/loc/strings_en.tsv` (every text the player can see). Thai: `|` marks a place where a line may
break, a space is a real space.

## Checks
`python -B tools/loc/text_checks.py --data STAGE/overlay --game CLEAN_GAME --plant` (about 20 s): K1 raw key or maker's text, K2 all five languages (names of `english_allow.tsv` stay English), K3 number in
the text = number in the script, K4 digits lost, K5 English left over, K6 glossary and marks, K7 boxes, K8 briefing list = script list, K9 key without a text,
K10 a corrected text hidden by a later English file, K11 a survival goal turned round, K12 letters of a foreign script, K13 a time limit lost,
K14 every objective and hint fits its place on the pause menu, the result page and the briefing (needs `objrows`; three lines at most, the frame, the groups and the hint have room), N1 unknown
call that shows a text. Each has a plant that must be caught. `tools/mistext/layer.py --out STAGE --check --plant` (M1-M5) and
`tools/brief/layer.py --out STAGE --check --plant` (B1-B4) check the two layers. `python -B tools/checks/loc_words.py --selftest` needs no stage: one wording per
term, no English word left over, no letters of another language, the two glossaries agree.

### Survival goals (K11)
The player's own ships are "kept", never "not sunk": an order "do not sink ..." names an enemy. K11 reads every text of the game (missions, multiplayer, menus).
| | write | never |
|---|---|---|
| en | Keep both ... afloat! / Keep at least 6 of the 9 ... afloat! | Do not sink ... / Don't lose both ... (= one may go) |
| vi | Giữ cả hai ... nổi! / Giữ ít nhất 6 trong 9 ... | Đừng đánh chìm ... / Không để mất cả hai ... |
| ja | ...をどちらも守り抜け！ / 9隻のうち6隻以上を守り抜け！ / 1隻も失うな！ | ...を沈めるな / 6隻以上を失うな / 2隻とも失うな |
| zh-TW | 保住 ... 兩艘 / 至少保住 6 艘 ... | 不要擊沉 ... / 不得同時失去 ... |
| th | รักษา ... ให้รอดทั้งสองลำ / อย่าเสีย ... แม้แต่ลำเดียว | อย่าจม ... / อย่าเสีย ... ทั้ง 2 ลำ |

A ship that really must not be sunk (to be captured) goes into `SINK_OK` in `text_checks.py` with the reason.

`python -B tools/loc/bitflip.py BASE [REV]` lists lines that differ from another commit in single flipped bits: damage by faulty memory, not an edit. Run it on
every text change made on a machine whose memory is in doubt, and write the tables twice and compare.

`python -B tools/loc/mission_texts.py --data STAGE/overlay --game CLEAN_GAME --dossier DIR` writes one page per mission with all its texts, for reading.
