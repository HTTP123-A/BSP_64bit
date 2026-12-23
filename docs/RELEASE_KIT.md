# Release kit (tools/release)

Commands for the work that comes back with every build, every model bundle and every page update.
Each command first makes its checks. If one fails it prints `REFUSED: reason`, ends with exit code 1 and changes nothing.
Every command that changes something takes `--dry`: it makes the checks and shows what would happen.

Paths, the web host and private names are not in git. They stand in `local.json.release` in the main checkout (example: `tools/release/config.example.json`).

## The page: web.py

    python tools/release/web.py show
    python tools/release/web.py done "text" [--row "part of the row"]     new line in "Vừa xong"; --row takes the finished row out
    python tools/release/web.py row "part of the row" --pct 40 --note "text"     also --text --effort --eta --risk
    python tools/release/web.py add D "text"                              new row in a group (A to F)
    python tools/release/web.py now "part of the line" "new text"         a line of "Đang làm gì"; --drop removes it; "-" makes a new one
    python tools/release/web.py pic FILE "caption"                        the page shows the six newest
    python tools/release/web.py news "text"                               only the log of the day, not on the page
    python tools/release/web.py push

Texts are Vietnamese. Refused: lost letters (`C?i`), a wrong code page, names, addresses, paths, keys, the word PRIVATE, a text that looks cut.
`push` makes the pages, looks for private words, checks that the rows and the time are really on the page, sends the files and compares them on the host.
`show` and `push` warn when a "Đang làm gì" line names an older build than the installed one.

## A model or data bundle: bundle.py

    python tools/release/bundle.py fly NAME OVERLAY [--mission USN05 --play 100] [--with TEST_SCRIPTS] [--on win4060|lg]
    python tools/release/bundle.py status NAME
    python tools/release/bundle.py install NAME OVERLAY --note "what the player gets" [--unseen "FILE=reason"]

OVERLAY is laid out as the game folder (`models/...`, `scripts/...`). The test package is the installed build plus the overlay.
Scripts that are only for the test go into `--with`; they are never installed.

- **Was each file used?** Before the flight all overlay files get an old access time on the test machine. After it, a file with a new time was read.
  A control file that the game never reads goes along. If it counts as read too, the proof is worth nothing and the flight is INCONCLUSIVE.
- Fly again with another mission for the files nobody read: the results add up. A file that no flight can reach needs `--unseen` with a reason; the reason goes into the install log.
- `install` is refused when the overlay was changed after the flight, or when the game has a newer version of one of its files (the bundle would undo other work).
- Settings: one `--extra name=value` for each. A `;` is refused, because the shell cuts there without a word.

## A release: release.py

    python tools/release/release.py build B10.105 [--jobs 6]      long: run it in the background
    python tools/release/release.py fly B10.105
    python tools/release/release.py status B10.105
    python tools/release/release.py install B10.105 --note "what is new"

**build**: tree check (committed, no conflict, MOD_CHANGES.tsv up to date, holds the installed release), player.py, freeze copy, package, list of imports, start of the judge gate.
After a stop the same command goes on at the next step. `--from STEP` does a step and all after it again. It never writes over an old freeze or package.

**fly**: smoke (IJN12), torpedoes (USN10), missiles (TRN9), hidden, shared over the test machines. Game data that differ from the main PC are synced first.
After each flight the machine is asked which exe, package, data and mission it really ran. Something else than meant is INCONCLUSIVE, never PASS. Only missing flights are flown.

**install** needs all of these, and there is no switch to skip one:
- no game runs on the main PC (playing.py says exactly 1)
- the gate says PASS, for the commit the package was built from
- the three flights passed with this exe on the game data of now
- no new private word in the tree to publish

Then: copy of the saves, snapshot, install_pkg.sh, comparison of every file, branch `main`, branch `publish`, one line in the handoff. It never pushes; the owner does.
If it stops after the game was installed, give the same command again.

## Where results are

`out/release/*.json` in the release tree (steps, flights), `out/w4060/<flight>/` (logs, pictures), one line for each flight in the status file of the agents.

## Tests

`python -B tools/release/test_release.py`: planted faults for every refusal, in a made-up game and repository, no network, about half a minute.
`--quick`: the part without child programs, under a second; player.py runs it with each build.
