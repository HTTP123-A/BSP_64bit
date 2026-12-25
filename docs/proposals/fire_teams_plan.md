# Fire teams: hydrants and hoses for every warship (owner 23.12)

> Destroyers as Fletcher, cruisers 4-6 hoses, battleships and carriers 8-12, both sides. Fixed hydrants on the deck; the hose comes from the
> hydrant nearest the fire.

Status 23.12, branch `hoses` (from `shipproof` f34e48a6a): 183 classes in the table. Offline tests and the MSVC single units pass. **Not flown
yet, not compiled with g++ yet.** Left out: the 10 modern missile ships (EXCLUDED in `stations.py`).

## What is in place (no per-class code)

- **Rules:** `src/x64/clean/own/ships/fire_team.h`, plain C++. Test: `src/x64/clean/tests/fire_team/run.py --plant` (17 rule plants, 4 site plants).
- **Game side:** `own/ships/deck_crew.cpp` (posts, hoses, effects, frame check), `own/ships/repair.cpp` (where a section burns).
- **Data:** `own/ships/fire_team_classes.h`, written from the ship models by `tools/mod/fire_team/stations.py write`. `verify` holds it against the
  models, `verify --plant` runs 10 plants, `png DIR ids` draws top views (private: stock models, never into the repo).
- **Which hydrant, which stream (F5, 24.12):** each fire point has a list written from the ship model: per hydrant the hose, the arc and where the
  stream ends (at the first thing it meets, so never through the ship), ordered by metres of hose way + 3 x metres it ends short + 8 for a long stream.
  The game takes the first usable one. The stream is a chain of 3 m pieces along the arc (Effects 1172) with a splash at its end (1173).
- **Which hydrant, a fire near no fire point:** at run time the nearest free one within 25 m from which a hose can be laid with the nozzle within 12 m of the fire. When there
  is none, the nearest within 32 m, its stream reaching 30 m ("far"). A fire beyond that gets no hose. Before, the hydrants of each fire were fixed offline.
- **The deck under a hose:** each hydrant carries the free run (0-27 m) in 32 directions, measured on the model. No hose lies through a
  deckhouse, over an edge or in the turning circle of a gunhouse.
- **Budget:** hoses only on the 2 burning ships nearest the camera, within 600 m; at most `fire_hoses_total` (12) hoses over all ships, the nearer
  ship first. A hose is at most 16 strips. The plan runs every 0.5 s per burning ship.

## Hoses and hydrants by ship size

One hose = one team of two men, a nozzleman and a plugman at the hydrant.

| kind | hoses at once | hoses on one fire | hydrants |
|---|---|---|---|
| destroyer / escort | 2 | 1 | 8 (4 on the 51 m PC-461) |
| cruiser | 4 under 170 m, 5 under 195 m, 6 above | 2 | hoses + 8 |
| battleship, carrier | 8 under 215 m, 10 under 245 m, 12 above | 3 | 2 x hoses |

Up to 4 more hydrants are added beside fires that none of them reaches. Carriers have them on the catwalks where the model has one, else at the
deck edge, never in the landing strip; hybrid carriers also on the open bow or stern.

Sources for the size of the damage-control organisation:
- The destroyer battle bills (BuPers *Destroyers, Enlisted Billet Descriptions*, ch. 3 "Typical Battle, Watch, and Routine Bills", complements
  of 14 July 1945) give three parties, Damage Control Repair Party No. I, II and III. The 1630-ton bill has 22 billets across them, the
  2100-ton (Fletcher) 23, the 2200-ton 24. https://ibiblio.org/hyperwar/USN/ref/DD-Billets/DD-Billets-3.html
- A Navy damage-control rate training manual (DC 3&2; postwar, but the same Repair I / II / III numbering) has carriers also manning
  Repair VII (gallery decks, island) and hangar-deck parties, and splits Repair V on large ships. https://tpub.com/dc32/11.htm,
  https://tpub.com/dc32/13.htm
- For how fires were fought, see the BuShips War Damage Reports: the destroyer report on gunfire, bomb and kamikaze damage
  (https://history.navy.mil/research/library/online-reading-room/title-list-alphabetically/w/war-damage-reports/destroyer-report-gunfire-bomb-kamikaze-damage.html)
  and the index at https://ibiblio.org/hyperwar/USN/rep/WDR/index.html. Also "You Can't Beat 'Em If You Can't Sink 'Em", USNI
  *Proceedings*, March 1946.
- I have not found a WWII source giving a fixed count of repair parties for battleships and carriers. The hoses are the owner's numbers (8-12), not from a source; the first 5-6 were scaled from the
  destroyer figure (3 parties, 2 hoses shown) and the bigger ship's longer deck. **This needs a check against a BB / CV battle bill.**

## Open points

- See it in a flight: burning cruiser, battleship and carrier (line `hoses` of the train queue).
- The stream is not checked against the superstructure: on a big ship it may pass through a deckhouse.
- Two fire points of 1298 stay out of reach (Clemson's after deckhouse, Yugumo's bridge top).
- NorthamptonREAL has a hole in its deck at z 57-71 m (the model itself).
