AUTOMATIC TRAIN: merge, build, check, test, compare, package. Installing stays with the coordinator.

    python -B train_auto.py --name T4            the same line again goes on after a restart or a stop
    python -B train_auto.py --name T4 --to check dry run: merge, compile, static checks, switch file; no game is started
    --skip BRANCH=reason                         leave a branch out        --redo gate    forget this step and all behind it

Result: obj/trains/T4/REPORT.txt, log.txt, state.json, freeze/ (checksums), BSP64/ (package); branch auto/T4 with boot/train4_replace.ini.

What is taken: autotrain/branches.tsv. Heads are read once, at the start of the train: what is committed then is in.

FOR WRITERS: one file clean/own/<subject>/switches.tsv, columns with tabs:
    planes_traffic	on	tested, 41 functions
    00522F10	off	takes one argument too many
    physics	off	waits for the pictured battles	whole
  key = the switch (name in REPLACE / GAME_MEMBER ...) or one address; on = tested against the exe, may run in battle; off = keep off; "whole" = only right as one piece, the gate never cuts it up.
  A new switch that stands in no such file stays OFF and is named in the report. Your line is stronger than the older switch file; a fault found by the checks or the gate is stronger than your line.

Conflicts: modules.json is joined by module, lists (.tsv, .ini) by line, tests of the writers (clean/tests) keep the earlier text. Any other conflict leaves the whole branch out. A branch that does not compile is left out too.

Gate: a STOP that names one of our functions switches it off. Freeze, wrong end, dark picture, STOP without a name, 1.35 times slower than the installed build beside it: repeated once, then halved down to a part or a function.
A program that does not leave after its stop event is never ended by force: the train stops and says so.

Files: common (folders, state), merge, cache (compiler results by content), compile_tree, build (library, link, freeze), checks, switches, game (one run), gate, compare, package, report, steps (order).
