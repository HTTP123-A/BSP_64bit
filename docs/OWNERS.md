# Class and file owners (libfix claims, 25.12)

No OWNERS.md existed at t7 184a01549: this file holds the claims of branch `libfix` only; merge the rows into the coordinator's list.

| What | Owner | Where |
|---|---|---|
| Class 1954 Hawker Sea Fury FB.11 (loadout, slots 20..25) and its model's added slots | libfix | tools/postwar_units/units.py (entry seafury_fb11) |
| Model models/ships/ussr/typhoon_ultra.MMOD, texture names of the hull (class 974) | libfix | tools/libfix/fix_typhoon.py |
| Library check (every row has a class, a model, and a plane holds its loadout) | libfix | tools/checks/library_check.py |

Not touched: classes 1955-1958 (pwmodels), 986 Akula, 83 Type A, 2 Hornet (looked at, left as they are: see the report to main).
