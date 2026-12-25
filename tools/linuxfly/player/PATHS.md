# What a player does, and which flight does it (review of train 5, 25.12)

"before" = the flights there were at 6efcbb149 and in the branches on top. "now" = the flight of this folder (flights.txt; P_...) or of tools/win4060/flights/PLAYER_QUIT.sh (PQ_...).
None of the new flights has been flown yet. Two gaps stood behind every other one: **no flight pressed Accept**, and **every flight was ended by its own script**
(`end`, `end=1`: quit_all at once; Windows: the stop event, exit 98), so WinMain's return and the atexit functions of the game never ran in a test.

| # | what the player does | before | now |
|---|---|---|---|
| 1 | Options > Accept (Game, Audio, Video) | never: pages opened, Escape; one change thrown away | P_APPLY_GAME, P_APPLY_AGAIN, P_APPLY_ALL, PQ_apply |
| 2 | quits: QUIT in the menu | never (script end / stop event) | P_QUIT, end of nearly every P_ flight, PQ_quit |
| 3 | quits: pause > EXIT GAME | never | P_EXIT_MISSION, P_TWO, P_DUEL ..., PQ_mission |
| 4 | quits: the window's close button, in the menu / a mission / while loading / in a film | never | P_CLOSE, P_CLOSE_MISSION, P_CLOSE_LOADING, P_FILM_CLOSE, PQ_close |
| 5 | another language, then the next start in it | never (one language flown by hand) | P_LANGUAGE, P_LANGUAGE2 |
| 6 | full screen / size: keep, do not keep, no answer | never | P_SCREEN_YES, P_SCREEN_NO, P_SCREEN_WAIT |
| 7 | the game is lost: "restart mission?" | never as a flight's aim (linux_verdict calls it ENDED, no pass) | P_LOST |
| 8 | the mission is won, debriefing, unlocks, then the next mission | debrief_fly (won, back in the menu, then `end=1`), no second mission | P_WON |
| 9 | "continue from the checkpoint?" answered in the menu | the load alone, by a test key (resume=1) | P_CONTINUE (YES), P_CONTINUE_LATER (the next start), P_CONTINUE_NO |
| 10 | two or three missions in one start | MENU_MOUSE (three skirmishes, Windows); no campaign, no Linux | P_TWO; **with ships burning at the change**: M_RESTART, M_MENU, M_NEXT (won, debriefing, next), M_NEXT_BSM (BSM 6 > 7), M_USN, M_PRCP, M_LOAD, M_TEN (ten changes); Windows: flights/TWO_MISSIONS.sh |
| 11 | the profile screen: a new name, the same one again | Windows, every flight (one Enter); Linux never | P_PROFILE, P_PROFILE2, P_PROFILE_NEW (deleted, another one made) |
| 12 | films on, skipped by hand | never hidden (films=0) | P_FILMS, P_FILM_CLOSE |
| 13 | alt+tab, minimised | `focus` gained only | P_ALTTAB |
| 14 | Options out of the pause menu, Accept, on with the mission | MENU_MOUSE opens and leaves the page | P_PAUSE_OPTIONS |
| 15 | RESTART MISSION | CHECKPOINT (Windows) | P_RESTART |
| 16 | Skirmish: Duel, Siege, Island Capture | MENU_MOUSE, SIEGE_REL (Windows); Linux never | P_DUEL, P_SIEGE, P_ISLAND |
| 17 | Training, Post-war | TRAINING (Windows), X_SINGLE (Post-war, Linux) | P_TWO |
| 18 | a controller plugged in: the Options keep what was changed (nothing is asked) | never | P_APPLY_PAD |
| 19 | Controls page: a key bound anew, the changes accepted, the next start | opened only (X_OPTIONS) | P_CONTROLS, P_CONTROLS2 |
| 20 | a save folder that may not be written / a full disk | never | tests/lx_start (case locked: bsp.sh says it and does not start the game); full disk: mem_review save_disk (no game) |
| 21 | the desktop ends the game (log out, SIGTERM); the game killed in a mission, then the next start | never judged | P_TERM, P_KILL, P_AFTER_KILL |
| 22 | save in one start, load in the next | S_SAVE + S_LOAD, m6_saveload, CHECKPOINT | the same |
| 23 | every list of SINGLE PLAYER, library, credits | X_SINGLE, X_LIBRARY, MENU_SIDE | the same |
| 24 | unit selection before a mission | UNITSEL (Windows), R_m3 (one page) | the same; every P_ flight with `pearl` clicks through it; BACK from the page behind it: P_BACK |

**M_ flights: two missions in one start** (crash of 25.12: BSM 6 won, then BSM 7; every flight before flew one mission and never saw it). Ships burn when the mission is left, so that effects of ours are alive;
a flight in which none was (`effects let go` missing) fails, it proves nothing. The game names what outlives its mission (`BSPCHECK effects outlive the mission`, own/effects/live_effects.cpp). Fly them with
`FLY_ENV="G64_FREE_FILL=1"` (freed memory is filled: a stale address stops at once). Shown on the A40 on 25.12: the build without the fixes fails five of five, the fixed one passes.

Still without a flight: a second monitor (`--monitor`, one screen in Xvfb); the size list of the Video page (Xvfb offers one size); the game killed in the middle of
a save (mem_review save_disk covers the files); a pad pulled out in a mission; multiplayer pages (nobody to play with); Escort and Competitive.

## What runs only the FIRST time of a profile (25.12)

Every flight without `after:` begins with a new profile. But until 25.12 the runner gave each one an options.txt, and the judge looked at the top fields of a save only:
a win, an unlock, a hint or a key that was not kept went unseen. "judged" = what the judge now asks of the save.

| # | first time of | flight | judged |
|---|---|---|---|
| 1 | no options.txt; an empty one; one that cannot be written | P_FIRST, P_FIRST2; P_EMPTY; one that cannot be written: tests/lx_start (locked: bsp.sh says it and does not start the game). Windows: every PQ_ flight (its launcher makes the file) | language and size in options.txt; no file; the game's own first start |
| 2 | Accept with HardwareReported = 0 | P_APPLY_GAME, then P_APPLY_AGAIN with 1; PQ_apply | quick HardwareReported=true |
| 3 | no save/0; a second player after the first | P_PROFILE, P_PROFILE_NEW, P_NEW_SECOND | saves whole, marked valid; nothing of the first player |
| 4 | the first win, the next mission open | P_WON, P_WON_NEXT, P_NEW_WON | mission_completed and count of IJN01; the next start opens IJN02 |
| 5 | the first unlock, shown once | P_WON goes through the pages; no flight has a mission that surely unlocks something | gap: mem_review new_player only |
| 6 | a hint, shown once | P_FIRST, P_FIRST2 | AllSeenHints has some, none twice |
| 7 | the first checkpoint and its load | P_CONTINUE (one start), P_CONTINUE_LATER (the next), S_SAVE + S_LOAD (two) | CONT / CKPT lines, saves whole |
| 8 | a key bound anew | P_CONTROLS, P_CONTROLS2 | the key stands in the save |
| 9 | medals, score table; DownloadedContent | P_WON; none (no content to buy) | gap: mem_review only |
| 10 | profiles/airgroup_presets.ini | P_CONTINUE (JM05: the player has a carrier) | the file is there, not empty |
| 11 | bsp.sh for a player (screen size, self-test, marks) | none: a hidden flight has no player's window | gap: tests/lx_start (stand-in game) |
